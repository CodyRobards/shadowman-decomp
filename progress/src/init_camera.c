typedef struct { f32 x, y, z; } Vec;
typedef struct { u8 pad00[8]; s16 kind; u8 pad0A[0x2A]; } SceneEntry;
typedef struct { s32 unk00, kind; u8 pad08[0xC]; } MapEntry;
typedef struct { u16 unk00, unk02; s16 index; } SceneIndex;
typedef struct { u8 pad00[0x12]; s16 m12; } Model;
typedef struct {
    s16 m0, m2, m4;
    u8 pad06[0x18];
    s16 m1E, m20, m22;
    u8 pad24[0xC];
    void *m30, *m34;
    u8 pad38[6];
    s16 count;
    void *m40, *m44;
    u16 *m48;
} Anim;
typedef struct {
    u8 pad00[0xC];
    Vec rot;
    u8 pad18[0xC];
    Vec pos;
    f32 m30;
    u8 m34[0x30];
    Model *model;
    s32 m68;
    Anim *anim;
    u8 pad70;
    s8 room;
    u8 pad72[6];
    u16 m78;
    u8 pad7A[4];
    u16 m7E;
    s32 m80;
} Instance;
typedef struct { Instance *a; Anim *b; } Pair;
typedef struct { u8 pad00[8]; Instance *m8; Anim *mC; u8 pad10[0xC]; Instance *m1C; Anim *m20; } Block45930;
typedef struct { u8 pad00[4]; s32 value; s32 m8; } SubSlot;
typedef struct { u8 pad00[0x16]; s16 m16; SubSlot slots[5]; u8 pad54[4]; } Slot;
typedef struct { s16 pad00[2]; s16 m4, m6, m8, mA; } Block75F58;
typedef struct { s32 f00, f04, f08, f0C, f10, f14, f18, f1C; } Block2DBD0;
typedef struct { s32 x, y, z; } IVec;
typedef struct { u8 pad00; u8 m1; u8 pad02[0x21]; u8 m23; u8 pad24[0x68]; u8 m8C; u8 m8D; } Save;
extern SceneEntry gLevels[];
extern MapEntry D_21A15C[];
extern Block2DBD0 gActorSlots;
extern s32 gEffectTableIndex;
extern struct { u8 pad00[0x14]; s32 flags; } gMotionAccum;
extern u8 D_800374B4[], gCameraMotionTable[], gTextureArchive[];
extern s32 D_80044E80, D_80044E8C;
extern s16 gCameraTextureBankIndices[];
extern Slot gContacts[];
extern struct { s16 m0; } gExternalMotionActive;
extern void *D_80045438;
extern f32 gTransitionRadiusSq;
extern s32 gCameraViewIndex;
extern SceneIndex gCameraViewTable[];
extern u8 gCameraTextureFlagValues[];
extern Block45930 gObjectTypeTable;
extern s32 gObjectList, gContactEntryCount;
extern s32 D_80072BC0, D_80072BC4, D_80072BC8, D_80072BCC, D_80072BD0, D_80072BD4, D_80072BD8, D_80072BDC, D_80072BE0, D_80072BE4, D_80072BE8;
extern s32 D_80072BF0, D_80072BF4, D_80072BF8, D_80072C00, D_80072C04, D_80072C08, D_80072C0C, D_80072C10, D_80072C14, gCameraMotionJointIndex, gCameraTargetIndex;
extern s32 gLevelId, gAltViewActive;
typedef struct { u8 pad00[8]; Instance *m8; } Node;
extern Node *D_80075510;
extern Anim gCameraMotion;
extern void *gCameraAuxBuffer;
extern Instance gCamera;
extern s32 gUnderwater;
extern Block75F58 gSlotActorSaveRecord;
extern u8 gCameraLevelKind;
extern Vec D_8007BDA8, gPrevCameraPos;
extern IVec gAimTargets, gExternalMotion, gMotionImpulse;
extern s32 gPendingCameraShotEntry;
extern u8 gCameraObjectEnabled;
extern s32 gPrevAimTargetPos, gApproachActor;
extern struct { s32 x, y; } D_8007BE98;
extern Save gEffectState;
extern u8 D_8007DB79, gGameMode, D_8007DC05;

