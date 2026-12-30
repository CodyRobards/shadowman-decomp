s32 func_80108B30();
s32 func_80109DB4();
s32 setMem();
s32 start_motion();
s32 get_state_value();
s32 func_802A3588();
extern s32 gInputHeld;
extern u8 D_80030E58;
extern char gChannel1EffectOffset[];
extern s32 gAltViewActive;
extern char gCameraMotion[];
extern s16 D_8007552C;
extern char gCamera[];
extern u8 D_8007DB81;

void func_802CE8F4(void) {
    char sp18[0x10];

    if (!(gInputHeld & 0x200) || ((get_state_value(9) == 0) && (D_8007552C >= 0x29) && (D_8007DB81 == 0))) {
        setMem(sp18, 0, 0xC);
        if ((gAltViewActive == 0) && (D_80030E58 != 0)) {
            D_80030E58 = 0;
            func_802A3588(sp18, gChannel1EffectOffset, 0xD);
        }
        if ((get_state_value(9) == 0) && (func_80108B30() == 0)) {
            func_80109DB4(1);
        }
        start_motion(gCamera, gCameraMotion, 0xF3, 0xA, 0x46, 1);
    }
}

