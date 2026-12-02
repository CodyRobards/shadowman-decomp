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
extern u8 D_8007DC29, D_80059088, D_8004638C;
extern s32 D_8007E03C, D_8007E038, D_8007E044, D_8007E050;
s32 func_802DA6E0();
void func_802DA5CC();
void func_802295C0(void *arg0, s32 arg1);
void func_802D980C(void *arg0) {
    __typeof__(D_80059088) mode;
 s32 value;
 if (D_8007DC29 != 0) {
   do { do { mode = D_80059088; } while (0); } while (0);
   if (mode == 1) { if (D_80059088 != 1) func_802295C0(arg0, D_8007E03C); return; }
   do { func_802295C0(arg0, D_8007E03C); } while (0);
   return;
 }
 value = func_802DA6E0();
 do { if (value == 0) { D_8007DC29 = 1; return; } } while (0);
 switch (value - 2) {
 case 0: D_8004638C = 1; func_802DA5CC(0); return;
 case 1: func_802295C0(arg0, D_8007E03C); return;
 case 2: func_802295C0(arg0, D_8007E050); return;
 case 3: if (D_8007E038 != 0) func_802295C0(arg0, D_8007E038); return;
 case 4: func_802295C0(arg0, D_8007E044); return;
 case 5: func_802295C0(arg0, D_8007E038); return;
 }
}
