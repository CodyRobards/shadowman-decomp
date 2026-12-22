s32 func_80241504(void *, void *, f32, void *, f32);
extern s8 D_80036B18;
extern void *D_8007AFF8;
extern u8 D_8007BAE8[];
extern u8 D_8007BB10[];
extern u8 D_8007BBC0[];

typedef struct { f32 x, y, z; } F32x3;
typedef struct { u8 pad0[0x24]; F32x3 pos; u8 pad30[0x10]; } Ent40;

void func_802A290C(void *arg0) {
    f32 *temp_a3;
    void *temp_s0;
    void *temp_s2;
    s32 i;
    F32x3 sp18;
    f32 fk;
    Ent40 *p;

    temp_a3 = *(f32 **)((char *)arg0 + 8);
    if (temp_a3 != NULL) {
        temp_s0 = *(void **)((char *)temp_a3 + 0x6C);
        D_8007AFF8 = temp_s0;
        if ((*(s32 *)((char *)temp_s0 + 0x44) & 0x08000000) != 0) {
            if (func_80241504(D_8007BAE8, D_8007BBC0, 2.0f, temp_a3,
                              (f32)*(u16 *)((char *)*(void **)((char *)temp_a3 + 0x64) + 0x12)) != 0) {
                temp_s2 = *(void **)((char *)temp_s0 + 0x10C);
                if (temp_s2 == NULL) {
                    D_80036B18 = 1;
                    return;
                }
                {
                    s16 count = *(s16 *)((char *)temp_s2 + 0x3E);
                    u8 *base = *(u8 **)((char *)temp_s2 + 0x40);
                    i = 0;
                    if (count <= 0) return;
                    fk = *(f32 *)0x216060;
                    p = (Ent40 *)base;
                    do {
                        sp18.x = p->pos.x;
                        sp18.y = p->pos.y;
                        sp18.z = p->pos.z;
                        if (func_80241504(D_8007BAE8, D_8007BBC0, 2.0f, &sp18, fk) != 0) {
                            *(F32x3 *)D_8007BB10 = sp18;
                            D_80036B18 = 1;
                        } else {
                            p = (Ent40 *)((char *)p + 0x40);
                        }
                        i += 1;
                    } while ((i & 0xFFFF) < *(s16 *)((char *)temp_s2 + 0x3E));
                }
            }
        }
    }
}
