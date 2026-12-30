typedef struct { f32 x, y, z; } V3_802A3AD0;
typedef struct {
    V3_802A3AD0 pos;
    V3_802A3AD0 prev;
    V3_802A3AD0 vel;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    u8 pad30[0x14];
    void *unk44;
    u8 pad48[4];
    f32 unk4C; f32 unk50; f32 unk54; f32 unk58;
    u8 pad5C[0x16];
    u8 unk72;
    s8 unk73;
} Rec802A3AD0;

extern V3_802A3AD0 gParticleVelBase;
extern char D_80036C08[];
extern f32 gEffectFrameTimes[];

Rec802A3AD0 *spawn_particle(s32, s32, void *);
void *allocZeroedBlock(s32, s32, s32);
f32 math_cos(f32);
s32 randomNext(void);
f32 math_sin(f32);

Rec802A3AD0 *spawn_swirl_particle(s32 arg0)
{
    Rec802A3AD0 *r;
    void *p;
    f32 k, k2, zero, s, a;

    r = spawn_particle(arg0, 0, D_80036C08);
    if (r != NULL) {
        r->unk58 = *(f32 *)0x2160F8;
        r->unk50 = *(f32 *)0x2160FC;
        r->unk54 = *(f32 *)0x2160FC;
        r->unk73 = 0;
        zero = 0.0f;
        r->unk2C = zero;
        r->unk24 = zero;
        r->vel = gParticleVelBase;
        p = allocZeroedBlock(0x9C, 2, 0);
        r->unk44 = p;
        if (p != NULL) {
            *(s32 *)p = 0;
            *(s32 *)((u8 *)p + 0x98) = 0;
        }
        r->pos.y -= *(f32 *)0x216100;
        k = *(f32 *)0x216104;
        r->prev = r->pos;
        s = math_sin(r->unk28 * k);
        a = r->unk28 * k;
        k2 = *(f32 *)0x216108;
        r->vel.x += s * k2;
        r->vel.y = zero;
        r->vel.z -= -math_cos(a) * k2;
        r->pos.x += r->vel.x;
        r->pos.y += r->vel.y;
        r->pos.z += r->vel.z;
        r->unk4C = k2;
        r->unk72 = randomNext() % 2;
        r->unk28 = randomNext() % 360;
        if (r->unk72 == 1) {
            r->unk28 -= gEffectFrameTimes[1] * *(f32 *)0x21610C;
        } else {
            r->unk28 += gEffectFrameTimes[1] * *(f32 *)0x216110;
        }
    }
    return r;
}

