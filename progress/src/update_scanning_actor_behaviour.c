/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void point_in_trigger_volume(f32, f32, f32);
void apply_actor_damage(void);
void turn_body_yaw(f32);
void *get_valid_actor_target(void);
void accumulate_actor_velocity_and_move(void);
void update_actor_vertical_velocity(void);
s32 play_actor_state_animation(s32, s32, s32, s32);
s32 random_next(void);
void set_actor_state(u8);
void play_actor_anim(s32, s32);
void commit_actor_attack(s32);
s32 turn_body_toward_actor_yaw(u8);

extern f32 gTriggerVolumeBound[];
extern void *gBody;

typedef struct {
    u8 pad00[0x3B];
    u8 mode;
    u8 pad3C[0x34];
    f32 posX, posY, posZ;
    u8 pad7C[0x20];
    s16 turn;
    s16 turnTicks;
    s16 pauseTicks;
    u8 padA2[4];
    s16 idleTicks;
    s16 turnsLeft;
    s16 chaseTicks;
    s16 scanTicks;
    u8 padAE[6];
    f32 ceiling;
    u8 padB8[4];
    f32 movementScale;
    f32 cooldown;
    u8 padC4[0x48];
    void *animation;
} UpdateActor;

extern UpdateActor *gActor;
extern void *gActorTarget;

/**
 * Per-frame behaviour for a scanning/chasing actor (dispatched through its actor entry). It applies
 * damage, refreshes the current target actor, and when there is no target and the scan timer expires
 * it tests the body in the trigger volume and sets the ceiling the body height is clamped to. The
 * state machine then wanders, pauses, randomly turns back and forth, or moves to the target's position
 * and commits an attack; it finishes by flagging the animation and accumulating velocity/movement.
 */
void update_scanning_actor_behaviour(void) {
    UpdateActor *p8007AFF8;
    UpdateActor *actor;
    UpdateActor *actor_1;
    UpdateActor *actor_2;
    UpdateActor *actor_3;
    UpdateActor *actor_4;
    UpdateActor *actor_5;
    UpdateActor *actor_6;
    UpdateActor *actor_7;
    void *player;
    void *player_1;
    void *player_2;
    void *player_3;
    s32 mode;
    s32 mode_1;
s32 __repair_result_mode;

    apply_actor_damage();
    gActorTarget = get_valid_actor_target();
    if (gActorTarget == NULL && gActor->scanTicks-- <= 0) {
        p8007AFF8 = gActor;
        p8007AFF8->scanTicks = 20;
        player_1 = gBody;
        point_in_trigger_volume(M2C_FIELD(player_1, f32 *, 0x24), M2C_FIELD(player_1, f32 *, 0x28),
                      M2C_FIELD(player_1, f32 *, 0x2C));
        p8007AFF8 = gActor;
        p8007AFF8->ceiling = gTriggerVolumeBound[0] - 75.0f;
        return;
    }
    player = gBody;
    p8007AFF8 = gActor;
    actor = p8007AFF8;
    if (M2C_FIELD(player, f32 *, 0x28) > actor->ceiling)
        M2C_FIELD(player, f32 *, 0x28) = actor->ceiling;
    p8007AFF8 = gActor;
    mode = p8007AFF8->mode;
    switch (mode) {
    case 0:
        play_actor_state_animation(-1, -1, -1, 0);
        return;
    case 2:
        gActor->cooldown = (f32)((random_next() & 3) + 3);
        if (gActorTarget == NULL) {
            play_actor_anim(0, 0);
        } else if (gActor->chaseTicks-- <= 0) {
            gActor->chaseTicks = random_next() % 10 + 10;
            actor_1 = gActor;
            player_2 = gActorTarget;
            actor_1->posX = M2C_FIELD(player_2, f32 *, 0x24);
            actor_1->posY = M2C_FIELD(player_2, f32 *, 0x28);
            actor_1->posZ = M2C_FIELD(player_2, f32 *, 0x2C);
            commit_actor_attack(5);
            break;
        } else {
            play_actor_anim(1, 0);
        }
        if (--gActor->idleTicks <= 0) {
            gActor->idleTicks = 70;
            gActor->idleTicks += random_next() & 0x1F;
            if ((random_next() & 0x1F) >= 0x10) {
                gActor->turn = random_next() % 12 - 6;
                gActor->turnTicks = random_next() % 20 + 10;
                set_actor_state(0x14);
            } else {
                gActor->turn = random_next() % 8 - 4;
                gActor->turnTicks = random_next() % 10 + 10;
                set_actor_state(0x16);
            }
        }
        if (random_next() % 100 < 20) {
            gActor->movementScale = 0.0f;
            if (random_next() % 100 < 16)
                gActor->movementScale = -1.0f;
            if (random_next() % 100 < 4)
                gActor->movementScale = 1.0f;
        }
        break;
    case 5:
        __repair_result_mode = random_next();
        actor_2 = gActor;
        actor_2->turn = 0;
        actor_2->turnsLeft = __repair_result_mode % 25 + 25;
        turn_body_toward_actor_yaw(25);
        break;
    case 3: case 15:
        if (gActor->cooldown-- <= 0.0f)
            set_actor_state(2);
        turn_body_yaw(25.0f);
        M2C_FIELD(gBody, f32 *, 0xC) = 0.0f;
        M2C_FIELD(gBody, f32 *, 0x10) = 0.0f;
        M2C_FIELD(gBody, f32 *, 0x14) = 0.0f;
        break;
    case 24:
        play_actor_anim(2, 0);
        if (gActor->pauseTicks-- <= 0)
            set_actor_state(2);
        break;
    case 21:
        M2C_FIELD(gBody, f32 *, 0x1C) += (f32)gActor->turn;
        if (gActor->turnTicks-- <= 0) {
            gActor->pauseTicks = random_next() % 25 + 25;
            gActor->movementScale = 0.0f;
            set_actor_state(2);
        }
        break;
    case 20:
        play_actor_anim(1, 0);
        turn_body_yaw((f32)gActor->turn);
        actor_5 = gActor;
        if (actor_5->turnTicks-- <= 0) {
            actor_5->turn = actor_5->turn - actor_5->turn * 2;
            gActor->turnTicks = random_next() % 10 + 15;
            set_actor_state(0x15);
        }
        break;
    case 23:
        gActor->chaseTicks = 0;
        play_actor_anim(1, 0);
        turn_body_yaw((f32)gActor->turn);
        actor_6 = gActor;
        if (actor_6->turnTicks-- <= 0) {
            actor_6->turn = actor_6->turn - actor_6->turn * 2;
            gActor->turnTicks = random_next() % 10 + 15;
            set_actor_state(2);
        }
        break;
    case 22:
        turn_body_yaw((f32)gActor->turn);
        if (gActor->turnTicks-- <= 0)
            set_actor_state(2);
        break;
    case 25:
        if (gActor->turn > 0)
            turn_body_yaw(1.0f);
        else
            turn_body_yaw(-1.0f);
        play_actor_anim(1, 0);
        gActor->turn = random_next() % 24 - 12;
        mode_1 = (random_next() & 0xF) + 15;
        actor_7 = gActor;
        actor_7->turnTicks = mode_1;
        if (--actor_7->turnsLeft <= 0)
            set_actor_state(0x17);
        break;
    }
    M2C_FIELD(gActor->animation, u16 *, 0x1C) |= 0x60;
    accumulate_actor_velocity_and_move();
    update_actor_vertical_velocity();
}
