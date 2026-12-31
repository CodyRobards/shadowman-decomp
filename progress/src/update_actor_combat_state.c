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
    u8 pad14[0x24];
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
    u8 pad70[0x9C];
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
    u8 pad30[0x3C];
} ActorTuning;

extern ActorState *gActor;
extern ActorTuning D_00212078[];
extern u8 D_80035400[], D_80035408[];

void update_actor_airborne_flag(void);
void apply_actor_damage(void);
s32 try_enter_actor_state_when_facing_camera_motion(s32);
s32 refresh_actor_line_of_sight_if_due(void);
f32 get_actor_yaw_difference(void);
void play_actor_action_sound_if_still(s32, f32);
void play_actor_state_animation(s32, s32, s32, s32);
void set_actor_state(u8);
s32 play_actor_anim(s32, s32);
s32 force_play_actor_anim(s32, s32);
s32 try_start_actor_attack(f32, s32);
s32 actor_try_start_attack(s32, s32);
s32 try_commit_actor_attack(s32);
s32 try_play_actor_anim_and_clear_goal_node(s32, s32);
void advance_actor_to_target_node(s32);
void try_record_aim_or_commit_attack(s32, f32);
void commit_attack_if_in_facing_range(f32, f32, s32);
void update_actor_attack_or_move_to_goal_node(s32);
void actor_attack_nearest_visible_node(s32);
void play_random_actor_anim_until_done(s32, void *, s32);
void play_actor_anim_if_not_playing(s32, s32, s32, s32);
void turn_body_toward_actor_yaw(s32);
void decide_actor_attack_or_idle_anim(void *, s32);
s32 try_actor_attack(u8, f32);
s32 set_state_if_anim_done(s32);
void try_play_actor_attack_anim(s32, s32, s32);
s32 begin_attack_if_in_range(s32, f32);
void update_actor_lunge_attack_step(void);
void try_play_actor_anim_pair(s32, s32, s32);
void set_state_if_anim_done_with_weapon_init(s32);
s32 try_record_actor_aim(s8, f32);
void start_attack_turn_if_yaw_off_target(void);
void accumulate_actor_velocity_and_move(void);

/**
 * Actor brain/combat update (second variant): applies damage, may enter the camera-facing state 0x17,
 * refreshes line of sight, then dispatches on brain state to record aim, commit attacks, turn, or play
 * animations, before accumulating velocity and moving the actor.
 */
