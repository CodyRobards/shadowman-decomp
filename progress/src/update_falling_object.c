typedef struct { f32 x, y, z; } Vec3;
typedef struct { s32 state; s32 timer; s32 unused8; f32 speed; } FallingObjectState;
typedef struct {
    u8 pad0[0x18];
    f32 rotX;
    f32 rotY;
    u8 pad20[4];
    Vec3 pos;
    u8 pad30[0x6C - 0x30];
    FallingObjectState *fallState;
    u8 pad70[0x7A - 0x70];
    s16 id;
} FallingObject;
typedef struct { u8 pad0[8]; FallingObject *object; } FallingObjectNode;
typedef struct { s32 unused0; s32 ticks; } FrameTicks;
extern FrameTicks gFrameCounters;
s32 random_next(void);
f32 math_sin(f32);
f32 math_cos(f32);
s32 flag_is_set(s32);
void spawn_effect_particle_full(Vec3 *, Vec3 *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
void start_camera_shake(f32);
s32 play_sound(s32, Vec3 *, s32);

/**
 * Per-frame update for an object that drops from the sky and bursts on
 * landing. State 0 lifts the object 5000 units and waits; once flag 0x8D
 * is set (state 1) it is lowered back, its fall speed reset, and a
 * per-id start delay armed. In state 2 it waits out that delay in frame
 * ticks, then accelerates downward (0.2 per tick) while spinning; when
 * its height reaches 2700 it clamps there, spawns ten effects in a ring
 * of radius 32 around it, triggers start_camera_shake(25.0f), plays sound
 * 0xD4, and rests in state 3.
 */
void update_falling_object(FallingObjectNode *node) {
    s32 fallDelaysById[7] = { 0x107, 0x10C, 0x23E, 6, 0x110, 7, 0x14E };
    Vec3 impactOffset;
    FallingObject *object;
    FallingObjectState *fallState;
    s32 ticksLeft;
    s32 effectsLeft;
    f32 spawnAngle;

    object = node->object;
    fallState = object->fallState;
    switch (fallState->state) {
    case 0:
        object->pos.y += 5000.0f;
        fallState->state = 1;
        break;
    case 1:
        if (flag_is_set(0x8D)) {
            object->pos.y -= 5000.0f;
            fallState->state = 2;
            fallState->speed = 0.0f;
            fallState->timer = fallDelaysById[object->id];
        }
        break;
    case 2:
        if (fallState->timer > 0) {
            fallState->timer -= gFrameCounters.ticks;
        } else {
            for (ticksLeft = gFrameCounters.ticks; ticksLeft != 0; ticksLeft--) {
                fallState->speed += 0.2f;
                object->pos.y -= fallState->speed;
                object->rotX += 0.6f;
                object->rotY += 0.8f;
                if (object->pos.y < 2700.0f) {
                    impactOffset.y = 0.0f;
                    object->pos.y = 2700.0f;
                    for (effectsLeft = 10; effectsLeft != 0;) {
                        effectsLeft--;
                        spawnAngle = (random_next() % 360) * 0.017453294f;
                        impactOffset.x = math_sin(spawnAngle) * 32.0f;
                        impactOffset.z = math_cos(spawnAngle) * 32.0f;
                        spawn_effect_particle_full(&object->pos, &impactOffset, 0.9f, 48.0f, 60.0f, 0x1C, random_next() % 3, 0xC4, 0x9E, 0x80, 0);
                    }
                    fallState->state = 3;
                    start_camera_shake(25.0f);
                    play_sound(0xD4, &object->pos, 0);
                }
            }
        }
        break;
    }
}
