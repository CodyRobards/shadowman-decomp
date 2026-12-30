typedef struct { s32 a, b, c, d, e; } Blk5;
typedef struct { s32 pad[3]; s32 w; } DB68;
typedef struct { u8 pad0[0xD2]; u16 flags; } Ent8A;
typedef struct { s32 pad; Ent8A *ent; } Mid8A;
typedef struct { s32 pad; Mid8A *mid; } Root8A;
s32 asset_length(void *, s32);
void waitPiDmaDone(void);
void flush_menu_backdrop_cache(void);
void func_80229470(void *);
Root8A *load_and_fixup_asset(void *, s32, Blk5 *);
void func_8022B090(void);
void func_8022B588(void *);
void func_8022EFF4(void *, s32, s32);
void func_8023040C(s32);
s32 alloc_zeroed_memory(s32);
void func_80266BA4(s32, s32, void *);
s32 flag_is_set(s32);
extern Blk5 D_201424;
extern u8 D_109620[];
extern u8 D_228904[];
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern u16 *gFrameBuffers[];
extern u16 *menuAssetBase;
extern s8 D_8002C1BC;
extern s32 gFrameBufferIndex;
extern s32 D_8002E0A0;
extern u8 D_8004ADF8[];
extern u8 D_8004AE08[];
extern s8 D_8004DF42;
extern void *D_80052778;
extern u8 D_80059640;
extern s32 gIconIds;
extern Root8A *gMenuAssetRoot;
extern void *D_80059668;
extern u8 gSceneObjectId;
extern DB68 D_8007DB68;
extern u8 gSaveMenuState[];

void open_menu_over_current_frame(void) {
    Blk5 blk;
    u16 *dst;
    u16 *src;
    s32 i;

    blk = D_201424;
    func_8023040C(0);
    D_8007DB68.w &= ~0x7F00;
    func_80266BA4(D_8002E0A0, 0x10, D_109620);
    waitPiDmaDone();
    D_8004DF42 = 0;
    func_8022B588(gSaveMenuState);
    func_8022B090();
    dst = menuAssetBase;
    src = gFrameBuffers[(gFrameBufferIndex + 1) % 2];
    for (i = 0; i < gScreenWidth * gScreenHeight; i++) {
        *dst++ = *src++ | 1;
    }
    D_8002C1BC = 1;
    D_80052778 = D_228904;
    flush_menu_backdrop_cache();
    gMenuAssetRoot = load_and_fixup_asset(D_8004ADF8, 1, &blk);
    if (gMenuAssetRoot == NULL) {
        D_8002C1BC = 1;
        D_80052778 = D_80059668;
    }
    func_80229470(gMenuAssetRoot->mid);
    D_80059640 = gSceneObjectId;
    gIconIds = alloc_zeroed_memory(asset_length(D_8004AE08, 4));
    func_8022EFF4(D_8004AE08, 4, gIconIds);
    if (flag_is_set(0xA3) != 0) {
        gMenuAssetRoot->mid->ent->flags |= 0x80;
    }
}
