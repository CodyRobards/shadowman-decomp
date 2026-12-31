typedef struct {
    u8 pad00[0xC];
    s16 pivot[3];
    u16 radius;
} ModelInfo;

typedef struct {
    f32 worldPos[3];
    u8 pad0C[0xC];
    f32 rotation[3];
    f32 position[3];
    f32 scale;
    f32 mtx[4][3];
    ModelInfo *model;
    u8 pad68[9];
    s8 objectId;
    u8 pad72[2];
    s8 altObjectIds[4];
    u16 visibility;
    u8 pad7A[4];
    u16 flags;
} GameObj;

typedef struct ObjDef {
    u8 pad00[0x18];
    u16 flags;
    u8 pad1A[2];
    void (*update)(void *);
} ObjDef;

typedef struct {
    u8 pad00[8];
    GameObj *obj;
    ObjDef *def;
    u8 pad10[4];
    s16 type;
    u16 stateFlags;
} Actor;

u16 object_visibility_test(GameObj *);
s32 point_hits_box_list(GameObj *, f32, s32);
void build_euler_rotation_matrix(f32 *, f32 (*)[3]);
void draw_object_model(GameObj *);
void advance_object_animation(GameObj *);
void set_rotated_frame_draw_order(Actor *);
s32 set_active_model(s32, s32, s32);
extern s32 gActiveModelId;
extern s32 gObjectList;
extern s32 gUpdateFlags;
extern u8 gFreezeUpdates;

/**
 * Updates one actor in two phases selected by gUpdateFlags. Phase 1 (bit 1) advances the
 * object's animation, activates its model by objectId, and runs the actor type's update
 * callback (when the model is not active, only if the type always updates). An actor whose
 * skip bit is set clears it instead. Phase 2 (bit 2) builds the object's matrix from its
 * rotation, position and scale, computes its world position from the model pivot, then
 * frustum-tests and draws it. gActiveModelId is the scene object id this phase is restricted
 * to: an object proceeds only if its objectId (or one of its altObjectIds, when flag 0x20
 * is set) matches it.
 */
void update_actor(Actor *actor) {
    GameObj *obj;
    ObjDef *def;
    s32 type;
    u16 visibility;
    s16 *pivot;
    f32 (*matrix)[3];
    f32 pivotX, pivotY, pivotZ;

    obj = actor->obj;
    type = actor->type;
    if (gUpdateFlags & 1) {
        if (!(actor->stateFlags & 4)) {
            def = actor->def;
            advance_object_animation(obj);
            if (set_active_model(gObjectList, obj->objectId, 0) != 0) {
                if (def->update != NULL) {
                    def->update(actor);
                }
            } else if (def->update != NULL && (def->flags & 0x4000)) {
                def->update(actor);
            }
        } else {
            actor->stateFlags &= ~4;
        }
    }
    if (!(gUpdateFlags & 2)) {
        return;
    }
    if ((obj->flags) & 0x1000) {
        return;
    }
    if (gFreezeUpdates != 0) {
        return;
    }
    if (!((obj->flags) & 0x20)) {
        if (obj->objectId != gActiveModelId) {
            return;
        }
    } else if (obj->objectId != gActiveModelId && obj->altObjectIds[0] != gActiveModelId &&
               obj->altObjectIds[1] != gActiveModelId && obj->altObjectIds[2] != gActiveModelId &&
               obj->altObjectIds[3] != gActiveModelId) {
        return;
    }
    if (obj->flags & 0x2000) {
        if (actor->def->update != NULL) {
            actor->def->update(actor);
        }
    }
    if (!(obj->flags & 0x800)) {
        build_euler_rotation_matrix(obj->rotation, obj->mtx);
    }
    obj->mtx[3][0] = obj->position[0];
    obj->mtx[3][1] = obj->position[1];
    obj->mtx[3][2] = obj->position[2];
    if (!(obj->flags & 0x800)) {
        if ((obj->scale) != *(f32 *)0x20986C) {
            obj->mtx[0][0] *= (obj->scale);
            obj->mtx[1][1] *= (obj->scale);
            obj->mtx[2][2] *= (obj->scale);
        }
    }
    pivot = obj->model->pivot;
    matrix = obj->mtx;
    pivotX = pivot[0];
    pivotY = pivot[1];
    pivotZ = pivot[2];
    obj->worldPos[0] = pivotX * matrix[0][0] + pivotY * matrix[0][1] + pivotZ * matrix[0][2] + matrix[3][0];
    obj->worldPos[1] = pivotX * matrix[1][0] + pivotY * matrix[1][1] + pivotZ * matrix[1][2] + matrix[3][1];
    obj->worldPos[2] = pivotX * matrix[2][0] + pivotY * matrix[2][1] + pivotZ * matrix[2][2] + matrix[3][2];
    if (!(obj->flags & 0x400) || !(obj->visibility & 1)) {
        visibility = object_visibility_test(obj);
        obj->visibility = visibility;
        if (!(visibility & 1)) {
            if (((s16)obj->flags & 0x8000) || point_hits_box_list(obj, obj->model->radius, 5) != 0) {
                if ((u32)(type - 0xB0) < 0xB) {
                    set_rotated_frame_draw_order(actor);
                }
                draw_object_model(obj);
            }
        }
    }
}
