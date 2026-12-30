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
s32 randomNext(void);
void set_actor_state(s32);
void func_802700F8(f32, f32, f32, s32, s32);
void restore_current_actor(void);

void func_80280700(void) {
    State0700 *state;
    Obj0700 *obj;
    u32 i;

    set_current_actor();
    force_play_actor_anim(0, 0);
    {
        f32 angle = randomNext() % 360;
        f32 a = *(f32 *)0x214A2C;
        f32 b = *(f32 *)0x214A30;
        gBody->angle = angle;
        gActor->unkB0 = a;
        gActor->unkBC = b;
        gActor->timer = 0xC;
    }
    gActor->unk90 = 0;
    gActor->flags &= ~2;
    gActor->flags2 &= ~0x40;
    gActor->flags |= 0x20004;
    set_actor_state(2);
    gActor->flags &= ~0x08000000;
    if (gActor->count != 0) {
        state = gActor;
        obj = gBody;
        i = 0;
        do {
            func_802700F8(0.0f, 0.0f, 0.0f, 1, 0);
            i++;
        } while (gActor->count >= i);
        gActor->count = 1;
        gBody = obj;
        gActor = state;
    }
    restore_current_actor();
}

