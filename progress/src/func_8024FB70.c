typedef struct { f32 x, y, z; } Vec8024FB70;
typedef struct { u8 pad0[0x12]; u16 unk12; } Info8024FB70;
typedef struct { s32 state; u8 pad4[0x18]; s32 timer; s32 limit; } St8024FB70;
typedef struct { u8 pad0[0x24]; Vec8024FB70 pos; u8 pad30[4]; u8 mtx[0x30]; Info8024FB70 *info; u8 pad68[4]; St8024FB70 *st; } Obj8024FB70;
typedef struct { u8 pad0[8]; Obj8024FB70 *obj; } Arg8024FB70;
s32 send_nearby_actors_to_node(void *, f32);
s32 flag_is_set(s32);
f32 distance_between_points(void *, void *);
s32 playSound(s16, s32, s32);
void transformVector(f32, f32, f32, void *, void *);
extern u8 gCameraPos[];

void func_8024FB70(Arg8024FB70 *arg0) {
    Obj8024FB70 *obj = arg0->obj;
    St8024FB70 *st = obj->st;
    Vec8024FB70 v;
    s32 step;

    if (st->state != 1 && st->state != 3) {
        send_nearby_actors_to_node(obj, 40000.0f);
    }
    switch ((u32)st->state) {
    case 0:
        st->limit = obj->info->unk12;
        st->timer = 0;
        st->state = 1;
        break;
    case 1:
        if (flag_is_set(0x9C)) {
            st->state = 3;
        }
        break;
    case 3:
        if (distance_between_points(gCameraPos, &obj->pos) < *(f32 *)0x20315C) {
            st->timer = 0;
            st->state = 4;
            playSound(0x1C4, (s32)&obj->pos, 0);
        }
        break;
    case 4:
        step = -(gFrameDelta * *(f32 *)0x203160);
        st->timer -= step;
        if (st->timer >= st->limit) {
            step += st->timer - st->limit;
            st->timer = st->limit;
            st->state = 5;
        }
        transformVector(0.0f, 0.0f, (f32)step, &v, obj->mtx);
        obj->pos.x += v.x;
        obj->pos.y += v.y;
        obj->pos.z += v.z;
        break;
    case 5:
        if (*(f32 *)0x203164 < distance_between_points(gCameraPos, &obj->pos)) {
            st->timer = 0;
            st->state = 6;
        }
        break;
    case 6:
        step = -(gFrameDelta * 2.0f);
        st->timer -= step;
        if (st->timer >= st->limit) {
            step += st->timer - st->limit;
            st->timer = st->limit;
            st->state = 3;
            playSound(0x1C3, (s32)&obj->pos, 0);
        }
        transformVector(0.0f, 0.0f, (f32)-step, &v, obj->mtx);
        obj->pos.x += v.x;
        obj->pos.y += v.y;
        obj->pos.z += v.z;
        break;
    }
}
