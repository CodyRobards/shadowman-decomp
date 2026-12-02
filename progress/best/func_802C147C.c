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
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
typedef struct { s32 a; s32 b; s32 c; } Trip;
extern Trip D_80045680;
extern s32 D_80045684;
extern s32 D_80045688;
extern signed char D_800755D9;
s32 func_8023DF7C();
s32 func_80266BA4();
extern char D_2C1034[];
extern char D_8002DBD0[];
extern s32 D_80030C58;
extern f32 D_80044E9C;
extern s32 D_80045678;
typedef struct { s32 value; } __repair_global_s32;
extern __repair_global_s32 D_8004567C;
extern char D_8004568C[];
extern char D_80075518[];
extern char D_80075568[];
extern f32 D_8007BDA0;

typedef struct {
    s32 m0;
    s32 m4;
    u8 m8;
    char pad9[0x3];
    s32 m10;
    s32 mC;
    s32 m14;
    s32 m18;
    f32 m1C;
    f32 m20;
} Rec_func_802C147C_var_s0;

struct __rows_D_80030C58_4 { struct { s32 m0; } e[1]; };
void func_802C147C(s32 arg0) {
    char *var_s0;
    s32 temp_a3;
    u32 var_s1;
    s32 *cfg;


    var_s1 = 0;
    cfg = (s32 *) D_8002DBD0;
    { { { {  } } } }
    for (; var_s1 < 14U; var_s1++) {
        if (((((Rec_func_802C147C_var_s0 *) (((s32 *) D_8004568C) + var_s1 * 36))->m8) == 0) && (cfg[1] == (((Rec_func_802C147C_var_s0 *) (((s32 *) D_8004568C) + var_s1 * 36))->m0))) {
            (D_80045680).a = (((Rec_func_802C147C_var_s0 *) (((s32 *) D_8004568C) + var_s1 * 36))->mC);
            temp_a3 = (((Rec_func_802C147C_var_s0 *) (((s32 *) D_8004568C) + var_s1 * 36))->m4);
            (D_80045680).c = (((Rec_func_802C147C_var_s0 *) (((s32 *) D_8004568C) + var_s1 * 36))->m14);
            (D_80045680).b = (((Rec_func_802C147C_var_s0 *) (((s32 *) D_8004568C) + var_s1 * 36))->m10);
            D_80045678 = 0;
            D_80044E9C = (((Rec_func_802C147C_var_s0 *) (((s32 *) D_8004568C) + var_s1 * 36))->m1C);
            D_8007BDA0 = (((Rec_func_802C147C_var_s0 *) (((s32 *) D_8004568C) + var_s1 * 36))->m20);
            D_8004567C.value = temp_a3;
            func_80266BA4(*(s32 *)(((struct __rows_D_80030C58_4 *)D_80030C58)->e[D_800755D9].m0), 2, D_2C1034);
            if ((D_80045678 != 0) && (arg0 != 0)) {
                func_8023DF7C(D_80075568, D_80075518, (((Rec_func_802C147C_var_s0 *) (((s32 *) D_8004568C) + var_s1 * 36))->m18), 0xA, 0x28, 2);
            }
        }
    }
}
