void *allocZeroedBlock(s32, s32, s32);
s32 play_sound_at(void *, s32, s16);
s32 get_state_value(s32);
s32 play_indexed_sound(void *, s32);
s32 init_effect_lifetime(void *);
extern s32 D_800458F0;
extern s32 gLevelId;

typedef struct { f32 x, y, z; } Position;

void func_802AAE58(void *arg0) {
    s32 var_a1;
    f32 temp_fv0;
    u32 var_a0;
    void *temp_v0;
    void *var_v1;

    *(void **)((u8 *)arg0 + 0xC) = allocZeroedBlock(0x278, 2, 0);
    temp_v0 = *(void **)((u8 *)arg0 + 0xC);
    if (temp_v0 != NULL) {
        var_a0 = 0;
        var_v1 = temp_v0;
        do {
            *(s32 *)((u8 *)var_v1 + 0x264) = 0;
            var_a0 += 1;
            var_v1 = (u8 *)var_v1 + 4;
        } while (var_a0 < 5U);
        *(s32 *)((u8 *)temp_v0 + 0) = 0;
        *(s32 *)((u8 *)temp_v0 + 4) = 0;
        *(s8 *)((u8 *)temp_v0 + 8) = 0;
    } else {
        temp_fv0 = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x2C) = temp_fv0;
        *(f32 *)((u8 *)arg0 + 0x30) = temp_fv0;
        return;
    }
    *(Position *)((u8 *)arg0 + 0x78) = *(Position *)((u8 *)arg0 + 0x54);
    *(f32 *)((u8 *)arg0 + 0x28) = (f32)(get_state_value(4) / 1000);
    init_effect_lifetime(arg0);
    temp_fv0 = (*(f32 *)((u8 *)arg0 + 0x30) * *(f32 *)((u8 *)arg0 + 0x28)) + *(f32 *)0x2164E8;
    *(f32 *)((u8 *)arg0 + 0x30) = temp_fv0;
    *(f32 *)((u8 *)arg0 + 0x2C) = temp_fv0;
    if ((D_800458F0 == 0) || (gLevelId == 0x11) || (gLevelId == 0x12)) {
        if (*(f32 *)((u8 *)arg0 + 0x28) < *(f32 *)0x2164EC) {
            play_indexed_sound((u8 *)arg0 + 0x78, 0x1A);
        } else {
            play_indexed_sound((u8 *)arg0 + 0x78, 0x1B);
        }
        if (*(f32 *)((u8 *)arg0 + 0x28) == *(f32 *)0x2164F0) {
            { extern s16 D_216C00; *(s32 *)((u8 *)arg0 + 0x1C) = play_sound_at((u8 *)arg0 + 0x54, 0x7F, D_216C00); }
        }
    }
}

