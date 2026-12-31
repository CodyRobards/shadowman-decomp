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

/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
s32 dequeue_thread(void *);                         /* extern */
M2C_UNK func_80117FB8(M2C_UNK *, s32);              /* extern */
extern M2C_UNK D_800285D8;
extern M2C_UNK gOsEventMessages;

void func_80117D18(s32 arg0) {
    s32 temp_t3;
    s32 temp_t4;
    void *temp_t1;
    void *temp_t2;

    temp_t2 = &gOsEventMessages + arg0;
    temp_t1 = M2C_FIELD(temp_t2, M2C_UNK **, 0);
    if (temp_t1 != NULL) {
        temp_t3 = M2C_FIELD(temp_t1, s32 *, 8);
        temp_t4 = M2C_FIELD(temp_t1, s32 *, 0x10);
        if (temp_t3 < temp_t4) {
            *(s32 *)(M2C_FIELD(temp_t1, s32 *, 0x14) + (((s32) (M2C_FIELD(temp_t1, s32 *, 0xC) + temp_t3) % temp_t4) * 4)) = M2C_FIELD(temp_t2, s32 *, 4);
            M2C_FIELD(temp_t1, s32 *, 8) = (s32) (temp_t3 + 1);
            if (*M2C_FIELD(temp_t1, s32 **, 0) != 0) {
                func_80117FB8(&D_800285D8, dequeue_thread(temp_t1));
            }
        }
    }
}
