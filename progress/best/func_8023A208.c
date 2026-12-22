typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GFX_PUT(pkt, c0, c1)     \
    {                            \
        Gfx *_g = (Gfx *)(pkt);  \
        (pkt) = (u8 *)(pkt) + 8; \
        _g->w0 = (u32)(c0);      \
        _g->w1 = (u32)(c1);      \
    }

typedef struct {
    u8 pad00[8];
    void *result;
} LoadObjectA208;

typedef struct {
    u8 pad00[0xC];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u8 pad14[0x28];
    union {
        u16 half;
        u32 word;
    } unk3C;
    u8 *unk40;
    u8 *unk44;
    u8 *unk48;
    u8 *unk4C;
} PackageA208;

typedef struct {
    u8 index;
    u8 kind;
    u16 offset;
} PatchA208;

typedef struct {
    u32 pad0;
    union {
        u32 word;
        u8 bytes[4];
    } size;
    u32 unk8;
    u32 unkC;
} TextureA208;

extern TextureA208 *D_8002C1B0;

PackageA208 *func_801043F8(s32, s32, s32);
void func_80104DE0(s32);
s32 func_80104EA4(s32);
void func_80104EC4(void *, s32, s32, s32);
s32 func_8023646C(s32);
s32 func_8023648C(s32);
void func_802364D0(s32);
static inline short __repair_store_halfword(int x){x=(unsigned int)x<<16;x=(int)x>>16;return x;}


