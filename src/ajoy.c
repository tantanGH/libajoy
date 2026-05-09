#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <x68k/iocs.h>
#include <x68k/dos.h>
#include "ajoy.h"

//
//  read analog stick data
//    buffer must have 5 words (10 bytes)
//      buffer[0] ... stick up/down
//      buffer[1] ... stick left/right
//      buffer[2] ... throttle up/down
//      buffer[3] ... option up/down
//      buffer[4] ... trigger -|-|-|-|A|B|A'|B'|A+A'|B+B'|C|D|E1|E2|START|SELECT
//
int32_t ajoy_read(uint16_t* buffer) {

    struct iocs_regs in_regs = { 0 };
    struct iocs_regs out_regs = { 0 };

    in_regs.d0 = 0xF2;
    in_regs.d1 = 0;
    in_regs.a1 = (uint32_t)buffer;

    _iocs_trap15(&in_regs, &out_regs);

    int32_t rc = out_regs.d0;

    return rc;
}

//
//  set/get mode
//    0: digital
//    1: analog
//   -1: get current mode
//
int16_t ajoy_mode(int16_t mode) {
    
    struct iocs_regs in_regs = { 0 };
    struct iocs_regs out_regs = { 0 };

    in_regs.d0 = 0xF2;
    in_regs.d1 = 1;
    in_regs.d2 = mode;

    _iocs_trap15(&in_regs, &out_regs);

    int32_t rc = out_regs.d0;

    return (int16_t)rc;
}

//
//  set/get speed
//    0: highest
//    1:
//    2:
//    3: lowest
//   -1: get current speed
//
int16_t ajoy_speed(int16_t speed) {

    struct iocs_regs in_regs = { 0 };
    struct iocs_regs out_regs = { 0 };

    in_regs.d0 = 0xF2;
    in_regs.d1 = 2;
    in_regs.d2 = speed;

    _iocs_trap15(&in_regs, &out_regs);
  
    int32_t rc = out_regs.d0;

    return (int16_t)rc;
}

//
//  check ajoy.x availability
//
int32_t ajoy_isavailable() {
  int32_t v = (int32_t)_dos_intvcg(0x1f2);
  return (v < 0 || (v >= 0xfe0000 && v <= 0xffffff)) ? 0 : 1;
}