typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad00[0x38];
    u8 field38;
    u8 pad39[2];
    u8 mode;
    u8 pad3C[0x70 - 0x3C];
    Vec3 pos;
    u8 pad7C[0x84 - 0x7C];
    f32 angle;
    u8 pad88[8];
    u16 field90;
    u8 pad92[6];
    u16 field98;
    s16 field9A;
    s16 turnStep;
    u8 pad9E[2];
    s16 wanderTimer;
    u8 padA2[2];
    s16 forwardTimer;
    s16 reverseTimer;
    s16 reverseDelay;
    s16 turnInterval;
    s16 turnDuration;
    u8 padAE[0xC8 - 0xAE];
    Vec3 home;
    f32 soundTimer;
} ActorState;
typedef struct {
    u8 pad0[0x10];
    f32 speed;
    u8 pad14[8];
    f32 angle;
    u8 pad20[4];
    Vec3 pos;
} Obj;

s32 play_sound(s16, Vec3 *, s32);
s32 random_next(void);
void set_actor_state(u8);
f32 distance_within_radius(f32, f32, f32, f32, f32, f32, f32);
void turn_body_yaw(f32);
void apply_actor_damage(void);
u8 set_actor_state_if_target_in_range(f32, u8);
void play_actor_state_animation(s32, s32, s32, s32);
void commit_actor_attack(u8);
u8 trace_los_from_body_to_raised_camera(void);
void step_wandering_actor_forward(f32);
void teleport_actor_to_random_spot_short_timer(void);
void teleport_actor_home_short_timer(void);

extern ActorState *gActor;
extern Obj *gBody;
extern Obj gCamera;

/**
 * Wandering-actor AI update. It stops the body, ticks a sound countdown that barks when it expires,
 * counts down an attack timer and applies pending damage, then switches on the actor's mode: mode 0
 * keeps the current animation, mode 1 either repositions the actor or drops it into the patrol, mode
 * 0x14 respawns it at the camera with its heading reversed and arms the patrol timers, and mode 2
 * wanders it around its home point — turning for a few frames in a random direction, walking forward
 * and then backwards on independent random timers, and repositioning it once it is more than 200
 * units from home or the wander timer runs out.
 */
void update_wander_ai(void)
{
    f32 angle;

    gBody->speed = 0.0f;
    gActor->soundTimer -= 1.0f;
    if (gActor->soundTimer <= 0.0f) {
        if (gActor->field38 == 1) {
            gActor->soundTimer = random_next() % 63 + 63;
        }
        if (gActor->soundTimer > 227.0f || gActor->field38 == 1) {
            if (gActor->soundTimer > 227.0f) {
                play_sound(0xB1, &gBody->pos, 0);
            } else {
                play_sound(random_next() % 3 + 0x8E, &gBody->pos, 0);
            }
        }
    }
    if (gActor->field98 != 0) {
        gActor->field98--;
    }
    apply_actor_damage();
    switch (gActor->mode) {
    case 0:
        play_actor_state_animation(-1, -1, -1, 0);
        break;
    case 1:
        if (gActor->field38 == 1) {
            if (set_actor_state_if_target_in_range(1000.0f, 1) != 0 && trace_los_from_body_to_raised_camera() == 0) {
                set_actor_state(0x14);
            }
        } else {
            set_actor_state(2);
        }
        break;
    case 0x14:
        gActor->pos.x = gCamera.pos.x;
        gActor->pos.y = gCamera.pos.y;
        gActor->pos.z = gCamera.pos.z;
        angle = gActor->angle + 180.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        gBody->angle = angle;
        commit_actor_attack(gActor->mode);
        gActor->turnDuration = 0x32;
        gActor->turnInterval = 0xFA;
        gActor->wanderTimer = 0xC8;
        gActor->soundTimer = random_next() & 0xF;
        set_actor_state(2);
        break;
    case 2:
        if (gActor->turnDuration != 0) {
            gActor->turnDuration--;
            turn_body_yaw((s8)gActor->turnStep);
        }
        if (gActor->forwardTimer != 0) {
            gActor->forwardTimer--;
            gBody->speed = 9.75f;
        } else {
            gBody->speed = 0.0f;
            if (gActor->reverseTimer != 0) {
                gActor->reverseDelay--;
                if (gActor->reverseDelay < 0) {
                    gActor->reverseTimer--;
                    gBody->speed = -9.75f;
                }
            }
        }
        if (gActor->forwardTimer == 0 && gActor->reverseTimer == 0) {
            gActor->reverseTimer = gActor->forwardTimer = (random_next() & 0xF) + 0xF;
            gActor->reverseDelay = random_next() & 0x1E;
        }
        gActor->wanderTimer--;
        if (gActor->turnInterval != 0) {
            gActor->turnInterval--;
            if (gActor->turnInterval <= 0) {
                gActor->turnInterval = random_next() & 0x16;
                gActor->turnDuration = random_next() & 0x16;
                if (random_next() % 100 > 50) {
                    gActor->turnStep = (random_next() & 7) + 7;
                } else {
                    gActor->turnStep = -((random_next() & 7) + 7);
                }
            }
        }
        if (distance_within_radius(gActor->home.x, gActor->home.y, gActor->home.z, gBody->pos.x, gBody->pos.y, gBody->pos.z, 200.0f) != -1.0f || gActor->wanderTimer <= 0) {
            gActor->field38 = 0;
            if (gActor->field90 == 0) {
                teleport_actor_to_random_spot_short_timer();
            } else {
                teleport_actor_home_short_timer();
            }
        }
        if (gActor->field38 == 1) {
            step_wandering_actor_forward(25.0f);
        } else {
            step_wandering_actor_forward(17.0f);
        }
        gActor->field9A = 0;
        break;
    }
}
