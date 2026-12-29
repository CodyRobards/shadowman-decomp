typedef struct { char pad[4]; s16 idx; char pad2[0x2a]; struct { char p[4]; u16 flags; char q[0x32]; } *tab; } T;
extern T gCameraMotion;
extern char gCamera[];
extern s32 gInputPressed;
extern u8 D_8007DBC0;
void start_motion();
void func_802CE214();

void func_802CE188(void) {
    if (D_8007DBC0 == 0) {
        if (gCameraMotion.tab[gCameraMotion.idx].flags & 4) {
            if (gInputPressed & 0x100) {
                start_motion(gCamera, &gCameraMotion, 0xE4, 0xA, 0x14, 0);
            }
        } else if (gInputPressed & 0x100) {
            start_motion(gCamera, &gCameraMotion, 0xE1, 0xA, 0, 0);
        }
    }
}

