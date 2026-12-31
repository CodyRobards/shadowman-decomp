typedef struct {
    u8 pad00[4];
    u16 flags;
    u8 pad06[0x32];
} AnimEntry8128;

typedef struct {
    s16 index0;
    s16 index1;
    s16 anim;
    u8 pad06[0x10];
    s16 frame;
    u8 pad18[0xA];
    s16 unk22;
    u8 pad24[0xC];
    AnimEntry8128 *entries;
} AnimState8128;

typedef struct {
    u8 pad00[8];
    s16 field08;
    u8 pad0A[0x2A];
} AnimRow8128;

typedef struct {
    u8 pad00[8];
    s32 first;
    u8 pad0C[0xC];
    s32 second;
} AnimInput8128;

extern AnimRow8128 gLevels[];
extern s32 gInputHeld, gInputPressed, gCameraButton80Latch, gLevelId;
extern AnimInput8128 gActorSlots;
extern AnimState8128 gCameraMotion, gCamera;
extern u8 gCameraPos[];

void start_motion(void *, void *, s32, s32, s32, s32);
s32 camera_motion_frame_before_limit(void);
s32 camera_path_clear(void);
f32 trace_horiz_clearance(void *);
f32 trace_vert_clearance(void *);

/**
 * Per-frame camera-motion state machine (called via a table): probes horizontal and vertical clearance
 * at the camera position ('first'/'second' clearance results, zeroed when an actor slot is busy), then
 * starts/switches camera motions in response to blocked/clear probes, entry flags, and held/pressed
 * input bits (0x80 latch, bit 0, bit 1).
 */
void update_camera_motion_state_machine(void) {
    s32 first = (s32)trace_horiz_clearance(gCameraPos);
    s32 second = (s32)trace_vert_clearance(gCameraPos);
    if (gActorSlots.first != 0) {
        first = 0;
    }
    if (gActorSlots.second != 0) {
        second = 0;
    }

    if ((gInputHeld & 0x80) && gCameraButton80Latch == 0) {
        gCameraButton80Latch = 1;
        if (gCameraMotion.anim == 0x43) {
            start_motion((u8 *)gCameraPos - 0x24, &gCameraMotion, 0x5C, 10, 0, 2);
        } else if (gCameraMotion.anim == 0x42) {
            start_motion(gCameraPos - 0x24, &gCameraMotion, 0x5D, 10, 0, 2);
        } else {
            start_motion(gCameraPos - 0x24, &gCameraMotion, 0x5B, 10, 0, 2);
        }
    }
    if ((u32)((u16)gCameraMotion.anim - 0x42) < 2U) {
        if (second != 0 && first != 0) {
            start_motion(&gCamera, &gCameraMotion, 0x41, 10, 40, 2);
        }
        if (gCameraMotion.anim == 0x43 && second != 0 && first == 0) {
            start_motion(&gCamera, &gCameraMotion, 0x42, 10, 20, 2);
        }
        if (gCameraMotion.anim == 0x42 && first != 0 && second == 0) {
            start_motion(&gCamera, &gCameraMotion, 0x43, 10, 20, 2);
        }
    }
    if (gCameraMotion.anim == 0x41) {
        if (second == 0) {
            start_motion(&gCamera, &gCameraMotion, 0x43, 10, 40, 2);
        } else if (first == 0) {
            start_motion(&gCamera, &gCameraMotion, 0x42, 10, 40, 2);
        }
    }
    if (gCameraMotion.anim == 0x43 && gCameraMotion.index1 != -1 && (gCameraMotion.entries[gCameraMotion.index1].flags & 2)) {
        start_motion(&gCamera, &gCameraMotion, 0xBC, 10, 0, 2);
    }
    if (gCameraMotion.anim == 0x42 && gCameraMotion.index0 != -1 && (gCameraMotion.entries[gCameraMotion.index0].flags & 2)) {
        start_motion(&gCamera, &gCameraMotion, 0xBE, 10, 0, 2);
    }
    if (gCameraMotion.anim == 0xBE && (gCameraMotion.index0 == -1 || !(gCameraMotion.entries[gCameraMotion.index0].flags & 2))) {
        start_motion(&gCamera, &gCameraMotion, 0xBF, 10, 0, 2);
    }
    if (gCameraMotion.anim == 0xBC && (gCameraMotion.index1 == -1 || !(gCameraMotion.entries[gCameraMotion.index1].flags & 2))) {
        start_motion(&gCamera, &gCameraMotion, 0xBD, 10, 0, 2);
    }
    if (gCameraMotion.anim == 0x1B && (gInputHeld & 1) && gCameraMotion.frame >= 0xAB && camera_path_clear()) {
        if (gLevels[gLevelId].field08 == 0) {
            start_motion(&gCamera, &gCameraMotion, 0x20, 0x6E, 40, 2);
        } else {
            start_motion(&gCamera, &gCameraMotion, 0x1F, 0x6E, 40, 2);
        }
        return;
    }
    if (gCameraMotion.anim == 0x4B && (gInputHeld & 1) && gCameraMotion.frame >= 0xAB && camera_path_clear()) {
        start_motion(&gCamera, &gCameraMotion, 0x47, 0x82, 40, 2);
        return;
    }
    if (gCameraMotion.anim == 0x4C && (gInputHeld & 1) && gCameraMotion.frame >= 0x5B && camera_path_clear()) {
        start_motion(&gCamera, &gCameraMotion, 0x48, 0x82, 40, 2);
        return;
    }
    if (((gInputPressed & 1) || (camera_motion_frame_before_limit() && (gInputHeld & 1))) && camera_path_clear()) {
        if (gCameraMotion.anim == 0x43) {
            start_motion(&gCamera, &gCameraMotion, 0x47, 10, 40, 2);
        } else if (gCameraMotion.anim == 0x42) {
            start_motion(&gCamera, &gCameraMotion, 0x48, 10, 40, 2);
        } else if (gLevels[gLevelId].field08 == 0) {
            start_motion(&gCamera, &gCameraMotion, 0x20, 10, 40, 2);
        } else {
            start_motion(&gCamera, &gCameraMotion, 0x1F, 10, 40, 2);
        }
    }
    if (first == 0 && second == 0) {
        start_motion(&gCamera, &gCameraMotion, 0x12, 10, 40, 2);
        gCameraMotion.unk22 = 0x40;
    }
    if (gInputPressed & 2) {
        if (gCameraMotion.anim == 0x41) {
            start_motion(&gCamera, &gCameraMotion, 0x44, 10, 0, 2);
        } else if (gCameraMotion.anim == 0x43) {
            start_motion(&gCamera, &gCameraMotion, 0x45, 10, 0, 2);
        } else if (gCameraMotion.anim == 0x42) {
            start_motion(&gCamera, &gCameraMotion, 0x46, 10, 0, 2);
        }
    }
}

