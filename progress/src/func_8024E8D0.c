typedef struct { f32 x, y, z; } V3;
typedef struct { u8 pad0[0x12]; u16 h12; } Info;
typedef struct { s32 state; s32 step; s32 count; } Data;
typedef struct { u8 pad0[0x24]; V3 pos; u8 pad30[4]; u8 rot[0x24]; V3 old; Info *info; u8 pad68[4]; Data *data; u8 pad70[8]; s16 f78; s16 f7A; u8 pad7C[2]; u16 f7E; } Obj;
typedef struct { u8 pad0[8]; Obj *obj; } Actor;
s32 playSound(s32, V3 *, s32);
s16 object_visibility_test(Obj *);
void transformVector(f32, f32, f32, V3 *, void *);
void set_flag(s32);
s32 flag_is_set(s32);
void register_actor_spawn(Obj *, s32);
extern s32 gLevelId;

void func_8024E8D0(Actor *arg0) {
    Obj *obj = arg0->obj;
    Data *data;
    V3 v;
    V3 w;
    s32 t;
    s32 t_b1;
    s16 kind;

    obj->f78 = 1;
    data = obj->data;
    obj->f7E &= 0xFFFE;
    if (data->state == 0 && gLevelId == 4 && flag_is_set(0x44) != 0) {
        register_actor_spawn(obj, obj->f7A);
        t = obj->info->h12 * 2;
        transformVector(0.0f, 0.0f, t, &v, obj->rot);
        obj->pos.x += v.x;
        obj->pos.y += v.y;
        obj->pos.z += v.z;
        data->state = 2;
    }
    kind = obj->f7A;
    if (kind == 1) {
        if (data->state != kind) {
            switch ((t = data->state)) {
            case 2:
                obj->f7A = t;
                break;
            case 0:
                register_actor_spawn(obj, 1);
                t_b1 = obj->info->h12 * 2;
                data->step = t_b1 / 16;
                data->count = 0;
                data->state = kind;
                w = obj->pos;
                transformVector(0.0f, 0.0f, t_b1 * *(f32 *)0x2030B8, &v, obj->rot);
                w.x += v.x;
                w.y += v.y;
                w.z += v.z;
                playSound(0x132, &w, 0);
                break;
            }
        } else {
            transformVector(0.0f, 0.0f, data->step, &v, obj->rot);
            obj->pos.x += v.x;
            obj->pos.y += v.y;
            obj->pos.z += v.z;
            if (++data->count >= 16) {
                data->state = 2;
                if (gLevelId == 4) {
                    set_flag(0x44);
                }
            }
        }
        goto update;
    }
    if (kind == 2) {
    update:
        obj->f78 = object_visibility_test(obj);
        obj->f7E |= 1;
    }
    obj->old.x = obj->pos.x;
    obj->old.y = obj->pos.y;
    obj->old.z = obj->pos.z;
}

