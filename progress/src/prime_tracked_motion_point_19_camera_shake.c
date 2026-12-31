extern void *gActor;
extern int gType3Object;
extern float D_00214CE4;
void transform_motion_point(int, int, float *, int);
void update_tracked_motion_point_19_camera_shake(void);
/**
 * Primes the camera-shake tracker for motion point 19 (0x13): transforms
 * the local point (0, 0, the ROM float at 0x214CE4) through the current
 * actor's motion-point table into the tracker's stored point at
 * gType3Object + 0x144, then runs update_tracked_motion_point_19_camera_shake,
 * which recomputes the point (with the float at 0x214CDC), tests the
 * segment against the camera and stores it back as the previous point.
 */
void prime_tracked_motion_point_19_camera_shake(void) {
    struct { float x; float y; float z; } localPoint;
    localPoint.x = 0;
    localPoint.z = *(float *)0x214CE4;
    localPoint.y = 0;
    transform_motion_point(*(int *)((char *)gActor + 0x10C), 0x13, &localPoint.x, gType3Object + 0x144);
    update_tracked_motion_point_19_camera_shake();
}
