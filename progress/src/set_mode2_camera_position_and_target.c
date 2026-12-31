extern float gMode2CamPos[];
extern int gMode2CamTargetPos;
/**
 * Copies a position vector into gMode2CamPos and stores the target argument in gMode2CamTargetPos (the
 * store sits between the Y and Z copies). The first argument is unused by the body; camera and
 * transition updates call this to place the mode-2 camera.
 */
void set_mode2_camera_position_and_target(int cameraObject, float *position, int target) { gMode2CamPos[0] = position[0]; gMode2CamPos[1] = position[1]; gMode2CamTargetPos = target; gMode2CamPos[2] = position[2]; }

