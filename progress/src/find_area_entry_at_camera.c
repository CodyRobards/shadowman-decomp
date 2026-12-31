typedef struct { s32 x, y, z; } V3i;
typedef struct { char pad0[0x24]; f32 x, y, z; char pad30[0x41]; s8 currentAreaId; } G;
typedef struct { char pad0[0x18]; f32 rotX, rotY, rotZ; V3i pos; } T;
typedef struct { char pad0[8]; T *transform; } H;
typedef struct { char pad0[0xC]; s32 objectId; char bounds[1]; } Obj;
typedef struct { V3i pos; f32 angle; u16 value; s16 team; s16 slotIndex; s16 pad; Obj *object; } Ent;
typedef struct Node { struct Node *next; struct Node *prev; Ent *entry; } Node;
s32 point_inside_box(f32, f32, f32, void *);
void move_node_to_team_list(void *, s32);
extern Node **D_8002D494;
extern G gCamera;
extern H *D_8004EC90[];
extern u8 gAreaEntrySlotClaimedFlags[];
extern u16 gAreaEntrySlotIds[];
extern u8 D_8007AFA4, D_8007AFE2;

/**
 * Walks the entry list pointed to by D_8002D494 looking for an entry whose
 * object's bounding box contains the camera position (its Y raised by the
 * float at the absolute address 0x101F60). On the first match, slots 0 and 2
 * (gated by D_8007AFA4 / D_8007AFE2) copy the entry position and yaw into
 * the slot transform and move the node to the entry's team list; the entry
 * value is then cached per-slot and returned. Returns 0xFFFF if no entry
 * contains the camera.
 */
s32 find_area_entry_at_camera(void) {
    Node *listNode;
    Ent *entry;
    Obj *object;

    if (D_8002D494 != 0) {
        for (listNode = *D_8002D494; listNode != 0; listNode = listNode->next) {
            entry = listNode->entry;
            if (entry != 0) {
                object = entry->object;
                if (object != 0 && object->objectId == gCamera.currentAreaId) {
                    if (D_8004EC90[entry->slotIndex] != 0 && gAreaEntrySlotClaimedFlags[entry->slotIndex] == 0 &&
                        point_inside_box(gCamera.x, gCamera.y + *(f32 *)0x101F60, gCamera.z, object->bounds)) {
                        if ((entry->slotIndex == 0 && D_8007AFE2 == 0) || (entry->slotIndex == 2 && D_8007AFA4 == 0)) {
                            T *transform = D_8004EC90[entry->slotIndex]->transform;
                            transform->pos = entry->pos;
                            transform->rotX = 0;
                            transform->rotY = entry->angle;
                            transform->rotZ = 0;
                            move_node_to_team_list(D_8004EC90[entry->slotIndex], entry->team);
                        }
                        gAreaEntrySlotIds[entry->slotIndex] = entry->value;
                        return entry->value;
                    }
                }
            }
        }
    }
    return 0xFFFF;
}
