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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_8011365C();
s32 func_8021D4C0();
s32 func_80222860();
s32 func_80223F4C();
s32 func_80232908();
s32 func_802397D0();
s32 func_8023981C();
s32 func_802398C8();
s32 func_8023B094();
s32 func_802D0B28();
extern s32 D_8002C1B0;
extern s32 D_8002D2B4;
extern s32 D_800305A0;
extern void *D_8005387C;
extern s32 D_8005E6F0;
extern void *D_8005E9F0;
extern s32 D_8005EA14;
extern void *D_8005EA2C;
extern char D_80075610[];
extern u8 D_8007DB98;

typedef struct {
    char pad0[0x18];
    s32 m18;
} Rec_func_802688E8_D_8005E9F0;
typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
} Rec_func_802688E8_D_8005387C;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_func_802688E8_temp_v0_3;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
} Rec_func_802688E8_D_8005EA2C;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_802688E8_temp_a0_2;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_func_802688E8_temp_v0_4;

typedef struct { unsigned char pad_0[28]; float field_1C; unsigned char pad_20[4]; float field_24; float field_28; float field_2C; unsigned char pad_30[80]; int field_80; } __repair_record_hoist_D_80075610;
void func_802688E8(void) {
    void *p8005EA2C;
    s32 *hoist_D_80075610;
    char sp10[0x40];
    s32 temp_v0;
    s32 temp_v0_2;
    void *temp_a0;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp;
    void *temp_a2;

    if ((D_800305A0 != 0) && (D_8007DB98 == 0)) {
        func_802D0B28(D_8005EA14, D_8002D2B4, 0);
        p8005EA2C = D_8005EA2C;
        temp_v0 = func_80232908(p8005EA2C);
        D_8005E6F0 = temp_v0;
        if ((((s32) *(s32 *)((((Rec_func_802688E8_D_8005E9F0 *) D_8005E9F0)->m18) + (temp_v0 >> 3)) >> (temp_v0 & 7)) & 1) && (func_80222860(D_8005EA2C + 0x3C, sp10) != 0)) {
            temp_v0_2 = func_8021D4C0();
            if (temp_v0_2 != 0) {
                void *temp;
                func_8011365C(sp10, temp_v0_2);
                (((Rec_func_802688E8_D_8005387C *) D_8005387C)->m0) = 0xD9FFFFFF;
                (((Rec_func_802688E8_D_8005387C *) D_8005387C)->m4) = 0x200004;
                temp_v0_3 = D_8005387C + 8;
                (((Rec_func_802688E8_D_8005387C *) D_8005387C)->m8) = 0xE200001C;
                (((Rec_func_802688E8_temp_v0_3 *) temp_v0_3)->m4) = 0x0F0A4000;
                D_8005387C = temp_v0_3;
                hoist_D_80075610 = D_80075610;
                p8005EA2C = D_8005EA2C;
                ((__repair_record_hoist_D_80075610*)hoist_D_80075610)->field_24 = (f32) (((Rec_func_802688E8_D_8005EA2C *) p8005EA2C)->m0);
                p8005EA2C = D_8005EA2C;
                ((__repair_record_hoist_D_80075610*)hoist_D_80075610)->field_28 = (f32) (((Rec_func_802688E8_D_8005EA2C *) p8005EA2C)->m4);
                temp = temp_v0_3 + 8;
                D_8005387C = temp;
                p8005EA2C = D_8005EA2C;
                ((__repair_record_hoist_D_80075610*)hoist_D_80075610)->field_2C = (f32) (((Rec_func_802688E8_D_8005EA2C *) p8005EA2C)->m8);
                ((__repair_record_hoist_D_80075610*)hoist_D_80075610)->field_1C = (f32) (((__repair_record_hoist_D_80075610*)hoist_D_80075610)->field_1C + *(f32 *)0x20E1D4);
                func_8023B094(hoist_D_80075610);
                func_802397D0(D_8005EA2C + 0x3C);
                temp_a2 = (D_8005EA2C + 0x3C);
                func_802398C8(temp_a2, D_80075610 + 0x34, temp_a2);
                D_8002C1B0 = ((__repair_record_hoist_D_80075610*)hoist_D_80075610)->field_80;
                func_80223F4C(hoist_D_80075610, 1);
                func_8023981C(D_8005EA2C + 0x3C);
                temp_v0_4 = (void *)(D_8005387C); temp_v0_4 = (void *)((char *)temp_v0_4 + (s32)(8));
                temp_a0 = D_8005387C;
                D_8005387C = temp_v0_4;
                (((Rec_func_802688E8_temp_a0_2 *) temp_a0)->m0) = 0xE7000000;
                D_8005387C = temp_v0_4 + 8;
                (((Rec_func_802688E8_temp_a0_2 *) temp_a0)->m4) = 0;
                (((Rec_func_802688E8_D_8005387C *) D_8005387C)->m8) = 0xD9FFFFFF;
                (((Rec_func_802688E8_temp_v0_4 *) temp_v0_4)->m4) = 1;
            }
        }
    }
}
