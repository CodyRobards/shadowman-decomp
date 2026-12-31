typedef struct { u8 pad0[4]; s16 id; } Anim;
typedef struct {
    u8 pad0[0x16];
    s16 unk16;
    u8 pad18[0x20];
    u8 unk38;
    u8 pad39[2];
    u8 state;
    u8 unk3C;
    u8 pad3D[3];
    u8 kind;
    u8 pad41[3];
    u32 flags;
    u32 flags48;
    u8 pad4C[8];
    s8 timer;
    u8 pad55[5];
    s16 health;
    u8 pad5C[0x10];
    f32 dist;
    f32 unk70;
    f32 unk74;
    f32 unk78;
    u8 pad7C[0x14];
    u16 unk90;
    u16 unk92;
    u16 unk94;
    u8 pad96[0x76];
    Anim *anim;
} Entity;
typedef struct { u8 pad00[0x10]; s32 unk10; u8 pad14[0x58]; } EntityType;
typedef struct { u8 pad0[0x24]; f32 x; f32 y; f32 z; u8 pad30[4]; s32 rot; } Body;
extern s32 D_800458F0;
extern Body *gBody;
extern Entity *gActor;
extern u8 gGameMode;
extern s16 gCameraGoalNode;
extern u8 D_80052777;
extern f32 gCamera[];
extern const EntityType gWeaponInfo[];
extern u8 D_80034650[];
void update_actor_airborne_flag(void); void accumulate_actor_velocity_and_move(void); void apply_actor_damage(void);
u8 refresh_actor_line_of_sight_if_due(void); u8 set_state_if_anim_done(s32); void force_play_actor_anim(s32, s32); void get_actor_yaw_difference(Entity *);
void play_actor_action_sound_if_still(s32, f32); void transform_vector(f32, f32, f32, f32 *, void *); void play_actor_state_animation(s32, s32, s32, s32);
void play_actor_anim(s32, s32); void set_actor_state(s32); u8 try_commit_actor_attack(s32); u8 actor_try_start_attack(s32, s32);
void advance_actor_to_target_node(s32); void update_actor_attack_or_move_to_goal_node(s32); void actor_attack_nearest_visible_node(s32); void play_actor_anim_if_not_playing(s32, s32, s32, s32);
void turn_body_toward_actor_yaw(s32); void commit_actor_attack(s32); void decide_actor_attack_or_idle_anim(void *, s32); void try_play_actor_attack_anim(s32, s32, s32);
u8 try_actor_attack(s32, s32); void try_play_actor_anim_pair(s32, s32, s32); void set_state_if_anim_done_with_weapon_init(s32); void update_actor_lunge_attack_step(void);
void try_record_actor_aim(s32, f32); u8 actor_sweep_ahead_and_maybe_attack(f32);

/**
 * Runs one frame of the current actor's AI. While updates are suspended it skips the state machine,
 * only refreshing the actor and resetting its height if it fell out of the level; otherwise it waits
 * for the update gate and the animation guard, then switches on the actor's state to play animations,
 * move the body, tick timers and change state, finishing with the actor's animation update unless the
 * actor reports it is done.
 */
