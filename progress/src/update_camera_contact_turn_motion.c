typedef struct { char pad[4]; s16 f4; char pad2[0x2A]; char *p30; } G;
s32 start_motion(void *, void *, s32, s32, s32, s32);
void apply_camera_input_to_axes(void);
void check_contact_vertices_for_camera_motion(void);
void update_camera_underwater_motion(void);
extern s32 gInputHeld;
extern f32 gMotionAccumY;
extern s16 gContactsActiveFlag;
extern f32 gCameraInputAxisRateY;
extern G gCameraMotion;
extern char gCamera[];

/**
 * Per-frame camera handler (one of the table-driven camera motion modes, sibling of
 * update_camera_fall_and_turn_motion): clears the two words at gCameraMotion.p30+0x410/+0x40C, and
 * while gContactsActiveFlag is set checks the camera contact vertices and, unless slot-2 motion
 * (gCameraMotion.f4) is already 0x14, starts slot-2 turn motion 0x15 (held input bit 2, duration 0xA)
 * or 0x16 (duration 0x14). Held input bit 0x80 then seeds the Y motion accumulator from
 * gCameraInputAxisRateY, and the input axes and underwater motion are applied.
 */
void update_camera_contact_turn_motion(void) {
    *(s32 *)(gCameraMotion.p30 + 0x410) = 0;
    *(s32 *)(gCameraMotion.p30 + 0x40C) = 0;
    if (gContactsActiveFlag != 0) {
        check_contact_vertices_for_camera_motion();
        if (gCameraMotion.f4 != 0x14) {
            if (gInputHeld & 2) {
                start_motion(gCamera, &gCameraMotion, 0x15, 0xA, 0xA, 2);
            } else {
                start_motion(gCamera, &gCameraMotion, 0x16, 0xA, 0x14, 2);
            }
        }
    }
    if (gInputHeld & 0x80) {
        gMotionAccumY = gCameraInputAxisRateY;
    }
    apply_camera_input_to_axes();
    update_camera_underwater_motion();
}

