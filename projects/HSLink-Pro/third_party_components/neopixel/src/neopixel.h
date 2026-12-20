#pragma once

#include <cstdint>
#include <cstring>

struct Color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

class NeoPixel {
public:
    enum class interface_type_t : uint8_t {
        GPIO_POLLING,
        SPI_POLLING,
        SPI_DMA
    };

    enum class color_type_t : uint8_t {
        COLOR_R,
        COLOR_G,
        COLOR_B
    };

    NeoPixel(interface_type_t interfaceType, uint32_t pixel_cnt, uint8_t *buffer);

    void SetPixel(uint8_t pixel_idx, uint32_t color);

    void SetPixel(uint8_t pixel_idx, uint8_t r, uint8_t g, uint8_t b);

    void SetPixel(uint8_t pixel_idx, const Color &color);

    void ModifyPixel(uint8_t pixel_idx, color_type_t color, uint8_t value);

    virtual void Flush() = 0;

protected:
    ~NeoPixel() = default;

    interface_type_t interfaceType;
    uint32_t pixel_cnt;
    uint8_t *buffer;
};

class NeoPixel_GPIO_Polling : public NeoPixel {
public:
    struct interface_config_t {
        void (*init)(void *user_data){};
        void (*set_level)(uint8_t level, void *user_data){};
        void (*lock)(void *user_data){};
        void (*unlock)(void *user_data){};
        uint32_t high_nop_cnt{};
        uint32_t low_nop_cnt{};
        void *user_data{};
    };

    NeoPixel_GPIO_Polling(uint32_t pixel_cnt, uint8_t *buffer) :
            NeoPixel(interface_type_t::GPIO_POLLING, pixel_cnt, buffer) {}

    ~NeoPixel_GPIO_Polling() = default;

    void SetInterfaceConfig(const interface_config_t *config) {
        if (!config) {
            return;
        }
        this->config = *config;
        if (this->config.init) {
            this->config.init(this->config.user_data);
        }
    }

    __attribute__((section(".fast")))
    void Flush() override;

private:
    interface_config_t config{};
};

class NeoPixel_SPI_Polling : public NeoPixel {
public:
    struct interface_config_t {
        void (*init)(void *user_data){};
        void (*trans)(uint8_t *data, uint32_t len, void *user_data){};
        void *user_data{};
    };

    static constexpr uint32_t CalcSpiBufferSize(uint32_t pixel_cnt) {
        return pixel_cnt * 3 * 8 + 75;
    }

    NeoPixel_SPI_Polling(uint32_t pixel_cnt, uint8_t *buffer, uint8_t *spi_buffer);

    ~NeoPixel_SPI_Polling() = default;

    void SetInterfaceConfig(const interface_config_t *config) {
        if (!config) {
            return;
        }
        this->config = *config;
        if (this->config.init) {
            this->config.init(this->config.user_data);
        }
    }

    void Flush() override;

private:
    interface_config_t config{};

    uint8_t *spi_buffer;

    static constexpr uint8_t _bit0_pulse_width = 0xe0;  /* 0b11100000 40% high */
    static constexpr uint8_t _bit1_pulse_width = 0xF8;  /* 0b11111000 60% high */
};