void *mem_block_alloc_zeroed(s32, s32, s32);
s32 lookup_texture_entry(void *, s16);
void update_object_rotation_matrix(Instance *);
void evaluate_animation_set(Instance *, Anim *);
void register_object_records_in_texture_table(void *);
void start_motion(Instance *, Anim *, s32, s32, s32, s32);
void clone_array_from_model_to_motion(Model *, Anim *);
u8 task_is_active(s32);
void update_water_effects(void);
void set_flag(s32);
void update_camera_room_at_position(f32, f32, f32);
void update_camera_underwater_state(f32, f32, f32);
void update_camera_texture(s32);
void spawn_camera_attached_objects(void);
void load_camera_model(void);
void update_underwater_effect_channel(void);
void set_active_model(s32, s32, s32);

/**
 * Initialises the camera for the current level: picks its model/texture bank and starting view,
 * allocates its motion buffers and camera joint table, resets aim/motion/contact state, and spawns
 * attached objects. Called from step_camera_state when a level (or view) is set up.
 */
void init_camera(void)
{
    s32 i, j;
    s16 index;
    Slot *slot;

    gCameraLevelKind = gLevels[gLevelId].kind;
    if (gLevelId == 8 && D_21A15C[gEffectTableIndex].kind == 0x10) {
        gCamera.pos.x = 21586.0f;
        gCamera.pos.y = 2763.0f;
        gCamera.pos.z = -2300.0f;
    }
    if (gLevels[gLevelId].kind == 0) gCameraViewIndex = 1;
    else gCameraViewIndex = 0;
    gObjectTypeTable.m8 = &gCamera;
    gObjectTypeTable.mC = &gCameraMotion;
    gObjectTypeTable.m1C = &gCamera;
    gObjectTypeTable.m20 = &gCameraMotion;
    register_object_records_in_texture_table(D_800374B4);
    gAltViewActive = 0;
    gCamera.anim = &gCameraMotion;
    gCameraMotion.m30 = gCameraMotionTable;
    gCameraMotion.m34 = D_800374B4;
    gCameraMotion.m0 = gCameraMotion.m2 = gCameraMotion.m4 = -1;
    gCameraMotion.m1E = gCameraMotion.m20 = gCameraMotion.m22 = -1;
    start_motion(&gCamera, &gCameraMotion, 1, 0xA, 0, 2);
    gUnderwater = 0;
    if (gLevels[gLevelId].kind == 0) {
        gCameraObjectEnabled = 0;
        index = gCameraViewTable[gCameraViewIndex].index;
        gMotionAccum.flags = 0;
    } else {
        gCameraObjectEnabled = 1;
        spawn_camera_attached_objects();
        if (gCameraViewTable[gCameraViewIndex].index != -1) index = gCameraViewTable[gCameraViewIndex].index;
        else index = gCameraTextureBankIndices[D_8007DB79];
        gMotionAccum.flags = gCameraTextureFlagValues[D_8007DB79];
        if (gMotionAccum.flags & 1) set_flag(0x40);
        if (gMotionAccum.flags & 2) set_flag(0x41);
        if (gMotionAccum.flags & 4) set_flag(0x42);
        if (gMotionAccum.flags & 8) set_flag(0x43);
    }
    D_80045438 = gCamera.m34;
    gCamera.m68 = 0;
    gCamera.m30 = 1.0f;
    if (gLevelId == 0x10 && (task_is_active(0x10) + task_is_active(0x11) + task_is_active(0x1C) == 3 || gGameMode == 4)) {
        if (gCameraViewIndex < 2) {
            index = 5;
            gCameraObjectEnabled = 0;
            gCameraLevelKind = 0;
        }
    }
    gCamera.model = mem_block_alloc_zeroed(0x8D40, 2, 0);
    gCameraAuxBuffer = mem_block_alloc_zeroed(0xA28, 2, 0);
    gCamera.m80 = lookup_texture_entry(gTextureArchive, index);
    load_camera_model();
    if (gLevels[gLevelId].kind == 1 && D_8007DC05 != 0) update_camera_texture(0);
    gCameraMotion.count = *gCameraMotion.m48;
    gCameraMotion.m40 = mem_block_alloc_zeroed(gCameraMotion.count * 0x40, 2, 0);
    gCameraMotion.m44 = mem_block_alloc_zeroed(gCameraMotion.count * 0x30, 2, 0);
    D_80072BE4 = 3;
    D_80072BE0 = 2;
    D_80072BDC = 1;
    D_80072C14 = 0xA;
    D_80072BF8 = 0xB;
    D_80072C08 = 0xC;
    D_80072BCC = 0xD;
    D_80072C0C = 6;
    D_80072BF4 = 7;
    D_80072C00 = 8;
    D_80072BC8 = 9;
    gCameraTargetIndex = 4;
    gCameraMotionJointIndex = 5;
    D_80072BD8 = 0;
    D_80072BF0 = 0x12;
    D_80072C10 = 0x13;
    D_80072BD4 = 0x14;
    D_80072BC4 = 0x15;
    D_80072BE8 = 0xE;
    D_80072C04 = 0xF;
    D_80072BD0 = 0x10;
    D_80072BC0 = 0x11;
    clone_array_from_model_to_motion(gCamera.model, &gCameraMotion);
    gCamera.m7E |= 0xC;
    update_object_rotation_matrix(&gCamera);
    gCameraMotion.m0 = -1;
    gCameraMotion.m2 = -1;
    start_motion(&gCamera, &gCameraMotion, 0, 0xA, 0, 2);
    evaluate_animation_set(&gCamera, &gCameraMotion);
    set_active_model(gObjectList, gCamera.room, 1);
    update_camera_room_at_position(gCamera.pos.x, gCamera.pos.y, gCamera.pos.z);
    update_camera_underwater_state(gCamera.pos.x, gCamera.pos.y, gCamera.pos.z);
    if (gEffectState.m23 == 0) {
        update_water_effects();
        update_underwater_effect_channel();
    }
    if (gLevelId == 0x14 || gEffectState.m8D == 0) {
        gSlotActorSaveRecord.m4 = -1;
        gSlotActorSaveRecord.m6 = -1;
        gSlotActorSaveRecord.m8 = -1;
        gSlotActorSaveRecord.mA = -1;
    }
    gPrevAimTargetPos = 0;
    D_8007BE98.x = D_8007BE98.y = 0;
    gAimTargets.x = gAimTargets.y = 0;
    gAimTargets.z = 0;
    gCamera.rot.x = 0.0f;
    gCamera.rot.y = 0.0f;
    gCamera.rot.z = 0.0f;
    D_8007BDA8 = gCamera.rot;
    gPrevCameraPos = gCamera.pos;
    gActorSlots.f18 = 0;
    gActorSlots.f08 = 0;
    gActorSlots.f00 = 0;
    gActorSlots.f10 = 0;
    gActorSlots.f0C = 0;
    gActorSlots.f1C = 0;
    gActorSlots.f04 = -1;
    gActorSlots.f14 = -1;
    D_80044E80 = 0;
    gContactEntryCount = 0;
    gCamera.model->m12 = 0x82;
    gExternalMotionActive.m0 = 0;
    for (i = 0; i < 15; i++) {
        slot = &gContacts[i];
        for (j = 0; j < 5; j++) {
            slot->slots[j].value = -1;
            slot->m16 = 0;
        }
    }
    if (gTransitionRadiusSq != -1.0f) D_80044E8C = 1;
    else D_80044E8C = 0;
    gExternalMotion.x = 0;
    gExternalMotion.y = 0;
    gExternalMotion.z = 0;
    gMotionImpulse.x = 0;
    gMotionImpulse.y = 0;
    gMotionImpulse.z = 0;
    gApproachActor = 0;
    gPendingCameraShotEntry = 0;
    gCamera.m78 = (gCamera.m78 & 0xFFF8) | 2;
    D_80075510->m8 = &gCamera;
    if (gLevels[gLevelId].kind == 2) gCamera.room = -1;
}
