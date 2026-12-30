s32 play_sound_at(void *, s32, s32);
s32 register_actor_spawn(void *, s32);
extern f32 gFrameDelta;

/* Rotation controller state machine states. */
enum {
    ROT_WAITING = 0,   /* waiting for a rotation command */
    ROT_STARTING = 1,  /* command accepted; start rotating next update */
    ROT_ROTATING = 2   /* angle advancing at the ramped-up speed */
};

typedef struct {
    u32 state;
    f32 speed;
    u8 dir;
    s32 sound;
} RotationCtl;

typedef struct {
    char pad0[0x1C];
    f32 angle;
    char pad20[4];
    char pos[0x48];
    RotationCtl *ctl;
    char pad70[0xA];
    s16 command;
} RotatingActor;

typedef struct {
    char pad0[8];
    RotatingActor *obj;
} ActorUpdateArg;

/* Per-frame update for a rotating actor (called through the actor table).
   In ROT_WAITING it consumes obj->command: 0/1 just set the direction, 2/3 set
   the direction and starting speed and arm the command. In ROT_STARTING an
   armed command zeroes the speed, plays the rotation sound and registers the
   spawned child (type dir+2). In ROT_ROTATING the speed ramps up to its cap
   and the angle advances (sign by dir), wrapped into [0, full turn). */
void update_rotating_actor(ActorUpdateArg *update_arg) {
    RotatingActor *obj = update_arg->obj;
    RotationCtl *ctl = obj->ctl;
    f32 wrap;
    f32 speed;

    switch (ctl->state) {
    case ROT_WAITING:
        switch (obj->command) {
        case 0:
        case 1:
            ctl->dir = obj->command == 1;
            obj->command = 0;
            break;
        case 2: {
            f32 start_speed = *(f32 *)0x203280;
            obj->command = 1;
            ctl->dir = 0;
            ctl->speed = start_speed;
            break;
        }
        case 3: {
            f32 start_speed = *(f32 *)0x203284;
            obj->command = 1;
            ctl->dir = 1;
            ctl->speed = start_speed;
            break;
        }
        }
        ctl->state = ROT_STARTING;
        ctl->sound = 0;
        break;
    case ROT_STARTING:
        if (obj->command == 1) {
            ctl->state = ROT_ROTATING;
            ctl->speed = 0.0f;
            ctl->sound = play_sound_at(obj->pos, 0x7F, 0x1CA);
            register_actor_spawn(obj, ctl->dir + 2);
        }
        break;
    case ROT_ROTATING:
        if (ctl->speed < *(f32 *)0x203288) {
            ctl->speed += gFrameDelta * *(f32 *)0x20328C;
        }
        if (ctl->dir) {
            speed = ctl->speed;
            speed *= gFrameDelta;
            obj->angle += speed;
        } else {
            speed = ctl->speed;
            speed *= gFrameDelta;
            obj->angle -= speed;
        }
        {
            f32 angle = obj->angle;
            wrap = *(f32 *)0x203290;
            if (wrap <= angle) {
                obj->angle = angle - wrap;
            }
        }
        speed = obj->angle;
        if (speed < 0.0f) {
            obj->angle = speed + wrap;
        }
        break;
    }
}
