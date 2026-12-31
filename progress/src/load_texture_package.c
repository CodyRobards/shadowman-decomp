typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define TXL2WORDS(txls, b) MAX(1, ((txls) * (b) / 8))
#define TXL2WORDS_4b(txls) MAX(1, ((txls) / 16))
#define CALC_DXT(width, b) (((1 << 11) + TXL2WORDS(width, b) - 1) / TXL2WORDS(width, b))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))
#define gSetImage(pkt, fmt, siz, width, i) \
    { Gfx *_g = (Gfx *)(pkt); \
      _g->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL((width) - 1, 0, 12); \
      _g->w1 = (uintptr_t)(i); }
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) \
    { Gfx *_g = (Gfx *)(pkt); \
      _g->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9); \
      _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | \
               _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); }
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) \
    { Gfx *_g = (Gfx *)(pkt); \
      _g->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); \
      _g->w1 = _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12); }
#define gDPNoParam(pkt, cmd) \
    { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(cmd, 24, 8); _g->w1 = 0; }
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) \
    { Gfx *_g = (Gfx *)(pkt); \
      _g->w0 = _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); \
      _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(MIN(lrs, 2047), 12, 12) | _SHIFTL(dxt, 0, 12); }
#define gDPLoadTLUTCmd(pkt, tile, count) \
    { Gfx *_g = (Gfx *)(pkt); \
      _g->w0 = _SHIFTL(0xF0, 24, 8); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(count, 14, 10); }

/* Holder handed in by load_object_into_holder: the loaded package is
 * stored at +8 (the same slot the model path fills with its object). */
typedef struct {
    u8 pad00[8];
    void *result;
} TexturePackageHolder;

/* Texture package allocated by load_texture_package: a header (four
 * stream s16s at +0xC..+0x12 whose meaning is not yet traced, and a
 * flags word at +0x3C seeded with 0xF in its top half) followed by four
 * data blocks; block1..3 are carved out of the stream data and block4
 * (the separately sized tail block) follows them 16-byte aligned. */
typedef struct {
    u8 pad00[0xC];
    u16 headerC;
    u16 headerE;
    u16 header10;
    u16 header12;
    u8 pad14[0x28];
    union {
        u16 half;
        u32 word;
    } flags;
    u8 *block1Data;
    u8 *block2Data;
    u8 *block3Data;
    u8 *block4Data;
} TexturePackage;

/* One Gfx patch record stored in the stream: rewrite the display-list
 * commands at byte offset `offset` (relative to the data start) for the
 * texture gLoadedObject[index], in the form `kind` selects. */
typedef struct {
    u8 index;
    u8 kind;
    u16 offset;
} GfxPatch;

typedef struct {
    u32 pad0;
    u8 width;
    u8 height;
    u8 masks;
    u8 maskt;
    void *tlut;
    void *image;
} LoadedTexture;
extern LoadedTexture *gLoadedObject;

TexturePackage *mem_block_alloc_zeroed(s32, s32, s32);
void close_stream(s32);
s32 stream_get_saved_pos(s32);
void read_stream_bytes(void *, s32, s32, s32);
s32 stream_read_u8(s32);
s32 stream_read_s16(s32);
void stream_read_u32(s32);

/**
 * Loads an "EMpc" texture package (the tag load_object_into_holder
 * dispatches here): reads a word, four block sizes (the first three
 * form the data allowance, the fourth is a tail block), four header
 * s16s and a flags byte from the stream, allocates the package, streams
 * the three data blocks and the tail block in, then reads a table of
 * Gfx patch records and rewrites the display-list commands at each
 * record's offset to load the referenced gLoadedObject texture (kinds
 * 10/14 load the image block; kinds 3/7 also load a 16-entry TLUT).
 * The package is stored in holder->result and the stream closed.
 */
