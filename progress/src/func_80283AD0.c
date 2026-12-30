s32 emit_weapon_effect_toward_target(s32 *, void *);
f32 yaw_between_points(void *, void *);
extern s32 D_8003374C;
extern void *gBody;
extern u8 gCamera[];

typedef struct { s32 a, b, c; } Words3;

void func_80283AD0(void)
{
    struct { s32 f10; f32 f14; s32 f18; } fr;
    u8 *p;
    u8 *q;

    p = (u8 *)gBody;
    q = gCamera;
    if (*((s8 *)(p + 0x71)) == *((s8 *)(q + 0x71))) {
        *(Words3 *)&fr = *(Words3 *)(q + 0x24);
        fr.f14 += *(f32 *)0x214CF0;
        q += 0x24;
        emit_weapon_effect_toward_target(&D_8003374C, (void *)&fr);
        *(f32 *)((u8 *)gBody + 0x1C) = yaw_between_points((u8 *)gBody + 0x24, q) + *(f32 *)0x214CF4;
    }
}
