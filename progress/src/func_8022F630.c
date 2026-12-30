typedef struct Obj {
    s32 id;
    s16 sub;
    s16 pad;
    s32 data;
} Obj;

typedef struct Slot {
    s32 id;
    s16 sub;
    s16 pad;
    Obj *refs[4];
    u16 index;
    u8 pad2[6];
} Slot;

extern Slot *gTextureTable;
void update_texture_table_pointers(Slot *arg0, s32 arg1);

Slot *func_8022F630(Obj *obj) {
    u32 i;
    u32 j;

    for (i = 0; i < 0x76C; i++) {
        if (obj->id == gTextureTable[i].id && obj->sub == gTextureTable[i].sub && gTextureTable[i].refs[0] == 0) {
            gTextureTable[i].refs[0] = obj;
            gTextureTable[i].index = i;
            return &gTextureTable[i];
        }
    }
    for (i = 0; i < 0x76C; i++) {
        if (obj->id == gTextureTable[i].id && obj->sub == gTextureTable[i].sub) {
            for (j = 0; j < 4; j++) {
                if (gTextureTable[i].refs[j] == obj) {
                    return &gTextureTable[i];
                }
            }
            for (j = 0; gTextureTable[i].refs[j] != 0 && j < 4; j++) {
            }
            gTextureTable[i].refs[j] = obj;
            if (gTextureTable[i].refs[0]->data != 0) {
                update_texture_table_pointers(&gTextureTable[i], gTextureTable[i].refs[0]->data);
            }
            return &gTextureTable[i];
        }
    }
    for (i = 0; i < 0x76C; i++) {
        if (gTextureTable[i].id == 0 && gTextureTable[i].sub == 0) {
            gTextureTable[i].id = obj->id;
            gTextureTable[i].sub = obj->sub;
            gTextureTable[i].refs[0] = obj;
            gTextureTable[i].index = i;
            return &gTextureTable[i];
        }
    }
    return 0;
}

