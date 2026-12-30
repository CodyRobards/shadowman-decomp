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
extern s32 D_80061988;
extern s32 D_80061978;
extern s32 gContactEntryCount;
extern Pos_80234CE8 D_8005EA70;
extern Vec_80234CE8 gLevelOrigin;
extern Row_80234CE8 gContactEntries[];
void func_80234DC8(s32);

s32 begin_contact_query(Vec_80234CE8 *arg0, s32 arg1) {
    gActiveModel = gActiveObject->unk_64;
    D_80061988 = gCurrentLevel->unk_04;
    D_80061978 = gCurrentLevel->unk_08;
    D_8005EA70.x = arg0->x;
    D_8005EA70.y = arg0->y;
    D_8005EA70.z = arg0->z;
    D_8005EA70.unk_0C = arg1;
    if (gActiveModel->unk_3E == 2) {
        D_8005EA70.x -= gLevelOrigin.x;
        D_8005EA70.y -= gLevelOrigin.y;
        D_8005EA70.z -= gLevelOrigin.z;
        func_80234DC8(0);
        gContactEntries[gContactEntryCount].unk_00 = -1;
    }
    return gContactEntryCount;
}

