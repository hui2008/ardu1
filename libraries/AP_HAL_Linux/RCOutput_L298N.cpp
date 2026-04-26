#include "RCOutput_L298N.h"

#if CONFIG_HAL_BOARD_SUBTYPE == HAL_BOARD_SUBTYPE_LINUX_DUFFY

#include <AP_HAL/AP_HAL.h>
#include <AP_Math/AP_Math.h>

extern const AP_HAL::HAL &hal;

namespace Linux {

RCOutput_L298N::RCOutput_L298N()
    : _pwm{}
    , _pending{}
    , _freq_hz(1000)
    , _corked(false)
    , _enabled{}
{
}

RCOutput_L298N::~RCOutput_L298N()
{
    for (uint8_t i = 0; i < MAX_MOTORS; i++) {
        delete _pwm[i];
    }
}

void RCOutput_L298N::init()
{
    _motors[0] = {HAL_L298N_MOTOR_A_IN1_PIN, HAL_L298N_MOTOR_A_IN2_PIN,
                  HAL_L298N_MOTOR_A_PWM_CHIP, HAL_L298N_MOTOR_A_PWM_CHAN};
    _motors[1] = {HAL_L298N_MOTOR_B_IN1_PIN, HAL_L298N_MOTOR_B_IN2_PIN,
                  HAL_L298N_MOTOR_B_PWM_CHIP, HAL_L298N_MOTOR_B_PWM_CHAN};

    for (uint8_t i = 0; i < MAX_MOTORS; i++) {
        // setup direction GPIOs
        hal.gpio->pinMode(_motors[i].in1_pin, HAL_GPIO_OUTPUT);
        hal.gpio->pinMode(_motors[i].in2_pin, HAL_GPIO_OUTPUT);
        hal.gpio->write(_motors[i].in1_pin, 0);
        hal.gpio->write(_motors[i].in2_pin, 0);

        // setup PWM via sysfs
        _pwm[i] = NEW_NOTHROW PWM_Sysfs(_motors[i].pwm_chip, _motors[i].pwm_channel);
        if (!_pwm[i]) {
            AP_HAL::panic("RCOutput_L298N: unable to allocate PWM channel %u", i);
        }
        _pwm[i]->init();
        _pwm[i]->set_freq(_freq_hz);
        _pwm[i]->set_duty_cycle(0);
        _pwm[i]->set_polarity(PWM_Sysfs::Polarity::NORMAL);
        _pwm[i]->enable(false);

        _pending[i] = 1500;  // centered = stopped
        _enabled[i] = false;
    }
}

void RCOutput_L298N::set_freq(uint32_t chmask, uint16_t freq_hz)
{
    for (uint8_t i = 0; i < MAX_MOTORS; i++) {
        if (chmask & (1U << i)) {
            _pwm[i]->set_freq(freq_hz);
        }
    }
    _freq_hz = freq_hz;
}

uint16_t RCOutput_L298N::get_freq(uint8_t ch)
{
    if (ch >= MAX_MOTORS) {
        return 0;
    }
    return _pwm[ch]->get_freq();
}

void RCOutput_L298N::enable_ch(uint8_t ch)
{
    if (ch >= MAX_MOTORS) {
        return;
    }
    _pwm[ch]->enable(true);
    _enabled[ch] = true;
}

void RCOutput_L298N::disable_ch(uint8_t ch)
{
    if (ch >= MAX_MOTORS) {
        return;
    }
    // coast: both direction pins low, PWM off
    hal.gpio->write(_motors[ch].in1_pin, 0);
    hal.gpio->write(_motors[ch].in2_pin, 0);
    _pwm[ch]->set_duty_cycle(0);
    _pwm[ch]->enable(false);
    _enabled[ch] = false;
}

void RCOutput_L298N::write(uint8_t ch, uint16_t period_us)
{
    if (ch >= MAX_MOTORS) {
        return;
    }
    if (_corked) {
        _pending[ch] = period_us;
    } else {
        _apply(ch, period_us);
    }
}

uint16_t RCOutput_L298N::read(uint8_t ch)
{
    if (ch >= MAX_MOTORS) {
        return 1500;
    }
    return _pending[ch];
}

void RCOutput_L298N::read(uint16_t *period_us, uint8_t len)
{
    for (uint8_t i = 0; i < MIN(len, MAX_MOTORS); i++) {
        period_us[i] = _pending[i];
    }
    for (uint8_t i = MAX_MOTORS; i < len; i++) {
        period_us[i] = 1500;
    }
}

void RCOutput_L298N::cork(void)
{
    _corked = true;
}

void RCOutput_L298N::push(void)
{
    if (!_corked) {
        return;
    }
    for (uint8_t i = 0; i < MAX_MOTORS; i++) {
        _apply(i, _pending[i]);
    }
    _corked = false;
}

void RCOutput_L298N::_apply(uint8_t ch, uint16_t period_us)
{
    if (ch >= MAX_MOTORS || !_pwm[ch] || !_enabled[ch]) {
        return;
    }

    _pending[ch] = period_us;

    uint8_t in1, in2;
    uint32_t duty_ns;
    const uint32_t period_ns = 1000000000UL / _freq_hz;

    if (period_us > DEADBAND_HIGH) {
        // forward
        in1 = 1;
        in2 = 0;
        const float magnitude = constrain_float(float(period_us - 1500) / 500.0f, 0.0f, 1.0f);
        duty_ns = uint32_t(magnitude * period_ns);
    } else if (period_us < DEADBAND_LOW) {
        // reverse
        in1 = 0;
        in2 = 1;
        const float magnitude = constrain_float(float(1500 - period_us) / 500.0f, 0.0f, 1.0f);
        duty_ns = uint32_t(magnitude * period_ns);
    } else {
        // deadband — coast
        in1 = 0;
        in2 = 0;
        duty_ns = 0;
    }

    hal.gpio->write(_motors[ch].in1_pin, in1);
    hal.gpio->write(_motors[ch].in2_pin, in2);
    _pwm[ch]->set_duty_cycle(duty_ns);
}

}  // namespace Linux

#endif  // HAL_BOARD_SUBTYPE_LINUX_DUFFY
