#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s16 start_sound_voice(s16, M2C_UNK, M2C_UNK, s16, f32, s32); /* extern */
M2C_UNK update_sound_voice(s32, s16, M2C_UNK, M2C_UNK, s32, f32); /* extern */
f32 sound_volume_for_distance(M2C_UNK *, s32);                  /* extern */
M2C_UNK transform_to_camera_space(M2C_UNK *, M2C_UNK);          /* extern */
extern M2C_UNK gSoundTable;

s16 func_80109450(s16 arg0, s16 arg1, M2C_UNK arg2) {
    M2C_UNK *__base_D_8001E5B0;
    s16 ret = arg0;
    char sp18[0x10];
    f32 temp_fv0;

    transform_to_camera_space(sp18, arg2);
    __base_D_8001E5B0 = &gSoundTable;
    temp_fv0 = sound_volume_for_distance(sp18, (__base_D_8001E5B0)[arg1 * 3]);
    if (arg0 != -1) {
        update_sound_voice((u8)ret, arg1, 0, 0x3F, (s32) (s16) (s32) temp_fv0, *(f32 *)0x100690);
    } else {
        ret = start_sound_voice(arg1, 0, 0x3F, (s16) (s32) temp_fv0, *(f32 *)0x100694, 1);
    }
    return ret;
}

