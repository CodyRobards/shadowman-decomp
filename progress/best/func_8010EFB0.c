#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
#endif

extern s32 D_8006A5B4;
M2C_UNK func_801104B0();

void func_8010EFB0(s32 arg0) {
    if (*(s32 *)0x80027410 == 0) {
        *(s32 *)0x80027410 = arg0;
        func_801104B0();
    }
}
