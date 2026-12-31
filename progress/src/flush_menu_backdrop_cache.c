void invalidate_dcache(s32, s32);
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern s32 menuAssetBase;
extern s32 gPendingOtherModeLMask;

/**
 * Clears bit 0x40 in gPendingOtherModeLMask and invalidates the data cache over the menu backdrop
 * framebuffer (gScreenWidth*gScreenHeight*2 bytes at menuAssetBase). Called before a new menu screen
 * is drawn over the current frame.
 */
void flush_menu_backdrop_cache(void)
{
    s32 pixelCount;
    gPendingOtherModeLMask &= ~0x40;
    pixelCount = gScreenWidth * gScreenHeight;
    invalidate_dcache(menuAssetBase, pixelCount * 2);
}

