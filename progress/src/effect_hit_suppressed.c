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

s32 effect_hit_suppressed(void)
{
    s32 i;

    if (gActorSlots[0].state == 0xA) {
        i = 0;
    } else if (gActorSlots[1].state == 0xA) {
        i = 1;
    } else {
        return 0;
    }
    if (gEffectState.flags[i] == 1) {
        if (call_effect_channel_handler(5, -0x64) != 0) {
            gEffectState.timers[i].unk_00 = *(f32 *)0x216308;
            return 1;
        }
    }
    return 0;
}
