typedef struct S { char pad[8]; char *p8; char pad2[0xA]; s16 s16; } S;
extern s32 playSound(s32, void *, s32);
extern f32 func_8023B800(void *, void *);
extern void func_8025BF10(void *);
extern void func_80268E6C(s32, s32);
extern u16 gCameraMotionMode;
extern char D_8007558C[];

void func_80260678(S *arg0) {
    char *p = arg0->p8;
    if (!(gCameraMotionMode & 4) && arg0->s16 != 0x10 && func_8023B800(D_8007558C, p + 0x24) < *(f32 *)0x20B408) {
        playSound(0xD0, D_8007558C, 0);
        func_8025BF10(arg0);
        func_80268E6C(9, 0x28);
    }
}

