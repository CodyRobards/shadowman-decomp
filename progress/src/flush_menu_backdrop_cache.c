void invalidate_dcache(s32, s32);
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern s32 menuAssetBase;
extern s32 D_800591E0;

void flush_menu_backdrop_cache(void)
{
    s32 temp_lo;
    D_800591E0 &= ~0x40;
    temp_lo = gScreenWidth * gScreenHeight;
    invalidate_dcache(menuAssetBase, temp_lo * 2);
}

