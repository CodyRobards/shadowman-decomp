typedef struct {
    char pad0[0xA];
    s16 unkA;
} S80075518;

s32 func_8023DF7C();
void update_camera_ground_contact();
void func_802C382C();
void func_802C3934(f32);
void func_802C49AC();
void func_802CC190();
extern s32 gInputHeld;
extern s32 gInputPressed;
extern f32 D_8003B030;
extern s32 D_800458AC;
extern S80075518 D_80075518;
extern char gCamera[];

void func_802C4E98(void) {
    s32 flags = gInputHeld;

    if ((flags & 0x28) != 0x28 && !(flags & 0x01000000)) {
        func_8023DF7C(gCamera, &D_80075518, 0, 0xA, 0x2D, 2);
    }
    if (*(volatile s32 *)&gInputHeld & 1) {
        func_8023DF7C(gCamera, &D_80075518, 0x63, 0xA, 0x2D, 2);
    }
    if (*(volatile s32 *)&gInputHeld & 2) {
        D_8003B030 = *(f32 *)0x218478;
    }
    if (*(volatile s32 *)&gInputHeld & 0x80) {
        if (D_800458AC == 0) {
            D_800458AC = 1;
            func_8023DF7C(gCamera, &D_80075518, 0x98, 0xA, 0x2D, 2);
        }
    }
    if (gInputPressed & 0x40) {
        func_8023DF7C(gCamera, &D_80075518, 0x9C, 0xA, 0x2D, 2);
    }
    func_802C3934(*(f32 *)0x21847C);
    func_802C49AC();
    update_camera_ground_contact();
    if (D_80075518.unkA == 0) {
        func_802CC190();
    }
    func_802C382C();
}

