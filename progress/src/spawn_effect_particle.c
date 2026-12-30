s32 randomNext(void);
f32 randomOffset(f32);
f32 randomScaled(f32);
s32 get_particle_frame_count(s32);
void *spawn_particle(s32, void *, void *);
extern s32 D_80036BAC;
extern s32 D_80036C98;

typedef struct {
    char pad0[0xC];
    f32 mC;
    char pad10[0x1C];
    f32 m2C;
    char pad30[0x8];
    f32 m38;
    char pad3C[0x10];
    f32 m4C;
    f32 m50;
    f32 m54;
    s32 m58;
    f32 m5C;
} Rec;

void *spawn_effect_particle(s32 arg0) {
    Rec *r;
    f32 f;
    f32 g;

    r = spawn_particle(arg0, &D_80036BAC, &D_80036C98);
    if (r != NULL) {
        r->m58 = 0;
        f = (f32) get_particle_frame_count(0x2D);
        r->m54 = f;
        r->m50 = f;
        g = randomScaled(*(f32 *)0x215F1C) + *(f32 *)0x215F20;
        r->m5C = *(f32 *)0x215F24;
        r->m4C = g;
        r->mC = g;
        r->m2C = (f32) (randomNext() % 360);
        r->m38 = randomOffset(*(f32 *)0x215F28);
    }
    return r;
}

