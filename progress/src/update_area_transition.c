/* One row of the area transition table: the value handed on and the area id to load. */
typedef struct {
    s32 value;
    u8 unk04[3];
    u8 id;
} TransitionEntry;
typedef struct { TransitionEntry entries[11]; } TransitionTable;
typedef struct { f32 x, y, z, unk0C; } TransitionPoint;
typedef struct { f32 m[3][3]; f32 t[3]; } TransitionMatrix;
typedef struct {
    u8 pad00[0x3C];
    TransitionMatrix matrix;
    u8 pad6C[0x98];
    f32 scale;
} TransitionCamera;
/* The mesh the wipe collapses: count says how many transition points it has. */
typedef struct { u8 pad00[0x32]; u16 count; } TransitionMesh;

extern const TransitionTable gAreaTransitionTable;
extern f32 gTransitionDir, gTransitionRadiusSq;
extern s32 gNextLevelId;
extern TransitionCamera *gView;
extern TransitionPoint *gTransitionPoints;
extern s32 gLevelId;
extern s16 gCameraMotion[];
extern s32 gCamera;
extern TransitionMesh *gTransitionMesh;
extern u8 gAreaId;
extern s32 gTransitionRowBase;
typedef struct { f32 x, y, z; } Vec3;
extern Vec3 gTransitionCenter;
extern s32 gSaveMenuState[];
void send_channel_stop_message(void);
s32 receive_reply_is_zero(void *);
void start_screen_fade(s32, s16, s8, s8, s8);
s32 screen_fade_active(void);
void start_motion(void *, void *, s32, s32, s32, s32);

/* Maps the world point in through the matrix (and the camera scale) to get out. */
static inline void transform(TransitionPoint *out, Vec3 *in, f32 *m, f32 *scale) {
f32 x = in->x * m[0] + in->y * m[1] + in->z * m[2] + m[9];
out->y = in->x * m[3] + in->y * m[4] + in->z * m[5] + m[10];
out->z = in->x * m[6] + in->y * m[7] + in->z * m[8] + m[11];
out->y *= *scale; out->x = x;
}

/**
 * Runs the wipe that changes area. gTransitionRadiusSq grows (or shrinks, while gTransitionDir is -1)
 * and every transition point inside it is dragged onto the centre, until the whole mesh has collapsed;
 * at that point the camera motion starts and the next area is looked up in gAreaTransitionTable from
 * the current gLevelId. Once the wipe has opened again the direction is flipped back so the next
 * transition can close.
 */
void update_area_transition(void) {
    TransitionTable table = gAreaTransitionTable;
    TransitionPoint center;
    TransitionPoint delta;
    TransitionPoint *point;
    s32 i, outside, collapsed, pointCount, tableIndex;

    gTransitionRadiusSq += gTransitionDir * __builtin_sqrtf(gTransitionRadiusSq) * gFrameDelta;
    pointCount = gTransitionMesh->count;
    transform(&center, &gTransitionCenter, (f32 *)&gView->matrix, &gView->scale);
    collapsed = 0;
    outside = 0;
    point = gTransitionPoints;
    for (i = 0; i < pointCount; i++, point++) {
        f32 distance, factor;
        delta.x = (point->x - center.x) * 0.25f;
        delta.y = (point->y - center.y) * 0.25f;
        delta.z = (point->z - center.z) * 0.25f;
        distance = delta.x * delta.x + delta.z * delta.z;
        if (distance < gTransitionRadiusSq) {
            if (distance < gTransitionRadiusSq - 10000.0f) {
                point->x = center.x;
                point->y = center.y;
                point->z = center.z;
                collapsed++;
            } else {
                factor = (1.0f - (gTransitionRadiusSq - distance) * 0.0001f) * 4.0f;
                point->x = center.x + factor * delta.x;
                point->y = center.y + factor * delta.y;
                point->z = center.z + factor * delta.z;
            }
        } else {
            outside++;
        }
    }

    if ((gTransitionRadiusSq > 300000.0f || collapsed == pointCount) &&
        gTransitionDir == 1.0f) {
        s16 *motion = gCameraMotion;
        if (motion[2] == 0x3A) {
            start_screen_fade(4, 0x32, 0, 0, 0);
        }
        start_motion(&gCamera, motion, 0, 0xA, 0, 2);
        if ((u8)screen_fade_active() == 0) {
            /* Every world keeps its own row of the transition table. */
            tableIndex = gTransitionRowBase;
            if (gLevelId == 2 || gLevelId == 0x12) {
                tableIndex += 7;
            }
            if (gLevelId == 0x13 || gLevelId == 3) {
                tableIndex = 0xA;
            }
            if (gLevelId == 1 || gLevelId == 0x11) {
                tableIndex = 6;
            }
            gNextLevelId = table.entries[tableIndex].value;
            gAreaId = table.entries[tableIndex].id;
            receive_reply_is_zero(gSaveMenuState);
            send_channel_stop_message();
        }
    }
    if (gTransitionRadiusSq <= 1.0f || outside == pointCount) {
        if (gTransitionDir == -1.0f) {
            gTransitionDir = 1.0f;
            gTransitionRadiusSq = -1.0f;
            start_motion(&gCamera, gCameraMotion, 0, 0xA, 0, 2);
        }
    }
}
