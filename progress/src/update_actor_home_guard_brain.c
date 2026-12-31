typedef struct { f32 x, y, z; } Vec3_D6A0;
typedef struct {
    u8 pad0[0x14];
    s8 unk14;
    u8 pad15[0x17];
    u16 unk2C;
    u8 pad2E[0xD];
    u8 state;
    u8 pad3C[8];
    s32 flags;
    u8 pad48[0x14];
    s8 turn;
    u8 pad5D[0xF];
    f32 dist;
    Vec3_D6A0 target;
    u8 pad7C[8];
    f32 unk84;
    u8 pad88[0xA];
    u16 unk92;
    u8 pad94[2];
    u16 unk96;
    u8 pad98[4];
    s16 unk9C;
    s16 unk9E;
    s16 timer;
    u8 padA2[0xE];
    Vec3_D6A0 home;
    u8 padBC[4];
    f32 yaw;
    f32 unkC4;
    f32 unkC8;
    f32 unkCC;
    f32 unkD0;
} Brain_D6A0;
typedef struct { u8 pad0[0x1C]; f32 yaw; u8 pad20[4]; Vec3_D6A0 pos; } Actor_D6A0;

extern Brain_D6A0 *gActor;
extern Actor_D6A0 *gBody;
extern Actor_D6A0 gCamera;
extern u16 D_80052776;
extern f32 D_8007B250;
extern f32 D_8007B254;
extern s16 D_80036410[];

s32 play_sound(s16, Vec3_D6A0 *, s32);
s32 random_next(void);
void update_object_rotation_matrix(Actor_D6A0 *);
s32 refresh_actor_line_of_sight_if_due(void);
void set_actor_state(u8);
void turn_body_yaw(f32);
f32 absolute_yaw_difference(f32, f32);
s32 play_actor_anim(s32, s32);
s32 force_play_actor_anim(s32, s32);
s32 set_state_if_anim_done(s32);
f32 get_actor_range_or_sentinel(f32);
f32 get_actor_yaw_difference(void);
void play_random_actor_anim_until_done(s32, s16 *, s32);
void commit_actor_attack(s32);
s32 try_record_actor_aim_points(s32, f32);
void update_actor_attack_timers(s32);
void integrate_body_force(f32, f32, f32, f32);
void apply_weapon_model(u8);
f32 distance_within_radius(f32, f32, f32, f32, f32, f32, f32);
void apply_actor_damage(void);
s32 play_actor_state_animation(s32, s32, s32, s32);
void select_random_node_and_attack(void);
void refresh_actor_home_node(void);

#define WRAP(a) if (a < 0.0f) { a += 360.0f; } if (a > 360.0f) { a -= 360.0f; }

/**
 * Actor brain update for a home-guarding actor: applies damage, plays a periodic sound on a timer,
 * then (in active states) records aim points, turns the body toward the camera or its home node and
 * integrates body force. Its state switch idles, applies its weapon model, guards or attacks from the
 * home node, or picks a random node to attack.
 */
