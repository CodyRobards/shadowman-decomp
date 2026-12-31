/* Spawn definition table entry consumed by spawn_effect_at. */
typedef struct CameraEffectDef CameraEffectDef;
/* Camera-motion object holding the 0x40-byte motion transform table. */
typedef struct CameraMotionObject CameraMotionObject;

s8 *set_mem(s8 *, s8, s32);
void transform_motion_point(void *, s32, void *, void *);
void *spawn_effect_at(void *, void *, CameraEffectDef *, s32, s32, s32);
void play_indexed_sound(void *, s32);

extern CameraMotionObject gCameraMotion;
extern s32 D_80072BC8;
extern CameraEffectDef D_21792C;

/**
 * Spawn the camera-motion effect at the current camera motion position.
 * The zero point is transformed by camera-motion entry D_80072BC8 of
 * gCameraMotion (with a zero input this yields that entry's translation,
 * i.e. the world position), then the effect definition at D_21792C is
 * spawned there with a zero direction. If the spawn fails (no node
 * returned), indexed sound 0x48 is played at the position.
 * The [4] arrays keep the original 0x10-byte stack slots; only xyz
 * (first 0xC bytes) are used.
 */
void spawn_camera_motion_effect(void) {
    f32 inputPoint[4];
    f32 worldPoint[4];

    set_mem((s8 *) inputPoint, 0, 0xC);
    transform_motion_point(&gCameraMotion, D_80072BC8, inputPoint, worldPoint);
    if (spawn_effect_at(worldPoint, inputPoint, &D_21792C, 0, 0, 0) == NULL) {
        play_indexed_sound(worldPoint, 0x48);
    }
}
