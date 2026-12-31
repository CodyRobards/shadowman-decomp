typedef struct {
    u8 pad00[4];
    s16 unk04;
    u8 pad06[0x16];
    u16 unk1C;
} ActionState;

typedef struct {
    u8 pad00[0xC];
    void *unk0C;
    void *unk10;
    u8 pad14[2];
    s16 unk16;
    u8 pad18[4];
    u16 unk1C;
    u8 pad1E[0x1A];
    u8 unk38;
    u8 pad39[2];
    u8 unk3B;
    u8 unk3C;
    u8 pad3D[3];
    u8 unk40;
    u8 pad41[3];
    u32 unk44;
    u32 unk48;
    u8 pad4C[8];
    u8 unk54;
    u8 pad55[5];
    s16 unk5A;
    u8 pad5C[0x10];
    f32 unk6C;
    u8 pad70[0x20];
    u16 unk90;
    u8 pad92[0xA];
    u16 unk9C;
    u8 pad9E[6];
    u16 unkA4;
    u8 padA6[0x62];
    s8 *unk108;
    ActionState *unk10C;
} ActorState;

typedef struct {
    u8 pad00[0x10];
    f32 unk10;
    u8 pad14[8];
    f32 unk1C;
    f32 unk20;
    u8 pad24[8];
    f32 unk2C;
    u8 pad30[0x10];
    f32 unk40;
    u8 pad44[0x28];
} ActorTuning;

extern ActorState *gActor;
extern ActorTuning D_00212078[];
extern u8 D_8007DB80;
extern u8 D_80035270[], D_80035278[], D_80035280[], D_80035288[];
extern void *jtbl_2150D0[];

void stop_sound(s8 *);
u32 random_next(void);
s32 attempt_actor_attack(s32);
s32 refresh_actor_line_of_sight_if_due(void);
s32 try_start_actor_attack(f32, s32);
void set_actor_state(u8);
s32 advance_actor_to_target_node(s32);
void update_actor_attack_or_move_to_goal_node(s32);
void apply_actor_damage(void);
void update_actor_lunge_attack_step(void);
u8 try_play_actor_anim_pair(s32, s32, s32);
s32 play_actor_anim(s32, s32);
s32 actor_try_start_attack(s32, f32);
void update_actor_airborne_flag(void);
void accumulate_actor_velocity_and_move(void);
s32 commit_attack_if_in_facing_range(f32, f32, s32);
void try_enter_actor_state16_when_in_range(f32, s32);
void set_state_if_anim_done_with_weapon_init(s32);
void play_actor_state_animation(s32, s32, s32, s32);
void decide_actor_attack_or_idle_anim(void *, s32);
void play_random_actor_anim_until_done(s32, void *, s32);
s32 play_sequential_actor_anim_until_done(s32, void *, s32);
void charge_or_commit_actor_attack(s32, f32);
void try_record_aim_or_commit_attack(s32, f32);
s32 current_actor_mode3_and_ptr_set(ActorState *);
void try_play_actor_attack_anim(s32, s32, s32);
s32 current_actor_list_contains_id(s16);
void start_attack_turn_if_yaw_off_target(void);
void play_actor_anim_if_not_playing(s32, s32, s32, s32);
void play_actor_action_sound_if_still(s32, f32);
void turn_body_toward_actor_yaw(s32);
void actor_attack_nearest_visible_node(s32);
s32 set_state_if_anim_done(s32);
f32 get_actor_yaw_difference(void);

/**
 * Actor AI brain update: applies pending damage (leaving a state when health runs out), refreshes line
 * of sight, then dispatches on the actor's brain state to play animations, turn, navigate, or attack,
 * before accumulating velocity and moving the actor.
 */
