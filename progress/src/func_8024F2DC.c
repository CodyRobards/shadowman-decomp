typedef struct { char pad[0x24]; f32 x; f32 y; f32 z; } S1;
typedef struct { f32 x; f32 y; f32 z; } V;
extern S1 gCamera;
extern V gExternalMotion;

void func_8024F2DC(void *arg0) {
    volatile f32 sp[3];
    f32 c;
    f32 a, b;
    S1 *p = *(S1 **)((char *)arg0 + 8);

    a = gCamera.x - p->x;
    sp[0] = a;
    c = *(f32 *)0x2030F0;
    b = gCamera.z - p->z;
    sp[2] = b;
    gExternalMotion.x = gExternalMotion.x + a * c;
    gExternalMotion.z = gExternalMotion.z + b * c;
}

