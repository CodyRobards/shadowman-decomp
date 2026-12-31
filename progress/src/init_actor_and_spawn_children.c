typedef struct { u8 pad00[0x1C]; f32 angle; } Obj0700;
typedef struct {
    u8 pad00[0x38];
    u8 count;
    u8 pad39[0xB];
    s32 flags;
    s32 flags2;
    u8 pad4C[0x44];
    u16 unk90;
    u8 pad92[0xA];
    s16 timer;
    u8 pad9E[0x12];
    f32 unkB0;
    u8 padB4[8];
    f32 unkBC;
} State0700;
extern Obj0700 *gBody;
extern State0700 *gActor;
void set_current_actor(void);
void force_play_actor_anim(s32, s32);
s32 random_next(void);
void set_actor_state(s32);
void spawn_actor_at_body(f32, f32, f32, s32, s32);
void restore_current_actor(void);

/* Initialize the current actor: play anim 0, give it a random facing angle
 * and the fixed origin floats at 0x214A2C/0x214A30, set its timer and state
 * flags, switch to state 2, then spawn type-1 children at the body position
 * (count+1 of them) and reset the child count to 1. The current actor/body
 * pointers are saved and restored around the spawn loop. The callee
 * spawn_actor_at_body (spawn_actor_at_body) spawns an actor at the body position. */
void init_actor_and_spawn_children(void) {
    State0700 *savedActor;
    Obj0700 *savedBody;
    u32 childIndex;

    set_current_actor();
    force_play_actor_anim(0, 0);
    {
        f32 angle = random_next() % 360;
        f32 originX = *(f32 *)0x214A2C;
        f32 originZ = *(f32 *)0x214A30;
        gBody->angle = angle;
        gActor->unkB0 = originX;
        gActor->unkBC = originZ;
        gActor->timer = 0xC;
    }
    gActor->unk90 = 0;
    gActor->flags &= ~2;
    gActor->flags2 &= ~0x40;
    gActor->flags |= 0x20004;
    set_actor_state(2);
    gActor->flags &= ~0x08000000;
    if (gActor->count != 0) {
        savedActor = gActor;
        savedBody = gBody;
        childIndex = 0;
        do {
            spawn_actor_at_body(0.0f, 0.0f, 0.0f, 1, 0);
            childIndex++;
        } while (gActor->count >= childIndex);
        gActor->count = 1;
        gBody = savedBody;
        gActor = savedActor;
    }
    restore_current_actor();
}
