#include "WaveshareDisplay.h"

#include <Wire.h>

using namespace display;



static constexpr int PIN_SDA = 11;
static constexpr int PIN_SCL = 10;
static constexpr uint8_t EXPANDER_ADDRESS = 0x20;
static constexpr uint8_t EXPANDER_OUTPUT_REG = 0x01;
static constexpr uint8_t EXPANDER_CONFIG_REG = 0x03;
static constexpr uint8_t EXPANDER_PIN_LCD_RESET = 0x02;

WaveshareDisplay::WaveshareDisplay() {
    {
        auto cfg = busInstance.config();
        cfg.spi_host = SPI2_HOST;
        cfg.spi_mode = 0;
        cfg.freq_write = 40000000UL;
        cfg.freq_read = 16000000UL;
        cfg.spi_3wire = true;
        cfg.use_lock = true;
        cfg.dma_channel = SPI_DMA_CH_AUTO;
        cfg.pin_sclk = 40;
        cfg.pin_io0 = 46;
        cfg.pin_io1 = 45;
        cfg.pin_io2 = 42;
        cfg.pin_io3 = 41;
        busInstance.config(cfg);
        panelInstance.setBus(&busInstance);
    }

    {
        auto cfg = panelInstance.config();
        cfg.pin_cs = 21;
        cfg.pin_rst = -1;
        cfg.pin_busy = -1;
        cfg.panel_width = 360;
        cfg.panel_height = 360;
        cfg.memory_width = 360;
        cfg.memory_height = 360;
        cfg.offset_x = 0;
        cfg.offset_y = 0;
        cfg.offset_rotation = 0;
        cfg.dummy_read_pixel = 8;
        cfg.dummy_read_bits = 1;
        cfg.readable = false;
        cfg.invert = true;
        cfg.rgb_order = true;
        cfg.dlen_16bit = false;
        cfg.bus_shared = false;
        panelInstance.config(cfg);
    }

    {
        auto cfg = lightInstance.config();
        cfg.pin_bl = 5;
        cfg.invert = false;
        cfg.freq = 20000;
        cfg.pwm_channel = 1;
        lightInstance.config(cfg);
        panelInstance.setLight(&lightInstance);
    }

    setPanel(&panelInstance);
}

bool WaveshareDisplay::begin() {
    resetPanel();
    return init();
}

void WaveshareDisplay::resetPanel() {
    Wire.begin(PIN_SDA, PIN_SCL);
    writeExpanderRegister(EXPANDER_CONFIG_REG, 0x00);
    writeExpanderRegister(EXPANDER_OUTPUT_REG, 0xFF & ~EXPANDER_PIN_LCD_RESET);
    delay(10);
    writeExpanderRegister(EXPANDER_OUTPUT_REG, 0xFF);
    delay(50);
}

void WaveshareDisplay::writeExpanderRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(EXPANDER_ADDRESS);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}
