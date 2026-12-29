extern s32 gInputPressed;
extern s32 gActorSlots[];
extern s32 D_80075518;
extern s32 gCamera;
void func_8023DF7C(s32 *, s32 *, s32, s32, s32, s32);

void func_802C9AC8(void) {
    if (gInputPressed & 0x80) {
        func_8023DF7C(&gCamera, &D_80075518, 0x59, 0xA, 0x28, 2);
    }
    if (gActorSlots[6] == 0) {
        func_8023DF7C(&gCamera, &D_80075518, 0x37, 0xA, 0x28, 2);
    }
    if (gActorSlots[2] != 0) {
        func_8023DF7C(&gCamera, &D_80075518, 0x59, 0xA, 0x28, 2);
    }
}

