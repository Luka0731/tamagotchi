#pragma once

#include <LovyanGFX.hpp>



namespace display {

    class WaveshareDisplay : public lgfx::LGFX_Device {
        public:
            WaveshareDisplay();

            bool begin();

        private:
            lgfx::Panel_ST77916 panelInstance;
            lgfx::Bus_SPI busInstance;
            lgfx::Light_PWM lightInstance;

            void resetPanel();
            void writeExpanderRegister(uint8_t reg, uint8_t value);
    };

}