void update_actor_brain_state(void) {
    ActorTuning *tuningTable;
    ActorState *actor;
    ActorState *damagedActor;
    ActorTuning *tuning;
    u8 ready;
    s32 remainingHealth;
  s32 remaining_web;
    s32 sep_remaining_web;
    u8 updated;
    f32 actorSpeed;
    u8 brainState;
    static void *const keepAlive[] = { &&Lcase0, &&Lcase1, &&Lcase2, &&Lcase3, &&Lcase4, &&Lcase5, &&Lcase6, &&Lcase7, &&Lcase8, &&Lcase9, &&Lcase10, &&Lcase11, &&Lcase12, &&Lcase13, &&Lcase14, &&Lcase15, &&Lcase16, &&Lcase17, &&Lcase21 };

    (void)keepAlive;
    update_actor_airborne_flag();
    actor = gActor;
    if (actor->unk90 == 0) {
        apply_actor_damage();
    } else {
        if (actor->unk10C->unk04 != 4 && actor->unk1C != 0) {
            if (D_8007DB80 == 1) {
                actor->unk1C = actor->unkA4;
            }
            damagedActor = gActor;
            remainingHealth = damagedActor->unkA4 - damagedActor->unk1C;
            damagedActor->unkA4 = remainingHealth;
            if ((s16)remainingHealth <= 0) {
                set_actor_state(0x14);
            }
        }
        gActor->unk1C = 0;
    }
    if (!(u8)refresh_actor_line_of_sight_if_due()) {
        return;
    }

    actorSpeed = gActor->unk6C;
    get_actor_yaw_difference();
    play_actor_action_sound_if_still(0xF, actorSpeed);

    brainState = gActor->unk3B;
    if (brainState >= 0x16) {
        goto Ldone;
    }
    goto *jtbl_2150D0[brainState];

Lcase0:
    if (gActor->unk108 != 0) {
        stop_sound(gActor->unk108);
        gActor->unk108 = 0;
    }
    play_actor_state_animation(0x1B, 6, 5, 0x4B);
    return;
Lcase1:
    play_actor_anim(0x19, 0x4B);
    try_start_actor_attack(D_00212078[gActor->unk40].unk2C, 0x12);
    return;
Lcase2:
    if ((u8)play_sequential_actor_anim_until_done(4, D_80035288, 3) == 1) {
        play_actor_anim(0x10, 0x4B);
        set_actor_state(4);
    }
    charge_or_commit_actor_attack(0x12, actorSpeed);
    goto Ldone;
Lcase3:
    try_play_actor_attack_anim(0xF, 0x4B, 2);
    goto Ldone;
Lcase4:
    actor = gActor;
    { 
 remaining_web = ~0x8000; sep_remaining_web = (actor->unk44) & remaining_web; remaining_web = sep_remaining_web; actor->unk44 = remaining_web; }
    ready = current_actor_mode3_and_ptr_set(actor);
    do { if (ready == 1) {
        updated = advance_actor_to_target_node(4);
        if (updated == ready && (u8)current_actor_list_contains_id(gActor->unk16) == updated) {
            set_actor_state(0x15);
        }
    } else {
        advance_actor_to_target_node(4);
    } } while (0);
    actor = gActor;
    if (actor->unk3C == 3) {
        if (actor->unk10 == 0) {
            if (actor->unk90 == 1) {
                play_actor_anim(4, 0x4B);
            } else {
                play_actor_anim(0x16, 0x4B);
            }
            try_record_aim_or_commit_attack(4, actorSpeed);
        } else {
            if (actor->unk90 == 1) {
                play_actor_anim(0x10, 0x4B);
            } else {
                play_actor_anim(0x18, 0x4B);
            }
            try_record_aim_or_commit_attack(0x12, actorSpeed);
        }
    } else {
        if (actor->unk90 == 1) {
            play_actor_anim(0x10, 0x4B);
        } else {
            play_actor_anim(0x18, 0x4B);
        }
        tuningTable = D_00212078;
        tuning = tuningTable + (gActor->unk40);
        if ((u8)commit_attack_if_in_facing_range(tuning->unk1C, tuning->unk20, 6) == 1) {
            goto Ldone;
        }
    }
    if ((u8)actor_try_start_attack(7, D_00212078[gActor->unk40].unk10) == 1) {
        goto Ldone;
    }
    try_enter_actor_state16_when_in_range(D_00212078[gActor->unk40].unk40, 0x7F);
    gActor->unk9C = (random_next() & 4) * 10;
    goto Ldone;
Lcase5:
    if ((u8)attempt_actor_attack(2) == 1) {
        gActor->unk54 = 0xA;
        gActor->unk3C = 2;
        goto Ldone;
    }
    actor_try_start_attack(7, D_00212078[gActor->unk40].unk10);
    play_actor_anim(gActor->unk90 == 1 ? 4 : 0x16, 0x4B);
    start_attack_turn_if_yaw_off_target();
    goto Ldone;
Lcase6:
    update_actor_attack_or_move_to_goal_node(5);
    goto Ldone;
Lcase7:
    actor_attack_nearest_visible_node(5);
    return;
Lcase8:
    play_random_actor_anim_until_done(2, D_80035280, 2);
    goto Ldone;
Lcase9:
    if (gActor->unk90 == 1) {
        play_actor_anim_if_not_playing(0x10, 4, 4, 0x4B);
    } else {
        play_actor_anim_if_not_playing(0x18, 0x16, 0x16, 0x4B);
    }
    turn_body_toward_actor_yaw(2);
    if (gActor->unk3C == 3) {
        return;
    }
    goto Ldone;
Lcase10:
    if (gActor->unk90 == 1) {
        decide_actor_attack_or_idle_anim(D_80035278, 2);
    } else {
        decide_actor_attack_or_idle_anim(D_80035270, 2);
    }
    goto Ldone;
Lcase11:
    set_state_if_anim_done(7);
    goto Ldone;
Lcase12:
    if (gActor->unk3C == 3) {
        charge_or_commit_actor_attack(4, actorSpeed);
        set_actor_state(4);
    } else {
        set_actor_state(2);
    }
    goto Ldone;
Lcase13:
    update_actor_lunge_attack_step();
    return;
Lcase14:
    if (gActor->unk90 == 1) {
        play_actor_anim(0, 0x64);
    } else {
        play_actor_anim(0x15, 0x64);
    }
    turn_body_toward_actor_yaw(2);
    return;
Lcase15:
    actor = gActor;
    if (actor->unk10C->unk04 == 0x11) {
        actor->unk5A = 1;
        actor->unk44 &= ~0x2000;
    }
    try_play_actor_anim_pair(8, 0x11, 0x50);
    set_state_if_anim_done(0xD);
    goto Ldone;
Lcase16:
    play_actor_anim(0xD, 0x4B);
    set_state_if_anim_done_with_weapon_init(2);
    goto Ldone;
Lcase17:
    gActor->unk54 = 0xA;
    play_actor_anim(0xB, 0x32);
    set_state_if_anim_done(2);
    goto Ldone;
Lcase21:
    turn_body_toward_actor_yaw(0x13);
    goto Ldone;
Ldone:
    accumulate_actor_velocity_and_move();
}

