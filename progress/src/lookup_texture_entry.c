extern char D_21DCC4[];
extern char gTextureBankArchive[];
extern s32 *func_80236594();
/**
 * Returns the cached data for a texture-bank entry: 0 when textureEntryId is -1, otherwise word 2 (the
 * loaded data) of the asset-cache entry for (gTextureBankArchive, textureEntryId, loader D_21DCC4)
 * acquired via func_80236594. Its first argument is unused; the texture-bank archive global is used
 * instead.
 */
s32 lookup_texture_entry(s32 unusedArg, s16 textureEntryId) {
    if (textureEntryId == -1) {
        return 0;
    } else {
        s32 *cacheEntry = func_80236594(gTextureBankArchive, textureEntryId, D_21DCC4);
        return cacheEntry[2];
    }
}

