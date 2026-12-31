typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad[0x2044]; f32 distance; } DistancePage;
typedef struct { u8 type; u8 p1[3]; s32 arg; u8 dur; u8 p9[3]; } Cmd;
typedef struct { u8 p0[8]; f32 f8; } Obj;
typedef struct Script {
    s32 f0; Cmd *cur; Cmd *base; Obj *obj;
    u8 flag; u8 state; u16 timer;
    s32 vals[10]; s32 cnt; f32 f40; s32 flags;
} Script;
typedef struct { u16 a; u16 b; } Info;
typedef struct Actor {
    u8 p0; u8 f1; u8 p2[0xE];
    f32 vx, vy, vz, f1C; u8 p20[4]; f32 f24;
    s16 f28; s16 p2A; s16 f2C; s16 p2E;
    f32 f30, f34, f38; s32 f3C; s16 f40; s16 p42; s32 f44; s16 f48;
    u8 p4A[0x13]; u8 f5D; u8 p5E[9]; u8 f67; Info *f68;
    u8 p6C[0x50]; u8 fBC[0x48];
    Script *scr; s32 f108; s32 tm[2]; s32 p114[2]; s32 f11C; s32 p120;
    s32 (*fn124)(struct Actor *); u8 p128[0x10]; u8 f138;
} Actor;
typedef struct { u8 p0[0xC]; f32 v0, v1, v2; u8 p18[0xC]; Vec3 pos; } Player;
typedef struct { u8 p0[0x3B]; u8 f3B; u8 p3C[4]; u8 f40; u8 p41[0x3F]; f32 f80; } Glob;
typedef struct { u8 p0[0x10]; s32 f10; u8 p14[0x10]; u8 f24; u8 p25[0x13]; f32 f38; u8 p3C[0x30]; } Tbl;

extern Tbl gWeaponInfo[];
extern s32 gFrameCounters[];
extern u16 D_80052776;
extern Player *gBody;
extern Player gCamera;
extern Glob *gActor;

s32 update_script_actor_anim_loop_flag(Actor *);
void play_script_actor_animation(Actor *, s32);
u8 steer_actor_toward_goal(Actor *);
u8 restart_script_actor_animation(Actor *, s32);
void turn_body_yaw_scaled(f32);
f32 trace_collision(Vec3 *, Vec3 *, f32);
s16 find_nearest_reachable_node(Vec3 *, s32, s32);
s16 find_nearest_clear_node(Vec3 *, s32, s32);
s32 pop_script_stack_value(Script *);
u8 turn_body_toward_target_point_until_in_range(Actor *, f32);
u8 is_actor_wait_condition_met(Actor *);
u8 turn_body_to_face_target(Actor *, Vec3 *, s32);
void run_script_body_yaw_command(Script *, Actor *, s32);
void dereference_pointer_field_104(Actor *);
void prepend_record_to_owner_list(Actor *, u8 *, s32);
void add_camera_shake(f32, Vec3 *, s32, s32);
f32 __builtin_fabsf(f32);

/**
 * Executes one tick of an actor's behaviour script: counts down its script timers and wait conditions,
 * then runs the current command and follow-on commands until one lasts (duration 0xFE) or does not
 * finish. Timer expiry or a satisfied wait condition advances the actor to its linked next script.
 * Returns 1 if a script ran, 0 if there is no script/current command/object.
 */
