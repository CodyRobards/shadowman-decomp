typedef struct { f32 x, y, z, w; } TestPoint;
typedef struct { u8 pad[0x1C]; TestPoint *points; } TestModel;
typedef struct { u8 pad[8]; u16 index; } TestIndex;
typedef struct { u8 pad[0x34]; f32 matrix[3][3]; u8 rest[0x30]; s32 transform; } TestTransform;
typedef struct { u8 pad[0x1C]; TestModel *model; TestTransform *object; TestIndex *item; } TestSlot;
typedef struct { u8 pad[0x16]; s16 active; u8 rest[0x40]; } TestState;
extern TestState D_80044EB0;
extern TestModel *D_80061A10;

s32 func_802C54E4(void)
{
    TestState *state = &D_80044EB0;
    if (state->active) {
        s32 i = 0;
        f32 threshold = *(f32 *)0x218498;
        TestSlot *slot = (TestSlot *)state;
        do {
            TestModel *model = slot->model;
            TestIndex *item;
            TestTransform *obj;
            TestPoint *point;
            f32 y;
            if (model == (TestModel *)-1)
                return 0;
            item = slot->item;
            if (!item)
                return 0;
            D_80061A10 = model;
            point = &model->points[item->index];
            obj = slot->object;
            if (obj) {
                if (!obj->transform) {
                    if (point->y < threshold)
                        goto success;
                } else {
                    volatile f32 result[3];
                    f32 (*m)[3];
                    f32 px, py, pz;
                    model = slot->model;
                    D_80061A10 = model;
                    point = &model->points[item->index];
                    if (!point)
                        goto next;
                    m = slot->object->matrix;
                    px = point->x;
                    py = point->y;
                    pz = point->z;
                    result[0] = px*m[0][0] + py*m[0][1] + pz*m[0][2];
                    y = px*m[1][0] + py*m[1][1] + pz*m[1][2];
                    result[1] = y;
                    result[2] = px*m[2][0] + py*m[2][1] + pz*m[2][2];
                    if (y < threshold)
                        goto success;
                }
            }
next:
            i++;
            slot = (TestSlot *)((u8 *)slot + 0xC);
        } while (i < 5);
    }
    return 0;
success:
    return 1;
}
