#ifndef __WIRE_H__
#define __WIRE_H__

#include <stdint.h>
#include "driver/i2c.h"

class TwoWire {
public:
    TwoWire() {}
    
    void begin() {}
    void begin(uint8_t address) {}
    
    void beginTransmission(uint8_t address) {
        _addr = address;
        _buf_index = 0;
    }
    
    uint8_t endTransmission(void) {
        // Simple I2C write
        i2c_cmd_handle_t cmd = i2c_cmd_link_create();
        i2c_master_start(cmd);
        i2c_master_write_byte(cmd, (_addr << 1) | I2C_MASTER_WRITE, true);
        for (int i = 0; i < _buf_index; i++) {
            i2c_master_write_byte(cmd, _write_buf[i], true);
        }
        i2c_master_stop(cmd);
        
        esp_err_t ret = i2c_master_cmd_begin(I2C_NUM_0, cmd, pdMS_TO_TICKS(1000));
        i2c_cmd_link_delete(cmd);
        
        _buf_index = 0;
        return (ret == ESP_OK) ? 0 : 1;
    }
    
    void write(uint8_t data) {
        if (_buf_index < 32) {
            _write_buf[_buf_index++] = data;
        }
    }
    
    void write(const uint8_t *data, size_t quantity) {
        for (size_t i = 0; i < quantity && _buf_index < 32; i++) {
            _write_buf[_buf_index++] = data[i];
        }
    }
    
    void requestFrom(uint8_t address, uint8_t quantity) {
        _addr = address;
        _read_index = 0;
        _read_count = 0;
        
        // Simple I2C read
        i2c_cmd_handle_t cmd = i2c_cmd_link_create();
        i2c_master_start(cmd);
        i2c_master_write_byte(cmd, (_addr << 1) | I2C_MASTER_READ, true);
        
        if (quantity > 1) {
            i2c_master_read(cmd, _read_buf, quantity - 1, I2C_MASTER_ACK);
        }
        i2c_master_read_byte(cmd, &_read_buf[quantity - 1], I2C_MASTER_NACK);
        i2c_master_stop(cmd);
        
        esp_err_t ret = i2c_master_cmd_begin(I2C_NUM_0, cmd, pdMS_TO_TICKS(1000));
        i2c_cmd_link_delete(cmd);
        
        if (ret == ESP_OK) {
            _read_count = quantity;
        }
    }
    
    uint8_t read(void) {
        if (_read_index < _read_count) {
            return _read_buf[_read_index++];
        }
        return 0;
    }
    
    int available(void) {
        return (_read_index < _read_count) ? 1 : 0;
    }
    
private:
    uint8_t _addr = 0;
    uint8_t _write_buf[32];
    uint8_t _buf_index = 0;
    uint8_t _read_buf[256];
    uint8_t _read_index = 0;
    uint8_t _read_count = 0;
};

extern TwoWire Wire;

#endif
