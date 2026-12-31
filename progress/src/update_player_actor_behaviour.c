typedef struct Obj {
    u8 pad0[0x20];
    s16 f20;
    u8 pad22[0xA];
    s16 f2C;
    u8 pad2E[0xD];
    u8 f3B;
    u8 f3C;
    u8 pad3D[3];
    u8 f40;
    u8 pad41[3];
    u32 f44;
    u32 f48;
    u8 pad4C[3];
    s8 f4F;
    u8 pad50[4];
    s8 f54;
    u8 pad55[5];
    s16 f5A;
    u8 pad5C[0x10];
    f32 f6C;
    f32 f70;
    f32 f74;
    f32 f78;
    u8 pad7C[4];
    f32 f80;
    f32 f84;
    u8 pad88[0xA];
    u16 f92;
    u16 f94;
    u8 pad96[0x2E];
    f32 fC4;
    f32 fC8;
    f32 fCC;
    u8 padD0[0x3C];
    s16 *f10C;
} Obj;
typedef struct Pl {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[8];
    f32 f28;
} Pl;
typedef struct S108 { u8 pad[0x10]; s32 f10; u8 pad14[0x58]; } S108;
typedef struct S52 { u8 pad[8]; s16 f8; u8 pad0A[0x2A]; } S52;

extern Obj *gActor;
extern Pl *gBody;
extern s32 D_800458F0;
extern s8 D_8007AFBC;
extern f32 gAimYawOffsetEntry8, gAimYawOffsetEntry9, gAimYawOffsetEntry7;
extern s32 gFrameCounters[];
extern s32 gActorSlots[];
extern s32 D_8004EC88[];
extern s32 gInputHeld;
extern S108 gWeaponInfo[];
extern S52 gLevels[];
extern s32 gLevelId;
extern f32 gCameraPosY;
extern s32 gCameraPos;
extern char D_80036650[];
extern char D_80036640[];
extern struct { u8 pad[0x24]; f32 f24, f28, f2C; } gCamera;

s32 get_state_value(s32);
s32 flag_is_set(s32);
u8 refresh_actor_line_of_sight_if_due(void);
void set_actor_state(u8);
void apply_actor_damage(void);
void get_actor_yaw_difference(void);
void update_actor_airborne_flag(void);
void accumulate_actor_velocity_and_move(void);
s32 find_area_entry_at_body_by_kind(s32);
void update_weapon_model_blink(s32, s32);
void trace_and_record_floor_height(void);
void refresh_body_variant(void *);
void start_level_entry(s32);
void play_actor_state_animation(s32, s32, s32, s32);
void release_aim_entries_7_8_9(void);
void update_aim_entries_7_through_9_toward_camera(void);
void find_best_visible_node(void);
void player_actor_attack_noop(s32);
u8 actor_try_start_attack(s32, s32);
u8 try_commit_actor_attack(s32);
void play_actor_anim(s32, s32);
void advance_actor_to_target_node(s32);
void commit_actor_attack(s32);
void decide_actor_attack_or_idle_anim(void *, s32);
u8 attempt_actor_attack(s32);
u8 set_state_if_anim_done(s32);
void update_actor_attack_or_move_to_goal_node(s32);
void actor_attack_nearest_visible_node(s32);
void play_random_actor_anim_until_done(s32, void *, s32);
void play_actor_anim_if_not_playing(s32, s32, s32, s32);
void turn_body_toward_actor_yaw(s32);
void update_actor_lunge_attack_step(void);
void try_play_actor_anim_pair(s32, s32, s32);
s32 random_next(void);
void queue_sound(s32, s32, s32);
void set_state_if_anim_done_with_weapon_init(s32);
void force_play_actor_anim(s32, s32);
u8 begin_attack_if_in_range(s32, f32);
void update_object_rotation_matrix(void *);
void update_aim_entry(s32, s32, void *, void *, void *, void *, f32);

/**
 * Per-frame update for the player actor. It handles the floor-height/body-variant early case,
 * refreshes line of sight and damage, resets the aim yaw offsets, then runs the state machine on the
 * actor state byte: idle, walking toward the target node, attack attempts/commits, lunging, turning,
 * and the aiming states that update aim entries 7-9 toward the camera (including the manual yaw
 * adjustment). Most paths end by accumulating velocity and moving the actor.
 */
