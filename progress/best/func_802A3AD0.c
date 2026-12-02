typedef struct {
    f32 m0; f32 m4; f32 m8; f32 mC; f32 m10; f32 m14; f32 m18; f32 m1C;
    f32 m20; f32 m24; f32 m28; f32 m2C;
    u8 pad30[0x14];
    void *m44;
    u8 pad48[4];
    f32 m4C; f32 m50; f32 m54; f32 m58;
    u8 pad5C[0x16];
    u8 m72;
    s8 m73;
} Rec802A3AD0;

extern u32 D_80036B1C[];
extern u32 D_80036C08;
extern u32 D_8007DB88;

void *func_80296BC0(s32, s32, void *);
void *func_80103878(s32, s32, s32);
f32 func_801132A0(void);
s32 func_80113AD0(void);
f32 func_80113BE0(f32);

void *func_802A3AD0(s32 arg0) {
    Rec802A3AD0 *r;
    void *p;
    f32 z, k, k2, a, t;
    f32 temp;
    float temp2;

    r = func_80296BC0(arg0, 0, &D_80036C08);
    if (r != NULL) {
        temp = *(f32 *)0x2160F8;
        r->m58 = temp;
        r->m50 = *(f32 *)0x2160FC;
        r->m54 = *(f32 *)0x2160FC;
        r->m73 = 0;
        temp2 = 0.0f;
        r->m2C = temp2;
        r->m24 = temp2;
        *(u32 *)&r->m18 = D_80036B1C[0];
        *(u32 *)&r->m20 = D_80036B1C[2];
        *(u32 *)&r->m1C = D_80036B1C[1];
        do
        {
          p = func_80103878(0x9C, 2, 0);
        }
        while (0);
        r->m44 = p;
        if (p != NULL) {
            *(s32 *)p = 0;
            *(s32 *)((u8 *)p + 0x98) = 0;
        }
        k = *(f32 *)0x216104;
        r->m4 = r->m4 - *(f32 *)0x216100;
        do { r->mC = r->m0;
        r->m14 = r->m8;
        r->m10 = r->m4;
        k2 = *(f32 *)0x216108;
        t = r->m18 + func_80113BE0(r->m28 * k) * k2;
        r->m1C = 0.0f;
        r->m18 = t;
        a = r->m20 - (-func_801132A0() * k2); } while (0);
        r->m4C = k2;
        r->m20 = a;
        r->m0 = r->m0 + r->m18;
        r->m4 = r->m4 + r->m1C;
        r->m8 = r->m8 + a;
        r->m72 = func_80113AD0() % 2;
        z = (f32)(func_80113AD0() % 360);
        r->m28 = z;
        if (r->m72 == 1) {
            r->m28 = z - (*(f32 *)((u8 *)&D_8007DB88 + 4) * *(f32 *)0x21610C);
        } else {
            r->m28 = z + (*(f32 *)((u8 *)&D_8007DB88 + 4) * *(f32 *)0x216110);
        }
    }
    return r;
}
