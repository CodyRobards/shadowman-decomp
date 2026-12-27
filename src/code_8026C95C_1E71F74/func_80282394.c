#include "common.h"

/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
void func_802823C4(f32, f32, f32); /* matched callee */
void func_80282394(void) {
    func_802823C4(*(f32 *)0x214BC4, *(f32 *)0x214BC8, 55.0f);
}
