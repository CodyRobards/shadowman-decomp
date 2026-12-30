typedef struct { u8 pad0[2]; u8 categoryId; } CameraContactConfig;
typedef struct { u8 pad0[0x88]; void *subObject; } CameraContactObject;
typedef struct { s32 modelData; CameraContactObject *object; CameraContactConfig *config; } CameraContactSlot;
typedef struct { s32 active; char pad4[0x12]; s16 count; s32 unk18; CameraContactSlot slots[5]; } CameraContactGroup;
typedef struct { char pad0[0x14]; s32 flags; } MotionAccumFlags;
typedef struct { char pad0[7]; u8 stateByte7; } EffectStateByte7;
extern CameraContactGroup gContacts;
extern MotionAccumFlags gMotionAccum;
extern EffectStateByte7 gEffectState;
extern u8 gContactCategoryTable[];
extern u8 gCameraPos[];
void spawn_effect_once(s32, s32);
void add_camera_shake(f32, void *, s32, s32);

/**
 * Reacts to a category-0xA contact in the first camera-contact group:
 * scans its five slots for one with a contacted object that has no
 * sub-object (+0x88) and whose config categoryId maps to category 0xA
 * in gContactCategoryTable. If the motion-accumulator flag bit 1 is
 * set, spawns the one-shot effects for motion slots 0x10 and 0x14;
 * otherwise, while effect-state byte 7 is clear, shakes the camera
 * (kind 9, focused on contact 0).
 */
void react_to_contact_category(void) {
    s32 slotIndex;
    CameraContactGroup *group = &gContacts;

    for (slotIndex = 0; slotIndex < 5; slotIndex++) {
        if (group->count != 0 && group->active != 0) {
            if (group->slots[slotIndex].modelData == -1 || group->slots[slotIndex].config == 0) {
                break;
            }
            if (group->slots[slotIndex].object != 0 && group->slots[slotIndex].object->subObject == 0
                && gContactCategoryTable[group->slots[slotIndex].config->categoryId] == 0xA) {
                if (gMotionAccum.flags & 2) {
                    spawn_effect_once(2, 0x10);
                    spawn_effect_once(2, 0x14);
                } else if (gEffectState.stateByte7 == 0) {
                    add_camera_shake(*(f32 *)0x218174, gCameraPos, 9, 0x16);
                }
                break;
            }
        }
    }
}
