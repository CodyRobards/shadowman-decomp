typedef struct { f32 x, y, z; } Vec802847D0;
typedef struct { u8 pad0[0x18]; Vec802847D0 rot; Vec802847D0 pos; } Actor802847D0;
typedef struct { u8 pad0[0x38]; u8 unk38; u8 pad39[0xB]; s32 flags; u8 pad48[0x54]; s16 unk9C; s16 unk9E; u8 padA0[2]; s16 unkA2; u8 padA4[4]; s16 unkA8; u8 padAA[6]; Vec802847D0 unkB0; Vec802847D0 unkBC; } State802847D0;
extern Actor802847D0 *gBody;
extern State802847D0 *gActor;
u32 randomNext(void);
void set_current_actor(void);
void restore_current_actor(void);
void teleport_actor_to_random_spot(void);
void build_rotation_matrix(void *, void *, void *);
void transformVector(f32, f32, f32, void *, void *);
void spawn_actor(void *, void *, s32, s32, s32, s32);

void randomize_actor_and_spawn_copies(void) {
    f32 mtx[12];
    Vec802847D0 v;
    State802847D0 *state;
    Actor802847D0 *actor;
    u32 i;

    set_current_actor();
    gActor->flags |= 4;
    gActor->unkB0.x = gBody->pos.x;
    gActor->unkB0.y = gBody->pos.y;
    gActor->unkB0.z = gBody->pos.z;
    gActor->unk9C = 500;
    gActor->unkBC.x = gBody->pos.x;
    gActor->unkBC.y = gBody->pos.y;
    gActor->unkBC.z = gBody->pos.z;
    gActor->unk9E = 800;
    gBody->rot.x = 0.0f;
    gBody->rot.y = (s32)randomNext() % 360;
    gBody->rot.z = 0.0f;
    build_rotation_matrix(&gBody->rot, mtx, &gBody->pos);
    transformVector(0.0f, 0.0f, (s32)randomNext() % gActor->unk9C, &v, mtx);
    gActor->unkA2 = 1;
    gActor->unkA8 = 1;
    gBody->rot.y = (s32)randomNext() % 360;
    gActor->flags &= ~2;
    gActor->unkA2 = (randomNext() & 0x1F) + 0x1F;
    teleport_actor_to_random_spot();
    if (gActor->unk38 != 0) {
        state = gActor;
        do { actor = gBody;
        i = 0;
        do {
            spawn_actor(&gBody->pos, &gBody->rot, 0x1C, 0, 0, 0);
            i++;
        } while (gActor->unk38 >= i); } while (0);
        gActor->unk38 = 1;
        gBody = actor;
        gActor = state;
    }
    restore_current_actor();
}
