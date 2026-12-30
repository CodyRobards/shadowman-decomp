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

s32 begin_contact_query(Vec_80234CE8 *arg0, s32 arg1) {
    gActiveModel = gActiveObject->unk_64;
    gCollisionNodeTable = gCurrentLevel->unk_04;
    gCollisionLeafTable = gCurrentLevel->unk_08;
    gContactQuerySphere.x = arg0->x;
    gContactQuerySphere.y = arg0->y;
    gContactQuerySphere.z = arg0->z;
    gContactQuerySphere.unk_0C = arg1;
    if (gActiveModel->unk_3E == 2) {
        gContactQuerySphere.x -= gLevelOrigin.x;
        gContactQuerySphere.y -= gLevelOrigin.y;
        gContactQuerySphere.z -= gLevelOrigin.z;
        traverse_bsp_for_sphere_contacts(0);
        gContactEntries[gContactEntryCount].unk_00 = -1;
    }
    return gContactEntryCount;
}

