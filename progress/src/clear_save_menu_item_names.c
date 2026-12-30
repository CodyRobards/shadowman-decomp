extern u8 gEffectState[];
extern s8 gSaveMenuActive;
extern s32 D_8007E014;
extern u8 D_8007E01D;
extern s32 gSaveMenuList;
void *get_menu_item();
s32 setMem();
s32 begin_save_pak_scan();
s32 str_len();

void clear_save_menu_item_names(void) {
char *__repair_addr;

    s32 *p;
    s32 len;

    p = get_menu_item(gSaveMenuList, D_8007E01D);
    while (p != 0) {
__repair_addr = (char *)((u8 *)p + gEffectState[0x8E] * 4);

        len = str_len(*(s32 *)(__repair_addr));
        setMem(*(s32 *)((u8 *)p + (gEffectState[0x8E] << 2)), 0, len);
        p = (s32 *)p[0x34 / 4];
    }
    begin_save_pak_scan(0);
    gSaveMenuActive = 0;
    D_8007E014 = 3;
}

