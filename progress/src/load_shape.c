typedef struct CachedAssetEntry CachedAssetEntry;
struct CachedAssetEntry {
    CachedAssetEntry *next;
    CachedAssetEntry *prev;
    void *data;
    void (*loader)(CachedAssetEntry *);
    void *archive;
    s16 entryId;
    u16 refCount;
};

typedef struct ShapeRecord {
    char pad00[0x3E];
    s8 stateByte;
} ShapeRecord;

CachedAssetEntry *func_80236594(void *archive, s32 entryId, void *loader);
extern char D_23A864[];

/**
 * Acquires the cached shape asset for (archive, shapeIndex) and returns
 * its data; if present, sets the byte at shape+0x3E to 2.
 */
void *load_shape(void *archive, s32 shapeIndex) {
    CachedAssetEntry *assetEntry;
    ShapeRecord *shapeData;

    assetEntry = func_80236594(archive, shapeIndex, (void *)D_23A864);
    shapeData = (ShapeRecord *)assetEntry->data;
    if (shapeData != NULL) {
        shapeData->stateByte = 2;
    }
    return assetEntry->data;
}
