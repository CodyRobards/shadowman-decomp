typedef struct { f32 x, y, z, w; } ContactPoint;
typedef struct { u8 pad00; u8 flags; u8 pad02[6]; u16 index; } ContactEntry;
typedef struct { u8 pad00[0x1C]; ContactPoint *points; } ContactModel;
typedef struct { u8 pad00[0x34]; f32 m[3][3]; u8 pad58[0x30]; s32 matrixMode; } ContactMatrixObj;
typedef struct { ContactModel *model; ContactMatrixObj *obj; ContactEntry *entry; } ContactSlot;
typedef struct { u8 pad00[0x16]; s16 count; u8 pad18[4]; ContactSlot slots[5]; u8 pad58[0xB0]; } ContactGroup;
typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad00[0x14]; s32 eventFlags; } MotionAccumRec;
extern ContactGroup gContacts[2];
extern MotionAccumRec gMotionAccum;
extern char gCameraMotion[];
extern char gCamera[];
extern ContactModel *gActiveModel;
extern s32 gUnderwater;
s32 sound_effect_suppression_active(void);
s32 func_80109DB4(s32);
s32 start_motion(void *, void *, s32, s32, s32, s32);
void call_effect_channel_handler(s32, s32);
s32 spawn_effect_actor(f32, void *, s32, s32);
s32 spawn_effect_once(s32, s32);

/**
 * Checks the camera's contact slots and spawns contact effects, returning 0
 * when sweep-motion callers should start camera motion 0x12. It returns 0
 * immediately while underwater, and 0 when a group-0 contact point - raw, or
 * transformed by its object's matrix - lies below y = -0.8. For a group-1
 * contact whose entry has flag 0x20, it either records one-shot effects at
 * camera-motion points 9, 0xD, 7 and 0xB (when the motion-accumulator event
 * flag's low bit is set), or dispatches effect-channel handler 1 with -1000,
 * spawns actor effects scaled 30/30/15/15 at those points, starts motion
 * 0x12 and returns 1. Otherwise it returns 1.
 */
s32 update_contact_camera_effects(void)
{
  s32 slotIndex;
  ContactPoint *contactPoint;
  ContactEntry *entryInfo;
  ContactMatrixObj *matrixObj;
  Vec3 transformedPoint;
  f32 *transformedPtr;
  f32 *matrixFlat;
  f32 pointX, pointY, pointZ;
  ContactGroup *contactGroup;

  if (gUnderwater != 0) {
    return 0;
  }
  if (gContacts[0].count != 0) {
    for (slotIndex = 0; slotIndex < 5; slotIndex++) {
      if (gContacts[0].slots[slotIndex].model == (ContactModel *) -1) {
        break;
      }
      entryInfo = gContacts[0].slots[slotIndex].entry;
      if (entryInfo == NULL) {
        break;
      }
      gActiveModel = gContacts[0].slots[slotIndex].model;
      contactPoint = &gActiveModel->points[entryInfo->index];
      if (gContacts[0].slots[slotIndex].obj != NULL) {
        if (gContacts[0].slots[slotIndex].obj->matrixMode == 0) {
          if (contactPoint->y < -0.8f) {
            return 0;
          }
        } else {
          gActiveModel = gContacts[0].slots[slotIndex].model;
          contactPoint = &gActiveModel->points[entryInfo->index];
          if (contactPoint != NULL) {
            pointX = contactPoint->x;
            pointY = contactPoint->y;
            pointZ = contactPoint->z;
            matrixFlat = gContacts[0].slots[slotIndex].obj->m[0];
            transformedPtr = &transformedPoint.x;
            transformedPoint.x = pointX * matrixFlat[0] + pointY * matrixFlat[1] + pointZ * matrixFlat[2];
            transformedPtr[1] = pointX * matrixFlat[3] + pointY * matrixFlat[4] + pointZ * matrixFlat[5];
            transformedPtr[2] = pointX * matrixFlat[6] + pointY * matrixFlat[7] + pointZ * matrixFlat[8];
            if (transformedPoint.y < -0.8f) {
              return 0;
            }
          }
        }
      }
    }
  }
  if (gContacts[1].count != 0) {
  contactGroup = &gContacts[1];
    for (slotIndex = 0; slotIndex < 5; slotIndex++) {
      if (contactGroup->slots[slotIndex].model == (ContactModel *) -1) {
        return 1;
      }
      entryInfo = contactGroup->slots[slotIndex].entry;
      if (entryInfo == NULL) {
        return 1;
      }
      if (entryInfo->flags & 0x20) {
        if (gMotionAccum.eventFlags & 1) {
          spawn_effect_once(1, 9);
          spawn_effect_once(1, 0xD);
          spawn_effect_once(1, 7);
          spawn_effect_once(1, 0xB);
        } else {
          if (sound_effect_suppression_active() == 0) {
            call_effect_channel_handler(1, -1000);
            func_80109DB4(0);
          }
          spawn_effect_actor(30.0f, gCameraMotion, 9, 0);
          spawn_effect_actor(30.0f, gCameraMotion, 0xD, 0);
          spawn_effect_actor(15.0f, gCameraMotion, 7, 0);
          spawn_effect_actor(15.0f, gCameraMotion, 0xB, 0);
          start_motion(gCamera, gCameraMotion, 0x12, 0xA, 0x28, 2);
          return 1;
        }
      }
    }
    return 1;
  }
  return 1;
}