void func_8023A208(LoadObjectA208 *arg0, s32 handle) {
    PatchA208 patch;
    s32 base;
    s32 count;
    s32 i;
    s32 total;
    s32 size1;
    s32 size2;
    s32 size3;
    s32 size4;
    s32 lim;
    s32 width, words, dxt;
    u32 high, result;
    Gfx *packet;
    u32 tileCmd, tile, x;
    u32 align8;
    u16 off;
    u8 *texels;
    u8 *ptr;
    u8 *cursor;
    TextureA208 *tex;
    PackageA208 *pkg;

    func_802364D0(handle);
    size1 = func_8023648C(handle) & 0xFFFF;
    total = size1 + 0x58;
    size2 = func_8023648C(handle) & 0xFFFF;
    total += size2;
    size3 = func_8023648C(handle) & 0xFFFF;
    total += size3;
    total = (total + 0xF) & -0x10;
    size4 = func_8023648C(handle) & 0xFFFF;
    align8 = ~7U;
    pkg = func_801043F8(total + size4, 3, 0);
    texels = (u8 *)(align8 & ((u32)pkg + 0x5B));
    ptr = texels;
    if (size1 != 0) {
        pkg->unk40 = texels;
        ptr = texels + size1;
    }
    if (size2 != 0) {
        pkg->unk44 = ptr;
        ptr += size2;
    }
    if (size3 != 0) {
        pkg->unk48 = ptr;
        ptr += size3;
    }
    pkg->unkC = func_8023648C(handle);
    pkg->unkE = func_8023648C(handle);
    pkg->unk10 = func_8023648C(handle);
    pkg->unk12 = func_8023648C(handle);
    ptr = (u8 *)(((u32)ptr + 0xF) & ~0xFU);
    pkg->unk4C = ptr;
    pkg->unk3C.half = 0xF;
    x = func_8023646C(handle);
    pkg->unk3C.word = ((((pkg->unk3C.word & ~0x80) | (x & 0x80)) & ~0x7F) | (x & 0x7F));
    count = func_8023646C(handle) & 0xFF;
    base = func_80104EA4(handle);
    func_80104EC4(texels, (size1 + size2) + size3, 1, handle);
    func_80104EC4(pkg->unk4C, size4, 1, handle);
    if (count-- != 0) {
        do {
            tileCmd = 0xF5180000;
            tile = 0x07000000;
            func_80104EC4(&patch, 4, 1, handle);
            off = patch.offset - base;
            patch.offset = off;
            tex = &D_8002C1B0[patch.index];
            cursor = (u8 *)(texels + (patch.offset & ~7));
            switch (patch.kind) {
            case 10:
                GFX_PUT(cursor, tileCmd,
                        ((tex->size.bytes[3] & 0xF) << 0xE) | ((((u32)tex->size.word >> 4) & 0xF0) | tile));
                GFX_PUT(cursor, ((((u32)((tex->size.bytes[0] * 2) + 7)) >> 3) << 9) | tileCmd,
                        ((tex->size.bytes[3] & 0xF) << 0xE) | (((u32)tex->size.word >> 4) & 0xF0));
                GFX_PUT(cursor, 0xF2000000,
                        ((((tex->size.bytes[0] - 1) * 4) & 0xFFF) << 12) | (((tex->size.bytes[1] - 1) * 4) & 0xFFF));
                GFX_PUT(cursor, 0xFD180000, tex->unkC);
                GFX_PUT(cursor, 0xE6000000, 0);
                {
                    Gfx *packet = (Gfx *)cursor;
                    s32 width, words, dxt;
                    cursor += 8;
                    packet->w0 = 0xF3000000;
                    width = tex->size.bytes[0];
                    words = (u32)width >> 1;
                    dxt = words > 0 ? words + 0x7FF : 0x800;
                    lim = (width * tex->size.bytes[1]) - 1;
                    if (lim >= 0x800) {
                        lim = 0x7FF;
                    }
                    result = (((lim & 0xFFF) << 12) | tile) |
                        (words > 0 ? dxt / words : dxt);
                    packet->w1 = result;
                }
                break;
            case 14:
                GFX_PUT(cursor, 0xFD180000, tex->unkC);
                GFX_PUT(cursor, 0xE6000000, 0);
                {
                    Gfx *packet = (Gfx *)cursor;
                    s32 width, words, dxt;
                    cursor += 8;
                    packet->w0 = 0xF3000000;
                    width = tex->size.bytes[0];
                    words = (u32)width >> 1;
                    dxt = words > 0 ? words + 0x7FF : 0x800;
                    lim = (width * tex->size.bytes[1]) - 1;
                    if (lim >= 0x800) {
                        lim = 0x7FF;
                    }
                    result = (((lim & 0xFFF) << 12) | tile) |
                        (words > 0 ? dxt / words : dxt);
                    packet->w1 = result;
                }
                break;
            case 3:
                GFX_PUT(cursor, 0xF5100000,
                        ((tex->size.bytes[3] & 0xF) << 0xE) | ((((u32)tex->size.word >> 4) & 0xF0) | tile));
                GFX_PUT(cursor, ((((u32)((tex->size.bytes[0] >> 1) + 7)) >> 3) << 9) | 0xF5000000,
                        ((tex->size.bytes[3] & 0xF) << 0xE) | (((u32)tex->size.word >> 4) & 0xF0));
                GFX_PUT(cursor, 0xF2000000,
                        ((((tex->size.bytes[0] - 1) * 4) & 0xFFF) << 12) | (((tex->size.bytes[1] - 1) * 4) & 0xFFF));
                GFX_PUT(cursor, 0xF5000100, 0x06000000);
                GFX_PUT(cursor, 0xFD100000, tex->unkC);
                GFX_PUT(cursor, 0xE6000000, 0);
                packet = (Gfx *)cursor; do { } while (0);
                cursor += 8;
                packet->w0 = 0xF3000000;
                width = tex->size.bytes[0];
                words = (u32)width >> 4;
                dxt = words != 0 ? words + 0x7FF : 0x800;
                lim = (((width * tex->size.bytes[1]) + 3) >> 2) - 1;
                if (lim >= 0x800) {
                    lim = 0x7FF;
                }
                high = ((lim & 0xFFF) << 12) | tile;
                if (words != 0) {
                    goto divide_1;
                }
                result = high | dxt;
                packet->w1 = result;
                GFX_PUT(cursor, 0xE7000000, 0);
                GFX_PUT(cursor, 0xFD100000, tex->unk8);
                GFX_PUT(cursor, 0xE6000000, 0);
                GFX_PUT(cursor, 0xF0000000, 0x0603C000);
                break;
            case 7:
                GFX_PUT(cursor, 0xFD100000, tex->unkC);
                GFX_PUT(cursor, 0xE6000000, 0);
                packet = (Gfx *)cursor;
                cursor += 8;
                packet->w0 = 0xF3000000;
                width = tex->size.bytes[0];
                words = (u32)width >> 4;
                dxt = words != 0 ? words + 0x7FF : 0x800;
                lim = (((width * tex->size.bytes[1]) + 3) >> 2) - 1;
                if (lim >= 0x800) {
                    lim = 0x7FF;
                }
                high = ((lim & 0xFFF) << 12) | tile;
                if (!(words != 0)) {
                    goto no_div_1;
                }
 divide_1:
                result = high | (dxt / words);
                goto store_1;
 no_div_1:
                result = high | dxt;
 store_1:
                packet->w1 = result;
                GFX_PUT(cursor, 0xE7000000, 0);
                GFX_PUT(cursor, 0xFD100000, tex->unk8);
                GFX_PUT(cursor, 0xE6000000, 0);
                GFX_PUT(cursor, 0xF0000000, 0x0603C000);
                break;
            }
        } while (count-- != 0);
    }
    arg0->result = pkg;
    func_80104DE0(handle);
}



