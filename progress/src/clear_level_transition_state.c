typedef struct { s32 x, y, z; } IntVec3;
typedef struct { s32 state; s32 pad04[2]; IntVec3 savedPosition; s32 field18; } TransitionLink;
typedef struct { char pad00[0x24]; IntVec3 position; char pad30[0x3C]; TransitionLink *linked; } TransitionObject;
extern TransitionObject *D_80072CAC;
extern s32 *D_80072D10;
extern s32 gLevelId;
extern s8 gAreaId;

/**
 * Resets the level-transition state for the transition levels (6-8
 * and 10) when entered at area 1, called from setup_level_scene
 * right after the level camera is placed: clears the current
 * transition state's first word (*D_80072D10, the pointer set up by
 * the transition-state machine in update_camera_level_transition_slide) and, if the global
 * transition object D_80072CAC is present, zeroes its linked object's
 * state/field18 words and snaps the object's position to the linked
 * object's savedPosition.
 */
void clear_level_transition_state(void) {
    if ((((u32)(gLevelId - 6) < 3U) || (gLevelId == 0xA)) && (gAreaId == 1)) {
        s32 *currentState = D_80072D10;
        TransitionObject *object = D_80072CAC;
        *currentState = 0;
        if (object != NULL) {
            TransitionLink *linked = object->linked;
            linked->field18 = 0;
            linked->state = 0;
            object->position = linked->savedPosition;
        }
    }
}
