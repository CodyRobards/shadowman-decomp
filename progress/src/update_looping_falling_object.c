typedef struct {
    u8 pad00[0x0C];
    EffectVec velocity;
    EffectVec rotation;
    EffectVec position;
    u8 pad30[0x4A];
    s16 resetRequest;
    u8 pad7C[2];
    u16 flags;
} LoopFallObject;
typedef struct { u8 pad00[8]; LoopFallObject *object; } LoopFallTask;

extern u32 gFallingObjectState;
extern f32 gFallingSpinX;
extern f32 gFallingSpinY;
extern f32 gFallingSpinZ;
extern void *jtbl_203168[];
void play_sound(s32, void *, s32);
void register_actor_spawn(LoopFallObject *, s32);

/**
 * Loops a spinning object falling to a fixed floor height. State 0 gives
 * it its constant velocity, plays a sound at its position and registers
 * the spawn. State 1 integrates position and rotation each frame (with
 * gFallingSpinX/Y/Z) and gravity on vy until it reaches the floor height.
 * State 2 zeroes the rotation, teleports it back to the start position
 * and returns to state 1, so the fall repeats. A nonzero resetRequest
 * on the object forces state 1.
 */
void update_looping_falling_object(LoopFallTask *task) {
    static void *cases[] = { &&case_a, &&case_b, &&case_c, &&end };
    LoopFallObject *object = task->object;

    if (object->resetRequest != 0) {
        gFallingObjectState = 1;
    }
    if (gFallingObjectState >= 5) {
        goto end;
    }
    goto *jtbl_203168[gFallingObjectState];
case_a:
    {
        f32 startVelX = *(f32 *)0x20317C;
        f32 startVelY = *(f32 *)0x203180;
        f32 startVelZ = *(f32 *)0x203184;

        object->velocity.x = startVelX;
        object->velocity.y = startVelY;
        object->velocity.z = startVelZ;
        if (object->resetRequest == 0) {
            play_sound(-1, &object->position, 0);
            register_actor_spawn(object, 1);
        }
        object->resetRequest = 0;
        gFallingObjectState++;
        object->flags &= 0xFFFE;
    }
    goto end;
case_b:
    {
        f32 unusedVelX, unusedVelY, unusedVelZ;
        f32 unusedStartX, unusedStartY, unusedStartZ;

        object->position.x += object->velocity.x * gFrameDelta;
        object->position.y += object->velocity.y * gFrameDelta;
        object->position.z += object->velocity.z * gFrameDelta;
        object->rotation.x += gFallingSpinX * gFrameDelta;
        object->rotation.y += gFallingSpinY * gFrameDelta;
        object->rotation.z += gFallingSpinZ * gFrameDelta;
        object->velocity.y -= gFrameDelta;
        if (object->position.y <= *(f32 *)0x203188) {
            object->position.y = *(f32 *)0x203188;
            gFallingObjectState++;
        }
    }
    goto end;
case_c:
    {
        f32 startPosX = *(f32 *)0x20318C;
        f32 startPosY = *(f32 *)0x203190;
        f32 startPosZ = *(f32 *)0x203194;

        object->rotation.x = 0.0f;
        object->rotation.y = 0.0f;
        object->rotation.z = 0.0f;
        gFallingObjectState = 1;
        object->position.x = startPosX;
        object->position.y = startPosY;
        object->position.z = startPosZ;
    }
end:
    ;
}