void update_actor_combat_state(void) {
    ActorTuning *tuningTable;
    ActorTuning *tuningTable2;
    ActorTuning *tuning;
    ActionState *action;
    f32 actorSpeed;
    s32 actionId, actionFrames;

    update_actor_airborne_flag();
    apply_actor_damage();
    if (gActor->unk3B != 0x17) {
        try_enter_actor_state_when_facing_camera_motion(0x17);
    }
    if (!(u8)refresh_actor_line_of_sight_if_due()) {
        return;
    }
    get_actor_yaw_difference();
    actorSpeed = gActor->unk6C;
    play_actor_action_sound_if_still(0x12, actorSpeed);

    switch (gActor->unk3B) {
    case 0:
        play_actor_state_animation(0x18, 0x1A, 0x19, 0x4B);
        return;
    case 1:
        if (gActor->unk0C) {
            set_actor_state(4);
            break;
        }
        if (gActor->unk38 == 4) {
            play_actor_anim(0x1F, 0x4B);
        } else {
            play_actor_anim(3, 0x4B);
            action = gActor->unk10C;
            action->unk1C &= 2;
            if (action->unk1C) {
                force_play_actor_anim(6, 0x4B);
            }
        }
        if ((u8)try_start_actor_attack(D_00212078[gActor->unk40].unk2C, 0x12) == 1 &&
            gActor->unk38) {
            force_play_actor_anim(0x12, 0x64);
            gActor->unk3C = 2;
            set_actor_state(0x10);
        }
        return;
    case 2: {
        ActorState *actor = gActor;
        s32 arg1 = 7;
        s32 arg2;
        u32 flags;
        ActorTuning *first;

        tuningTable = D_00212078;
        first = tuningTable + actor->unk40;
        flags = actor->unk44;
        arg2 = *(s32 *)&first->unk10;
        actor->unk44 = flags & ~0x8000;
        if ((u8)actor_try_start_attack(arg1, arg2) == 1 ||
            (u8)try_commit_actor_attack(6) == 1) {
            break;
        }
        if ((u8)try_play_actor_anim_and_clear_goal_node(9, 0x4B) == 1) {
            return;
        }
        advance_actor_to_target_node(4);
        if (gActor->unk3C == 3) {
            if (gActor->unk10) {
                play_actor_anim(4, 0x7D);
                try_record_aim_or_commit_attack(0x12, actorSpeed);
                break;
            }
            play_actor_anim(0x13, 0x7D);
            try_record_aim_or_commit_attack(4, actorSpeed);
            break;
        }
        play_actor_anim(4, 0x7D);
        tuningTable2 = D_00212078;
        tuning = tuningTable2 + (gActor->unk40);
        commit_attack_if_in_facing_range(tuning->unk1C, tuning->unk20, 0x15);
        break;
    }
    case 4:
        update_actor_attack_or_move_to_goal_node(5);
        break;
    case 11:
        actor_attack_nearest_visible_node(5);
        return;
    case 12:
        play_random_actor_anim_until_done(2, D_80035400, 2);
        break;
    case 5:
        play_actor_anim_if_not_playing(4, 0x13, 0x13, 0x4B);
        turn_body_toward_actor_yaw(2);
        if (gActor->unk3C == 3) {
            return;
        }
        break;
    case 7:
        decide_actor_attack_or_idle_anim(D_80035408, 4);
        break;
    case 9:
        if ((u8)try_actor_attack(2, D_00212078[gActor->unk40].unk10) == 1) {
            return;
        }
        set_state_if_anim_done(7);
        break;
    case 18:
        try_play_actor_attack_anim(0x12, 0x4B, 2);
        break;
    case 16:
        gActor->unk54 = 0x1E;
        play_actor_anim(9, 0x64);
        if ((u8)begin_attack_if_in_range(6, actorSpeed) == 1) {
            force_play_actor_anim(0x13, 0x7D);
            return;
        }
        if (gActor->unk3C == 3) {
            if ((u8)set_state_if_anim_done(4) == 1) {
                force_play_actor_anim(0x13, 0x7D);
            }
        } else if ((u8)set_state_if_anim_done(2) == 1) {
            force_play_actor_anim(0x13, 0x7D);
        }
        break;
    case 3:
        update_actor_lunge_attack_step();
        return;
    case 15:
        play_actor_anim(5, 0x64);
        turn_body_toward_actor_yaw(2);
        return;
    case 14:
        if (gActor->unk10C->unk04 == 0x1C) {
            gActor->unk5A = 1;
            gActor->unk44 &= ~0x2000;
        }
        try_play_actor_anim_pair(0x1E, 0x1C, 0xA);
        set_state_if_anim_done(0xD);
        break;
    case 13:
        play_actor_anim(0x1B, 0x4B);
        set_state_if_anim_done_with_weapon_init(2);
        break;
    case 21:
        turn_body_toward_actor_yaw(0x13);
        break;
    case 6:
        play_actor_anim_if_not_playing(4, 0x13, 0x13, 0x4B);
        turn_body_toward_actor_yaw(0xA);
        break;
    case 10:
        gActor->unk54 = 0xA;
        try_record_actor_aim(2, actorSpeed);
        play_actor_anim(0xD, 0x64);
        set_state_if_anim_done(2);
        if (gActor->unk3B == 2) {
            force_play_actor_anim(4, 0x4B);
        }
        return;
    case 19:
        gActor->unk3C = 4;
        if ((u8)try_record_actor_aim(2, actorSpeed) == 1 ||
            (u8)try_commit_actor_attack(6) == 1) {
            break;
        }
        ((s32 (*)(s32, f32))actor_try_start_attack)(7, D_00212078[gActor->unk40].unk10);
        play_actor_anim(0x13, 0x7D);
        start_attack_turn_if_yaw_off_target();
        break;
    case 23:
        gActor->unk48 |= 0x4000;
        if ((u8)try_record_actor_aim(2, actorSpeed) == 1) {
            break;
        }
        play_actor_anim(0xA, 0x19);
        gActor->unk54 = 0xA;
        set_state_if_anim_done(2);
        if (gActor->unk3B == 2) {
            actionId = 4;
            actionFrames = 0x4B;
            gActor->unk48 &= ~0x4000;
change_action:
            force_play_actor_anim(actionId, actionFrames);
        }
        break;
    }
    accumulate_actor_velocity_and_move();
}




