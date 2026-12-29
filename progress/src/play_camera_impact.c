typedef struct { u8 pad[0x1C]; u16 flags; } S75518;
void playSound(s32, void *, s32);
void func_8022B090(void);
void func_8022B588(void *);
void start_motion(void *, void *, s32, s32, s32, s32);
void func_80247F98(s32);
s32 pick_random_impact_motion();
void func_80268E6C(s32, s32);
void init_effect_channel(s32, s32);
s32 flag_is_set(s32);
void start_ambient_effect(s32, s32, s32, s32, s32);
void func_802D2B40(s32);
extern s32 D_80030C74, gLevelId, gAltViewActive, D_800753E4, D_80075510, gUnderwater;
extern S75518 gCameraMotion;
extern s32 gCamera[], gCameraPos[], gSaveMenuState[];
typedef struct { s32 unk0; s32 kind; u8 pad8[0x48]; } KindRow;
typedef struct { u8 pad0[8]; KindRow *rows; } RowOwner;
typedef struct { u8 pad0[8]; RowOwner *owner; u8 padC[0x38]; s32 row; } Shooter;
extern Shooter *gCurEffectOwner;

void play_camera_impact(s32 arg0, s32 arg1, s32 arg2)
{
    S75518 *p;

    func_8022B588(gSaveMenuState);
    func_8022B090();
    if (gAltViewActive) {
        gAltViewActive = 0;
        D_800753E4 = 0;
        D_80030C74 = 1;
    }
    p = &gCameraMotion;
    if (p->flags & 4) {
        return;
    }
    if (flag_is_set(0x8A)) {
        playSound(0xC0, gCameraPos, 0);
        start_motion(gCameraPos - 9, p, pick_random_impact_motion(), 0xA, 0x4B, 2);
        func_802D2B40(0x10);
        return;
    }
    func_80268E6C(4, -10000);
    init_effect_channel(0, 0);
    init_effect_channel(1, 0);
    if (gUnderwater) {
        playSound(0xC3, gCameraPos, 0);
        start_motion(gCameraPos - 9, p, 0x67, 0xA, 0x78, 2);
        if (arg1 == 3) {
            start_ambient_effect(3, arg0, arg2, 0, 0x6E);
        } else {
            start_ambient_effect(0xA, arg0, arg2, 0, gLevelId ? 0x32A : 0x6E);
        }
        return;
    }
    switch (arg1) {
    case 8:
        start_ambient_effect(8, arg0, arg2, 0, 0x6E);
        start_motion(gCamera, p, 0xB0, 0xA, 0x4B, 2);
        func_80247F98(D_80075510);
        return;
    case 9:
        playSound(0xC2, gCameraPos, 0);
        start_ambient_effect(9, arg0, arg2, 0, 0x6E);
        start_motion(gCameraPos - 9, p, 0xB2, 0xA, 0x4B, 2);
        return;
    case 3:
        playSound(0xC1, gCameraPos, 0);
        start_ambient_effect(3, arg0, arg2, 0, 0x6E);
        start_motion(gCameraPos - 9, p, 0xB1, 0xA, 0x4B, 2);
        return;
    case 5:
        switch (gCurEffectOwner->owner->rows[gCurEffectOwner->row].kind) {
        case 1:
            start_ambient_effect(3, arg0, arg2, 1, 0x6E);
            playSound(0xC1, gCameraPos, 0);
            start_motion(gCameraPos - 9, p, 0xB1, 0xA, 0x4B, 2);
            return;
        case 3:
            start_motion(gCamera, p, pick_random_impact_motion(), 0xA, 0x4B, 2);
            start_ambient_effect(5, arg0, arg2, 0, 0x6E);
            return;
        default:
            start_motion(gCamera, p, pick_random_impact_motion(), 0xA, 0x4B, 2);
            start_ambient_effect(5, arg0, arg2, 0, 0x6E);
            return;
        }
    default:
        playSound(0xC0, gCameraPos, 0);
        start_ambient_effect(arg1, arg0, arg2, 0, 0x6E);
        start_motion(gCameraPos - 9, &gCameraMotion, pick_random_impact_motion(), 0xA, 0x4B, 2);
        return;
    }
}
