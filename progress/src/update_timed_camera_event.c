typedef struct {
    f32 x, y, z;
} EventVec;

typedef struct {
    s32 unk00, span;
} EventTiming;

typedef struct {
    s32 channel;
    u8 pad04[8];
    s32 mode;
    EventTiming *timing;
} EventControl;

typedef struct {
    u8 pad00[0xC];
    s16 x, y, z;
} EventCoord;

typedef struct {
    u8 pad00[0x1C];
    u16 flags;
    u8 pad1E[6];
    EventVec origin;
    u8 pad30[4];
    f32 matrix[3][3];
    EventVec translation;
    EventCoord *coord;
    EventControl *control;
    u8 pad6C[0xE];
    s16 phase;
} EventActor;

typedef struct {
    u8 pad00[8];
    u32 state;
    EventActor *actor;
    s32 *flags;
    u8 pad14[4];
    s32 scale;
    u8 pad1C[0x1C];
    s32 ticks, nextTick, limit;
} EventState;

typedef struct {
    u8 pad00[0x16];
    s16 state;
} EventFlag;

extern s32 gCameraModeIndex;
extern EventActor gCameraMotion, gCamera;
extern EventFlag *D_80075510;
extern s16 gScreenWidth, gScreenHeight;
extern s32 gTimedCameraOverrideState, D_8002D48C, D_8002D554[];
extern char D_80036AF8[];
extern s32 gFrameTicks;
extern u32 D_8006A9C0;
extern s32 D_8006A9C4, D_8006A9C8, D_8006A9CC, D_8006A9D0;

void queue_sound(s16, s32, s32);
s32 play_sound(s16, EventVec *, s32);
void stop_sound_voice(s32);
u32 random_next(void);
void queue_sprite();
f32 random_offset(f32);
f32 random_scaled(f32);
void transform_vector(f32, f32, f32, EventVec *, f32 (*)[3]);
void start_motion(EventActor *, EventActor *, s32, s32, s32, s32);
s32 tick_countdown_timer(EventState *);
void vec3_normalize(EventVec *);
s32 get_state_value(s32);
void call_effect_channel_handler(s32, s32);
void set_flag(s32);
s32 flag_is_set(s32);
void register_actor_spawn(EventActor *, s32);
void update_timed_camera_sparkle_effect(EventState *);
void *spawn_debris_particle(s32, s32, EventVec *, EventVec *, EventVec *, EventVec *, f32, f32);
void clear_slot_actors(s32);

/**
 * Timed in-game event driven by a camera override. State 1 starts the camera motion, two sounds and
 * the linked visual effect; state 2 cycles effect channels on a timer, and depending on the state
 * values either bursts debris toward the camera or plays the alternate camera motion, then fades the
 * screen out before ending. Returns 0 when finished or aborted, 1 while the event is still running.
 */
