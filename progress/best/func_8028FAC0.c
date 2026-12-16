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
    s32 unkC8;
    s32 unkCC;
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
    s32 unk28;
    s32 unk2C;
} Cam8028;

#define gObj (*(Obj8028 **)0x8007AFF8)
#define gCam (*(Cam8028 **)0x8006A4FC)
#define gPos (*(S_D_80075568_Layout *)0x80075568)
s32 func_80109318(s16, s32, s32);
u32 func_80113AD0(void);
void func_80270090(u8);
f32 func_802701A4(s32, s32, s32, s32, s32, s32, f32);
void func_80270E0C(f32);
void func_80270E5C(void);
u8 func_80272144(f32, u8);
void func_802745C4(s32, s32, s32, s32);
void func_802776D8(s32);
u8 func_8029001C(void);
void func_80290098(f32);
void func_80290320(void);
void func_8029045C(void);

void func_8028FAC0(void)
{
    Obj8028 *p;
    Obj8028 *p_1____;
    Obj8028 *p_1___;
    Obj8028 *p_1__;
    Obj8028 *p_1_;
    Obj8028 *p_1;
    f32 d;
    f32 a;
    s16 t;

    p = gObj;
    gCam->unk10 = 0.0f;
    p->unkD4 -= *(const f32 *)0x215610;
    if (p->unkD4 <= 0.0f) {
        if (p->unk38 == 1) {
            gObj->unkD4 = (s32)func_80113AD0() % 63 + 63;
        }
        p = gObj;
        d = *(const f32 *)0x215614;
        if (d < p->unkD4 || p->unk38 == 1) {
            func_80109318(d < p->unkD4 ? 0xB1 : (s32)func_80113AD0() % 3 + 0x8E, (s32)&gCam->unk24, 0);
        }
    }
    p_1____ = gObj;
    if (p_1____->unk98 != 0) {
        p_1____->unk98--;
    }
    func_80270E5C();
    p_1___ = gObj;
    switch (p_1___->unk3B) {
    case 0:
        func_802745C4(-1, -1, -1, 0);
        break;
    case 1:
        if (p_1___->unk38 == 1) {
            if (func_80272144(*(const f32 *)0x215618, 1) && !func_8029001C()) {
                func_80270090(0x14);
            }
        } else {
            func_80270090(2);
        }
        break;
    case 0x14:
        p_1___->unk70 = gPos.pos.x;
        a = p_1___->unk84 + *(const f32 *)0x21561C;
        p_1___->unk74 = gPos.pos.y;
        p_1___->unk78 = gPos.pos.z;
        if (a < 0.0f) {
            a += *(const f32 *)0x215620;
        }
        if (*(const f32 *)0x215624 < a) {
            a -= *(const f32 *)0x215624;
        }
        gCam->unk1C = a;
        func_802776D8(p_1___->unk3B);
        p_1__ = gObj;
        p_1__->unkAC = 0x32;
        p_1__->unkAA = 0xFA;
        p_1__->unkA0 = 0xC8;
        gObj->unkD4 = (s32)(func_80113AD0() & 0xF);
        func_80270090(2);
        break;
    case 2:
        if (p_1___->unkAC != 0) {
            p_1___->unkAC--;
            func_80270E0C(((s8 *)&p_1___->unk9C)[1]);
        }
        p_1 = gObj;
        if (p_1->unkA4 != 0) {
            p_1->unkA4--;
            gCam->unk10 = *(const f32 *)0x215628;
        } else {
            gCam->unk10 = 0.0f;
            if (p_1->unkA6 != 0) {
                if (--p_1->unkA8 < 0) {
                    p_1->unkA6--;
                    gCam->unk10 = *(const f32 *)0x21562C;
                }
            }
        }
        if (*(s32 *)&gObj->unkA4 == 0) {
            p = gObj;
            t = (func_80113AD0() & 0xF) + 0xF;
            p->unkA4 = t;
            p->unkA6 = t;
            gObj->unkA8 = func_80113AD0() & 0x1E;
        }
        p_1_ = gObj;
        p_1_->unkA0--;
        if (p_1_->unkAA != 0) {
            if (--p_1_->unkAA <= 0) {
                gObj->unkAA = func_80113AD0() & 0x16;
                gObj->unkAC = func_80113AD0() & 0x16;
                if ((s32)func_80113AD0() % 100 > 50) {
                    gObj->unk9C = (func_80113AD0() & 7) + 7;
                } else {
                    gObj->unk9C = -((func_80113AD0() & 7) + 7);
                }
            }
        }
        if (func_802701A4(gObj->unkC8, gObj->unkCC, gObj->unkD0,
                          gCam->unk24, gCam->unk28, gCam->unk2C,
                          *(const f32 *)0x215630) != *(const f32 *)0x215634
            || gObj->unkA0 <= 0) {
            gObj->unk38 = 0;
            if (gObj->unk90 == 0) {
                func_80290320();
            } else {
                func_8029045C();
            }
        }
        func_80290098(gObj->unk38 != 1 ? *(const f32 *)0x215638 : *(const f32 *)0x21563C);
        gObj->unk9A = 0;
        break;
    }
}
