typedef struct { int a; unsigned short b; } SA;
typedef struct { int pad[4]; int x10; int pad2; float x18; } SB;
extern int gUnderwater;
extern int gWaterFxActive;
extern float gFrameDelta;
extern SA gCameraMotion;
extern SB gCamera;
extern short gCameraMotionCounter;
void start_motion(void *, void *, int, int, int, int);
void setup_level_scene(void);
void update_ambient_particles(void);
void reset_ambient_effect_after_level_setup(void);
void func_802C2F20(void);

/**
 * Table-dispatched per-frame update: while underwater with water effects active it starts camera
 * motion 0x67 unless already in motion 0x66/0x67 and exponentially lerps a camera float toward its
 * underwater target; then, once the counter at 0x80075546 reaches 300, it sets up the level scene and
 * finishes the transition, otherwise it updates ambient particles.
 */
void update_underwater_fx_and_scene(void) {
    if (gUnderwater != 0 && gWaterFxActive != 0) {
        if ((unsigned short)(gCameraMotion.b - 0x66) >= 2U) {
            start_motion(&gCamera, &gCameraMotion, 0x67, 0xA, 0x28, 2);
            gCamera.x10 = 0;
        }
        {
        float current = gCamera.x18;
        gCamera.x18 = current + (*(float *)0x2183A4 - current) * gFrameDelta * *(float *)0x2183A8;
        }
    }
    if (gCameraMotionCounter >= 0x12D) {
        setup_level_scene();
        reset_ambient_effect_after_level_setup();
    } else {
        update_ambient_particles();
    }
}

