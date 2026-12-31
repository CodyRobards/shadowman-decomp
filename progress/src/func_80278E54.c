extern void *gActor;
extern int gActorObject4;
extern float D_0021437C;
void transform_motion_point(int, int, float *, int);
void update_tracked_motion_point_27_camera_shake(void);
void func_80278E54(void) {
    float sp10[3];
    sp10[0] = 0;
    sp10[2] = 0;
    sp10[1] = *(float *)0x21437C;
    transform_motion_point(*(int *)((char *)gActor + 0x10C), 0x1B, sp10, gActorObject4 + 0x144);
    update_tracked_motion_point_27_camera_shake();
}

