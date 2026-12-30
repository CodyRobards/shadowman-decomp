typedef struct {
    f32 x, y, z;
} Vec_80234CE8;

typedef struct {
    f32 x, y, z;
    s32 unk_0C;
} Pos_80234CE8;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Row_80234CE8;

typedef struct {
    u8 pad_00[0x3E];
    u8 unk_3E;
} Ctx_80234CE8;

typedef struct {
    u8 pad_00[0x64];
    Ctx_80234CE8 *unk_64;
} Obj_80234CE8;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Info_80234CE8;

extern Obj_80234CE8 *gActiveObject;
extern Info_80234CE8 *gCurrentLevel;
extern Ctx_80234CE8 *gActiveModel;
extern s32 gCollisionNodeTable;
extern s32 gCollisionLeafTable;
extern s32 gContactEntryCount;
extern Pos_80234CE8 gContactQuerySphere;
extern Vec_80234CE8 gLevelOrigin;
extern Row_80234CE8 gContactEntries[];
void traverse_bsp_for_sphere_contacts(s32);

/**
 * Starts a sphere contact query against the current level's collision BSP: loads the active model's
 * collision tables, stores the query centre and radius into the shared query sphere, and - only when
 * the model is in mode 2 - converts the centre to level space, traverses the BSP collecting contacts,
 * and marks the end of the contact list with -1. Returns the current contact entry count.
 */
s32 begin_contact_query(Vec_80234CE8 *centre, s32 radius) {
    gActiveModel = gActiveObject->unk_64;
    gCollisionNodeTable = gCurrentLevel->unk_04;
    gCollisionLeafTable = gCurrentLevel->unk_08;
    gContactQuerySphere.x = centre->x;
    gContactQuerySphere.y = centre->y;
    gContactQuerySphere.z = centre->z;
    gContactQuerySphere.unk_0C = radius;
    if (gActiveModel->unk_3E == 2) {
        gContactQuerySphere.x -= gLevelOrigin.x;
        gContactQuerySphere.y -= gLevelOrigin.y;
        gContactQuerySphere.z -= gLevelOrigin.z;
        traverse_bsp_for_sphere_contacts(0);
        gContactEntries[gContactEntryCount].unk_00 = -1;
    }
    return gContactEntryCount;
}

