typedef struct { char b[28]; short s; } S;
extern S gActionButtonPresets[];
extern S gActionButtonMap;
/**
 * Applies a stored action-button layout preset: copies gActionButtonPresets[(s32)presetIndex] (15
 * button masks) into the live gActionButtonMap that update_input_state polls, then returns presetIndex
 * unchanged. Boot code does the same copy using the saved config byte.
 */
f32 apply_action_button_preset(f32 presetIndex) {
    gActionButtonMap = gActionButtonPresets[(s32)presetIndex];
    return presetIndex;
}

