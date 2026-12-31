extern char D_2181EC[];
extern s32 gInputHeld;
extern s32 gInputPressed;
extern s32 D_800458F0;
extern s32 D_80045C40;
void update_camera_main(void);
void init_camera(void);
void debug_trace_stub(char *, ...);

/**
 * Steps the camera on its state field (word 0xB of the holder):
 * state 0 calls the empty logging stub, init_camera() and advances
 * to state 2; state 1 saves the real held/pressed input, replaces
 * held with D_80045C40 when D_800458F0 is set (else 0) and clears
 * pressed, runs update_camera_main(), then restores the real input;
 * state 2 simply runs update_camera_main() with the real input.
 */
void step_camera_state(s16 *stateHolder) {
    s32 savedHeld, savedPressed;
    switch (stateHolder[0xB]) {
    case 0:
        debug_trace_stub(D_2181EC);
        init_camera();
        stateHolder[0xB] = 2;
        break;
    case 1:
        savedHeld = gInputHeld;
        savedPressed = gInputPressed;
        if (D_800458F0 != 0) {
            gInputHeld = D_80045C40;
        } else {
            gInputHeld = 0;
        }
        gInputPressed = 0;
        update_camera_main();
        gInputHeld = savedHeld;
        gInputPressed = savedPressed;
        break;
    case 2:
        update_camera_main();
        break;
    }
}
