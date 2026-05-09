#ifndef __H_AJOY__
#define __H_AJOY__

#include <stdint.h>
#include <stddef.h>

int32_t ajoy_read(uint16_t* buffer);
int16_t ajoy_mode(int16_t mode);
int16_t ajoy_speed(int16_t speed);
int32_t ajoy_isavailable(void);

#endif