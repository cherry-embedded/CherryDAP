//
// Created by yekai on 2025/3/17.
//
#include "neopixel.h"

NeoPixel_SPI_Polling::NeoPixel_SPI_Polling(uint32_t pixel_cnt, uint8_t *buffer, uint8_t *spi_buffer) :
        NeoPixel(interface_type_t::SPI_POLLING, pixel_cnt, buffer), spi_buffer(spi_buffer) {
    if (this->spi_buffer != nullptr) {
        memset(this->spi_buffer, 0, CalcSpiBufferSize(pixel_cnt));
    }
}

void NeoPixel_SPI_Polling::Flush() {
    if (buffer == nullptr || spi_buffer == nullptr || config.trans == nullptr) {
        return;
    }
    for (uint32_t j = 0; j < 3 * pixel_cnt; j++) {
        uint8_t byte = buffer[j];
        for (auto i = 0; i < 8; i++) {
            if (byte & 0x80) { // positive
                spi_buffer[j * 8 + i] = _bit1_pulse_width;
            } else {  // negative
                spi_buffer[j * 8 + i] = _bit0_pulse_width;
            }
            byte <<= 1;
        }
    }
    this->config.trans(spi_buffer, CalcSpiBufferSize(pixel_cnt), config.user_data);
}
