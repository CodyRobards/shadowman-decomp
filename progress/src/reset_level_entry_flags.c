extern signed char D_8007AFE1;
extern signed char D_8007AFE0;
s32 move_node_to_team_list();
s32 find_kind1_node_by_id();
extern char gAreaEntrySlotClaimedFlags[];
extern s32 gLevelId;
extern s8 D_8007AFA4;
extern s8 D_8007AFBC;
extern s8 D_8007AFE2;
extern s8 gAimYawLimits;

/**
 * Re-arms the level-entry state when a level is (re)entered in place
 * (called from setup_level_scene and from process_pending_level_transition's
 * same-level branch). Sets the aim-yaw-limits flag and the four flag bytes
 * reset_level_globals also sets (D_8007AFA4 gates area-entry slot 2 and
 * D_8007AFE2 slot 0 in find_area_entry_at_camera; D_8007AFBC selects the
 * level-1 music sting in update_level_music), clears the six area-entry slot
 * claimed flags so entries can trigger again, and clears D_8007AFE0 (the
 * levels 3/0x13 rotation-sound suppression flag read by
 * start_object_rotation). On levels 3 and 0x13 it also moves the kind-1
 * node with id 0x1F to team list 0x10.
 */
void reset_level_entry_flags(void) {
    s32 specialNode;
    s32 slotIndex;

    slotIndex = 6;
    gAimYawLimits = 1;
    D_8007AFA4 = 1;
    D_8007AFBC = 1;
    D_8007AFE2 = 1;
    D_8007AFE1 = 1;
    do {
        slotIndex -= 1;
        *(slotIndex + gAreaEntrySlotClaimedFlags) = 0;
    } while (slotIndex != 0);
    D_8007AFE0 = 0;
    if ((gLevelId == 3) || (gLevelId == 0x13)) {
        specialNode = find_kind1_node_by_id(0x1F);
        if (specialNode != 0) {
            move_node_to_team_list(specialNode, 0x10);
        }
    }
}
