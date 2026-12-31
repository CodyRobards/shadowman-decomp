extern s32 play_sound(s32, void *, s32);
extern f64 math_sin_double(f64);
extern s32 build_euler_rotation_matrix(void *, void *);
extern s32 build_matrix(void *, void *, void *);
extern s32 queue_surface_decal(void *, f32, f32, f32, s32);
extern f32 D_8002DC50[];
extern s32 gSwayPeriod;
extern s32 gSwayClock;
extern s32 gLevelId;
extern s32 gUpdateFlags;

typedef struct { f32 x, y, z; } FVec3;
typedef struct { u8 pad[0x12]; u16 field12; } OscSub64;
typedef struct OscState OscState;
typedef struct {
    FVec3 homePosition;     /* 0x00 */
    u8 pad0C[0xC];
    FVec3 rotation;         /* 0x18 */
    FVec3 position;         /* 0x24 */
    u8 pad30[4];
    FVec3 matrix;           /* 0x34 */
    u8 pad40[0x18];
    FVec3 resetPosition;    /* 0x58 */
    OscSub64 *subObj;       /* 0x64 */
    u8 pad68[4];
    OscState *oscState;     /* 0x6C */
    u8 pad70;
    s8 teamId;              /* 0x71 */
    u8 pad72[8];
    s16 phaseOffset;        /* 0x7A */
} OscObject;
struct OscState { s32 initialized; FVec3 baseRotation; s32 direction; };
typedef struct { u8 pad[8]; OscObject *obj; } OscEntry;

/* Oscillating-object update. With update flag 1: the state at +0x6C
 * (initialized/baseRotation/direction) captures the object's rotation
 * once, then drives rotation.x (level 9 with teamId 0xC, or level 0xC
 * with teamId 0x14: build_matrix) or rotation.z (otherwise:
 * build_euler_rotation_matrix, resetPosition = position) to
 * base + sin(((counter + phaseOffset) % period) / period * phase) *
 * amplitude (D_8002DC50[1]), playing sound 0x1B1 at the position when
 * the driven value crosses to a new direction. With update flag 2 it
 * queues a surface decal below the home position (y adjusted by the
 * sub-object field at +0x12) and restores resetPosition from position. */
void update_oscillating_object(OscEntry *entry) {
    FVec3 decalPos;
    OscObject *obj;
    OscState *oscState;
    f32 drivenValue;
    f64 sineX;
    f64 sineZ;
    s32 phaseCounter;

    obj = entry->obj;
    oscState = obj->oscState;
    if (gUpdateFlags & 1) {
        if (oscState->initialized == 0) {
            oscState->baseRotation.x = obj->rotation.x;
            oscState->baseRotation.y = obj->rotation.y;
            oscState->baseRotation.z = obj->rotation.z;
            oscState->initialized = 1;
        }
        if ((gLevelId == 9 && obj->teamId == 0xC) || (gLevelId == 0xC && obj->teamId == 0x14)) {
            phaseCounter = (gSwayClock + obj->phaseOffset) % gSwayPeriod;
            sineX = oscState->baseRotation.x;
            sineX += math_sin_double(((f32)phaseCounter / (f32)gSwayPeriod) * *(f32 *)0x202DF4) * D_8002DC50[1];
            drivenValue = sineX;
            if (obj->rotation.x < drivenValue) {
                if (oscState->direction == -1) {
                    play_sound(0x1B1, &obj->position, 0);
                    oscState->initialized = 1;
                }
                oscState->direction = 1;
            } else {
                if (oscState->direction == 1) {
                    oscState->initialized = 1;
                    play_sound(0x1B1, &obj->position, 0);
                }
                oscState->direction = -1;
            }
            obj->rotation.x = drivenValue;
            build_matrix(&obj->rotation, &obj->matrix, &obj->position);
        } else {
            phaseCounter = (gSwayClock + obj->phaseOffset) % gSwayPeriod;
            sineZ = oscState->baseRotation.z;
            sineZ += math_sin_double(((f32)phaseCounter / (f32)gSwayPeriod) * *(f32 *)0x202DF8) * D_8002DC50[1];
            drivenValue = sineZ;
            if (obj->rotation.z < drivenValue) {
                if (oscState->direction == -1) {
                    oscState->initialized = 1;
                    play_sound(0x1B1, &obj->position, 0);
                }
                oscState->direction = 1;
            } else {
                if (oscState->direction == 1) {
                    oscState->initialized = 1;
                    play_sound(0x1B1, &obj->position, 0);
                }
                oscState->direction = -1;
            }
            obj->rotation.z = drivenValue;
            build_euler_rotation_matrix(&obj->rotation, &obj->matrix);
            obj->resetPosition.x = obj->position.x;
            obj->resetPosition.y = obj->position.y;
            obj->resetPosition.z = obj->position.z;
        }
    }
    if (gUpdateFlags & 2) {
        decalPos = obj->homePosition;
        decalPos.y -= (f32)obj->subObj->field12 - *(f32 *)0x202DFC;
        *(s32 *)&obj->resetPosition.x = 0;
        *(s32 *)&obj->resetPosition.y = 0;
        *(s32 *)&obj->resetPosition.z = 0;
        queue_surface_decal(&decalPos, 400.0f, 300.0f, 500.0f, 1);
        obj->resetPosition.x = obj->position.x;
        obj->resetPosition.y = obj->position.y;
        obj->resetPosition.z = obj->position.z;
    }
}
