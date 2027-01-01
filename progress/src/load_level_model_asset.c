/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 acquire_cached_asset_entry();
extern char load_level_model_loader[];

/**
 * Acquire the cached asset-cache entry for (archive, entryId) using load_level_model_loader,
 * discarding the result: on a cache miss the loader parses the level-model stream into the level
 * globals. load_level calls it early with the level entry's +0x14 entry id to preload the level model.
 */
void load_level_model_asset(s32 archive, s32 entryId) {
    acquire_cached_asset_entry(archive, entryId, load_level_model_loader); /*call*/
}

