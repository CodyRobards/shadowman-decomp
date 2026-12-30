extern void *gActor;
extern int D_8007B1A0;
extern float D_00214CE4;
void transform_motion_point(int, int, float *, int);
void update_tracked_motion_point_19_camera_shake(void);
void func_80283940(void) {
    struct { float pad0; float pad1; float value; } sp10;
    sp10.pad0 = 0;
    sp10.value = *(float *)0x214CE4;
    sp10.pad1 = 0;
    transform_motion_point(*(int *)((char *)gActor + 0x10C), 0x13, &sp10.pad0, D_8007B1A0 + 0x144);
    update_tracked_motion_point_19_camera_shake();
}
