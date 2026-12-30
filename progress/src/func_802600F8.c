extern s32 gActorSlots[];
extern s16 gMenuEntries[][16];
extern char gCameraMotion[];
extern char gCamera[];
s32 start_motion();
s32 set_slot_actor();

void func_802600F8(s32 arg0) {
    s32 i;
    for (i = 0; i < 0x1E; i++) {
        if (gMenuEntries[i][0] == 7) {
            if (arg0 == 0 && gActorSlots[5] == 7) {
                start_motion(gCamera, gCameraMotion, -1, 10, 0x28, 0);
            } else if (arg0 == 1 && gActorSlots[1] == 7) {
                start_motion(gCamera, gCameraMotion, -1, 10, 0x28, arg0);
            } else {
                set_slot_actor(7, arg0);
            }
            return;
        }
    }
}

