struct E { char p[8]; s16 h; char q[0x2a]; };
extern struct E gLevels[];
extern s32 gLevelId;
extern u8 D_80074C32;

void set_menu_level_mode(void) {
    if (gLevels[gLevelId].h == 0) {
        D_80074C32 = 1;
    } else {
        D_80074C32 = 2;
    }
    if ((u32)(gLevelId - 4) >= 0xC) {
        D_80074C32 |= 4;
    }
}

