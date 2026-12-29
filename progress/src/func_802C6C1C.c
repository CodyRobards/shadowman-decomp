typedef struct { u8 pad0[0x1C]; f32 unk1C; u8 pad20[0x28]; f32 unk48; u8 pad4C[0x2C]; f32 unk78; u8 pad7C[0x2C]; f32 unkA8; u8 padAC[0x5C]; f32 unk108; } Parts;
typedef struct { s32 unk0; s16 state; u8 pad6[0x3E]; Parts *parts; } Actor;
typedef struct { u8 pad0[0x1C]; f32 unk1C; } Body;
extern f32 gStickXNeg[];
extern s32 gInputHeld;
extern Actor D_80075518;
extern Body gCamera;
void func_8023DF7C(void *, void *, s32, s32, s32, s32);
void func_802C413C(void);
void func_802C2CC0(void);
void update_camera_ground_contact(void);
void func_802CC190(void);

void func_802C6C1C(void) {
    switch (D_80075518.state) {
    case 6:
        gCamera.unk1C -= gFrameDelta * (gStickXNeg[0] * *(const f32 *)0x21850C);
        if (!(gInputHeld & 4)) {
            func_8023DF7C(&gCamera, &D_80075518, 0, 0xA, 0x4B, 2);
        }
        break;
    case 7:
        gCamera.unk1C += gFrameDelta * (gStickXNeg[1] * *(const f32 *)0x218510);
        if (!(gInputHeld & 8)) {
            func_8023DF7C(&gCamera, &D_80075518, 0, 0xA, 0x4B, 2);
        }
        break;
    }

    if ((gInputHeld & 0x24) == 0x24 || (gInputHeld & 0x800000)) {
        func_8023DF7C(&gCamera, &D_80075518, 0xA6, 0xA, 0x3C, 2);
    } else if ((gInputHeld & 0x28) == 0x28) {
        func_8023DF7C(&gCamera, &D_80075518, 0xA7, 0xA, 0x3C, 2);
    }

    if (gInputHeld & 4) {
        D_80075518.parts->unk1C += (*(const f32 *)0x218514 - D_80075518.parts->unk1C) * *(const f32 *)0x218518;
        D_80075518.parts->unkA8 += (*(const f32 *)0x21851C - D_80075518.parts->unkA8) * *(const f32 *)0x218518;
        D_80075518.parts->unk78 += (*(const f32 *)0x21851C - D_80075518.parts->unk78) * *(const f32 *)0x218518;
        D_80075518.parts->unk48 += (*(const f32 *)0x21851C - D_80075518.parts->unk48) * *(const f32 *)0x218518;
        D_80075518.parts->unk108 += (*(const f32 *)0x218520 - D_80075518.parts->unk108) * *(const f32 *)0x218518;
    } else if (gInputHeld & 8) {
        D_80075518.parts->unk1C += (*(const f32 *)0x218524 - D_80075518.parts->unk1C) * *(const f32 *)0x218528;
        D_80075518.parts->unkA8 += (*(const f32 *)0x21852C - D_80075518.parts->unkA8) * *(const f32 *)0x218528;
        D_80075518.parts->unk78 += (*(const f32 *)0x21852C - D_80075518.parts->unk78) * *(const f32 *)0x218528;
        D_80075518.parts->unk48 += (*(const f32 *)0x21852C - D_80075518.parts->unk48) * *(const f32 *)0x218528;
        D_80075518.parts->unk108 += (*(const f32 *)0x218530 - D_80075518.parts->unk108) * *(const f32 *)0x218528;
    }

    func_802C413C();
    func_802C2CC0();
    update_camera_ground_contact();
    func_802CC190();
}

