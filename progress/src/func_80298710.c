s32 randomNext(void);
f32 randomScaled(f32 a);
void *spawn_particle(s32 a, s32 b, void *c);
extern char D_80036CD8[];

void *func_80298710(s32 arg0, s32 arg1) {
    s32 *p;
    s32 angle;
    s32 q;
    f32 f;
    f32 c0;
    f32 c1;
    f32 c2;

    p = spawn_particle(arg0, arg1, D_80036CD8);
    if (p != NULL) {
        angle = randomNext();
        c0 = *(f32 *)0x2159B8;
        c1 = *(f32 *)0x2159BC;
        c2 = *(f32 *)0x2159C0;
        *(f32 *)((s8 *)p + 0x54) = c0;
        *(f32 *)((s8 *)p + 0x4C) = c1;
        *(s32 *)((s8 *)p + 0x58) = 0;
        q = angle / 360;
        *(f32 *)((s8 *)p + 0x2C) = (f32)(angle % 360);
        f = randomScaled(c2) + *(f32 *)0x2159C4;
        *(f32 *)((s8 *)p + 0x5C) = *(f32 *)0x2159C8;
        *(f32 *)((s8 *)p + 0x54) = f;
        *(f32 *)((s8 *)p + 0x50) = f;
    }
    return p;
}

