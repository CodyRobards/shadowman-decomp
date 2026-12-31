typedef struct { f32 x, y, z; } V3;
typedef struct { u8 pad0[0x12]; u16 h12; } Info;
typedef struct { s32 state; s32 step; s32 count; } Data;
typedef struct { u8 pad0[0x24]; V3 pos; u8 pad30[4]; u8 rot[0x24]; V3 old; Info *info; u8 pad68[4]; Data *data; u8 pad70[8]; s16 f78; s16 f7A; u8 pad7C[2]; u16 f7E; } Obj;
typedef struct { u8 pad0[8]; Obj *obj; } Actor;
s32 play_sound(s32, V3 *, s32);
s16 object_visibility_test(Obj *);
void transform_vector(f32, f32, f32, V3 *, void *);
void set_flag(s32);
s32 flag_is_set(s32);
void register_actor_spawn(Obj *, s32);
extern s32 gLevelId;

/**
 * Per-frame update for a sliding object. Kind-1 objects slide along their
 * rotation axis by info->h12 * 2 over 16 frames (playing a sound at the
 * destination and settling into state 2), while kind-2 objects only refresh
 * their visibility result. On level 4 with flag 0x44 already set, a
 * not-yet-moved object jumps straight to its final position. The current
 * position is copied to old at the end.
 */
void update_sliding_object(Actor *actor) {
    Obj *obj = actor->obj;
    Data *moveData;
    V3 delta;
    V3 soundPos;
    s32 t;
    s32 travel;
    s16 objKind;

    obj->f78 = 1;
    moveData = obj->data;
    obj->f7E &= 0xFFFE;
    if (moveData->state == 0 && gLevelId == 4 && flag_is_set(0x44) != 0) {
        register_actor_spawn(obj, obj->f7A);
        t = obj->info->h12 * 2;
        transform_vector(0.0f, 0.0f, t, &delta, obj->rot);
        obj->pos.x += delta.x;
        obj->pos.y += delta.y;
        obj->pos.z += delta.z;
        moveData->state = 2;
    }
    objKind = obj->f7A;
    if (objKind == 1) {
        if (moveData->state != objKind) {
            switch ((t = moveData->state)) {
            case 2:
                obj->f7A = t;
                break;
            case 0:
                register_actor_spawn(obj, 1);
                travel = obj->info->h12 * 2;
                moveData->step = travel / 16;
                moveData->count = 0;
                moveData->state = objKind;
                soundPos = obj->pos;
                transform_vector(0.0f, 0.0f, travel * *(f32 *)0x2030B8, &delta, obj->rot);
                soundPos.x += delta.x;
                soundPos.y += delta.y;
                soundPos.z += delta.z;
                play_sound(0x132, &soundPos, 0);
                break;
            }
        } else {
            transform_vector(0.0f, 0.0f, moveData->step, &delta, obj->rot);
            obj->pos.x += delta.x;
            obj->pos.y += delta.y;
            obj->pos.z += delta.z;
            if (++moveData->count >= 16) {
                moveData->state = 2;
                if (gLevelId == 4) {
                    set_flag(0x44);
                }
            }
        }
        goto update;
    }
    if (objKind == 2) {
    update:
        obj->f78 = object_visibility_test(obj);
        obj->f7E |= 1;
    }
    obj->old.x = obj->pos.x;
    obj->old.y = obj->pos.y;
    obj->old.z = obj->pos.z;
}
