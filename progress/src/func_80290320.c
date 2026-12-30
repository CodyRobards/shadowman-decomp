/* adapted from similar verified C in teleport_actor_to_random_spot (matched), with its names changed by decompdecomp */
s32 randomNext();
void transformVector(f32, f32, f32, f32 *, void *);
void build_rotation_matrix();
void commit_actor_attack();
typedef struct { u8 pad0[0x18]; f32 unk18; f32 unk1C; f32 unk20; f32 unk24; } S6A4FC;
typedef struct { u8 pad0[0x2C]; u16 unk2C; u8 pad2E[0xD]; u8 unk3B; u8 pad3C[0x34]; f32 pos[3]; u8 pad7C[0x14]; s16 unk90; u8 pad92[0xC]; s16 unk9E; s16 unkA0; u8 padA2[0x1A]; f32 base[3]; } S7AFF8;
extern S6A4FC *gBody;
extern S7AFF8 *gActor;

void func_80290320(void) {
    f32 mtx[12];
    f32 out[3];

    gBody->unk18 = 0;
    gBody->unk1C = randomNext() % 360;
    gBody->unk20 = 0;
    build_rotation_matrix(&gBody->unk18, mtx, &gBody->unk24, gBody);
    transformVector(0.0f, 0.0f, randomNext() % gActor->unk9E, out, mtx);
    gActor->pos[0] = gActor->base[0] + out[0];
    gActor->pos[1] = gActor->base[1] + out[1];
    gActor->pos[2] = gActor->base[2] + out[2];
    gActor->unk90 = 1;
    gActor->unkA0 = (randomNext() & 0xF) + 0x7;
    commit_actor_attack(gActor->unk3B);
    gBody->unk1C = gActor->unk2C;
}

