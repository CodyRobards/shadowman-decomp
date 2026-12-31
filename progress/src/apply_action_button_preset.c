typedef struct {
    u16 buttonMask[15];
} ActionButtonPreset;
extern ActionButtonPreset gActionButtonPresets[];
extern ActionButtonPreset gActionButtonMap;

/**
 * Applies a stored action-button layout preset: copies preset
 * (s32)presetIndexFloat -- the 15 pad-button masks -- into the live
 * gActionButtonMap that update_input_state polls each frame, and
 * returns the float unchanged. Boot code (game_main_loop) makes the
 * same copy using the saved config byte as the index.
 */
f32 apply_action_button_preset(f32 presetIndexFloat) {
    gActionButtonMap = gActionButtonPresets[(s32)presetIndexFloat];
    return presetIndexFloat;
}
