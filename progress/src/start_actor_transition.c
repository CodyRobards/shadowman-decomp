typedef struct { char pad[0x24]; f32 x; f32 y; f32 z; } P;
typedef struct { char pad[8]; P *p; } A;
typedef struct { s32 a, b, c; } V;
extern P gCamera;
extern char gCameraMotion;
extern f32 gTransitionRadiusSq;
extern P gTransitionCenter;
extern void playSound(s32, void *, s32);
extern void start_motion(void *, void *, s32, s32, s32, s32);

void start_actor_transition(A *arg0) {
    P *p = arg0->p;
    f32 dx = p->x - gCamera.x;
    f32 dz = p->z - gCamera.z;
    f32 d = dx * dx + dz * dz - *(f32 *)0x203084;
    f32 c = *(f32 *)0x203088;
    gTransitionRadiusSq = d;
    if (d < c) {
        gTransitionRadiusSq = c;
    }
    *(V *)&gTransitionCenter = *(V *)&p->x;
    playSound(-1, &gCamera.x, 0);
    start_motion(&gCamera, &gCameraMotion, 0x3A, 10, 0x32, 2);
}

