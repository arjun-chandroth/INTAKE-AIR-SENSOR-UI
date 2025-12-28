#ifndef __ARDUINO_H__
#define __ARDUINO_H__

#include <stdint.h>
#include <stddef.h>

// Minimal Arduino.h compatibility for ESP-IDF

typedef unsigned char boolean;
typedef uint8_t byte;

// Forward declaration for Wire 
class TwoWire;
extern TwoWire Wire;

#endif
