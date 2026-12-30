typedef struct { s32 a[13]; u16 n; } B;
typedef struct { s32 f0; s32 f4; s32 f8; } O;
extern u8 D_8001E400;
extern s32 gPadButtons;
extern B gMenuState;
extern O *D_8007DB68;
extern char gSaveMenuState[];
void osCreateMesgQueue(void *, void *, s32);
void poll_controller_pads(void);
void open_menu_screen(s32);
void open_save_menu(B *);

void func_802DA500(void) {
    B *b = &gMenuState;
    if (D_8001E400 != 0) {
        osCreateMesgQueue(gSaveMenuState, gSaveMenuState + 0x18, 2);
        poll_controller_pads();
        if (gPadButtons & 0x1000) {
            open_menu_screen(D_8007DB68->f8 + 0x500);
            b->a[(s16)b->n++] = D_8007DB68->f4;
        } else {
            open_save_menu(b);
        }
        D_8001E400 = 0;
    }
}

