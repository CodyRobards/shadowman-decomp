typedef struct { char pad[8]; s16 f8; char pad2[0x2A]; } Ent34;
s32 func_8023DF7C();
s32 func_802C7FF4();
extern Ent34 D_209890[];
extern s32 gInputHeld;
extern s32 D_80074BB0;
extern char D_80075518[];
extern char gCamera[];

void func_802CAFA0(void) {
    if ((gInputHeld & 1) && (func_802C7FF4() != 0)) {
        if (D_209890[D_80074BB0].f8 == 0) {
            func_8023DF7C(gCamera, D_80075518, 0x20, 0xA, 0x28, 2);
        } else {
            func_8023DF7C(gCamera, D_80075518, 0x1F, 0xA, 0x28, 2);
        }
    }
}

