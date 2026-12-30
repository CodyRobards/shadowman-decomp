extern s32 gInputPressed;
extern s32 gObjectListHeads;
extern s32 D_80045678;
extern s32 D_8004567C;
extern s32 gSoundGroupIndex;
extern struct { s32 a; f32 b; f32 c; } D_80045680;
extern s16 D_8007551A;
extern void *D_80075510;
extern char gCameraMotion[];
extern char gCamera[];
extern char D_2C1034[];
extern s32 gUnderwater;
extern u8 gFreezeUpdates;
s32 start_motion();
s32 func_80266BA4();

void func_802CF0B0(void) {
    char *p;

    if ((gInputPressed & 0x200) && (gFreezeUpdates == 0) && (*(s16 *)((p = gCameraMotion) + 4) != 0x82)) {
        D_80045678 = 0;
        if (gUnderwater == 0) {
            D_8004567C = 0x1F7;
            D_80045680.a = 0;
            D_80045680.b = *(f32 *)0x218864;
            D_80045680.c = *(f32 *)0x218868;
            func_80266BA4(((struct { s32 m; } *)((s32 **)gObjectListHeads)[gSoundGroupIndex])->m, 2, D_2C1034);
        }
        if (D_80045678 != 0) {
            start_motion(gCamera, p, 0x82, 0xA, 0x28, 2);
            *(s16 *)(p + 2) = -1;
            *(s16 *)((u8 *)D_80075510 + 0x16) = 1;
            return;
        }
        if (*(u16 *)(*(u32 *)(p + 0x30) + (*(s16 *)(p + 4) * 0x38) + 4) & 4) {
            start_motion(gCamera, p, 0xC5, 0xA, 0x14, 1);
        } else {
            start_motion(gCamera, p, 0x103, 0xA, 0x1E, 1);
        }
    }
}