s32 update_timed_camera_event(EventState *event)
{
    EventActor *actor = event->actor;
    s32 *flags = event->flags;
    EventControl *control = actor->control;
    EventTiming *timing = control->timing;
    switch (event->state) {
    case 1:
        if (gCameraModeIndex == 0) {
            return 0;
        }
        if (gCameraMotion.flags & 4) {
            gTimedCameraOverrideState = 0;
            event->state = 0;
            D_80075510->state = 2;
            return 0;
        }
        if (actor->phase != 0) {
            event->state = 4;
            gTimedCameraOverrideState = 0;
            D_80075510->state = 2;
            break;
        }
        if (tick_countdown_timer(event)) {
            D_8006A9C8 = play_sound(0xD6, &actor->origin, 1);
            D_8006A9D0 = 0;
            update_timed_camera_sparkle_effect(event);
            gTimedCameraOverrideState = 1;
            call_effect_channel_handler(4, -10100);
            clear_slot_actors(1);
            start_motion(&gCamera, &gCameraMotion, 0x76, 10, 70, 2);
            timing->span = 3;
            event->ticks = 120;
            D_8006A9C0 = 0;
            event->nextTick = 120 - timing->span;
            event->state = 2;
            event->limit = event->scale * 100;
            D_8002D48C = event->limit;
            D_8006A9CC = play_sound(0xD5, &gCamera.origin, 1);
            D_8006A9C4 = 255;
            D_80075510->state = 1;
        }
        break;
    case 2:
        {
        s32 elapsed = D_8006A9D0;
        s32 delta = gFrameTicks;
        s32 threshold = 75;
        elapsed += delta;
        D_8006A9D0 = elapsed;
        if (threshold < elapsed) {
        if (D_8006A9C4 == 255) {
            update_timed_camera_sparkle_effect(event);
            event->ticks -= gFrameTicks;
            if (event->ticks < event->nextTick) {
                s32 nextTick = event->nextTick - timing->span;
                u32 channel = D_8006A9C0 + 1;
                event->nextTick = nextTick;
                D_8006A9C0 = channel;
                if (channel >= 6U) {
                    D_8006A9C0 = 0;
                }
                control->channel = D_8002D554[D_8006A9C0];
            }
            if (control->channel == 0) {
                s32 value;
                if (get_state_value(4) < event->limit) {
                    value = get_state_value(4);
                    if (value < get_state_value(3)) {
                        goto slow;
                    }
                }
                if (get_state_value(3) >= event->limit) {
                    EventVec position;
                    EventVec direction;
                    EventVec particle;
                    EventCoord *coord;
                    f32 spread;
                    s32 i;

                    D_8006A9C4 -= gFrameTicks + 1;
                    if (flag_is_set(8) == 0) {
                        set_flag(8);
                    }
                    register_actor_spawn(actor, 0);
                    flags[0] &= ~0x20;
                    flags[0] &= ~0x80;
                    queue_sound(0x70, 0x3F, 0x7FFF);
                    start_motion(&gCamera, &gCameraMotion, 0x78, 10, 30, 2);
                    actor->phase = 1;
                    timing->span = 2;
                    control->mode = 2;
                    stop_sound_voice(D_8006A9C8);
                    stop_sound_voice(D_8006A9CC);
                    play_sound(0xD4, &actor->origin, 0);
                    coord = actor->coord;
                    transform_vector(coord->x, coord->y, coord->z, &position, actor->matrix);
                    position.x += actor->translation.x;
                    position.y += actor->translation.y;
                    position.z += actor->translation.z;
                    direction.x = gCamera.origin.x - position.x;
                    direction.y = (gCamera.origin.y + *(f32 *)0x2028C4) - position.y;
                    direction.z = gCamera.origin.z - position.z;
                    spread = *(f32 *)0x2028C8;
                    vec3_normalize(&direction);
                    for (i = 25; i >= 0; i--) {
                        s32 variant;
                        f32 speed;
                        s32 size;
                        particle = direction;
                        particle.x += random_offset(spread);
                        particle.y += random_offset(*(f32 *)0x2028CC);
                        particle.z += random_offset(spread);
                        variant = (s32)random_next();
                        variant %= 3;
                        speed = random_scaled(*(f32 *)0x2028D0) + *(f32 *)0x2028D4;
                        size = (s32)random_next() % 50 + 100;
                        spawn_debris_particle(6, variant, &position, &particle, &direction, &particle, speed, size);
                    }
                    goto penalty;
                } else {
                    start_motion(&gCamera, &gCameraMotion, 0x77, 10, 30, 2);
                    play_sound(0xCE, &gCamera.origin, 0);
                    control->mode = 0;
                    event->state = 0;
                    gTimedCameraOverrideState = 0;
                    D_80075510->state = 2;
                    flags[1] = 0;
                    stop_sound_voice(D_8006A9C8);
                    stop_sound_voice(D_8006A9CC);
                penalty:
                    call_effect_channel_handler(4, -10000);
                    break;
                }
            }
        slow:
            call_effect_channel_handler(4, 50);
        } else {
            if (D_8006A9C4 != 0) {
                queue_sprite(0, 0, gScreenWidth, gScreenHeight, 2, 2, D_80036AF8, NULL,
                              0, 3, ((u8 *)&D_8006A9C4)[3], ((u8 *)&D_8006A9C4)[3],
                              ((u8 *)&D_8006A9C4)[3], ((u8 *)&D_8006A9C4)[3]);
            }
            D_8006A9C4 -= (gFrameTicks + 1) * 2;
            if (D_8006A9C4 <= 0) {
                event->state = 999;
                update_timed_camera_sparkle_effect(event);
                event->state = 4;
                gTimedCameraOverrideState = 0;
                D_80075510->state = 2;
                break;
            }
        }
        }
        }
        break;
    case 0:
    case 3:
    case 4:
    default:
        break;
    }
    return 1;
}




