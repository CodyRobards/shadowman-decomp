typedef struct { f32 x, y, z, w; } ContactPoint;
typedef struct { u8 pad[0x1C]; ContactPoint *points; } ContactModel;
typedef struct { u8 pad[8]; u16 index; } ContactItem;
typedef struct { u8 pad[0x34]; f32 matrix[9]; u8 rest[0x30]; s32 transform; } ContactObject;
typedef struct { ContactModel *model; ContactObject *object; ContactItem *item; } ContactSlot;
typedef struct { u8 pad[0x16]; s16 active; u8 pad2[4]; ContactSlot slots[5]; } ContactState;
typedef struct { f32 x, y, z; } ContactVec;
extern ContactState gContacts;
extern ContactModel *gActiveModel;

/**
 * Contact test for camera motion: while the contact state is active, walk
 * its five slots. Each slot names a model point (through its item's index
 * into the model's points) and an object; the point's Y coordinate (through
 * the object's 3x3 matrix when the object is transformed, raw otherwise)
 * is compared against the threshold constant. Returns 1 as soon as any
 * point is below the threshold, and 0 when the test is inactive, a slot
 * has no model/item, or no point is below it.
 */
s32 any_contact_point_below_threshold(void)
{
    s32 slotIndex;
    if (gContacts.active) {
        f32 yThreshold;
        slotIndex = 0;
        (void)&yThreshold;
        yThreshold = *(f32 *)0x218498;
        for (; slotIndex < 5; slotIndex++) {
            ContactVec transformedPoint;
            ContactPoint *contactPoint;
            ContactModel *slotModel = gContacts.slots[slotIndex].model;
            ContactItem *slotItem;
            ContactObject *slotObject;
            if (slotModel == (ContactModel *)-1)
                return 0;
            slotItem = gContacts.slots[slotIndex].item;
            if (!slotItem)
                return 0;
            gActiveModel = slotModel;
            contactPoint = &slotModel->points[slotItem->index];
            slotObject = gContacts.slots[slotIndex].object;
            if (slotObject) {
                if (!slotObject->transform) {
                    if (contactPoint->y < yThreshold)
                        return 1;
                } else {
                    f32 *matrix;
                    f32 pointX, pointY, pointZ;
                    contactPoint = &(gActiveModel = gContacts.slots[slotIndex].model)->points[slotItem->index];
                    if (!contactPoint)
                        continue;
                    matrix = gContacts.slots[slotIndex].object->matrix;
                    pointX = contactPoint->x;
                    pointY = contactPoint->y;
                    pointZ = contactPoint->z;
                    transformedPoint.x = pointX * matrix[0] + pointY * matrix[1] + pointZ * matrix[2];
                    transformedPoint.y = pointX * matrix[3] + pointY * matrix[4] + pointZ * matrix[5];
                    transformedPoint.z = pointX * matrix[6] + pointY * matrix[7] + pointZ * matrix[8];
                    if (transformedPoint.y < yThreshold)
                        return 1;
                }
            }
        }
    }
    return 0;
}
