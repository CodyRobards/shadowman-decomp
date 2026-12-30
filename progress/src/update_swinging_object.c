typedef struct { u32 state; EffectVec base; } SwayState;
typedef struct { u8 p0[0x12]; u16 height; } SwayInfo;
typedef struct { EffectVec basePos; u8 pC[0xC]; EffectVec swayAngles; EffectVec matrixPos; u8 p30[4]; u8 matrix[0x24]; EffectVec decalVec; SwayInfo *info; u8 p68[4]; SwayState *data; u8 p70; s8 kind; u8 p72[8]; s16 phase; u8 p7C[2]; u16 flags; } Obj;
typedef struct { u8 p0[8]; Obj *obj; } Actor;
extern s32 gUpdateFlags, gLevelId, gSwayClock, gSwayPeriod;
extern f32 D_8002DC50[];
f32 math_sin(f32);
f64 math_sin_double(f64);
void build_matrix(void *, void *, void *);
void build_rotation_matrix(void *, void *, void *);
void queue_surface_decal(EffectVec *, f32, f32, f32, s32);

/**
 * Actor-table update for a swinging object (e.g. a hanging or pivoting
 * piece whose orientation angles oscillate). On update flag 1 it saves
 * the base angles once, then offsets one angle component by a sine of
 * the sway cycle ((gSwayClock + phase) mod gSwayPeriod) and rebuilds the
 * object's matrix; kind 0x14 uses the alternate matrix builder, and
 * level 0xE sways Z with the double-precision sine instead. On update
 * flag 2 it queues the ground decal under the object.
 */
void update_swinging_object(Actor *actor) {
    Obj *obj = actor->obj;
    SwayState *data = obj->data;
    EffectVec decalPos;

    if (gUpdateFlags & 1) {
        if (data->state == 0) {
            data->base.x = obj->swayAngles.x;
            data->base.y = obj->swayAngles.y;
            data->base.z = obj->swayAngles.z;
            data->state = 1;
            if (gLevelId != 0xE) {
                obj->flags |= 0x800;
            }
        }
        if (gLevelId != 0xE) {
            if (obj->kind != 0x14) {
                obj->swayAngles.x = data->base.x + math_sin((f32)((gSwayClock + obj->phase) % gSwayPeriod) / (f32)gSwayPeriod * *(f32 *)0x202E00) * D_8002DC50[1];
                build_matrix(&obj->swayAngles, obj->matrix, &obj->matrixPos);
            } else {
                obj->swayAngles.z = data->base.z + math_sin((f32)((gSwayClock + obj->phase) % gSwayPeriod) / (f32)gSwayPeriod * *(f32 *)0x202E04) * D_8002DC50[1];
                build_rotation_matrix(&obj->swayAngles, obj->matrix, &obj->matrixPos);
            }
        } else {
            f32 swayPhase = (f32)((gSwayClock + obj->phase) % gSwayPeriod) / (f32)gSwayPeriod * *(f32 *)0x202E08;
            f64 baseZ = data->base.z;
            obj->swayAngles.z = baseZ + math_sin_double(swayPhase) * D_8002DC50[1];
        }
    }
    if (gUpdateFlags & 2) {
        decalPos = obj->basePos;
        decalPos.y -= (f32)obj->info->height - *(f32 *)0x202E0C;
        obj->decalVec.x = 0.0f;
        obj->decalVec.y = 0.0f;
        obj->decalVec.z = 0.0f;
        queue_surface_decal(&decalPos, 400.0f, 300.0f, 500.0f, 1);
        obj->decalVec.x = obj->matrixPos.x;
        obj->decalVec.y = obj->matrixPos.y;
        obj->decalVec.z = obj->matrixPos.z;
    }
}
