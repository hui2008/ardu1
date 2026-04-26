#pragma once

#include "AP_HAL_Linux.h"

#if CONFIG_HAL_BOARD_SUBTYPE == HAL_BOARD_SUBTYPE_LINUX_DUFFY

#include "PWM_Sysfs.h"

namespace Linux {

class RCOutput_L298N : public AP_HAL::RCOutput {
public:
    struct MotorDef {
        uint8_t in1_pin;       // GPIO for forward direction
        uint8_t in2_pin;       // GPIO for reverse direction
        uint8_t pwm_chip;      // sysfs PWM chip number
        uint8_t pwm_channel;   // sysfs PWM channel number
    };

    RCOutput_L298N();
    ~RCOutput_L298N();

    void init() override;
    void set_freq(uint32_t chmask, uint16_t freq_hz) override;
    uint16_t get_freq(uint8_t ch) override;
    void enable_ch(uint8_t ch) override;
    void disable_ch(uint8_t ch) override;
    void write(uint8_t ch, uint16_t period_us) override;
    uint16_t read(uint8_t ch) override;
    void read(uint16_t *period_us, uint8_t len) override;
    void cork(void) override;
    void push(void) override;

private:
    static constexpr uint8_t MAX_MOTORS = 2;
    static constexpr uint16_t DEADBAND_LOW  = 1490;
    static constexpr uint16_t DEADBAND_HIGH = 1510;

    MotorDef _motors[MAX_MOTORS];
    PWM_Sysfs_Base *_pwm[MAX_MOTORS];
    uint16_t _pending[MAX_MOTORS];
    uint16_t _freq_hz;
    bool _corked;
    bool _enabled[MAX_MOTORS];

    void _apply(uint8_t ch, uint16_t period_us);
};

}  // namespace Linux

#endif  // HAL_BOARD_SUBTYPE_LINUX_DUFFY
