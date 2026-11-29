/* machine draft (m2c) for ido-5.3 -g -mips2 -G 0 -non_shared -Xcpluscomm -Wab,-r4300_mul, tried by autopilot */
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

extern int D_80052774;
extern int D_8002DBD4;
extern int D_8002DBE4;
extern int D_8002DBEC;
/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
s32 func_80268AF8();
s32 func_8026E2F4();
s32 func_8026F8FC();
s32 func_80270090();
s32 func_80270E5C();
s32 func_80272260();
s32 func_80273BCC();
void *func_80273E28();
s16 func_80275C80();
s32 func_80275D50();
s32 func_80276050();
void *func_802D2180();
s32 func_802D2B40();
extern char D_8002DBD0[];
extern s32 D_800458F0;
extern char D_80052770[];
extern s32 D_8006A4FC;
extern s8 D_8007AFBC;
extern void *D_8007AFF8;
extern f32 D_8007B264;
extern f32 D_8007B268;
extern f32 D_8007B26C;
extern s32 jtbl_215718;

void *func_80290BE0(void) {
    f32 temp_f0;
    f32 temp_f4;
    s16 temp_v0;
    s32 var_v0;
    u8 temp_v1;
    u8 temp_v1_2;

    D_8007AFBC = 0;
    if (D_800458F0 == 1) {
        func_80276050();
        return func_802D2180(D_8006A4FC);
    }
    if (!(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x10000000) && (func_8026E2F4(0x8B) == 0)) {
        func_802D2B40(9);
        M2C_FIELD(D_8007AFF8, s32 *, 0x44) &= ~0x10;
        return D_8007AFF8;
    }
    func_80273BCC();
    var_v0 = func_8026F8FC() & 0xFF;
    if (var_v0 != 0) {
        func_80270E5C();
        func_80272260();
        temp_f0 = *(f32 *)0x215710;
        D_8007B264 = temp_f0;
        D_8007B268 = temp_f0;
        D_8007B26C = temp_f0;
        temp_f4 = M2C_FIELD(D_8007AFF8, f32 *, 0xCC);
        M2C_FIELD(D_8007AFF8, s32 *, 0x48) |= 0x4000;
        if (temp_f4 <= 0.0f) {
            temp_v1_2 = M2C_FIELD(D_8007AFF8, u8 *, 0x3B);
            if ((temp_v1_2 != 0) && (((s32) temp_v1_2 < 0) || ((s32) temp_v1_2 >= 0xF) || ((s32) temp_v1_2 < 0xD))) {
                temp_v0 = func_80275C80(1);
                if ((temp_v0 & 0xFFFF) != 0xFFFF) {
                    M2C_FIELD(D_8007AFF8, s16 *, 0x94) = 1;
                    M2C_FIELD(D_8007AFF8, s16 *, 0x92) = temp_v0;
                    M2C_FIELD(D_8007AFF8, s16 *, 0x20) = temp_v0;
                    M2C_FIELD(D_8007AFF8, f32 *, 0xCC) = *(f32 *)(f32 *)0x215714;
                    func_80270090(0xB);
                }
            }
        } else {
            M2C_FIELD(D_8007AFF8, f32 *, 0xCC) = (f32) (temp_f4 - (f32) D_80052774);
        }
        if (func_80268AF8(5) != 0) {
            if (D_8002DBD4 == 0xA) {

            }
            if (D_8002DBE4 == 0xA) {
                if (D_8002DBEC != 0) {

                }
            }
        }
        func_80275D50(0x30, 0x3D);
        temp_v1 = M2C_FIELD(D_8007AFF8, u8 *, 0x3B);
        if (temp_v1 < 0x19U) {
            return *(s32 *)((temp_v1 * 4) + &jtbl_215718);
        }
        var_v0 = func_80273E28();
        /* Duplicate return node #105. Try simplifying control flow for better match */
        return (void *) var_v0;
    }
    return (void *) var_v0;
}
