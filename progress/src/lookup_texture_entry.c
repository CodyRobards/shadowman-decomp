extern char D_21DCC4[];
extern char gTextureBankArchive[];
extern s32 *acquire_and_remember_asset_entry();
/**
 * Returns the cached data for a texture-bank entry: 0 when textureEntryId is -1, otherwise word 2 (the
 * loaded data) of the asset-cache entry for (gTextureBankArchive, textureEntryId, loader D_21DCC4)
 * acquired via acquire_and_remember_asset_entry. Its first argument is unused; the texture-bank archive global is used
 * instead.
 */
s32 lookup_texture_entry(s32 unusedArg, s16 textureEntryId) {
    if (textureEntryId == -1) {
        return 0;
    } else {
        s32 *cacheEntry = acquire_and_remember_asset_entry(gTextureBankArchive, textureEntryId, D_21DCC4);
        return cacheEntry[2];
    }
}

