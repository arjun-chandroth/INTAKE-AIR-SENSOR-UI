#ifndef __PM25_CPP_WRAPPER_H__
#define __PM25_CPP_WRAPPER_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void pm25_cpp_init(void);
uint16_t pm25_cpp_get_pm1_0(void);
uint16_t pm25_cpp_get_pm2_5(void);
uint16_t pm25_cpp_get_pm10(void);

#ifdef __cplusplus
}
#endif

#endif
