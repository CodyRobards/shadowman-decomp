typedef struct { f32 x, y, z; } Vec3_BAEC;
typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    u8 pad14[8];
    f32 unk1C;
    u8 pad20[4];
    Vec3_BAEC pos;
    u8 pad30[4];
    f32 m[3][3];
} Rec_BAEC;
typedef struct { u8 pad0[0x1C]; f32 unk1C; } Sub_BAEC;
typedef struct { u8 pad0[8]; Sub_BAEC *unk8; u8 padC[0xC]; s32 unk18; } Obj_BAEC;
typedef struct { u8 pad0[0x78]; s32 unk78; u8 pad7C[0x10]; s32 unk8C; void *unk90; u8 pad94[4]; Obj_BAEC *unk98; } Glob_BAEC;
typedef struct { u8 pad0[0xB0]; s32 unkB0; u8 padB4[0x12]; s16 unkC6; } A_BAEC;
typedef struct { u8 pad0[8]; s32 unk8; u8 padC[0xC]; s32 unk18; } B_BAEC;
void start_motion(void *, void *, s32, s32, s32, s32);
void trace_collision(Vec3_BAEC *, Vec3_BAEC *, f32);
f32 get_object_longest_edge_yaw(void *);
extern A_BAEC gContacts;
extern B_BAEC gActorSlots;
extern s32 gActiveModel;
extern Glob_BAEC gSweepState;
extern s32 gTraceMode;
extern char gCameraMotion[];
extern s16 D_8007553A;
extern Rec_BAEC gCamera;

/**
 * Handles camera contact: probes from the camera position, then traces in mode 3 toward the
 * camera-matrix-transformed offset point; on a hit it sets the camera yaw (+0x1C) from the hit
 * object's longest edge (adding the sub-object yaw for type-2 parents) and starts the matching camera
 * motion 0x17/0x18/0x19, otherwise it sets D_8007553A to 0x4A.
 */
void update_camera_contact_yaw(void) {
    Vec3_BAEC v;
    Vec3_BAEC out;
    Vec3_BAEC *src;
    f32 (*m)[3];
    Rec_BAEC *rec;
    f32 probeRadius;
    f32 upOffset;
    f32 x;
    f32 hitYaw;

    if (gContacts.unkB0 != 0 && gContacts.unkC6 != 0 && (gActorSlots.unk18 == 0 || gActorSlots.unk8 == 0)) {
        rec = &gCamera;
        v = rec->pos;
        v.y += *(f32 *)0x217FE4;
        v.z += *(f32 *)0x217FE8;
        probeRadius = *(f32 *)0x217FE8;
        v.x += probeRadius;
        trace_collision(&rec->pos, &v, probeRadius);
        if (gSweepState.unk78 == 0) {
            src = &v;
            upOffset = *(f32 *)0x217FEC;
            v.x = 0.0f;
            v.y = upOffset;
            v.z = *(f32 *)0x217FF0;
            m = rec->m;
            out.x = src->y * m[0][1] + src->z * m[0][2];
            out.y = src->y * m[1][1] + src->z * m[1][2];
            out.z = src->y * m[2][1] + src->z * m[2][2];
            out.x += rec->pos.x;
            out.y += rec->pos.y;
            out.z += rec->pos.z;
            x = v.x;
            v = rec->pos;
            v.y += upOffset;
            rec->unk10 = x;
            gTraceMode = 3;
            trace_collision(&v, &out, probeRadius);
            gActiveModel = gSweepState.unk8C;
            if (gSweepState.unk90 != 0 && gSweepState.unk78 != 0) {
                hitYaw = get_object_longest_edge_yaw(gSweepState.unk90);
                rec->unk1C = hitYaw;
                if (gSweepState.unk98 != 0 && gSweepState.unk98->unk18 == 2) {
                    rec->unk1C = hitYaw + gSweepState.unk98->unk8->unk1C;
                }
                if (gActorSlots.unk8 == 0) {
                    if (gActorSlots.unk18 == 0) {
                        start_motion(&gCamera, gCameraMotion, 0x17, 0xA, 0x28, 2);
                    } else {
                        start_motion(&gCamera, gCameraMotion, 0x18, 0xA, 0x28, 2);
                    }
                } else if (gActorSlots.unk18 == 0) {
                    start_motion(&gCamera, gCameraMotion, 0x19, 0xA, 0x28, 2);
                }
                return;
            }
        }
        D_8007553A = 0x4A;
    }
}
