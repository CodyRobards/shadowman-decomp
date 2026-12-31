typedef struct {
    s32 unk_00;
    s32 state;
    s32 unk_08;
    s32 unk_0C;
} Slot802A7C3C;

typedef struct {
    f32 unk_00;
    u8 pad_04[0xC];
} Timer802A7C3C;

typedef struct {
    u8 pad_00[0x48];
    u8 flags[0x30];
    Timer802A7C3C timers[2];
} Data802A7C3C;

s32 call_effect_channel_handler(s32, s32);
extern Slot802A7C3C gActorSlots[];
extern Data802A7C3C gEffectState;

/**
 * Returns 1 if this frame's effect hit should be suppressed: finds the first actor slot (0 or 1) whose
 * state is 0xA, and if that slot's effect flag (gEffectState.flags[slotIndex]) is 1 and effect channel
 * handler 5 called with -100 returns nonzero, it resets that channel's timer
 * (timers[slotIndex].unk_00) to the float constant at 0x00216308 and reports suppression. Called by
 * update_effect for kind-3 contacts, where a suppressed hit skips the camera shake.
 */
s32 effect_hit_suppressed(void)
{
    s32 slotIndex;

    if (gActorSlots[0].state == 0xA) {
        slotIndex = 0;
    } else if (gActorSlots[1].state == 0xA) {
        slotIndex = 1;
    } else {
        return 0;
    }
    if (gEffectState.flags[slotIndex] == 1) {
        if (call_effect_channel_handler(5, -0x64) != 0) {
            gEffectState.timers[slotIndex].unk_00 = *(f32 *)0x216308;
            return 1;
        }
    }
    return 0;
}
