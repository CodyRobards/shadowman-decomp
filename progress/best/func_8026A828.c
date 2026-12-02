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

extern unsigned char D_8005EA0F;
extern int D_8005EA0C;
/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
s32 func_8021DD0C();
s32 func_80230D88();
s32 func_80231380();
void *func_80239398();
void *func_8023A1D0();
s32 func_8023B094();
s32 func_8023B104();
void *func_8023C3E0();
s32 func_80261408();
extern char D_200468[];
extern char D_203A10[];
extern char D_25B6C0[];
extern s32 D_8002C1B0;
extern char D_80075B40[];
extern char D_8007DB78[];
extern s32 jtbl_20E290;

typedef struct { u8 pad_0[0xC]; s32 fC; s32 f10; s32 f14; f32 f18; f32 f1C; f32 f20; f32 f24; f32 f28; f32 f2C; f32 f30; u8 pad_34[0x30]; s32 * f64; s32 f68; s32 f6C; u8 f70; u8 f71; s16 f72; u8 pad_74[0x6]; s16 f7A; u8 pad_7C[0x2]; s16 f7E; s32 f80; s32 f84; s32 * f88; } PtrRec_temp_v0;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
} Rec_func_8026A828_arg0;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
} Rec_func_8026A828_arg1;
typedef struct {
    s32 m0;
    s16 m4;
    s16 m6;
} Rec_func_8026A828_temp_s0;
typedef struct {
    char pad0[0x8];
    s32 m8;
    char padC[0xC];
    u16 m18;
} Rec_func_8026A828_temp_s0_2;
typedef struct {
    char pad0[0x3C];
    u16 m3C;
} Rec_func_8026A828_temp_v1_2;
typedef struct {
    char pad0[0xC];
    void *mC;
} Rec_func_8026A828_temp_v0_3;

void *func_8026A828(void *arg0, void *arg1, s32 arg2, s16 arg3, s32 arg4) {
char *__repair_addr;

    s32 temp_a0;
    s32 temp_v0_2;
    u16 *temp_s0_3;
    u16 temp_a1;
    u16 temp_v0_4;
    u32 temp_v1;
    void *temp_a0_2;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_v0;
    void *temp_v0_3;
    void *temp_v1_2;

    temp_v0 = func_8023C3E0();
    ((PtrRec_temp_v0 *) temp_v0)->f84 = 0;
    ((PtrRec_temp_v0 *) temp_v0)->f24 = (f32) (((Rec_func_8026A828_arg0 *) arg0)->m0);
    ((PtrRec_temp_v0 *) temp_v0)->f28 = (f32) (((Rec_func_8026A828_arg0 *) arg0)->m4);
    ((PtrRec_temp_v0 *) temp_v0)->f2C = (f32) (((Rec_func_8026A828_arg0 *) arg0)->m8);
    ((PtrRec_temp_v0 *) temp_v0)->f18 = (f32) (((Rec_func_8026A828_arg1 *) arg1)->m0);
    ((PtrRec_temp_v0 *) temp_v0)->f1C = (f32) (((Rec_func_8026A828_arg1 *) arg1)->m4);
    temp_v1 = arg2 - 2;
    ((PtrRec_temp_v0 *) temp_v0)->fC = 0;
    ((PtrRec_temp_v0 *) temp_v0)->f10 = 0;
    ((PtrRec_temp_v0 *) temp_v0)->f14 = 0;
    ((PtrRec_temp_v0 *) temp_v0)->f20 = (f32) (((Rec_func_8026A828_arg1 *) arg1)->m8);
    ((PtrRec_temp_v0 *) temp_v0)->f68 = 0;
    ((PtrRec_temp_v0 *) temp_v0)->f6C = 0;
    ((PtrRec_temp_v0 *) temp_v0)->f70 = 0xFF;
    ((PtrRec_temp_v0 *) temp_v0)->f72 = 0;
    if (temp_v1 < 0x1DU) {
        return *(s32 *)((temp_v1 * 4) + &jtbl_20E290);
    }
    { u8 *bp = D_203A10; temp_s0 = (void *)(bp); temp_s0 = (void *)((char *)temp_s0 + (s32)(arg2 * 0x2C)); }
    temp_v0_2 = func_8021DD0C((((Rec_func_8026A828_temp_s0 *) temp_s0)->m0), (((Rec_func_8026A828_temp_s0 *) temp_s0)->m6));
    ((PtrRec_temp_v0 *) temp_v0)->f80 = temp_v0_2;
    D_8002C1B0 = temp_v0_2;
    ((PtrRec_temp_v0 *) temp_v0)->f64 = func_8023A1D0((((Rec_func_8026A828_temp_s0 *) temp_s0)->m0), (((Rec_func_8026A828_temp_s0 *) temp_s0)->m4));
__repair_addr = (char *)((arg4 + D_8007DB78));

    M2C_FIELD(__repair_addr, s8 *, 0x2C) = 0;
    { u8 *bp = D_203A10; temp_s0_2 = bp + arg2 * 0x2C; }
    temp_a1 = (((Rec_func_8026A828_temp_s0_2 *) temp_s0_2)->m18);
    if (!(temp_a1 & 0xC)) {
        temp_v1_2 = ((PtrRec_temp_v0 *) temp_v0)->f64;
        (((Rec_func_8026A828_temp_v1_2 *) temp_v1_2)->m3C) &= 0xFFF7;
    }
    temp_a0 = (((Rec_func_8026A828_temp_s0_2 *) temp_s0_2)->m8);
    ((PtrRec_temp_v0 *) temp_v0)->f7E = (s16) (temp_a1 & 0xFFFE);
    ((PtrRec_temp_v0 *) temp_v0)->f7A = arg3;
    ((PtrRec_temp_v0 *) temp_v0)->f30 = *(f32 *)(f32 *)0x20E30C;
    ((PtrRec_temp_v0 *) temp_v0)->f71 = (u8) D_8005EA0F;
    if (temp_a0 != 0) {
        ((PtrRec_temp_v0 *) temp_v0)->f68 = func_8023B104(temp_a0);
    }
    temp_a0_2 = ((PtrRec_temp_v0 *) temp_v0)->f64;
    func_80231380(temp_a0_2, temp_a0_2 + 0xC);
    ((PtrRec_temp_v0 *) temp_v0)->f71 = (u8) D_8005EA0F;
    func_8023B094(temp_v0);
    temp_v0_3 = func_80239398(*(s32 *)((D_8005EA0C * 4) + func_80261408()), temp_v0, arg2, D_25B6C0, 2);
    ((PtrRec_temp_v0 *) temp_v0)->f88 = temp_v0_3;
    (((Rec_func_8026A828_temp_v0_3 *) temp_v0_3)->mC) = temp_s0_2;
    if (-1 != -1) {
        { u8 *bp = D_80075B40; temp_s0_3 = bp + arg4 * 2; }
        temp_v0_4 = *(u16 *)*((-1 * 0xC) + D_200468);
        *temp_s0_3 = temp_v0_4;
        func_80230D88(temp_v0_4 & 0xFFFF, temp_v0 + 0x64);
        func_80230D88(*temp_s0_3, M2C_FIELD(((PtrRec_temp_v0 *) temp_v0)->f88, s32 *, 8) + 0x64);
    } else {
        *(s32 *)((arg4 * 2) + D_80075B40) = 0xFFFF;
    }
    return ((PtrRec_temp_v0 *) temp_v0)->f88;
}
