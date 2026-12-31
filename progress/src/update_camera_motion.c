extern f32 gFrameDelta;
typedef struct {
    f32 x, y, z;
} MotionVec;

typedef struct {
    u8 pad00[0xC];
    MotionVec motion;
    u8 pad18[0xC];
    f32 factor;
    u8 pad28[0x10];
} MotionEntry;

typedef struct {
    u8 pad00[4];
    s16 index;
    u8 pad06[0x16];
    u16 mode;
    u8 pad1E[0x10];
    s16 threshold;
    MotionEntry *entries;
} MotionPlayer;

typedef struct {
    u8 pad00[0xC];
    MotionVec velocity;
    u8 pad18[0x1C];
    f32 matrix[9];
} MotionObject;

typedef struct {
    s32 ticks;
    MotionVec motion;
} MotionAccumulator;

typedef struct {
    u8 pad00[0x1C];
    MotionVec velocity;
} MotionOutput;

typedef struct {
    u8 pad00[8];
    s16 enabled;
    u8 pad0A[0x2A];
} MotionMap;

extern MotionPlayer gCameraMotion;
extern u16 gCameraMotionMode, gExternalMotionActive;
extern s32 gFrameTicks, gLevelId;
extern f32 D_80045418;
extern MotionAccumulator gMotionAccum;
extern MotionVec gCameraOffset, gExternalMotion, gMotionImpulse;
extern MotionOutput gCameraSweep;
extern const MotionMap gLevels[];

f32 powf(f32, f32);
void transform_vector(f32, f32, f32, MotionVec *, f32 *);

static inline f32 weight(f32 t, f32 decay) {
    if (t == 1.0f) {
        return 1.0f;
    }
    return t * (1.0f - decay) / (1.0f - t);
}

/**
 * Advances the camera actor's velocity from the current camera-motion entry: the entry's motion is
 * transformed into world space and blended into the velocity (all axes, XZ only, or a plain per-tick
 * add, depending on the motion mode), with gravity added when the mode allows and the fall speed
 * clamped in some levels. It then writes the frame's motion into gCameraSweep - velocity times
 * gFrameDelta plus the decaying external motion and the one-frame impulse - and clears the impulse.
 */
void update_camera_motion(MotionObject *obj) {
    MotionVec worldMotion;
    MotionVec worldAccum;
    s32 index;
    MotionEntry *entries;
    f32 x, y, z, decay, amount, len;
    s32 adjustY, adjustAll, adjustXZ, external, i;

    adjustY = 0;
    adjustAll = 0;
    adjustXZ = 0;
    external = 0;
    x = obj->velocity.x;
    y = obj->velocity.y;
    z = obj->velocity.z;
    index = gCameraMotion.index;
    entries = gCameraMotion.entries;
    decay = powf(entries[index].factor, gFrameDelta);
    transform_vector(entries[index].motion.x, entries[index].motion.y, entries[index].motion.z, &worldMotion, obj->matrix);
    len = gCameraOffset.x * gCameraOffset.x + gCameraOffset.y * gCameraOffset.y + gCameraOffset.z * gCameraOffset.z;
    if (gExternalMotionActive || len > 1.0f) {
        external = 1;
    }
    if (!external) {
        if (gCameraMotionMode & 0x10) {
            worldMotion.x = worldMotion.z = 0.0f;
        }
        gMotionAccum.ticks += gFrameTicks;
        if (gCameraMotionMode & 0x20) {
            adjustAll = 1;
        } else {
 adjustAll = 0;
 }
    } else {
        gMotionAccum.ticks = 0;
        if (gCameraMotion.threshold <= gFrameTicks) {
            if (!(gCameraMotion.mode & 1)) {
                adjustAll = 1;
            } else {
 adjustAll = 0;
 }
        } else if (!(gCameraMotion.mode & 1)) {
            adjustAll = 1;
        } else {
            adjustXZ = 1;
        }
    }
    if (!(gCameraMotionMode & 0x40)) {
        adjustY = 1;
    }
    if (adjustY) {
        worldMotion.y += -1.0f;
        if (external && D_80045418 < 0.8f && D_80045418 > 0.2f) {
            worldMotion.y = worldMotion.y + -1.0f - D_80045418;
        }
    }
    transform_vector(gMotionAccum.motion.x, gMotionAccum.motion.y, gMotionAccum.motion.z, &worldAccum, obj->matrix);
    worldMotion.x += worldAccum.x;
    worldMotion.y += worldAccum.y;
    worldMotion.z += worldAccum.z;
    amount = weight(entries[index].factor, decay);
    if (adjustAll) {
        x = x * decay + amount * worldMotion.x;
        y = y * decay + amount * worldMotion.y;
        z = z * decay + amount * worldMotion.z;
    } else if (adjustXZ) {
        x = x * decay + amount * worldMotion.x;
        z = z * decay + amount * worldMotion.z;
        y += gFrameDelta * worldMotion.y;
    } else {
        x += gFrameDelta * worldMotion.x;
        y += gFrameDelta * worldMotion.y;
        z += gFrameDelta * worldMotion.z;
    }
    if (gLevelId != 12 && gLevels[gLevelId].enabled == 1) {
        if (y < -30.0f) {
            y = -30.0f;
        }
    }
    obj->velocity.x = x;
    obj->velocity.y = y;
    obj->velocity.z = z;
    gCameraSweep.velocity.x = obj->velocity.x * gFrameDelta;
    gCameraSweep.velocity.y = obj->velocity.y * gFrameDelta;
    gCameraSweep.velocity.z = obj->velocity.z * gFrameDelta;
    gCameraSweep.velocity.x += gExternalMotion.x * gFrameDelta;
    gCameraSweep.velocity.y += gExternalMotion.y * gFrameDelta;
    gCameraSweep.velocity.z += gExternalMotion.z * gFrameDelta;
    for (i = 0; i < gFrameTicks; i++) {
        gExternalMotion.x *= 0.8f;
        gExternalMotion.y *= 0.8f;
        gExternalMotion.z *= 0.8f;
    }
    gCameraSweep.velocity.x += gMotionImpulse.x;
    gCameraSweep.velocity.y += gMotionImpulse.y;
    gCameraSweep.velocity.z += gMotionImpulse.z;
    gMotionImpulse.x = 0.0f;
    gMotionImpulse.y = 0.0f;
    gMotionImpulse.z = 0.0f;
}