void update_actor_ai(void) {
    f32 dist;
    f32 dir[3];

    if (D_800458F0 != 0 && gGameMode != 5) {
        update_actor_airborne_flag();
        accumulate_actor_velocity_and_move();
        if (gBody->z < -9800.0f) {
            gBody->z = -6900.0f;
        }
        return;
    }
    update_actor_airborne_flag();
    apply_actor_damage();
    if (!refresh_actor_line_of_sight_if_due()) {
        return;
    }
    if (gActor->unk38 == 0xFF) {
        if (set_state_if_anim_done(gActor->state) == 1) {
            force_play_actor_anim(13, 100);
        }
        return;
    }
    get_actor_yaw_difference(gActor);
    dist = gActor->dist;
    play_actor_action_sound_if_still(17, dist);
    switch (gActor->state) {
    case 0:
        if (set_state_if_anim_done(gActor->state) == 1) {
            transform_vector(0.0f, 0.0f, 200.0f, dir, &gBody->rot);
            gBody->x += dir[0];
            gBody->y -= 100.0f;
            gBody->z += dir[2];
        }
        play_actor_state_animation(-1, -1, 10, 75);
        return;
    case 1:
        play_actor_anim(13, 100);
        set_actor_state(18);
        return;
    case 2:
        gActor->flags &= ~0x8000;
        play_actor_anim(9, 75);
        if (try_commit_actor_attack(6) != 1 && actor_try_start_attack(7, gWeaponInfo[gActor->kind].unk10) != 1) {
            advance_actor_to_target_node(4);
        }
        break;
    case 16:
        if (!(gActor->flags & 0x8000)) {
            force_play_actor_anim(13, 100);
            gActor->flags |= 0x8000;
        }
        set_state_if_anim_done(2);
        break;
    case 4:
        update_actor_attack_or_move_to_goal_node(5);
        break;
    case 11:
        actor_attack_nearest_visible_node(5);
        return;
    case 5:
        play_actor_anim_if_not_playing(9, 9, 9, 75);
        turn_body_toward_actor_yaw(2);
        if (gActor->state == 2) {
            gActor->unk94 = 0;
            if (gActor->unk16 == gCameraGoalNode) {
                gActor->unk70 = gCamera[9];
                gActor->unk74 = gCamera[10];
                gActor->unk78 = gCamera[11];
                gActor->flags |= 0x40;
                commit_actor_attack(22);
                return;
            }
        }
        if (gActor->unk94 == 1 || gActor->unk3C == 3) {
            return;
        }
        break;
    case 7:
        decide_actor_attack_or_idle_anim(D_80034650, 3);
        break;
    case 22:
        turn_body_toward_actor_yaw(23);
        break;
    case 23:
        play_actor_anim(5, 0);
        set_state_if_anim_done(4);
        break;
    case 18:
        try_play_actor_attack_anim(17, 75, 21);
        break;
    case 21:
        if (gActor->flags & 0x20000) {
            gActor->flags &= ~0x20000;
            gActor->timer = 75;
        }
        play_actor_anim(9, 75);
        gActor->timer -= D_80052777;
        if (gActor->timer < 0) {
            gActor->unk92 = 1;
            set_actor_state(2);
        }
        break;
    case 9:
        gActor->flags48 &= ~0x1000;
        gActor->unk90 = try_actor_attack(9, gWeaponInfo[gActor->kind].unk10);
        gActor->flags48 |= 0x1000;
        if (set_state_if_anim_done(7) == 1 && gActor->unk90 == 1) {
            gActor->timer = 10;
            set_actor_state(2);
        }
        break;
    case 12:
        set_actor_state(2);
        break;
    case 14:
        if (gActor->anim->id == 18) {
            gActor->health = 1;
            gActor->flags &= ~0x2000;
        }
        try_play_actor_anim_pair(14, 18, 10);
        set_state_if_anim_done(13);
        break;
    case 13:
        play_actor_anim(16, 75);
        set_state_if_anim_done_with_weapon_init(2);
        break;
    case 3:
        update_actor_lunge_attack_step();
        return;
    case 15:
        play_actor_anim(9, 0);
        gActor->timer = 40;
        turn_body_toward_actor_yaw(2);
        return;
    case 6:
        turn_body_toward_actor_yaw(10);
        return;
    case 10:
        try_record_actor_aim(2, dist);
        play_actor_anim(11, 100);
        set_state_if_anim_done(2);
        if (gActor->state != 2) {
            return;
        }
        force_play_actor_anim(9, 75);
        break;
    }
    if (gActor->unk92 != 1 || actor_sweep_ahead_and_maybe_attack(dist) != 1) {
        accumulate_actor_velocity_and_move();
    }
}
