void play_sound(s32, void *, s32);
void spawn_effect_at(void *, void *, void *, s32, s32, s32);
extern s32 D_21788C;
extern s32 gFrameTicks;
typedef struct { f32 x, y, z; } EffectVec3;
typedef struct { s32 unused0; s32 timer; f32 initialValue; f32 cycleTarget; s32 state; s32 intervalTicks; s32 fired; } EffectCycle;
typedef struct {
    u8 pad0[0x1C];
    f32 cycleValue;
    u8 pad20[4];
    EffectVec3 pos;
    u8 pad30[4];
    f32 mtx[3][3];
    u8 pad58[0x14];
    EffectCycle *cycle;
    u8 pad70[0xA];
    s16 intervalParam;
} EffectCycleObject;
typedef struct { u8 pad0[8]; EffectCycleObject *obj; } EffectCycleNode;

/* Float constants in the overlay's data (ROM 0x202E78..0x202E84). */
#define EFFECT_CYCLE_RISE_STEP (*(f32 *)0x202E78)
#define EFFECT_SPAWN_Y_OFFSET (*(f32 *)0x202E7C)
#define EFFECT_SPAWN_SIDE_OFFSET (*(f32 *)0x202E80)
#define EFFECT_CYCLE_SINK_STEP (*(f32 *)0x202E84)

/**
 * Per-frame update for an object with a repeating effect cycle. State 0
 * captures the object's cycleValue as the start and target and arms the
 * interval (default 0x32 ticks). State 2 raises cycleValue by the frame
 * delta until it reaches the target plus a rise step, then moves to
 * state 1. In state 1 the timer counts frame ticks; at the midpoint it
 * spawns a pair of effects offset to either side along the object's
 * matrix Z axis, and when the interval expires it plays sound 0x1B2 at
 * the object, resets to state 2, and sinks the start/target/value by one
 * sink step if both start and target are still above that step.
 */
void update_object_effect_cycle(EffectCycleNode *node) {
    EffectCycleObject *obj = node->obj;
    EffectCycle *cycle = obj->cycle;
    EffectVec3 spawnPos;
    EffectVec3 sideDir;
    EffectVec3 zSideVec;
    EffectVec3 basePos;
    f32 initialValue;

    switch (cycle->state) {
    case 0:
        initialValue = obj->cycleValue;
        cycle->timer = 0;
        cycle->state = 2;
        cycle->initialValue = initialValue;
        cycle->cycleTarget = initialValue;
        cycle->intervalTicks = obj->intervalParam;
        if (cycle->intervalTicks == 0) {
            cycle->intervalTicks = 0x32;
        }
        break;
    case 2:
        obj->cycleValue += gFrameDelta;
        if (cycle->cycleTarget + EFFECT_CYCLE_RISE_STEP <= obj->cycleValue) {
            cycle->state = 1;
            obj->cycleValue = cycle->cycleTarget + EFFECT_CYCLE_RISE_STEP;
            cycle->cycleTarget = obj->cycleValue;
        }
        break;
    case 1:
        cycle->timer += gFrameTicks;
        if (cycle->fired == 0 && cycle->intervalTicks / 2 < cycle->timer) {
            f32 (*matrix)[3] = obj->mtx;
            cycle->fired = 1;
            spawnPos.x = obj->pos.x;
            spawnPos.y = obj->pos.y + EFFECT_SPAWN_Y_OFFSET;
            spawnPos.z = obj->pos.z;
            zSideVec.x = 0.0f;
            zSideVec.y = 0.0f;
            zSideVec.z = EFFECT_SPAWN_SIDE_OFFSET;
            sideDir.x = matrix[0][2] * zSideVec.z;
            sideDir.y = matrix[1][2] * zSideVec.z;
            sideDir.z = matrix[2][2] * zSideVec.z;
            basePos = spawnPos;
            spawnPos.x += sideDir.x;
            spawnPos.y += sideDir.y;
            spawnPos.z += sideDir.z;
            spawn_effect_at(&spawnPos, &sideDir, &D_21788C, 0, 2, 0);
            sideDir.x = -sideDir.x;
            sideDir.z = -sideDir.z;
            spawnPos = basePos;
            spawnPos.x += sideDir.x;
            spawnPos.y += sideDir.y;
            spawnPos.z += sideDir.z;
            spawn_effect_at(&spawnPos, &sideDir, &D_21788C, 0, 2, 0);
        }
        if (cycle->timer > cycle->intervalTicks) {
            cycle->fired = 0;
            cycle->state = 2;
            cycle->timer = 0;
            play_sound(0x1B2, &obj->pos, 0);
            if (cycle->initialValue > EFFECT_CYCLE_SINK_STEP && cycle->cycleTarget > EFFECT_CYCLE_SINK_STEP) {
                cycle->initialValue -= EFFECT_CYCLE_SINK_STEP;
                cycle->cycleTarget -= EFFECT_CYCLE_SINK_STEP;
                obj->cycleValue -= EFFECT_CYCLE_SINK_STEP;
            }
        }
        break;
    }
}