void update_player_actor_behaviour(void) {
    Obj *p8007AFF8;
    u8 x;
    s32 s;
    f32 sv;
    u32 r;
    f32 f;
    u32 t;

    D_8007AFBC = 0;
    if (D_800458F0 == 1) {
        trace_and_record_floor_height();
        refresh_body_variant(gBody);
        return;
    }
    if (!(gActor->f44 & 0x10000000) && flag_is_set(0x8B) == 0) {
        Obj *p8007AFF8_a1;
        start_level_entry(9);
        do {
            p8007AFF8_a1 = gActor;
            p8007AFF8_a1->f44 &= ~0x10;
        } while (0);
        return;
    }
    update_actor_airborne_flag();
    if (!refresh_actor_line_of_sight_if_due()) return;
    apply_actor_damage();
    get_actor_yaw_difference();
    f = -90.0f;
    gAimYawOffsetEntry8 = f;
    gAimYawOffsetEntry9 = f;
    gAimYawOffsetEntry7 = f;
    {
        Obj *p = gActor;
        f32 cc = p->fCC;
        sv = p->f6C;
        p->f48 |= 0x4000;
        if (cc <= 0.0f) {
            switch (p->f3B) {
            case 0:
            case 13:
            case 14:
                break;
            default: {
                s = find_area_entry_at_body_by_kind(1);
                if ((s & 0xFFFF) != 0xFFFF) {
                    Obj *q = gActor;
                    q->f94 = 1;
                    q->f92 = s;
                    q->f20 = s;
                    q->fCC = 300.0f;
                    set_actor_state(0xB);
                }
            }
            }
        } else {
            p->fCC = cc - (f32)gFrameCounters[1];
        }
    }
    x = 0;
    if (get_state_value(5)) {
        if (gActorSlots[1] == 10) x = gActorSlots[3] != 0;
        if (gActorSlots[5] == 10) {
            if (gActorSlots[7] != 0) x = 1;
        }
    }
    update_weapon_model_blink(0x30, 0x3D);
    switch (gActor->f3B) {
    case 0:
        play_actor_state_animation(10, 10, 10, 0x4B);
        D_8007AFBC = 1;
        return;
    case 1:
        set_actor_state(0xB);
        gActor->f4F = 5;
        return;
    case 2:
        release_aim_entries_7_8_9();
        p8007AFF8 = gActor;
        p8007AFF8->f44 &= 0xFFFF7FFF;
        if (!(u8)x) {
            if (actor_try_start_attack(7, gWeaponInfo[gActor->f40].f10) == 1) break;
        }
        if (gActor->f3C != 2 && !(u8)x && gActor->f4F == 0) {
            s = (u16)gActor->f20;
            gActor->f20 = -1;
            if (try_commit_actor_attack(6) == 1) {
                if (gActor->f3C != 3) break;
                player_actor_attack_noop(-1);
                break;
            }
            gActor->f20 = s;
        }
        play_actor_anim(0x18, 0x7D);
        advance_actor_to_target_node(4);
        {
            Obj *p = gActor;
            if (p->f94 == 0) break;
            if (p->f20 != -1) break;
            p->f70 = gCamera.f24;
            p->f74 = gCamera.f28;
            p->f78 = gCamera.f2C;
            p->f44 |= 0x40;
            commit_actor_attack(0x18);
        }
        break;
    case 7:
        release_aim_entries_7_8_9();
        decide_actor_attack_or_idle_anim(D_80036650, 4);
        break;
    case 9:
        if (attempt_actor_attack(4) == 1) {
            set_actor_state(2);
            return;
        }
        set_state_if_anim_done(7);
        break;
    case 4:
        update_actor_attack_or_move_to_goal_node(5);
        if (gActor->f3B == 5) {
            if (gActor->f3C == 4) {
                if (x == 1) goto L27C;
            }
        }
        break;
    case 11:
        release_aim_entries_7_8_9();
        actor_attack_nearest_visible_node(5);
        return;
    case 12:
        play_random_actor_anim_until_done(2, D_80036640, 4);
        break;
    case 5:
        play_actor_anim_if_not_playing(0x18, 0x18, 0x18, 0x4B);
        turn_body_toward_actor_yaw(2);
        if (gActor->f3C == 3) return;
        break;
    case 16:
        set_actor_state(2);
        break;
    case 3:
        update_actor_lunge_attack_step();
        return;
    case 15:
        play_actor_anim(0x1F, 0x64);
        turn_body_toward_actor_yaw(2);
        return;
    case 14:
        if (gActor->f10C[2] == 0x19) {
            gActor->f5A = 1;
            gActor->f44 &= ~0x2000;
        }
        try_play_actor_anim_pair(0x11, 0x19, 0xA);
        if (set_state_if_anim_done(0xD) == 1) {
            if (gLevels[gLevelId].f8 == 0) {
                queue_sound((random_next() & 0x10) ? 0x32 : 0x33, 0x3F, 0x7FFF);
            }
        }
        break;
    case 13:
        play_actor_anim(0x14, 0x4B);
        set_state_if_anim_done_with_weapon_init(2);
        break;
    case 6:
        release_aim_entries_7_8_9();
        play_actor_anim_if_not_playing(0x18, 0x18, 0x18, 0x4B);
        turn_body_toward_actor_yaw(0xA);
        if (gActor->f3B != 0xA) return;
        {
            s32 v = random_next();
            s32 a;
            if (v % 100 < 50 || !(__builtin_fabs(gBody->f28 - gCameraPosY) < 200.0)) a = 0xD;
            else a = 8;
            force_play_actor_anim(a, 0x64);
        }
        return;
    case 10:
        update_aim_entries_7_through_9_toward_camera();
        if (x == 1) {
L27C:
            set_actor_state(0x16);
            break;
        }
        if ((D_8004EC88[0] == (s32)gBody || D_8004EC88[1] == (s32)gBody)
            && gActor->f80 < 422500.0f
            && (gInputHeld & 0x1800020)) {
            Obj *p = gActor;
            p->fC8 = p->fC8 + (f32)gFrameCounters[1];
            if (60.0f < p->fC8) {
                f32 g = p->f84;
                g += 180.0f;
                if (g < 0.0f) g += 360.0f;
                if (360.0f < g) g -= 360.0f;
                gBody->f1C = g;
                gActor->f2C = (u32)g;
                update_object_rotation_matrix(gBody);
            }
        } else {
            gActor->fC8 = 0;
        }
        if (gActor->fC8 < 60.0f) {
            attempt_actor_attack(0x16);
            if (actor_try_start_attack(7, gWeaponInfo[gActor->f40].f10) == 1) break;
        }
        update_aim_entry(7, 1, gActor->f10C, &gCameraPos, (char *)gBody + 0x18, (char *)gBody + 0x24, gAimYawOffsetEntry7);
        update_aim_entry(8, 1, gActor->f10C, &gCameraPos, (char *)gBody + 0x18, (char *)gBody + 0x24, gAimYawOffsetEntry8);
        update_aim_entry(9, 1, gActor->f10C, &gCameraPos, (char *)gBody + 0x18, (char *)gBody + 0x24, gAimYawOffsetEntry9);
        gActor->f54 = 0xA;
        set_state_if_anim_done(6);
        return;
    case 22:
        release_aim_entries_7_8_9();
        find_best_visible_node();
        {
            Obj *p = gActor;
            u16 a = p->f92;
            p->f94 = 1;
            p->f20 = a;
            set_actor_state(0xB);
        }
        break;
    case 24:
        play_actor_anim_if_not_playing(0x18, 0x18, 0x18, 0x4B);
        turn_body_toward_actor_yaw(0x17);
        if (gActor->f3B != 0x17) return;
        force_play_actor_anim(0x20, 0x64);
        gActor->fC4 = (f32)((random_next() & 0x1FF) + 0x1FF);
        return;
    case 23:
        update_aim_entries_7_through_9_toward_camera();
        gActor->f94 = 0;
        if (begin_attack_if_in_range(6, sv) == 1) player_actor_attack_noop(-1);
        {
            Obj *p = gActor;
            p->fC4 = p->fC4 - (f32)gFrameCounters[1];
            if (p->fC4 < 0.0f) {
                p->f20 = -1;
                set_actor_state(0xB);
                break;
            }
            if (set_state_if_anim_done(p->f3B) == 1) {
                player_actor_attack_noop(-1);
                r = random_next() % 100;
                if (r < 0x64) force_play_actor_anim(0xF, 0x64);
                if (r < 0x46) force_play_actor_anim(0x20, 0x64);
                if (r < 0x32) force_play_actor_anim(9, 0x64);
                if (r < 0x19) force_play_actor_anim(7, 0x64);
            }
        }
        break;
    }
    accumulate_actor_velocity_and_move();
}
