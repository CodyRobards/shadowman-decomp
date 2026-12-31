extern char *gTextureEntries;
extern s8 D_8006A7C2;
extern s8 D_8006A8C5;

void mark_texture_entry_for_reload(void) {
    (*(u8 *)&D_8006A8C5) = 0xA6;
    (*(u8 *)&D_8006A7C2) = 1;
    *(s32 *)(gTextureEntries + 0xA60) |= 0x800000;
}

