/* Object at effect+8: word at its +8 is the base of the effect class's
 * entry table (0x50-byte entries). */
typedef struct {
    u8 pad00[8];
    void *entryTable;
} EffectClassTableHolder;

/* Effect owner handed to the per-class effect callbacks: class holder at
 * +8, this effect's index into the class entry table at +0x44, and the
 * float at +0x70 that this callback decays. */
typedef struct {
    u8 pad00[8];
    EffectClassTableHolder *classHolder;
    u8 pad0C[0x44 - 0x0C];
    s32 classIndex;
    u8 pad48[0x70 - 0x48];
    f32 decayingValue;
} EffectDecayOwner;

extern f32 gEffectFrameTimes[2];

/**
 * Decay an effect's float field when its class entry flags say so.
 *
 * One of the table-dispatched per-effect-class callbacks (like
 * advance_effect_life_after_update). It looks up this effect's entry —
 * index at +0x44, entries 0x50 bytes apart in the table named by the
 * word at +8 of the object at +8 — and, if bit 0 of the entry's flags
 * byte at +0x33 is set, subtracts gEffectDelta (gEffectFrameTimes[1])
 * times the ROM float at 0x217C90 from the float at owner +0x70.
 */
void tick_effect_decay_when_class_flag_set(EffectDecayOwner *effect) {
    u8 *entryFlags = (u8 *)((effect->classIndex * 0x50) + (s32)effect->classHolder->entryTable) + 0x33;
    if (*entryFlags & 1) {
        effect->decayingValue = effect->decayingValue - (gEffectFrameTimes[1] * *(f32 *)0x217C90);
    }
}
