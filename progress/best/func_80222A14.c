/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
extern u16 D_8002C110;
extern u16 D_8002C112;
extern void *D_8005387C;
extern s32 D_800591E0;

typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80222A14_temp_a0;
typedef struct {
    char pad0[0x8];
    s32 m8;
} Rec_func_80222A14_D_8005387C;
typedef struct {
    char pad0[0x4];
    s32 m4;
    s32 m8;
    char padC[0x4];
    s32 m10;
    char pad14[0x4];
    s32 m18;
    char pad1C[0x4];
    s32 m20;
} Rec_func_80222A14_temp_t1;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_func_80222A14_temp_v1;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_func_80222A14_temp_a1;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_func_80222A14_temp_a3;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_func_80222A14_temp_t0;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80222A14_temp_a0_3;
typedef struct {
    char pad0[0x4];
    s32 m4;
    s32 m8;
} Rec_func_80222A14_temp_a2;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_func_80222A14_temp_a1_2;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80222A14_temp_v1_2;

void func_80222A14(void) {
    s32 temp_a0_2;
    s32 temp_a3_2;
    void *temp_a0;
    
    
    void *temp_a3;
    void *temp_t0_1;
    void *temp_t0_2;
    void *temp_t0_3;
    void *temp_t1;
    void *temp_v1;

    temp_a0 = D_8005387C;
    (((Rec_func_80222A14_temp_a0 *) temp_a0)->m0) = 0xE3000A01;
    temp_t1 = D_8005387C + 8;
    D_8005387C = temp_t1;
    (((Rec_func_80222A14_temp_a0 *) temp_a0)->m4) = 0x300000;
    if (D_800591E0 & 0x40) {
do {
        temp_v1 = temp_t1 + 8;
        temp_a0 = temp_t1 + 0x10;
        (((Rec_func_80222A14_D_8005387C *) D_8005387C)->m8) = 0xFE000000;
        temp_a3 = temp_t1 + 0x18;
        temp_t0_1 = temp_t1 + 0x20;
        (((Rec_func_80222A14_temp_t1 *) temp_t1)->m4) = 0x02000000;
        (((Rec_func_80222A14_temp_t1 *) temp_t1)->m8) = 0xF7000000;
        (((Rec_func_80222A14_temp_v1 *) temp_v1)->m4) = 0xFFFCFFFC;
        D_8005387C = temp_v1;
        D_8005387C = temp_a0;
        D_8005387C = temp_a3;
        temp_a0_2 = D_8002C110 - 1;
        D_8005387C = temp_t0_1;
        (((Rec_func_80222A14_temp_t1 *) temp_t1)->m10) = (s32) ((temp_a0_2 & 0xFFF) | 0xFF100000);
        D_8005387C = temp_t1 + 0x28;
        (((Rec_func_80222A14_temp_a1 *) temp_a0)->m4) = 0x02000000;
        (((Rec_func_80222A14_temp_t1 *) temp_t1)->m18) = (s32) (0xF6000000 | (temp_a0_2 & 0x3FF) << 0xE | ((D_8002C112 - 1) & 0x3FF) * 4);
        (((Rec_func_80222A14_temp_a3 *) temp_a3)->m4) = 0;
        (((Rec_func_80222A14_temp_t1 *) temp_t1)->m20) = 0xE7000000;
        (((Rec_func_80222A14_temp_t0 *) temp_t0_1)->m4) = 0;
} while (0);
}
    temp_t0_2 = D_8005387C;
    temp_a0 = D_8005387C + 8;
    temp_a3_2 = D_8002C110 - 1;
    (((Rec_func_80222A14_temp_a0_3 *) temp_t0_2)->m0) = (s32) ((temp_a3_2 & 0xFFF) | 0xFF100000);
    D_8005387C = temp_a0;
    (((Rec_func_80222A14_temp_a0_3 *) temp_t0_2)->m4) = 0x01000000;
temp_t0_2 = 0;
    if (!(D_800591E0 & 0x80)) {
        temp_t0_3 = temp_a0 + 8;
        (((Rec_func_80222A14_D_8005387C *) D_8005387C)->m8) = 0xF7000000;
        D_8005387C = temp_t0_3;
        (((Rec_func_80222A14_temp_a2 *) temp_a0)->m4) = 0x10001;
        D_8005387C = temp_a0 + 0x10;
        (((Rec_func_80222A14_temp_a2 *) temp_a0)->m8) = (s32) (0xF6000000 | (temp_a3_2 & 0x3FF) << 0xE | ((D_8002C112 - 1) & 0x3FF) * 4);
        (((Rec_func_80222A14_temp_a1_2 *) temp_t0_3)->m4) = 0;
    }
    temp_v1 = D_8005387C;
    D_8005387C += 8;
    (((Rec_func_80222A14_temp_v1_2 *) temp_v1)->m0) = 0xE7000000;
    (((Rec_func_80222A14_temp_v1_2 *) temp_v1)->m4) = 0;
}
