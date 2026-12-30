/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK unpack_archive_entry_sync(s16, s32, s32, M2C_UNK *);    /* extern */
s32 asset_length(s32, s16);                        /* extern */
s32 alloc_zeroed_memory(s32);                             /* extern */
extern s32 menuAssetBase;
extern M2C_UNK gEntryUnpackReplyQueue;

/**
 * Loads the assets for a linked list of menu nodes: for each node whose asset descriptor (at node+0xC)
 * has no loaded pointer yet (descriptor+0x10 == 0), chooses a destination buffer from the descriptor
 * flags at +0xE (bit 4: the shared menu asset base; bit 8: none/existing pointer at +0x14 when bit 1
 * is also set; otherwise a freshly zero-allocated buffer of the asset's length), loads the asset into
 * it, then stores the resulting pointer back into the descriptor (offset by 0x200 or 0x20 when flag
 * bit 1 is set, depending on the descriptor's type field at +0xC).
 */
void load_menu_asset_list(void *assetListHead) {
    s32 loadDest;
    s32 assetBuffer;
    u16 assetFlags;
    void *assetDesc;
    void *listNode;
    int useMenuBaseTest;

    listNode = assetListHead;
    if (listNode != NULL) {
        do {
            assetDesc = M2C_FIELD(listNode, void **, 0xC);
            if (M2C_FIELD(assetDesc, s32 *, 0x10) == 0) {
                assetFlags = M2C_FIELD(assetDesc, u16 *, 0xE);
                useMenuBaseTest = assetFlags & 4;
                if (useMenuBaseTest) {
                    assetBuffer = menuAssetBase;
                    loadDest = assetBuffer;
                } else if (assetFlags & 8) {
                    assetBuffer = 0;
                    if (!(assetFlags & 1)) {
                        loadDest = assetBuffer;
                    } else {
                        assetBuffer = M2C_FIELD(assetDesc, s32 *, 0x14);
                        loadDest = assetBuffer;
                    }
                } else {
                    assetBuffer = alloc_zeroed_memory(asset_length(M2C_FIELD(assetDesc, s32 *, 0), M2C_FIELD(assetDesc, s16 *, 4)));
                    loadDest = assetBuffer;
                }
                unpack_archive_entry_sync(M2C_FIELD(assetDesc, s16 *, 4), loadDest, M2C_FIELD(assetDesc, s32 *, 0), &gEntryUnpackReplyQueue);
                if (M2C_FIELD(assetDesc, u16 *, 0xE) & 1) {
                    M2C_FIELD(assetDesc, s32 *, 0x14) = assetBuffer;
                    if (M2C_FIELD(assetDesc, s16 *, 0xC) == 1) {
                        M2C_FIELD(assetDesc, s32 *, 0x10) = (s32) (assetBuffer + 0x200);
                    } else {
                        M2C_FIELD(assetDesc, s32 *, 0x10) = (s32) (assetBuffer + 0x20);
                    }
                } else {
                    M2C_FIELD(assetDesc, s32 *, 0x10) = assetBuffer;
                }
            }
            listNode = M2C_FIELD(listNode, void **, 0x10);
        } while (listNode != NULL);
    }
}