s32 run_actor_script_commands(Script *s, Actor *a) {
    Vec3 g1;
    Vec3 g2;
    Vec3 b1;
    Vec3 b2;
    Vec3 *pb;
    Player *pl;
    f32 k0;
    f32 k1;
    f32 k2;
    Cmd *next;
    s32 dbg;
    s32 t;
s32 __repair_phase_t;

    dbg = 0;
    next = NULL;
    if (s == NULL) {
        return 0;
    }
    if (s->cur == NULL) {
        return 0;
    }
    if (s->obj == NULL) {
        return 0;
    }
    __repair_phase_t = a->tm[0];
    if (__repair_phase_t != 99999999) {
        if (__repair_phase_t > 0) {
            a->tm[0] = __repair_phase_t - gFrameCounters[1];
        } else if ((s->flags & 1) && s->f0 != 0) {
            a->f67 = 1;
            dereference_pointer_field_104(a);
            s = a->scr;
            s->cur = s->base + a->f108;
        }
    }
    t = a->tm[1];
    if (t != 99999999) {
        if (t > 0) {
            a->tm[1] = t - gFrameCounters[1];
        } else if ((s->flags & 2) && s->f0 != 0) {
            a->f67 = 1;
            dereference_pointer_field_104(a);
        }
    }
    if (a->f5D != 0) {
        if ((s->flags & 8) && s->f0 != 0) {
            a->f67 = 1;
            dereference_pointer_field_104(a);
        }
        a->f5D = 0;
    }
    if (a->f1 == 0) {
        if ((s->flags & 0x20) && s->f0 != 0) {
            a->f67 = 1;
            dereference_pointer_field_104(a);
        }
    }
    if (a->f1 != 0) {
        if ((s->flags & 0x40) && s->f0 != 0) {
            a->f67 = 1;
            dereference_pointer_field_104(a);
        }
    }
    if (s->obj->f8 * s->obj->f8 < gActor->f80 && (s->flags & 0x10) && s->f0 != 0) {
        a->f67 = 1;
        dereference_pointer_field_104(a);
    }
    if (a->f138 >= 10 && (s->flags & 0x80) && s->f0 != 0) {
        a->f67 = 1;
        dereference_pointer_field_104(a);
    }
    a->f67 = 0;
    if (s->cur->dur < 0xFE) {
        s->timer += D_80052776;
    }
    update_script_actor_anim_loop_flag(a);

    k0 = *(f32 *)0x102048;
    k1 = *(f32 *)0x10204C;
    k2 = *(f32 *)0x102050;

    for (;;) {
        Cmd *c;
        switch (s->cur->type) {
        case 2:
            play_script_actor_animation(a, a->f68->b);
            a->f2C = -2;
            if (steer_actor_toward_goal(a)) s->flag = 1;
            break;
        case 4:
            switch (s->state) {
            case 0: {
                f32 r1;
                f32 r2;
                b2 = gBody->pos;
                b1 = b2;
                b1.x += -a->vx * k0;
                b1.y += -a->vy * k0 + k1;
                b1.z += -a->vz * k0;
                b2.x += a->vx * k0;
                b2.y += a->vy * k0 + k1;
                b2.z += a->vz * k0;
                r1 = trace_collision(&gCamera.pos, &b1, k2);
                r2 = trace_collision(&gCamera.pos, &b2, k2);
                if (r2 == 0.0f) r2 = ((volatile DistancePage *)0x100000)->distance;
                if (r1 == 0.0f) r1 = ((volatile DistancePage *)0x100000)->distance;
                if (r2 < r1) {
                    a->f24 = (f32)(-s->cur->arg);
                } else {
                    a->f24 = (f32)s->cur->arg;
                }
                s->state++;
                break;
            }
            case 1:
                turn_body_yaw_scaled(a->f24);
                break;
            }
            play_script_actor_animation(a, a->f68->b);
            break;
        case 5:
            if (restart_script_actor_animation(a, s->cur->arg)) s->flag = 1;
            break;
        case 6:
            dbg = a->fn124(a);
            s->flag = 1;
            break;
        case 1:
        case 3:
            s->flag = 1;
            break;
        case 7:
            switch (s->state) {
            case 0:
                a->f11C = s->cur->arg;
                s->state++;
                break;
            case 1:
                if (--a->f11C == 0) s->flag = 1;
                break;
            }
            break;
        case 8:
            switch (s->state) {
            case 0:
                a->f28 = -3;
                a->f2C = find_nearest_reachable_node(&gBody->pos, a->f44, a->f48);
                if (a->f2C == -1) s->flag = 1;
                s->state++;
                break;
            case 1:
                play_script_actor_animation(a, a->f68->b);
                if (steer_actor_toward_goal(a)) s->flag = 1;
                break;
            }
            break;
        case 9: {
            f32 f = a->f1C * *(f32 *)0x1020C4;
            f32 n;
            if (f > *(f32 *)0x1020C8) f = *(f32 *)0x1020C8;
            else if (f < *(f32 *)0x1020CC) f = *(f32 *)0x1020CC;
            turn_body_yaw_scaled(f);
            n = (f32)(s->cur->arg * s->cur->arg);
            {
                f32 dx = gCamera.pos.x - gBody->pos.x;
                f32 dz = gCamera.pos.z - gBody->pos.z;
                dx *= dx;
                dz *= dz;
                dz = __builtin_fabsf(dx + dz);
                if (dz < n) {
                    add_camera_shake((f32)(gWeaponInfo[gActor->f40].f24 * 100), &gBody->pos, 7, -1);
                    s->flag = 1;
                }
            }
            g1 = gBody->pos;
            g1.y += gWeaponInfo[gActor->f40].f38;
            g2.x = g1.x + gBody->v0 * k2;
            g2.y = g1.y + gBody->v1 * k2;
            g2.z = g1.z + gBody->v2 * k2;
            if (trace_collision(&g1, &g2, 30.0f) != 0.0f) s->flag = 1;
            break;
        }
        case 10:
            pop_script_stack_value(s);
            break;
        case 11: {
            s32 *p = (s32 *)s->cur->arg;
            *p = pop_script_stack_value(s);
            s->flag = 1;
            break;
        }
        case 12:
            switch (s->state) {
            case 0:
                a->f38 = (f32)pop_script_stack_value(s);
                a->f34 = (f32)pop_script_stack_value(s);
                a->f30 = (f32)pop_script_stack_value(s);
                s->state++;
                break;
            case 1:
                play_script_actor_animation(a, a->f68->a);
                if (turn_body_toward_target_point_until_in_range(a, (f32)s->cur->arg)) s->flag = 1;
                break;
            }
            break;
        case 13:
            a->f108 = s->cur->arg;
            s->flag = 1;
            break;
        case 14:
            t = pop_script_stack_value(s);
            a->tm[t] = s->cur->arg;
            s->flag = 1;
            break;
        case 15: {
            s32 arg = s->cur->arg;
            s->flag = 1;
            s->flags = arg;
            break;
        }
        case 16:
            switch (s->state) {
            case 0:
                a->f28 = -3;
                a->f2C = find_nearest_clear_node(&gBody->pos, a->f3C, a->f40);
                if (a->f2C == -1) s->flag = 1;
                s->state++;
                break;
            case 1:
                if (a->f2C == -1) s->flag = 1;
                play_script_actor_animation(a, a->f68->b);
                if (steer_actor_toward_goal(a)) s->flag = 1;
                break;
            }
            break;
        case 17:
            s->f40 = (f32)s->cur->arg;
            s->flag = 1;
            break;
        case 18:
            if (is_actor_wait_condition_met(a)) s->flag = 1;
            break;
        case 20:
            play_script_actor_animation(a, s->cur->arg);
            s->flag = 1;
            break;
        case 19:
            dereference_pointer_field_104(a);
            break;
        case 21:
            if (a->f1) s->flag = 1;
            break;
        case 22:
            s->cnt++;
            if (s->cnt < 10) s->vals[s->cnt] = s->cur->arg;
            s->flag = 1;
            break;
        case 23:
            run_script_body_yaw_command(s, a, s->cur->arg);
            break;
        case 24:
            switch (s->state) {
            case 0:
                a->f28 = -3;
                s->state++;
                break;
            case 1:
                play_script_actor_animation(a, a->f68->b);
                a->f2C = -2;
                if (steer_actor_toward_goal(a)) s->flag = 1;
                break;
            }
            break;
        case 25:
            play_script_actor_animation(a, a->f68->b);
            if (turn_body_to_face_target(a, &gCamera.pos, gWeaponInfo[gActor->f40].f10)) s->flag = 1;
            break;
        case 26: {
            s32 arg = s->cur->arg;
            s->flag = 1;
            next = s->base + arg;
            break;
        }
        case 27:
            gActor->f3B = 1;
            s->cur->dur = 1;
            break;
        default:
            break;
        }
        do { do { do { if (s->cur->type != 0x11 && s->f40 != 0.0f) {
            f32 dx = gCamera.pos.x - gBody->pos.x;
            f32 dz = gCamera.pos.z - gBody->pos.z;
            if (__builtin_fabsf(dx * dx + dz * dz) < s->f40 * s->f40) {
                s->flag = 1;
                s->f40 = 0.0f;
            }
        } } while (0); } while (0); } while (0);
        c = *(Cmd *volatile *)&s->cur;
        if (s->timer >= c->dur * 10 || s->flag == 1 || c->dur == 0xFE) {
            s->flag = 0;
            s->timer = 0;
            s->state = 0;
            s->cur = s->cur + 1;
        }
        if (*(volatile u8 *)&c->dur != 0xFE) break;
    }
    if (next != NULL) s->cur = next;
    if (dbg != 0) prepend_record_to_owner_list(a, a->fBC, dbg);
    return 1;
}



