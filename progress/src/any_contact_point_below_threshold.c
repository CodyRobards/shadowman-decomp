typedef struct { f32 x, y, z, w; } TestPoint;
typedef struct { u8 pad[0x1C]; TestPoint *points; } TestModel;
typedef struct { u8 pad[8]; u16 index; } TestIndex;
typedef struct { u8 pad[0x34]; f32 matrix[9]; u8 rest[0x30]; s32 transform; } TestTransform;
typedef struct { TestModel *model; TestTransform *object; TestIndex *item; } TestSlot;
typedef struct { u8 pad[0x16]; s16 active; u8 pad2[4]; TestSlot slots[5]; } TestState;
typedef struct { f32 x, y, z; } TestVec;
extern TestState gContacts;
extern TestModel *gActiveModel;

s32 any_contact_point_below_threshold(void)
{
    s32 i;
    if (gContacts.active) {
        f32 threshold;
        i = 0;
        (void)&threshold;
        threshold = *(f32 *)0x218498;
        for (; i < 5; i++) {
            TestVec out;
            TestPoint *point;
            TestModel *model = gContacts.slots[i].model;
            TestIndex *item;
            TestTransform *obj;
            if (model == (TestModel *)-1)
                return 0;
            item = gContacts.slots[i].item;
            if (!item)
                return 0;
            gActiveModel = model;
            point = &model->points[item->index];
            obj = gContacts.slots[i].object;
            if (obj) {
                if (!obj->transform) {
                    if (point->y < threshold)
                        return 1;
                } else {
                    f32 *m;
                    f32 px, py, pz;
                    point = &(gActiveModel = gContacts.slots[i].model)->points[item->index];
                    if (!point)
                        continue;
                    m = gContacts.slots[i].object->matrix;
                    px = point->x;
                    py = point->y;
                    pz = point->z;
                    out.x = px * m[0] + py * m[1] + pz * m[2];
                    out.y = px * m[3] + py * m[4] + pz * m[5];
                    out.z = px * m[6] + py * m[7] + pz * m[8];
                    if (out.y < threshold)
                        return 1;
                }
            }
        }
    }
    return 0;
}

