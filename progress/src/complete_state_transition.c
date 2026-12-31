struct B { s32 p0; s32 x; };
struct S { s32 p0; s32 flags; s32 state; s32 c; struct B *b; };
struct T { char pad[0x16]; s16 h; };
extern struct T *D_80075510;

/**
 * Finishes a timed state's transition: sets state to 4 when the linked object's word at +4 is 2, or
 * when it is 0 (then back to 0 if flag bit 0 is set). Flag bit 1 also sets the global at D_80075510
 * (+0x16) to 2, and clearing bit 0 zeroes the word at +0xC.
 */
void complete_state_transition(struct S *stateObj) {
    s32 linkedState = stateObj->b->x;
    if (linkedState == 2) {
        stateObj->state = 4;
    } else if (linkedState == 0) {
        stateObj->state = 4;
        if (stateObj->flags & 1) {
            stateObj->state = 0;
        }
    }
    if (stateObj->flags & 2) {
        D_80075510->h = 2;
    }
    if (!(stateObj->flags & 1)) {
        stateObj->c = 0;
    }
}

