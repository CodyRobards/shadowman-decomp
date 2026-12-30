s32 call_effect_channel_handler(s32, s32);
void play_indexed_sound(void *, s32);

/* First spawn entry of a definition: id at +0x00, mode at +0x04 and the
 * channel cost checked by can_spawn_effect at +0x2C. */
typedef struct {
    s32 id;
    s32 mode;
    u8 pad08[0x24];
    f32 channelCost;
} CanSpawnEntry;

/* Spawn definition as this check reads it: the type word at +0x00
 * (type/subtype packed) and the entry table pointer at +0x08. */
typedef struct {
    u32 type;
    s32 count;
    CanSpawnEntry *entries;
} CanSpawnDef;

/* Effect-system state (gEffectState): the byte at +0x09 forces effects
 * to be spawnable regardless of the channel quota checks. */
typedef struct {
    u8 pad00[9];
    u8 forceActive;
    u8 pad0A[0x14 - 0x0A];
    f32 delta;
} CanSpawnEffectState;

extern CanSpawnEffectState gEffectState;
extern u8 gCameraPos[];

/**
 * Quota check run before an effect is spawned (see spawn_effect_at):
 * returns 1 if the effect may spawn, 0 if its channel cannot take the
 * entry's cost right now. Unless the effect state's force-active flag
 * is set, the entry mode selects the check: mode 0 dispatches to the
 * effect channel handler by definition type (1 -> channel 6, also
 * playing sound 0x16 at the camera position on failure; 0xD -> 7;
 * 0xE/0xF -> 9), while mode 1 (for types other than 9 and 4) asks
 * channel 5 for a scaled-down cost and, if the handler reports zero,
 * resets that channel and blocks the spawn.
 */
s32 can_spawn_effect(CanSpawnDef *def) {
    if (gEffectState.forceActive != 1) {
        switch (def->entries->mode) {
        case 0:
            switch (def->type) {
            case 1:
                if ((f32)call_effect_channel_handler(6, (s32)-def->entries->channelCost) != -def->entries->channelCost) {
                    play_indexed_sound(gCameraPos, 0x16);
                    return 0;
                }
                break;
            case 0xD:
                if ((f32)call_effect_channel_handler(7, (s32)-def->entries->channelCost) != -def->entries->channelCost) {
                    return 0;
                }
                break;
            case 0xE:
            case 0xF:
                if ((f32)call_effect_channel_handler(9, (s32)-def->entries->channelCost) != -def->entries->channelCost) {
                    return 0;
                }
                break;
            }
            break;
        case 1:
            if (def->type != 9 && def->type != 4) {
                f32 cost = def->entries->channelCost;
                f32 costScale = *(f32 *)0x2162C8;
                s32 handlerResult = call_effect_channel_handler(5, (s32)-(cost * costScale));

                if ((f32)handlerResult != -(def->entries->channelCost * costScale)) {
                    if (handlerResult == 0) {
                        call_effect_channel_handler(5, 0);
                        return 0;
                    }
                }
            }
            break;
        }
    }
    return 1;
}
