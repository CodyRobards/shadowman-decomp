typedef struct { u8 pad[18]; u16 f12; s32 f14,f18,f1C,f20,f24,f28; u8 gap[12]; u16 f38,f3A; u8 gap2[2],state; } Model;
typedef struct { u8 pad[16]; s32 f10; Model *model; u8 gap[4]; u16 f1C; } Dest;
typedef struct { u8 pad[100]; Model *model; s32 gap; Dest *dest; } Obj;
typedef struct { u8 pad[28]; s8 index; u8 gap[3]; Model *model; s32 tail; } Entry;
extern Entry *gModelEntries;
extern Obj *gActiveObject;
extern Model *gActiveModel;
extern Dest *gCurrentLevel;
extern volatile s32 gModelSlot;
extern u16 D_800458E2;
extern s32 gSoundGroupIndex,D_8005E9C8,D_8005EA08,gShadeTable,D_8005E9DC;
extern s32 D_8007BEF8[],D_8007BF00[],D_8007BF08[],D_8007BF10[],D_8007BF18[],D_8007BF28[],D_8007BF30[];
Obj *find_object_by_id(s32,s32);
s32 find_free_model_slot(void);
void pump_background_thread(void),wait_for_pending_model_loads(void),compute_level_tree_summaries(void);
void compute_shape_bounds(void *,void *),compute_mesh_bounds(void *,void *),load_model_parts(s32,s32,Model *,Dest *);
/**
 * Sets up the active object and model for objectId: finds the object in the object list, points
 * gActiveObject/gCurrentLevel at it and fills gActiveModel with the model-slot buffer pointers. mode 1
 * waits for pending models, loads the object's assets into a free model slot and then activates it;
 * mode 0 activates a model that is already loaded; mode 2 attaches the object with no model, unless
 * one is already loaded, in which case it activates that. Returns 1 on success, or 0 when the object
 * is missing or its model is not in a usable state.
 */
s32 set_active_model(s32 objectList,s32 objectId,u8 mode) {
 Obj *savedObject = gActiveObject;
 s32 idx;
 switch(mode) {
 case 2:
    if (gModelEntries[objectId].model) {
        switch (gModelEntries[objectId].model->state) {
        case 1: case 2: return set_active_model(objectList,objectId,0);
        }
    }
    gActiveObject = find_object_by_id(objectList,objectId);
    if (!gActiveObject) { gActiveObject = savedObject; return 0; }
    gCurrentLevel = gActiveObject->dest;
    gActiveModel = NULL;
    gSoundGroupIndex = objectId;
    D_8005E9C8 = 0;
    D_8005EA08 = 0;
    gShadeTable = 0;
    D_8005E9DC = 0;
    return 1;
 case 0:
    if (!gModelEntries[objectId].model) return 0;
    if (!gModelEntries[objectId].model->state) return 0;
    if (gModelEntries[objectId].model->state == 3) return 0;
    gActiveObject = find_object_by_id(objectList,objectId);
    if (!gActiveObject) { gActiveObject = savedObject; return 0; }
    gSoundGroupIndex = objectId;
    gCurrentLevel = gActiveObject->dest;
    gActiveModel = gActiveObject->model;
    gCurrentLevel->model = gActiveModel;
    gModelSlot = gModelEntries[objectId].index;
    gActiveModel->f18 = D_8007BEF8[gModelSlot];
    gActiveModel->f14 = D_8007BF00[gModelSlot];
    gActiveModel->f1C = D_8007BF08[gModelSlot];
    gActiveModel->f20 = D_8007BF10[gModelSlot];
    gActiveModel->f24 = D_8007BF28[gModelSlot];
    gActiveModel->f28 = D_8007BF30[gModelSlot];
    gCurrentLevel->f10 = D_8007BF18[gModelSlot];
    gCurrentLevel->f1C = D_800458E2;
    gActiveModel->state = 2;
    D_8005E9C8 = gActiveModel->f24;
    D_8005EA08 = gActiveModel->f38;
    gShadeTable = gActiveModel->f28;
    D_8005E9DC = gActiveModel->f3A;
    
    if (!gActiveModel->f12) {
        compute_shape_bounds(gActiveModel,(char *)gActiveModel+12);
        compute_mesh_bounds(gActiveModel,gActiveModel);
        compute_level_tree_summaries();
    }
    return 1;
 case 1:
    if (!gModelEntries[objectId].model) return 0;
    switch(gModelEntries[objectId].model->state) {
    case 1: case 2: return set_active_model(objectList,objectId,0);
    case 3:
        while (gModelEntries[objectId].model->state == 3) pump_background_thread();
        return set_active_model(objectList,objectId,0);
    }
    wait_for_pending_model_loads();
    gActiveObject = find_object_by_id(objectList,objectId);
    if (!gActiveObject) { gActiveObject = savedObject; return 0; }
    gSoundGroupIndex = objectId;
    gCurrentLevel = gActiveObject->dest;
    gActiveModel = gActiveObject->model;
    gCurrentLevel->model = gActiveModel;
    idx = find_free_model_slot();
    gActiveModel->f18 = D_8007BEF8[idx];
    gActiveModel->f14 = D_8007BF00[idx];
    gActiveModel->f1C = D_8007BF08[idx];
    gActiveModel->f20 = D_8007BF10[idx];
    gActiveModel->f24 = D_8007BF28[idx];
    gActiveModel->f28 = D_8007BF30[idx];
    gCurrentLevel->f10 = D_8007BF18[idx];
    gCurrentLevel->f1C = D_800458E2;
    
    D_8005E9C8 = gActiveModel->f24;
    D_8005EA08 = gActiveModel->f38;
    gShadeTable = gActiveModel->f28;
    D_8005E9DC = gActiveModel->f3A;
    load_model_parts(objectId,idx,gActiveModel,gCurrentLevel); gActiveModel->state = 2;
    if (!gActiveModel->f12) {
        compute_shape_bounds(gActiveModel,(char *)gActiveModel+12);
        compute_mesh_bounds(gActiveModel,gActiveModel);
        compute_level_tree_summaries();
    }
    return 1;
 }
 return 0;
}