void load_texture_package(TexturePackageHolder *holder, s32 stream) {
    GfxPatch gfxPatch;
    s32 dataStreamPos;
    s32 patchCount;
    s32 packageSize;
    s32 block1Size;
    s32 block2Size;
    s32 block3Size;
    s32 block4Size;
    s32 flagsByte;
    u32 alignMask;
    u32 mem;
    s32 off;
    u8 *packageData;
    u8 *blockPtr;
    Gfx *gfx;
    LoadedTexture *texture;
    TexturePackage *package;

    stream_read_u32(stream);
    block1Size = (u16)stream_read_s16(stream);
    packageSize = block1Size + 0x58;
    block2Size = (u16)stream_read_s16(stream);
    packageSize += block2Size;
    block3Size = (u16)stream_read_s16(stream);
    packageSize += block3Size;
    packageSize = (packageSize + 0xF) & ~0xF;
    block4Size = (u16)stream_read_s16(stream);
    alignMask = ~7;
    package = mem_block_alloc_zeroed(packageSize + block4Size, 3, 0);
    packageData = (u8 *)(((uintptr_t)package + 0x5B) & alignMask);
    blockPtr = packageData;
    if (block1Size != 0) {
        package->block1Data = blockPtr;
        blockPtr += block1Size;
    }
    if (block2Size != 0) {
        package->block2Data = blockPtr;
        blockPtr += block2Size;
    }
    if (block3Size != 0) {
        package->block3Data = blockPtr;
        blockPtr += block3Size;
    }
    package->headerC = stream_read_s16(stream);
    package->headerE = stream_read_s16(stream);
    package->header10 = stream_read_s16(stream);
    package->header12 = stream_read_s16(stream);
    blockPtr = (u8 *)(((uintptr_t)blockPtr + 0xF) & ~0xF);
    package->block4Data = blockPtr;
    package->flags.half = 0xF;
    flagsByte = stream_read_u8(stream);
    package->flags.word = (((package->flags.word & ~0x80) | (flagsByte & 0x80)) & ~0x7F) | (flagsByte & 0x7F);
    patchCount = (u8)stream_read_u8(stream);
    dataStreamPos = stream_get_saved_pos(stream);
    read_stream_bytes(packageData, block1Size + block2Size + block3Size, 1, stream);
    read_stream_bytes(package->block4Data, block4Size, 1, stream);
    while (patchCount--) {
        read_stream_bytes(&gfxPatch, 4, 1, stream);
gfxPatch.offset -= dataStreamPos; gfx = &((Gfx *)packageData)[gfxPatch.offset / 8];
        texture = &gLoadedObject[gfxPatch.index];
        switch (gfxPatch.kind) {
        case 10:
            gDPSetTile(gfx++, 0, 3, 0, 0, 7, 0, 0, texture->maskt, 0, 0, (*(u32 *)&texture->width >> 8), 0);
            gDPSetTile(gfx++, 0, 3, (texture->width * 2 + 7) >> 3, 0, 0, 0, 0, texture->maskt, 0, 0, (*(u32 *)&texture->width >> 8), 0);
            gDPSetTileSize(gfx++, 0, 0, 0, (texture->width - 1) << 2, (texture->height - 1) << 2);
            gSetImage(gfx++, 0, 3, 1, texture->image);
            gDPNoParam(gfx++, 0xE6);
            gDPLoadBlock(gfx++, 7, 0, 0, texture->width * texture->height - 1, CALC_DXT(texture->width, 4));
            break;
        case 14:
            gSetImage(gfx++, 0, 3, 1, texture->image);
            gDPNoParam(gfx++, 0xE6);
            gDPLoadBlock(gfx++, 7, 0, 0, texture->width * texture->height - 1, CALC_DXT(texture->width, 4));
            break;
        case 3:
            gDPSetTile(gfx++, 0, 2, 0, 0, 7, 0, 0, texture->maskt, 0, 0, (*(u32 *)&texture->width >> 8), 0);
            gDPSetTile(gfx++, 0, 0, ((texture->width >> 1) + 7) >> 3, 0, 0, 0, 0, texture->maskt, 0, 0, (*(u32 *)&texture->width >> 8), 0);
            gDPSetTileSize(gfx++, 0, 0, 0, (texture->width - 1) << 2, (texture->height - 1) << 2);
            gDPSetTile(gfx++, 0, 0, 0, 0x100, 6, 0, 0, 0, 0, 0, 0, 0);
            gSetImage(gfx++, 0, 2, 1, texture->image);
            gDPNoParam(gfx++, 0xE6);
            gDPLoadBlock(gfx++, 7, 0, 0, ((texture->width * texture->height + 3) >> 2) - 1, CALC_DXT_4b(texture->width));
            gDPNoParam(gfx++, 0xE7);
            gSetImage(gfx++, 0, 2, 1, texture->tlut);
            gDPNoParam(gfx++, 0xE6);
            gDPLoadTLUTCmd(gfx++, 6, 15);
            break;
        case 7:
            gSetImage(gfx++, 0, 2, 1, texture->image);
            gDPNoParam(gfx++, 0xE6);
            gDPLoadBlock(gfx++, 7, 0, 0, ((texture->width * texture->height + 3) >> 2) - 1, CALC_DXT_4b(texture->width));
            gDPNoParam(gfx++, 0xE7);
            gSetImage(gfx++, 0, 2, 1, texture->tlut);
            gDPNoParam(gfx++, 0xE6);
            gDPLoadTLUTCmd(gfx++, 6, 15);
            break;
        }
    }
    holder->result = package;
    close_stream(stream);
}
