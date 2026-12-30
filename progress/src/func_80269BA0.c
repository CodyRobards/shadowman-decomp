/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;



#define M2C_CARRY 0

#endif

M2C_UNK func_8026A714(M2C_UNK *, f32, f32, f32, s32); /* extern */
extern u16 gGauge2Red;
extern u16 gGauge2Green;
extern u16 gGauge2Blue;
extern u16 gGauge3Red;
extern u16 gGauge3Green;
extern u16 gGauge3Blue;
extern M2C_UNK D_80030F40;
extern M2C_UNK gLevelGaugeState;

void func_80269BA0(void) {
  s8 *temp;
    temp = (s8 *)(&gLevelGaugeState);
    if ((*(s32 *)(temp + (0x80))) != 0) {
        func_8026A714(&D_80030F40, 10.0f, 0.0f, (f32) (*(s32 *)((s8 *)(&gLevelGaugeState) + (0x80))), (((gGauge3Red << 8) & ~0x7FF) | ((gGauge3Green * 8) & 0x7C0) | (((u16) gGauge3Blue >> 2) & 0x3E) | 1) & 0xFFFF);
    }
    if ((*(s32 *)((s8 *)(&gLevelGaugeState) + (0x80))) != (*(s32 *)((s8 *)(&gLevelGaugeState) + (0x78)))) {
        func_8026A714(&D_80030F40, 10.0f, (f32) (*(s32 *)((s8 *)(&gLevelGaugeState) + (0x80))), (f32) (*(s32 *)((s8 *)(&gLevelGaugeState) + (0x78))), (((gGauge2Red << 8) & ~0x7FF) | ((gGauge2Green * 8) & 0x7C0) | (((u16) gGauge2Blue >> 2) & 0x3E) | 1) & 0xFFFF);
    }
    if ((*(s32 *)((s8 *)(&gLevelGaugeState) + (0x78))) != 0x2710) {
        func_8026A714(&D_80030F40, 10.0f, (f32) (*(s32 *)((s8 *)(&gLevelGaugeState) + (0x78))), 10000.0f, 0);
    }
}

