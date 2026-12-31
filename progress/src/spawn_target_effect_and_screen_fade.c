/* 3-float vector used for spawn positions and directions. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SpawnVec;

/* Spawn definition passed to spawn_effect_at. */
typedef struct GTargetEffectSpawnDef GTargetEffectSpawnDef;
struct GTargetEffectSpawnDef {
    u8 pad00[0x10];
};

/* Object selected by a script command as an effect target: the (+0x24)
 * floats are read for the direction, and spawn_effect_at reads the
 * position from the object's base floats. */
typedef struct ScriptEffectTarget {
    u8 pad00[0x24];
    f32 position[3];
} ScriptEffectTarget;

extern ScriptEffectTarget *gScriptEffectTarget;
extern GTargetEffectSpawnDef gTargetEffectSpawnDef;
extern f32 gCamera[];
s32 start_screen_fade(s32, s32, s32, s32, s32);
void *spawn_effect_at(SpawnVec *, SpawnVec *, GTargetEffectSpawnDef *, s32, s32, s32);

/**
 * Spawn an effect at the script's target object (gScriptEffectTarget):
 * spawn_effect_at takes the position from the object's base floats and
 * the direction is the object's +0x24 floats minus the camera position,
 * using gTargetEffectSpawnDef with flags 0, find 1 and id 0. Then start
 * a white screen fade (mode 1, duration 0xA). Does nothing when no
 * target object is set. Called by execute_script_command.
 */
void spawn_target_effect_and_screen_fade(void) {
    SpawnVec direction;
    ScriptEffectTarget *target;
    if (gScriptEffectTarget != NULL) {
        target = gScriptEffectTarget;
        direction.x = target->position[0] - gCamera[0];
        direction.y = target->position[1] - gCamera[1];
        direction.z = target->position[2] - gCamera[2];
        spawn_effect_at((SpawnVec *)target, &direction, &gTargetEffectSpawnDef, 0, 1, 0);
        start_screen_fade(1, 0xA, 0xFF, 0xFF, 0xFF);
    }
}
