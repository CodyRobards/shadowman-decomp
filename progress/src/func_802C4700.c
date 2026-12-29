typedef struct { s16 pad0; s16 pad2; char pad[0x2C]; struct { char p[4]; u16 flags; char q[0x32]; } *tab; } S518;
extern S518 gCameraMotion;
extern char gCamera[];
void start_motion(void *, void *, s32, s32, s32, s32);
void func_802C2CC0(void);
void func_802C2F30(void);
void update_camera_ground_contact(void);
void func_802C3BC0(void);
void func_802C413C(void);
void func_802CC190(void);

void func_802C4700(void) {
    if (gCameraMotion.pad0 != -1 && (gCameraMotion.tab[gCameraMotion.pad0].flags & 2)) {
        start_motion(gCamera, &gCameraMotion, 0x5F, 10, 0x28, 2);
    }
    if (gCameraMotion.pad2 != -1 && (gCameraMotion.tab[gCameraMotion.pad2].flags & 2)) {
        start_motion(gCamera, &gCameraMotion, 0x60, 10, 0x28, 2);
    }
    func_802C2CC0();
    func_802C3BC0();
    func_802C2F30();
    func_802C413C();
    update_camera_ground_contact();
    func_802CC190();
}

