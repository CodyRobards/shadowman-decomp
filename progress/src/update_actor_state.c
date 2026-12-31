typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0x2B];
    u8 state;
    u8 pad3C[0x4];
    u8 kind;
    u8 pad41[0x3];
    s32 flags;
    u8 pad48[0x12];
    s16 health;
    u8 pad5C[0x28];
    f32 targetYaw;
    u8 pad88[0x16];
    s16 moveCommand;
    u8 padA0[0x18];
    f32 savedYaw;
    u8 padBC[0x4];
    f32 halfHealthMark;
    f32 soundTimer;
} CurrentActor;
typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    s16 unk10;
} BodyAimState;
typedef struct {
    u8 pad0[0x1C];
    f32 yaw;
    u8 pad20[0x4];
    Vec3 pos;
    u8 pad30[0x34];
    BodyAimState *aimState;
} BodyObject;
typedef struct {
    u8 pad0[4];
    u16 maxHealth;
    u8 pad6[0x66];
} KindInfo;

s32 play_sound(s32, s32, s32, s32);
s32 random_next(void);
s32 screen_fade_active(void);
s32 update_object_rotation_matrix(BodyObject *);
s32 flag_is_set(s32);
void apply_actor_damage(void);
void run_actor_move_step(void);
void set_actor_state(s32);
void run_actor_move_command(void);
void play_random_actor_anim_until_done(s32, void *, s32);
void play_actor_anim(s32, s32);
u8 set_state_if_anim_done(u8);
void start_level_entry(s32);
extern KindInfo gWeaponInfo[];
extern s32 D_800458F0;
extern s32 gFrameTicks;
extern BodyObject *gBody;
extern CurrentActor *gActor;
extern u8 D_8003632C[];

/**
 * Per-frame update of the current actor (gActor). Does nothing while the
 * actor's 0x10000000 flag is set; while the mode word D_800458F0 is on or
 * the actor's word at +0xC is zero it only sets flag 0x10 (and only from
 * state 0 while no screen fade is active), and likewise until story flag
 * 0x83 is set. Once active it counts down a sound timer (rearming to
 * 127..253 ticks and playing sound 0x12 at the body with a random variant),
 * runs one move-script step when the move command is idle (-1), marks the
 * actor when its health is at or below half its kind's maximum, applies
 * the damage the actor is holding, clears the body's aim state and
 * rebuilds the body matrix, then dispatches on the actor state:
 * 1 and 14 go to state 2 (14 also clears flag 0x2000), 2 runs the
 * animation handler, 12 plays an animation from a table, and 0 plays
 * animation 0 and, when it finishes, calls start_level_entry(15). Finally it
 * saves the body yaw, turns the body to targetYaw + 180 wrapped into
 * 0..360 degrees, and rebuilds the body matrix again.
 */
void update_actor_state(void) {
    s32 randValue;
    f32 yaw;
    f32 fullTurn;

    s32 unkC;
    CurrentActor *actor = gActor;
    unkC = actor->unkC;
    if (actor->flags & 0x10000000) {
        return;
    }
    if (D_800458F0 != 0 || unkC == 0) {
        if (gActor->state != 0) {
            return;
        }
        if (screen_fade_active() != 0) {
            return;
        }
        gActor->flags |= 0x10;
        return;
    }
    if (flag_is_set(0x83) == 0) {
        gActor->flags |= 0x10;
        return;
    }
    gActor->soundTimer -= (f32)gFrameTicks;
    if (gActor->soundTimer < 0.0f) {
        randValue = random_next();
        gActor->soundTimer = randValue % 127 + 127;
        play_sound(0x12, (s32)(uintptr_t)&gBody->pos, 0, randValue / 127);
    }
    if (gActor->moveCommand == -1) {
        run_actor_move_step();
    }
    if ((s16)gWeaponInfo[gActor->kind].maxHealth / 2 >= gActor->health) {
        gActor->halfHealthMark = 1.0f;
    }
    apply_actor_damage();
    gBody->aimState->unkC = 0;
    gBody->aimState->unkE = 0;
    gBody->aimState->unk10 = 0;
    update_object_rotation_matrix(gBody);
    switch (gActor->state) {
    case 1:
        set_actor_state(2);
        break;
    case 2:
        run_actor_move_command();
        break;
    case 12:
        play_random_actor_anim_until_done(2, D_8003632C, 1);
        break;
    case 0:
        play_actor_anim(0, 100);
        if (set_state_if_anim_done(gActor->state) == 1) {
            start_level_entry(15);
        }
        break;
    case 14:
        gActor->flags &= ~0x2000;
        set_actor_state(2);
        break;
    }
    yaw = gActor->targetYaw;
    yaw += 180.0f;
    gActor->savedYaw = gBody->yaw;
    if (yaw < 0.0f) {
        yaw += 360.0f;
    }
    fullTurn = 360.0f;
    if (fullTurn < yaw) {
        yaw -= fullTurn;
    }
    gBody->yaw = yaw;
    update_object_rotation_matrix(gBody);
}
