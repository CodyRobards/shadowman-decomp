typedef struct { f32 x, y, z; } Vec3_8028E3E8;
typedef struct {
    u8 pad00[0xC];
    f32 vx, vy, vz;
    u8 pad18[0x1C];
    f32 mtx[3][3];
} Obj_8028E3E8;

void transformVector(f32, f32, f32, void *, void *);
void update_object_rotation_matrix(void *);
void move_actor(f32, f32, f32, s32);
extern s32 gFrameTicks;
extern Obj_8028E3E8 *gBody;

void func_8028E3E8(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 vx, vy, vz;
    f32 sumX, sumY, sumZ;
    Vec3_8028E3E8 accel;
    f32 frames;
    f32 i;
    f32 temp;

    vx = gBody->vx;
    vy = gBody->vy;
    vz = gBody->vz;
    update_object_rotation_matrix(gBody);
    transformVector(arg0, arg1, arg2, &accel, gBody->mtx);
    sumZ = sumX = sumY = 0.0f;
    frames = gFrameTicks;
    for (i = 0.0f; i < frames; i += 1.0f) {
        vx += accel.x * *(f32 *)0x215520;
        vx *= arg3;
        vy += accel.y * *(f32 *)0x215520;
        vz += accel.z * *(f32 *)0x215520;
        vz *= arg3;
        vy *= arg3;
        sumX += vx;
        sumY += vy;
        sumZ += vz;
    }
    gBody->vx = vx;
    gBody->vy = vy;
    gBody->vz = vz;
    move_actor(sumX, sumY, sumZ, 0x60);
}

