typedef struct { int a; unsigned short b; } SA;
typedef struct { int pad[4]; int x10; int pad2; float x18; } SB;
extern int gUnderwater;
extern int gWaterFxActive;
extern float gFrameDelta;
extern SA gCameraMotion;
extern SB gCamera;
extern short D_80075546;
void start_motion(void *, void *, int, int, int, int);
void setup_level_scene(void);
void update_ambient_particles(void);
void func_802A28B8(void);
void func_802C2F20(void);

void func_802C2E48(void) {
    if (gUnderwater != 0 && gWaterFxActive != 0) {
        if ((unsigned short)(gCameraMotion.b - 0x66) >= 2U) {
            start_motion(&gCamera, &gCameraMotion, 0x67, 0xA, 0x28, 2);
            gCamera.x10 = 0;
        }
        {
        float t = gCamera.x18;
        gCamera.x18 = t + (*(float *)0x2183A4 - t) * gFrameDelta * *(float *)0x2183A8;
        }
    }
    if (D_80075546 >= 0x12D) {
        setup_level_scene();
        func_802A28B8();
    } else {
        update_ambient_particles();
    }
}

