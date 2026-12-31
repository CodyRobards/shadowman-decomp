typedef struct {
    f32 x, y, z;
} Vec3f;

/* Camera block at gCamera; unk10 is the camera's height above the water plane. */
typedef struct {
    u8 pad0[4];
    f32 unk04;
    u8 pad08[8];
    f32 unk10;
    u8 pad14[0x10];
    Vec3f pos;
} WaterObject;

extern s32 gCameraEventFlags, gSplashDone, D_80044FB8;
extern f32 gWaterLevel;
extern s32 gWaterFxActive, gCameraInWater, D_80072BD0, gCameraMotionJointIndex;
extern f32 gWaterSurfaceHeightFromCamera, gCameraPosY;
extern u8 gCameraMotion[];
extern u16 gCameraMotionMode;
extern WaterObject gCamera;
extern Vec3f gCameraPos;
extern s32 gUnderwater;

s32 play_sound(s16, void *, s32);
u32 random_next(void);
void transform_motion_point(void *, s32, void *, void *);
s32 camera_under_water(void);
void add_camera_shake(f32, void *, s32, s32);
void *spawn_droplet_particle(void *);
void spawn_splash_particle(void *);
void spawn_effect_once(s32, s32);

/**
 * Per-frame water update for the camera. While the camera sits inside a level
 * water volume it keeps gWaterSurfaceHeightFromCamera (water surface height measured from the
 * camera, the value camera_under_water tests) up to date, watches two points of
 * the motion rig for submersion so it can play the entry and exit water sounds
 * and throw spray at the surface, scatters an occasional droplet on the surface
 * near the camera, and - when the volume carries water FX - either shakes the
 * camera with a rumble or spawns effects on four points of the rig.
 */
void update_water_effects(void) {
    Vec3f localOrigin;
    Vec3f nodePos;
    Vec3f spawnPos;

    if (gCameraInWater != 0) {
        if (D_80044FB8 == 0) {
            gWaterSurfaceHeightFromCamera = (gWaterLevel - gCameraPosY) + (*(const f32 *)0x20DF30);
        } else {
            gWaterSurfaceHeightFromCamera = (gWaterLevel - gCamera.unk04) + (*(const f32 *)0x20DF34);
        }
        localOrigin.x = localOrigin.y = localOrigin.z = 0.0f;
        transform_motion_point(gCameraMotion, D_80072BD0, &localOrigin, &nodePos);
        if (nodePos.y < gWaterLevel) {
            if (gSplashDone == 0) {
                if (gCamera.unk10 < (*(const f32 *)0x20DF38)) {
                    spawnPos = gCamera.pos;
                    spawnPos.y = gWaterLevel;
                    spawn_splash_particle(&spawnPos);
                    play_sound(0x10F, &gCamera.pos, 0);
                }
                gSplashDone = 1;
            }
        } else {
            gSplashDone = 0;
        }
        transform_motion_point(gCameraMotion, gCameraMotionJointIndex, &localOrigin, &nodePos);
        if (nodePos.y == 0.0f && nodePos.x == 0.0f && nodePos.z == 0.0f) {
            gUnderwater = 0;
        } else if (nodePos.y < gWaterLevel - (*(const f32 *)0x20DF3C)) {
            if (gUnderwater == 0 && gCamera.unk10 < (*(const f32 *)0x20DF40)) {
                play_sound(0x142, &gCamera.pos, 0);
            }
            gUnderwater = 1;
        } else {
            if (gUnderwater != 0) {
                play_sound(0xBE, &gCameraPos, 0);
            }
            gUnderwater = 0;
        }
        if (camera_under_water() == 1 && (s32)random_next() % 20 >= 19 && gUnderwater == 0) {
            spawnPos.x = gCamera.pos.x + (f32)((s32)random_next() % 50 - 25);
            spawnPos.y = gWaterLevel;
            spawnPos.z = gCamera.pos.z + (f32)((s32)random_next() % 50 - 25);
            spawn_droplet_particle(&spawnPos);
        }
    } else {
        gSplashDone = 0;
        gWaterSurfaceHeightFromCamera = (*(const f32 *)0x20DF44);
        if (gUnderwater != 0) {
            play_sound(0xBE, &gCameraPos, 0);
        }
        gUnderwater = 0;
    }
    if (gWaterFxActive != 0) {
        if (!(gCameraEventFlags & 4)) {
            if (!(gCameraMotionMode & 4)) {
                add_camera_shake((*(const f32 *)0x20DF48), &gCameraPos, 9, 0);
                play_sound(0xC2, &gCameraPos, 0);
            }
        } else if (gCameraMotionMode & 0x100) {
            spawn_effect_once(4, 9);
            spawn_effect_once(4, 0xD);
            spawn_effect_once(4, 0xF);
            spawn_effect_once(4, 0x13);
        }
    }
}
