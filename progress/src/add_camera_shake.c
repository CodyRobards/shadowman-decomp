typedef struct { f32 x; f32 y; f32 z; } V3f;
typedef struct { char pad0[0xA]; s16 unkA; char padC[0x16]; s16 unk22; char pad24[0xA]; s16 unk2E; } S75518;
typedef struct { char pad0[8]; f32 unk8; char padC[0x4C]; } S44EB0;
typedef struct { char pad0[0x24]; V3f unk24; char pad30[0x10]; } S75558;
typedef struct { char pad0[0x24]; V3f unk24; } S75568;
extern s32 D_80030E34;
extern s32 gCameraEventFlags;
extern S44EB0 gContacts[];
extern f32 gTransitionRadiusSq;
extern s32 D_800458F0;
extern s32 gAltViewActive;
extern s32 D_800753E4;
extern u8 *D_80075510;
extern S75518 gCameraMotion;
extern s16 D_8007551C;
extern u16 gCameraMotionMode;
extern S75558 *gCameraTargets;
extern S75568 gCamera;
extern u8 gCameraPos[];
extern s32 gUnderwater;
extern u8 D_8007DB7F;
extern u8 gFreezeUpdates;
void start_motion(void *, void *, s32, s32, s32, s32);
void func_80267A40(void);
void func_80267B80(void *, s32, s32);
void func_80268390(u32);
int get_state_value(int);
s32 func_80108B30(void);
u32 randomNext(void);
void playSound(s32, void *, s32);

void add_camera_shake(f32 argF, void *arg1, s32 arg2, s32 arg3) {
    f32 unused0[4];
    V3f pos;
    f32 unused1[4];
    S75568 *obj = &gCamera;

    pos = obj->unk24;
    if ((gAltViewActive != 0 || (D_80030E34 < 3 && D_800753E4 == 0 && D_800458F0 == 0 && D_8007551C != 0x76 && !(gTransitionRadiusSq > 0.0f) && *(s16 *)(D_80075510 + 0x16) != 1 && gFreezeUpdates == 0))
        && (arg2 != 3 || !(gCameraEventFlags & 4)) && !(gCameraMotionMode & 4)) {
        if (D_8007DB7F == 0) {
            func_80268390((u32)({ u32 a; if (!(*(f32 *)0x20DF64 <= argF)) a = (s32)argF; else { a = (s32)(argF - *(f32 *)0x20DF64); a |= 0x80000000; } a; }));
        }
        if (get_state_value(1) <= 0) {
            func_80267B80(arg1, arg2, arg3);
            return;
        }
        if (gUnderwater != 0) {
            if (gCameraMotion.unkA != 0 || gCameraMotion.unk2E < 0x19) {
                if (gCameraMotion.unk22 == 0x2D) {
                    start_motion(&gCamera, &gCameraMotion, 0x2D, 0, 0x14, 2);
                } else if (gCameraMotion.unk22 == 0x2E) {
                    start_motion(&gCamera, &gCameraMotion, 0x2E, 0, 0x14, 2);
                } else if (gCameraMotion.unk22 == 0x2F) {
                    start_motion(&gCamera, &gCameraMotion, 0x2F, 0, 0x14, 2);
                } else {
                    func_80267A40();
                }
            } else {
                func_80267A40();
            }
            playSound(0xC6, gCameraPos, 0);
        } else {
            switch (D_8007551C) {
            case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x3E: case 0x3F: case 0xA4: case 0xA5:
                start_motion(&gCamera, &gCameraMotion, 0xB4, 0, 0x14, 2);
                break;
            case 0x34: case 0x35: case 0x36: case 0x9F: case 0xA0: case 0xA1:
                start_motion(&gCamera, &gCameraMotion, 0xB3, 0, 0x14, 2);
                break;
            case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x4B: case 0x4C:
                start_motion(&gCamera, &gCameraMotion, 0xB7, 0, 0x14, 2);
                break;
            case 0x6F: case 0x70: case 0x71: case 0x72:
                break;
            default:
                switch ((s32)randomNext() % 3) {
                case 0:
                    start_motion(&gCamera, &gCameraMotion, 0x6A, 0, 0, 2);
                    break;
                case 1:
                    start_motion(&gCamera, &gCameraMotion, 0x68, 0, 0, 2);
                    break;
                case 2:
                default:
                    start_motion(&gCamera, &gCameraMotion, 0x69, 0, 0, 2);
                    break;
                }
                break;
            }
            if (arg3 >= 0x16) {
                arg3 -= 0x16;
                if (arg3 < 0x10) {
                    pos.y += gContacts[arg3].unk8;
                }
            } else if (arg3 >= 0) {
                pos.x = gCameraTargets[arg3].unk24.x;
                pos.y = gCameraTargets[arg3].unk24.y;
                pos.z = gCameraTargets[arg3].unk24.z;
            }
            if (func_80108B30() == 0) {
                if (arg2 != 3) {
                    s32 half = get_state_value(1) * 2;
                    if (get_state_value(0) < half) {
                        playSound(0xC6, gCameraPos, 0);
                    } else {
                        playSound(0xCA, gCameraPos, 0);
                    }
                } else {
                    playSound(0xBF, gCameraPos, 0);
                }
            }
        }
    }
}
