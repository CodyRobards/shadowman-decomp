typedef struct { s16 unk0; s16 unk2; s16 index; } CameraViewEntry;
typedef struct { u8 pad[0x80]; void *texture_bank; } Camera;
extern s32 gCameraEventFlags;
extern s32 gCameraViewIndex;
extern CameraViewEntry gCameraViewTable[];
extern u8 gCameraTextureFlagValues[];
extern s16 gCameraTextureBankIndices[];
extern Camera gCamera;
void *load_texture_bank(s16, void *, s32);
s32 flag_is_set(s32);
void dispose_burst_effect2(void);
void dispose_burst_effect(void);

/**
 * Reload the camera's texture bank when the event flags that select
 * its variant (flags 0x40-0x43, packed into bits 0-3) have changed
 * since the last call, or unconditionally when force_reload is set
 * (load_camera_model passes 1). The packed flags are matched against
 * gCameraTextureFlagValues to find the variant, whose bank index in
 * gCameraTextureBankIndices is loaded into the camera's existing
 * texture-bank buffer. The packed flags are then saved and the two
 * burst effects disposed, so they respawn against the new textures.
 */
void update_camera_texture(u8 force_reload) {
    s16 event_flags;
    u16 variant;

    event_flags = flag_is_set(0x40) != 0;
    if (flag_is_set(0x41)) {
        event_flags |= 2;
    }
    if (flag_is_set(0x42)) {
        event_flags |= 4;
    }
    if (flag_is_set(0x43)) {
        event_flags |= 8;
    }
    if (force_reload || (event_flags != gCameraEventFlags && gCameraViewTable[gCameraViewIndex].index == -1)) {
        for (variant = 0; variant < 8; variant++) {
            if (gCameraTextureFlagValues[(s16)variant] == event_flags) {
                break;
            }
        }
        gCamera.texture_bank = load_texture_bank(gCameraTextureBankIndices[(s16)variant], gCamera.texture_bank, 0);
    }
    gCameraEventFlags = event_flags;
    dispose_burst_effect2();
    dispose_burst_effect();
}
