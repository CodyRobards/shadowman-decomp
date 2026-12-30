typedef struct { u8 p0[0xC]; f32 unkC; f32 unk10; s32 unk14; u8 p18[0xC]; f32 unk24; u8 p28[0x10]; } E8010CDA8;
typedef struct { u8 p0[4]; s16 unk4; u8 p6[0x16]; u16 unk1C; u8 p1E[0x12]; E8010CDA8 *unk30; } O8010CDA8;
typedef struct { u8 p0[0x10C]; O8010CDA8 *unk10C; } G8010CDA8;
typedef struct { u8 p0[0xC]; f32 pos[3]; u8 p18[0x1C]; u8 unk34[4]; } C8010CDA8;
typedef struct { u8 p0[0x20]; f32 unk20; } A8010CDA8;
typedef struct { s32 unk0; s32 unk4; } T8010CDA8;
void move_body_with_collision(s32, A8010CDA8 *, f32 *);
void transformVector(f32, f32, s32, f32 *, u8 *);
extern T8010CDA8 gFrameCounters;
extern C8010CDA8 *gBody;
extern G8010CDA8 *gActor;

void func_8010CDA8(s32 arg0, A8010CDA8 *arg1) {
    f32 sp18[3];
    f32 scale;
    f32 t;
    O8010CDA8 *obj;
    E8010CDA8 *e;

    obj = gActor->unk10C;
    e = (E8010CDA8 *)(obj->unk4 * sizeof(E8010CDA8) + (u32)obj->unk30);
    scale = e->unk24;
    transformVector(e->unkC, e->unk10, e->unk14, sp18, gBody->unk34);
    t = gFrameCounters.unk4;
    gBody->pos[0] += sp18[0] * t;
    gBody->pos[1] += sp18[1] * t;
    gBody->pos[2] += sp18[2] * t;
    gBody->pos[0] *= arg1->unk20;
    gBody->pos[2] *= arg1->unk20;
    if (gActor->unk10C->unk1C & 0x20) {
        gBody->pos[1] *= scale;
    }
    move_body_with_collision(arg0, arg1, gBody->pos);
}
