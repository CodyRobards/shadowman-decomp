typedef struct { u8 p0[4]; f32 x, y, z; s32 vx, vy; s32 unk18; s32 unk1C; s32 unk20; s16 unk24; } Src61DB8;
typedef struct { u8 p0[8]; s32 unk8; u8 pC[0xA]; s16 unk16; } Obj61DB8;
typedef struct { u8 p0[0x2C]; } Info61DB8;
typedef struct { u8 p0[8]; s16 unk8; u8 pA[0x2A]; } Row61DB8;
void *play_sound_at(s32, s32, s32);
u32 random_next(void);
s8 *set_mem(s8 *, s8, s32);
void *find_object_by_id(s32, s32);
Obj61DB8 *spawn_object(f32 *, f32 *, s32, s32, s32, Info61DB8 *);
s32 hash_string(char *);
s32 flag_is_set(s32);
void set_active_model(s32, s32, s32);
void register_object_for_type(s32, Obj61DB8 *);
extern Info61DB8 gActorInfoTable[];
extern Info61DB8 D_203A3C[];
extern Row61DB8 gLevels[];
extern char D_20DC7C[];
extern char D_20DC88[];
extern void *gActiveObject;
extern s32 gObjectList;
extern Obj61DB8 *D_80072CB0;
extern s8 D_80073330[];
extern Obj61DB8 *gSpawnedType144Object;
extern s32 gLevelId;

static inline Obj61DB8 *spawn61DB8(Src61DB8 *src, f32 *pos, f32 *vel, s32 type) {
    return spawn_object(pos, vel, type + 1, src->unk18, src->unk1C, &D_203A3C[type]);
}
static inline void unused61DB8(void) {
}

/**
 * Spawns the object described by a level record at its position/velocity as the given spawn type.
 * Story-flag gates suppress a few types once set; the record's model is looked up and made active, the
 * spawned object is registered by type and may play a hashed-name sound, and types 0x25/0x1F7 (level
 * dependent) spawn a second chained object inheriting kind 0x10. Returns 0 if gated or no model is
 * found, else 1.
 */
s32 spawn_object_from_record(Src61DB8 *record, s32 spawnType) {
    f32 pos[3];
    f32 vel[3];
    Obj61DB8 *spawnedObj;
    Obj61DB8 *chainedObj;
    s32 soundBase;

    pos[0] = record->x;
    pos[1] = record->y;
    pos[2] = record->z;
    vel[0] = record->vx;
    vel[1] = record->vy;
    vel[2] = 0;
    if (spawnType == 0x71) {
        if (record->unk24 == 0x17) {
            if (flag_is_set(0x9B)) return 0;
        } else if (record->unk24 == 5) {
            if (flag_is_set(0x9C)) return 0;
        }
    }
    if (spawnType == 0x171) {
        if (flag_is_set(0xA0)) return 0;
    }
    gActiveObject = find_object_by_id(gObjectList, record->unk24);
    if (gActiveObject == 0) return 0;
    set_active_model(gObjectList, record->unk24, 1);
    spawnedObj = spawn_object(pos, vel, spawnType, record->unk18, record->unk1C, &gActorInfoTable[spawnType]);
    if (spawnedObj != 0) {
        if (spawnedObj->unk16 != 0x10) {
            register_object_for_type(spawnType, spawnedObj);
            if (spawnType == 0x19B) {
                set_mem(D_80073330, 0, 0x18);
                D_80072CB0 = spawnedObj;
            }
            if (hash_string(D_20DC7C) == record->unk20) {
                soundBase = spawnedObj->unk8;
                play_sound_at(soundBase + 0x24, 0x7F, 0x169);
            } else if (hash_string(D_20DC88) == record->unk20) {
                soundBase = spawnedObj->unk8;
                if (random_next() & 0x100) {
                    play_sound_at(soundBase + 0x24, 0x7F, 0x104);
                } else {
                    play_sound_at(soundBase + 0x24, 0x7F, -1);
                }
            }
            if (spawnType == 0x144) {
                gSpawnedType144Object = spawnedObj;
            }
        }
        chainedObj = 0;
        if (spawnType == 0x25) {
            chainedObj = spawn61DB8(record, pos, vel, 0x25);
        } else if (spawnType == 0x1F7 && gLevels[gLevelId].unk8 == 1) {
            chainedObj = spawn61DB8(record, pos, vel, 0x1F7);
        }
        if (chainedObj != 0) {
            s32 kind = spawnedObj->unk16;
            if (kind == 0x10) {
                chainedObj->unk16 = kind;
            }
        }
    }
    return 1;
}
