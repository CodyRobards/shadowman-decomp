/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

SynthParamRecord * __alloc_param(void); /* matched callee */
void _free_p_voice(void *, void *); /* matched callee */
void alSynFreeVoice(void *arg0, void *arg1) {
    SynthParamRecord *temp_v0;
    void *temp_a0;
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg1, M2C_UNK **, 8);
    if (temp_a1 != NULL) {
        if (M2C_FIELD(temp_a1, s32 *, 0xD8) != 0) {
            temp_v0 = __alloc_param();
            if (temp_v0 != NULL) {
                M2C_FIELD(temp_v0, s16 *, 8) = 0;
                M2C_FIELD(temp_v0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) + M2C_FIELD(M2C_FIELD(arg1, M2C_UNK **, 8), s32 *, 0xD8));
                M2C_FIELD(temp_v0, M2C_UNK **, 0xC) = (void *) M2C_FIELD(arg1, M2C_UNK **, 8);
                temp_a0 = M2C_FIELD(M2C_FIELD(arg1, M2C_UNK **, 8), M2C_UNK **, 0xC);
                M2C_FIELD(temp_a0, M2C_UNK (**)(void *, M2C_UNK, SynthParamRecord *), 8)(temp_a0, 3, temp_v0);
                M2C_FIELD(arg1, M2C_UNK **, 8) = NULL;
            }
        } else {
            _free_p_voice(arg0, temp_a1);
            M2C_FIELD(arg1, M2C_UNK **, 8) = NULL;
        }
    }
}
