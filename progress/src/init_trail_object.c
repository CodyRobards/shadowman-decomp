void *alloc_zeroed_block(s32, s32, s32);
s32 play_sound_at(void *, s32, s16);
s32 get_state_value(s32);
s32 play_indexed_sound(void *, s32);
s32 init_effect_lifetime(void *);
extern s32 D_800458F0;
extern s32 gLevelId;

typedef struct { f32 x, y, z; } Position;

/**
 * Initialises a trail effect object: allocates its trail history (five strips, cleared counts) or
 * zeroes its lifetime on allocation failure, copies its position to the trail target, sets its
 * lifetime from the effect definition scaled by gauge state 4, and plays a gauge-dependent sound.
 */
void init_trail_object(void *object) {
    s32 var_a1;
    f32 lifetime;
    u32 stripIndex;
    void *history;
    void *historyCursor;

    *(void **)((u8 *)object + 0xC) = alloc_zeroed_block(0x278, 2, 0);
    history = *(void **)((u8 *)object + 0xC);
    if (history != NULL) {
        stripIndex = 0;
        historyCursor = history;
        do {
            *(s32 *)((u8 *)historyCursor + 0x264) = 0;
            stripIndex += 1;
            historyCursor = (u8 *)historyCursor + 4;
        } while (stripIndex < 5U);
        *(s32 *)((u8 *)history + 0) = 0;
        *(s32 *)((u8 *)history + 4) = 0;
        *(s8 *)((u8 *)history + 8) = 0;
    } else {
        lifetime = 0.0f;
        *(f32 *)((u8 *)object + 0x2C) = lifetime;
        *(f32 *)((u8 *)object + 0x30) = lifetime;
        return;
    }
    *(Position *)((u8 *)object + 0x78) = *(Position *)((u8 *)object + 0x54);
    *(f32 *)((u8 *)object + 0x28) = (f32)(get_state_value(4) / 1000);
    init_effect_lifetime(object);
    lifetime = (*(f32 *)((u8 *)object + 0x30) * *(f32 *)((u8 *)object + 0x28)) + *(f32 *)0x2164E8;
    *(f32 *)((u8 *)object + 0x30) = lifetime;
    *(f32 *)((u8 *)object + 0x2C) = lifetime;
    if ((D_800458F0 == 0) || (gLevelId == 0x11) || (gLevelId == 0x12)) {
        if (*(f32 *)((u8 *)object + 0x28) < *(f32 *)0x2164EC) {
            play_indexed_sound((u8 *)object + 0x78, 0x1A);
        } else {
            play_indexed_sound((u8 *)object + 0x78, 0x1B);
        }
        if (*(f32 *)((u8 *)object + 0x28) == *(f32 *)0x2164F0) {
            { extern s16 D_216C00; *(s32 *)((u8 *)object + 0x1C) = play_sound_at((u8 *)object + 0x54, 0x7F, D_216C00); }
        }
    }
}

