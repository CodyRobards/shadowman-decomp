typedef struct { f32 offsetX, offsetY, offsetZ; f32 focusX, focusY, focusZ; f32 range; } CameraMode;
extern u8 D_80030C60[];
extern CameraMode gCameraModes[];
extern u8 gMode6Camera[], gMode1Camera[], gMode5Camera[], gMode2Camera[], gMode0Camera[], gMode4Camera[];
extern s32 gCameraModeIndex;
extern u16 gScreenWidth, gScreenHeight;
extern f32 D_8002C0F4;
void resolve_anim_track_references(void *);
void init_viewport_rect(void *, f32, f32, f32, f32, f32, f32);
#define DRAW(p) init_viewport_rect(p, zero, zero, gScreenWidth, gScreenHeight, D_8002C0F4, depth)

/**
 * Sets up the camera state for a level load: resolves the asset references
 * in the D_80030C60 table, initializes all six camera viewports to cover
 * the full screen (sharing one depth value read from ROM at 0x20DD30),
 * resets the camera mode to 0, and recomputes each of the nine camera
 * modes' range as the length of its offset vector plus the ROM constant
 * at 0x20DD34. That range is later used as the radius of the camera's
 * contact/sweep query (see update_orbit_camera).
 */
void init_viewports_and_camera_ranges(void) {
    f32 zero;
    f32 depth;
    s32 mode;

    resolve_anim_track_references(D_80030C60);
    zero = 0.0f;
    init_viewport_rect(gMode1Camera, zero, zero, gScreenWidth, gScreenHeight, D_8002C0F4,
                 depth = *(const f32 *)0x20DD30);
    DRAW(gMode0Camera);
    DRAW(gMode2Camera);
    DRAW(gMode4Camera);
    DRAW(gMode5Camera);
    DRAW(gMode6Camera);
    gCameraModeIndex = 0;
    for (mode = 0; mode < 9; mode++) {
        gCameraModes[mode].range = __builtin_sqrtf(gCameraModes[mode].offsetX * gCameraModes[mode].offsetX + gCameraModes[mode].offsetY * gCameraModes[mode].offsetY + gCameraModes[mode].offsetZ * gCameraModes[mode].offsetZ) + *(f32 *)0x20DD34;
    }
}
