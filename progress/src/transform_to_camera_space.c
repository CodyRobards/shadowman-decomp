s32 buildYawMatrix(f32);
s32 transform_vec3(f32 *, void *, s32 *);
extern s32 gYawMatrix;
extern void *gView;
extern s32 gCameraModeIndex;
extern s32 gCamera;
typedef struct { f32 x,y,z; } Vec3;
typedef struct { f32 f[16]; } Matrix;
void transform_to_camera_space(Vec3 *arg0, Vec3 *arg1) {
    f32 x,y,z;
    Matrix *m;
    if (gView != 0) {
        if (gCameraModeIndex != 0) {
            m = (Matrix *)((char *)gView + 0x3C);
            x = (f32)arg1->x; y = (f32)arg1->y; z = (f32)arg1->z;
            arg0->x = x * m->f[0] + y * m->f[1] + z * m->f[2] + m->f[9];
            arg0->y = x * m->f[3] + y * m->f[4] + z * m->f[5] + m->f[10];
            arg0->z = x * m->f[6] + y * m->f[7] + z * m->f[8] + m->f[11];
        } else {
            f32 v[3];
            f32 *p = (f32 *)&gCamera;
            v[0] = (f32)arg1->x - p[9];
            v[1] = (f32)arg1->y - p[10];
            v[2] = (f32)arg1->z - p[11];
            buildYawMatrix(p[7]);
            transform_vec3(v, arg0, &gYawMatrix);
        }
    } else {
        *arg0 = *arg1;
    }
}
