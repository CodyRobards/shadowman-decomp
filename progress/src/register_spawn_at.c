typedef struct { char pad0[0x24]; f32 x, y, z; } T8026E;
typedef struct { s16 x, y, z; u8 type; u8 arg; u8 tex; u8 pad; } R8026E;
typedef struct { u8 b0, b1, b2, b3; } U8026E;
T8026E *find_object_by_id(s32, s32);
s32 find_level_spawn_arg(f32 *);
extern U8026E *gCurrentLevel;
extern s32 gObjectList;
extern s32 gLevelId;
extern u16 gSpawnRecordTable;
#define RECS ((R8026E *)&gSpawnRecordTable)

void register_spawn_at(f32 *pos, s32 arg1) {
    s32 type = gLevelId;

    if (find_level_spawn_arg(pos) == -1) {
        u16 old = gSpawnRecordTable++;
        u8 tex = gCurrentLevel->b3;
        s32 idx = (s16)old;
        T8026E *t = find_object_by_id(gObjectList, tex);

        RECS[idx].x = (s32)pos[0] - (s32)t->x;
        RECS[idx].y = (s32)pos[1] - (s32)t->y;
        RECS[idx].z = (s32)pos[2] - (s32)t->z;
        RECS[idx].tex = tex;
        switch (gLevelId) {
        case 1: type = 0x11; break;
        case 2: type = 0x12; break;
        case 3: type = 0x13; break;
        case 16: type = 0; break;
        }
        RECS[idx].type = type;
        RECS[idx].arg = arg1;
    }
}

