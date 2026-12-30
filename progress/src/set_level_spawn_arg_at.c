typedef struct { char pad0[0x24]; f32 x, y, z; } T8026E;
typedef struct { s16 x, y, z; u8 type; s8 arg; u8 tex; u8 pad; } R8026E;
T8026E *find_object_by_id(s32, u8);
void register_spawn_at(f32 *, s32);
extern s32 gObjectList;
extern s32 gLevelId;
extern s16 gSpawnRecordTable;
#define RECS ((R8026E *)&gSpawnRecordTable)

void set_level_spawn_arg_at(f32 *pos, s32 value) {
    s32 v[3];
    s32 type = gLevelId;
    s32 count;
    s32 i;

    v[0] = pos[0];
    v[1] = pos[1];
    v[2] = pos[2];
    count = gSpawnRecordTable;
    switch (type) {
    case 1: type = 0x11; break;
    case 2: type = 0x12; break;
    case 3: type = 0x13; break;
    case 16: type = 0; break;
    }
    for (i = 1; i < count; i++) {
        if (RECS[i].type == type) {
            T8026E *t = find_object_by_id(gObjectList, RECS[i].tex);

            if (v[0] == RECS[i].x + (s32)t->x && v[1] == RECS[i].y + (s32)t->y && v[2] == RECS[i].z + (s32)t->z) {
                RECS[i].arg = value;
                return;
            }
        }
    }
    register_spawn_at(pos, value);
}

