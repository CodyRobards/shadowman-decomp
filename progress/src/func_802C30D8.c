typedef struct { f32 x, y, z; } Vec3_30D8;
typedef struct { u8 pad0[0x10]; f32 unk10; u8 pad14[0x10]; Vec3_30D8 pos; } Rec68_30D8;
typedef struct { u8 pad0[0x40C]; s32 unk40C; s32 unk410; } Sub_30D8;
typedef struct { u8 pad0[0x2E]; s16 unk2E; Sub_30D8 *unk30; } Rec18_30D8;
void start_motion(void *, void *, s32, s32, s32, s32);
extern s16 D_80044EC6;
extern f32 D_80045418;
extern u16 gExternalMotionActive;
extern s32 gGroundContactState;
extern f32 gFrameDelta;
extern Rec18_30D8 gCameraMotion;
extern Rec68_30D8 gCamera;
extern Vec3_30D8 gPrevCameraPos;
extern Vec3_30D8 gGroundContactPos;

void func_802C30D8(void) {
    f32 dx, dy, dz;

    if (D_80044EC6 == 0) {
        if (gCamera.unk10 <= *(f32 *)0x2183BC) {
            gCameraMotion.unk30->unk410 = 0;
            gCameraMotion.unk30->unk40C = 0;
            start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
        }
        if (gExternalMotionActive != 0 && gCameraMotion.unk2E >= 0x29) {
            start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x28, 2);
            gGroundContactState = 2;
            gGroundContactPos = gCamera.pos;
        }
    } else if (gCameraMotion.unk2E >= 0x29 || D_80045418 > *(f32 *)0x2183C0) {
        dx = gPrevCameraPos.x - gCamera.pos.x;
        dy = gPrevCameraPos.y - gCamera.pos.y;
        dz = gPrevCameraPos.z - gCamera.pos.z;
        if (dx * dx + dy * dy + dz * dz < gFrameDelta * *(f32 *)0x2183C4) {
            start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0x28, 2);
            gGroundContactState = 2;
            gGroundContactPos = gCamera.pos;
        }
    }
}