void update_actor_home_guard_brain(void)
{
    f32 dist;
    f32 turn;
    f32 a;

    apply_actor_damage();
    if (gActor->flags & 0x10000000) {
        return;
    }
    gActor->flags &= ~0x40;
    if (!(u8)refresh_actor_line_of_sight_if_due()) {
        return;
    }
    gActor->timer -= D_80052776;
    if (gActor->timer < 0) {
        gActor->timer = random_next() % 127 + 127;
        play_sound(0x34, &gBody->pos, 0);
    }
    gBody->yaw = gActor->yaw;
    update_object_rotation_matrix(gBody);
    dist = gActor->dist;
    if (gActor->state >= 2 && gActor->state != 21) {
        D_8007B250 = get_actor_range_or_sentinel(4000.0f);
        if ((u8)try_record_actor_aim_points(gActor->state, dist) == 1 && gActor->unk14 <= 0) {
            gActor->unk14 = 0x1E;
            set_actor_state(6);
        }
        if (gActor->unk92 == 1 || gActor->unk92 == 2) {
            a = get_actor_yaw_difference();
            WRAP(a)
            if (a > 170.0f && a < 190.0f) {
                gActor->turn *= 0.75f;
            }
            turn_body_yaw(gActor->turn);
        } else {
            gActor->unkD0 = 5.0f;
            if (gActor->turn != 0) {
                turn = fabs(gActor->turn);
                if (turn < absolute_yaw_difference(gBody->yaw, gActor->unk2C)) {
                    turn_body_yaw(gActor->turn);
                    if (gActor->unk96 == 1) {
                        gActor->unkD0 = 10.0f;
                    } else {
                        gActor->unkD0 = 0.0f;
                    }
                }
            }
        }
        integrate_body_force(gActor->unkC8, gActor->unkCC, gActor->unkD0, 0.9f);
        gActor->yaw = gBody->yaw;
    }
    switch (gActor->state) {
    case 0:
        play_actor_state_animation(6, 7, 6, 0x4B);
        return;
    case 1:
        gActor->flags |= 0x10000;
        gActor->flags &= ~0x08000000;
        set_state_if_anim_done(21);
        return;
    case 2:
        play_actor_anim(12, 0x4B);
        update_actor_attack_timers(21);
        break;
    case 21:
        apply_weapon_model(0x25);
        set_actor_state(20);
        break;
    case 20:
        gActor->unkC4 = 15.0f;
        refresh_actor_home_node();
        gActor->unk92 = 0;
        gActor->unkD0 = 5.0f;
        gActor->target.x = gActor->home.x;
        gActor->target.y = gActor->home.y;
        gActor->target.z = gActor->home.z;
        D_8007B254 = distance_within_radius(gActor->home.x, gActor->home.y, gActor->home.z, gBody->pos.x, gBody->pos.y, gBody->pos.z, 300.0f);
        if (D_8007B254 != -1.0f) {
            gActor->unkD0 = 0.0f;
            gActor->target.x = gCamera.pos.x;
            gActor->target.y = gCamera.pos.y;
            gActor->target.z = gCamera.pos.z;
            gActor->unk92 = 2;
        }
        if (gActor->unk92 != 0) {
            if (D_8007B250 != -1.0f) {
                gActor->unk92 = 1;
                gActor->unkD0 = 0.0f;
                gActor->target.x = gCamera.pos.x;
                gActor->target.y = gCamera.pos.y;
                gActor->target.z = gCamera.pos.z;
                gActor->unk9C = 4;
            }
            if (D_8007B254 == -1.0f || D_8007B250 == -1.0f) {
                gActor->unkD0 = 5.0f;
                gActor->unk92 = 0;
                gActor->target.x = gActor->home.x;
                gActor->target.y = gActor->home.y;
                gActor->target.z = gActor->home.z;
            }
        }
        if (gActor->unk92 != 0) {
            gActor->unk9E = 0;
            gActor->turn = 0;
            a = get_actor_yaw_difference();
            WRAP(a)
            if (a < 160.0f || a > 200.0f) {
                gActor->flags &= ~0x40;
                commit_actor_attack(gActor->state);
            }
        } else {
            gActor->turn = 0;
            gActor->unk9E = 1;
            gActor->flags &= ~0x40;
            commit_actor_attack(gActor->state);
        }
        gActor->flags &= ~0x10000;
        gActor->flags |= 0x08000000;
        set_actor_state(2);
        break;
    case 12:
        play_random_actor_anim_until_done(2, D_80036410, 2);
        select_random_node_and_attack();
        break;
    case 6:
        force_play_actor_anim(10, 0x64);
        set_actor_state(10);
        break;
    case 10:
        if ((u8)set_state_if_anim_done(2) == 1) {
            force_play_actor_anim(12, 0x4B);
        }
        break;
    }
    a = gActor->unk84;
    a += 180.0f;
    WRAP(a)
    gBody->yaw = a;
    update_object_rotation_matrix(gBody);
}
