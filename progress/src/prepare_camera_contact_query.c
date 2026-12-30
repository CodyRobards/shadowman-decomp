typedef struct {
    f32 x, y, z;
} SweepVec;

typedef struct {
    u8 pad00[4];
    s16 motionType;
    u8 pad06[0x16];
    u16 motionModeFlags;
    u8 pad1E[4];
    s16 secondaryType;
    u8 pad24[0x0C];
    s32 modeRecordTable;
    u8 pad34[0x0C];
    s32 cameraTargetTable;
} CameraMotionView;

typedef struct {
    s32 slot0Enabled;
    u8 pad04[0x54];
    s32 slot1Enabled;
    u8 pad5C[0x54];
    s32 slot2Enabled;
    u8 padB4[0x54];
    s32 slot3Enabled;
    u8 pad10C[0x54];
    s32 slot4Enabled;
    u8 pad164[0x54];
    s32 slot5Enabled;
    u8 pad1BC[0x54];
    s32 slot6Enabled;
    u8 pad214[0x54];
    s32 slot7Enabled;
    u8 pad26C[0x54];
    s32 slot8Enabled;
    u8 pad2C4[0x54];
    s32 slot9Enabled;
    u8 pad31C[0x54];
    s32 slot10Enabled;
    u8 pad374[0x54];
    s32 slot11Enabled;
    f32 slot11VecX;
    f32 slot11VecY;
    f32 slot11VecZ;
    u8 pad3D8[0x48];
    s32 slot12Enabled;
    u8 pad424[0x54];
    s32 slot13Enabled;
    u8 pad47C[0x54];
    s32 slot14Enabled;
} ContactSlotsView;

typedef struct {
    u8 pad00[0x0C];
    f32 previousX;
    f32 previousY;
    f32 previousZ;
    u8 pad18[0x0C];
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    u8 pad30[4];
    f32 matrix00;
} CameraView;

typedef struct {
    u8 pad00[4];
    f32 currentX;
    f32 currentY;
    f32 currentZ;
    f32 previousX;
    f32 previousY;
    f32 previousZ;
    f32 sweepExpand;
} CameraSweepView;

typedef struct {
    u8 pad00[8];
    s32 slotAActive;
    u8 pad0C[0x0C];
    s32 slotBActive;
} ActorSlotsView;

void reset_contact_entry_count(void);
s32 begin_contact_query(SweepVec *, f32);
s32 gather_sphere_contacts(SweepVec *, f32);
void transform_vec3(f32 *, f32 *, void *);

extern CameraMotionView gCameraMotion;
extern ContactSlotsView gContacts;
extern s32 D_80044F60;
extern CameraSweepView gCameraSweep;
extern s32 gCameraMotionJointIndex;
extern CameraView gCamera;
extern s32 gUnderwater;
extern f32 D_8007BDDC;
extern SweepVec D_8007BE20;
extern s32 D_8007BED4;
extern ActorSlotsView gActorSlots;

/**
 * Prepares the camera contact query for this frame. Copies the enabled
 * flags for the fifteen contact slots from the camera-motion mode record,
 * with a few camera modes suppressing individual slots, and fills slot 11
 * with the camera-space offset to the current target when underwater (or
 * when mode flag bit 2 is set). It then builds a sphere around the camera
 * (centred on the camera position plus the sweep expansion along each
 * axis), gathers the objects inside it, and records the current and
 * previous camera positions in the sweep state used afterwards.
 */
