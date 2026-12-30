typedef struct { u8 pad0[0x1C]; u8 *data1C; } ContactModelData;
typedef struct { u8 pad0[2]; u8 categoryId; u8 pad3[5]; u16 vectorIndex; } ContactConfig;
typedef struct { u8 pad0[0xC]; u8 *data0C; } ContactSubObject;
typedef struct { u8 pad0[0x34]; u8 matrix34[0x4C]; s32 field80; u8 pad84[4]; ContactSubObject *sub88; } ContactObject;
typedef struct { ContactModelData *modelData; ContactObject *object; ContactConfig *config; } ContactEntry;
typedef struct { u8 pad0[0x16]; s16 field16; u8 pad18[4]; ContactEntry ent[5]; } ContactList;
extern s32 gApproachPlaced;
extern ContactList gContacts;
extern u8 gContactCategoryTable[];
extern s32 gTextureEntries;
extern ContactModelData *gActiveModel;
void transform_vec_by_matrix(void *vec, f32 *out, void *matrix);

/**
 * Scans the five contact entries in gContacts for the one whose vector Y
 * is lowest below zero, and returns its category. Entries are visited
 * until a NULL model-data sentinel ((Dat *)-1) or a NULL config; each
 * entry's vector is selected from its model's data1C array by the
 * config's vectorIndex (16-byte records), transformed by the object's
 * matrix at +0x34 when it has a sub-object, and compared against the
 * best Y found so far (starting at 0). Returns -1 when there are no
 * contacts (field16 == 0) or no entry qualifies. The winning category
 * id comes from the winning object's sub88->data0C[0x28] byte when the
 * winner is an object whose field80 differs from gTextureEntries, otherwise
 * from the gContactCategoryTable table indexed by the config's categoryId.
 */
s32 find_lowest_contact_category(void) {
    f32 transformedVec[4];
    f32 lowestY;
    s32 i;
    s16 result;
    ContactObject *bestObj;
    ContactConfig *cfg;
    u8 *contactVec;
    ContactObject *objEntry;

    gApproachPlaced = 0;
    if (gContacts.field16 == 0) {
        return -1;
    }
    result = -1;
    bestObj = NULL;
    lowestY = 0.0f;
    for (i = 0; i < 5; i++) {
        if (gContacts.ent[i].modelData == (ContactModelData *)-1) {
            break;
        }
        cfg = gContacts.ent[i].config;
        if (cfg == NULL) {
            break;
        }
        gActiveModel = gContacts.ent[i].modelData;
        contactVec = gActiveModel->data1C + cfg->vectorIndex * 16;
        if (contactVec != NULL) {
            objEntry = gContacts.ent[i].object;
            if (objEntry != NULL) {
                if (objEntry->sub88 == NULL) {
                    if (((f32 *)contactVec)[1] < lowestY) {
                        lowestY = ((f32 *)contactVec)[1];
                        result = cfg->categoryId;
                        bestObj = NULL;
                    }
                } else {
                    transform_vec_by_matrix(contactVec, transformedVec, objEntry->matrix34);
                    if (transformedVec[1] < lowestY) {
                        lowestY = transformedVec[1];
                        result = cfg->categoryId;
                        bestObj = NULL;
                        if (gContacts.ent[i].object->field80 != gTextureEntries) {
                            bestObj = gContacts.ent[i].object;
                        }
                    }
                }
            }
        }
    }
    if (result == -1) {
        return -1;
    }
    if (bestObj != NULL) {
        return bestObj->sub88->data0C[0x28];
    }
    return gContactCategoryTable[result];
}
