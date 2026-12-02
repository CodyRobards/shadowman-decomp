void func_802393D4(void *, s32);
void *func_8025BA08(void *, void *, s32, s32, s32, void *);
extern u8 D_2041F8[];
extern u8 D_2BF5B4[];
extern u8 D_2BF78C[];
extern s32 D_80075510;
extern u8 D_8007558C[];
extern s32 D_8007BE14;
extern u8 D_8007BE38[];

typedef struct { char pad0[0x8]; void *m8; char padC[0x4]; void *m10; } V0T;
typedef struct { char pad0[0x18]; s32 m18; f32 m1C; s32 m20; s32 m24; f32 m28; f32 m2C; char pad30[0x34]; void *m64; } T0T;
typedef struct { char pad0[0x3C]; u16 m3C; } T1T;

typedef struct { u16 v; } Field_u16;
void func_802BF8EC(void) {
    s32 *__base_D_80075510;
    u8 *__base_D_8007558C;
    f32 f20;
    f32 f21;
    void *s2;
    void *t0;
    void *t1;
    void *v0;
    void *v1;
    void *t0b;
    
    f32 temp;
    f32 temp2;

    __base_D_8007558C = D_8007558C;
    s2 = __base_D_8007558C - 0xC;
    v0 = func_8025BA08(__base_D_8007558C, s2, 0x2E, 0, 0, D_2041F8);
    __base_D_80075510 = &D_80075510;
    func_802393D4(v0, (*__base_D_80075510));
    { t0 = ((V0T *)v0)->m8;
    temp2 = *(f32 *)0x2181C0;
    f20 = *(f32 *)0x2181BC;
    temp = temp2;
    f21 = temp;
    ((V0T *)v0)->m10 = D_2BF5B4;
    t1 = ((T0T *)t0)->m64;
    ((T0T *)t0)->m28 = *(f32 *)0x2181B8;
    ((T0T *)t0)->m24 = 0;
    ((T0T *)t0)->m2C = f20;
    ((T0T *)t0)->m18 = 0; }
    ((T0T *)t0)->m1C = f21;
    ((T0T *)t0)->m20 = 0;
    D_8007BE14 = -1;
    *((u16 *) (((char *) t1) + 0x3C)) = (u16)((((Field_u16 *) (((char *) t1) + 0x3C))->v) & 0xFFFB);
    *(s32 *)(D_8007BE38 + 0) = 0;
    *(f32 *)(D_8007BE38 + 4) = *(f32 *)0x2181C8;
    *(f32 *)(D_8007BE38 + 8) = *(f32 *)0x2181C4;
    v0 = func_8025BA08(__base_D_8007558C, s2, 0x2F, 0, 0, D_2041F8 + 0x2C);
    func_802393D4(v0, (*__base_D_80075510));
    { t0b = ((V0T *)v0)->m8;
    ((V0T *)v0)->m10 = D_2BF78C;
    v1 = ((T0T *)t0b)->m64;
    ((T0T *)t0b)->m24 = *(f32 *)0x2181CC;
    ((T0T *)t0b)->m28 = f20;
    ((T0T *)t0b)->m2C = *(f32 *)0x2181D0;
    ((T0T *)t0b)->m18 = 0;
    ((T0T *)t0b)->m1C = f21;
    ((T0T *)t0b)->m20 = 0;
    *((u16 *) (((char *) v1) + 0x3C)) = (u16)((((Field_u16 *) (((char *) v1) + 0x3C))->v) & 0xFFFB); }
}