void prepare_camera_contact_query(void)
{
    CameraMotionView *motion;
    ContactSlotsView *contacts;
    CameraView *camera;
    CameraSweepView *sweep;
    SweepVec *sphereCentre;
    f32 targetOffset[4];
    f32 transformedOffset[4];
    SweepVec sphereOffset;
    f32 unused_a1_2;
    f32 unused_ft0;
    f32 offsetComponent;
    s32 temp_v0;
    s32 sharedBit8;
    u16 modeFlags;
    void *targetBase;

    modeFlags = *(u16 *)((gCameraMotion.motionType * 0x38) + gCameraMotion.modeRecordTable + 0x34);
    gContacts.slot0Enabled = modeFlags & 1;
    gContacts.slot1Enabled = modeFlags & 2;
    gContacts.slot2Enabled = modeFlags & 4;
    if ((gCameraMotion.secondaryType == 0x40) || (gCameraMotion.secondaryType == 0x4A) || (gCameraMotion.secondaryType == 0x49)) {
        D_80044F60 = 0;
    }
    motion = &gCameraMotion;
    if ((u32)((u16)motion->secondaryType - 0x17) < 3U) {
        D_80044F60 = 0;
    }
    contacts = &gContacts;
    sharedBit8 = modeFlags & 8;
    contacts->slot3Enabled = sharedBit8;
    contacts->slot4Enabled = modeFlags & 0x10;
    contacts->slot5Enabled = modeFlags & 0x20;
    temp_v0 = modeFlags & 0x40;
    contacts->slot6Enabled = temp_v0;
    contacts->slot7Enabled = temp_v0;
    contacts->slot8Enabled = temp_v0;
    contacts->slot9Enabled = temp_v0;
    contacts->slot10Enabled = modeFlags & 0x100;
    contacts->slot3Enabled = sharedBit8;
    contacts->slot12Enabled = modeFlags & 0x400;
    contacts->slot13Enabled = sharedBit8;
    contacts->slot14Enabled = modeFlags & 0x800;
    if ((u32)((u16)motion->motionType - 0x17) < 3U) {
        contacts->slot13Enabled = 0;
    }
    D_8007BED4 = 0;
    if (!((gUnderwater == 0) && !(motion->motionModeFlags & 4))) {
        contacts->slot11Enabled = 1;
        targetBase = (void *)((gCameraMotionJointIndex << 6) + motion->cameraTargetTable);
        targetOffset[0] = ((f32 *)targetBase)[9] - gCamera.positionX;
        targetOffset[1] = ((f32 *)targetBase)[10] - gCamera.positionY;
        targetOffset[2] = ((f32 *)targetBase)[11] - gCamera.positionZ;
        transform_vec3(targetOffset, transformedOffset, &gCamera.matrix00);
        contacts->slot11VecX = transformedOffset[0];
        contacts->slot11VecY = transformedOffset[1];
        contacts->slot11VecZ = transformedOffset[2];
    } else {
        contacts->slot11Enabled = 0;
    }
    if ((gActorSlots.slotAActive != 0) && (gActorSlots.slotBActive != 0)) {
        gContacts.slot2Enabled = 0;
        gContacts.slot10Enabled = 0;
    }
    reset_contact_entry_count();
    sweep = &gCameraSweep;
    camera = &gCamera;
    sphereCentre = &D_8007BE20;
    offsetComponent = sweep->sweepExpand * *(f32 *)0x217FA0;
    sphereOffset.x = offsetComponent;
    sphereOffset.y = offsetComponent;
    sphereOffset.z = offsetComponent;
    sphereCentre->x = camera->positionX + sphereOffset.x;
    sphereCentre->y = camera->positionY + sphereOffset.y;
    sphereCentre->z = camera->positionZ + sphereOffset.z;
    D_8007BDDC = __builtin_sqrtf(sphereOffset.x * sphereOffset.x + sphereOffset.y * sphereOffset.y + sphereOffset.z * sphereOffset.z) + *(f32 *)0x217FA4;
    begin_contact_query(sphereCentre, D_8007BDDC);
    gather_sphere_contacts(sphereCentre, D_8007BDDC);
    sweep->currentX = camera->positionX;
    sweep->currentY = camera->positionY;
    sweep->currentZ = camera->positionZ;
    sweep->previousX = camera->previousX;
    sweep->previousY = camera->previousY;
    sweep->previousZ = camera->previousZ;
}
