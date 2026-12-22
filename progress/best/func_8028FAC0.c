typedef struct {
    u8 pad00[0x38];
    u8 unk38;
    u8 pad39[2];
    u8 unk3B;
    u8 pad3C[0x34];
    f32 unk70;
    f32 unk74;
    f32 unk78;
    u8 pad7C[8];
    f32 unk84;
    u8 pad88[8];
    u16 unk90;
    u8 pad92[6];
    u16 unk98;
    s16 unk9A;
    s16 unk9C;
    u8 pad9E[2];
    s16 unkA0;
    u8 padA2[2];
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    s16 unkAA;
    s16 unkAC;
    u8 padAE[0x1A];
    f32 unkC8;
    f32 unkCC;
    s32 unkD0;
    f32 unkD4;
} Obj8028;

typedef struct {
    u8 pad00[0x10];
    f32 unk10;
    u8 pad14[8];
    f32 unk1C;
    u8 pad20[4];
    s32 unk24;
    f32 unk28;
    f32 unk2C;
} Cam8028;

#define gObj (*(Obj8028 **)(objBase - 0x5008))
#define gCam (*(Cam8028 **)(camBase - 0x5B04))
#define gPos (*(S_D_80075568_Layout *)0x80075568)
s32 func_80109318(s16, s32, s32);
u32 func_80113AD0(void);
void func_80270090(u8);
f32 func_802701A4(f32, f32, s32, s32, f32, f32, f32);
void func_80270E0C(f32);
void func_80270E5C(void);
u8 func_80272144(f32, u8);
s32 func_802745C4(s32, s32, s32, s32);
void func_802776D8(s32);
u8 func_8029001C(void);
void func_80290098(f32);
void func_80290320(void);
void func_8029045C(void);

void func_8028FAC0(void)
{
    u8 *objBase;
    u8 *camBase;
    f32 d;
    f32 a;
    s16 t;

    camBase = (u8 *)0x80070000;
    objBase = (u8 *)0x80080000;
    gCam->unk10 = 0.0f;
    gObj->unkD4 -= *(const f32 *)0x215610;
    if (gObj->unkD4 <= 0.0f) {
        if (gObj->unk38 == 1) {
            gObj->unkD4 = (s32)func_80113AD0() % 63 + 63;
        }
        d = *(const f32 *)0x215614;
        if (d < gObj->unkD4 || gObj->unk38 == 1) {
            if (d < gObj->unkD4) {
                func_80109318(0xB1, (s32)&gCam->unk24, 0);
            } else {
                func_80109318((s32)func_80113AD0() % 3 + 0x8E, (s32)&gCam->unk24, 0);
            }
        }
    }
    if (gObj->unk98 != 0) {
        gObj->unk98--;
    }
    func_80270E5C();
    {
    Obj8028 *obj = gObj;
    switch (obj->unk3B) {
        f32 temp;
    case 0:
        func_802745C4(-1, -1, -1, 0);
        break;
    case 1:
        if (obj->unk38 == 1) {
            if (func_80272144(*(const f32 *)0x215618, 1) && !func_8029001C()) {
                func_80270090(0x14);
            }
        } else {
            func_80270090(2);
        }
        break;
    case 0x14:
        obj->unk70 = gPos.pos.x;
        a = obj->unk84 + *(const f32 *)0x21561C;
        obj->unk74 = gPos.pos.y;
        temp = gPos.pos.z;
        obj->unk78 = temp;
        if (a < 0.0f) {
            a += *(const f32 *)0x215620;
        }
        if (*(const f32 *)0x215624 < a) {
            a -= *(const f32 *)0x215624;
        }
        do { gCam->unk1C = a; } while (0);
        func_802776D8(obj->unk3B);
        obj = gObj;
        obj->unkAC = 0x32;
        obj->unkAA = 0xFA;
        obj->unkA0 = 0xC8;
        gObj->unkD4 = (s32)(func_80113AD0() & 0xF);
        func_80270090(2);
        break;
    case 2:
        if (obj->unkAC != 0) {
            obj->unkAC--;
            func_80270E0C(((s8 *)&obj->unk9C)[1]);
        }
        {
            Cam8028 *camera;
            f32 speed;
            obj = gObj;
            camera = gCam;
            if (obj->unkA4 != 0) {
                speed = *(const f32 *)0x215628;
                obj->unkA4--;
                goto set_camera;
            }
            camera->unk10 = 0.0f;
            if (obj->unkA6 != 0) {
                s16 count = obj->unkA8 - 1;
                obj->unkA8 = count;
                if (count < 0) {
                    speed = *(const f32 *)0x21562C;
                    obj->unkA6--;
set_camera:
                    camera->unk10 = speed;
                }
            }
        }
        if (*(s32 *)&gObj->unkA4 == 0) {
            t = (func_80113AD0() & 0xF) + 0xF;
            gObj->unkA6 = gObj->unkA4 = t;
            gObj->unkA8 = func_80113AD0() & 0x1E;
        }
        obj = gObj;
        obj->unkA0--;
        if (obj->unkAA != 0) {
            if (--obj->unkAA <= 0) {
                gObj->unkAA = func_80113AD0() & 0x16;
                gObj->unkAC = func_80113AD0() & 0x16;
                if ((s32)func_80113AD0() % 100 > 50) {
                    gObj->unk9C = (func_80113AD0() & 7) + 7;
                } else {
                    gObj->unk9C = -((func_80113AD0() & 7) + 7);
                }
            }
        }
        {
            Cam8028 *cam = gCam;
            Obj8028 *source = gObj;
        if (func_802701A4(source->unkC8, source->unkCC, source->unkD0,
                          cam->unk24, cam->unk28, cam->unk2C,
                          *(const f32 *)0x215630) != *(const f32 *)0x215634
            || gObj->unkA0 <= 0) {
            gObj->unk38 = 0;
            if (gObj->unk90 == 0) {
                func_80290320();
            } else {
                func_8029045C();
            }
        }
        }
        func_80290098(gObj->unk38 != 1 ? *(const f32 *)0x215638 : *(const f32 *)0x21563C);
        gObj->unk9A = 0;
        break;
    }
    }
}
