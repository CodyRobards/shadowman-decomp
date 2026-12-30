typedef struct { f32 x; f32 y; f32 z; } CameraTargetOffsetVec;
typedef struct { s32 slotActorId; s32 targetActorId; u8 slotIndex; u8 pad_9[3]; CameraTargetOffsetVec targetOffset; s32 motionId; f32 aimConeHalfAngle; f32 yawOffset; } SlotCameraTargetRecord;
extern CameraTargetOffsetVec gCameraTargetOffset;
extern s32 gActorSlots[];
extern s32 **gObjectListHeads;
extern f32 gAimConeHalfAngle;
extern s32 gCameraTargetFound;
extern s32 gCameraTargetActorId;
extern SlotCameraTargetRecord gSlotCameraTargetRecords[];
extern u8 gCameraMotion[];
extern s8 gCamera[];
extern f32 gCameraTargetYawOffset;
extern u8 D_2C1034[];
void invoke_callback_on_flagged_objects(s32, s32, void *);
void start_motion(void *, void *, s32, s32, s32, s32);

/**
 * Loads the second actor slot's camera-target settings: scans the 14 slot
 * camera records for the one whose slotIndex is 1 (second slot) and whose
 * slotActorId matches the actor id currently in slot 1 (gActorSlots[5]), then
 * copies that record's target actor id, offset vector, aim-cone half angle
 * and yaw offset into the camera-target globals. It walks the current object
 * list invoking trigger_target_camera (the callback at D_2C1034) on entries
 * flagged with 2; if that sets gCameraTargetFound and startMotion is set, it
 * starts the record's motionId in motion slot 2 (frame 0xA, argument 0x28).
 */
void load_second_slot_actor(s32 startMotion) {
    u32 i;
    SlotCameraTargetRecord *record;

    for (i = 0; i < 0xE; i++) {
        record = &gSlotCameraTargetRecords[i];
        if (record->slotIndex == 1 && gActorSlots[5] == record->slotActorId) {
            gCameraTargetFound = 0;
            gCameraTargetActorId = record->targetActorId;
            gCameraTargetOffset = record->targetOffset;
            gAimConeHalfAngle = record->aimConeHalfAngle;
            gCameraTargetYawOffset = record->yawOffset;
            invoke_callback_on_flagged_objects(((struct { s32 m; } *)gObjectListHeads[gCamera[0x71]])->m, 2, D_2C1034);
            if (gCameraTargetFound != 0 && startMotion != 0) {
                start_motion(gCamera, gCameraMotion, record->motionId, 0xA, 0x28, 2);
            }
        }
    }
}
