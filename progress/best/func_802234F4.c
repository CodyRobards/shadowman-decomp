typedef struct { u32 w0; u32 w1; } DLCmd;

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} MeshVtx;

typedef struct { s16 x, y, z; } MeshPos;
typedef struct { u16 pos, uv, color; } MeshIndex;
typedef struct { s16 s, t; } MeshUV;
typedef struct { u8 pad[4]; u8 r, g, b, a; } MeshColor;
typedef struct { f32 x, y, z, w; } MeshXform;

typedef struct {
    u8 pad[0x18];
    u32 positions;
    u32 unk1C;
    u32 indices;
    u32 uvs;
    u32 colors;
} MeshData;

typedef struct {
    u8 count;
    u8 flags;
    u8 material;
    u8 pad03;
    u16 previous;
    u16 indexStart;
    u8 pad08[10];
} MeshFace;

typedef struct {
    union {
        u32 flags;
        struct { u8 type; u8 f1; u16 next; } b;
    } h;
    union {
        u32 word;
        struct { u8 w, h, ms, mt; } b;
    } u;
    u32 pal;
    u32 image;
} MeshImage;

extern MeshImage *gLoadedObject;
extern u8 gGammaLut[];
extern MeshXform *gTransitionPoints;
void free_buffer(s32);

#define SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01u << (w)) - 1u)) << (s)))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define TXL2WORDS(txls, b_txl) MAX(1, ((txls) * (b_txl) / 8))
#define TXL2WORDS_4b(txls) MAX(1, ((txls) / 16))
#define CALC_DXT(width, b_txl) (((1 << 11) + TXL2WORDS(width, b_txl) - 1) / TXL2WORDS(width, b_txl))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))

#define SetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) \
    { DLCmd *_g = (DLCmd *)(pkt); \
      _g->w0 = SHIFTL(0xF5, 24, 8) | SHIFTL(fmt, 21, 3) | SHIFTL(siz, 19, 2) | SHIFTL(line, 9, 9) | SHIFTL(tmem, 0, 9); \
      _g->w1 = SHIFTL(tile, 24, 3) | SHIFTL(palette, 20, 4) | SHIFTL(cmt, 18, 2) | SHIFTL(maskt, 14, 4) | \
               SHIFTL(shiftt, 10, 4) | SHIFTL(cms, 8, 2) | SHIFTL(masks, 4, 4) | SHIFTL(shifts, 0, 4); }
#define SetTileSize(pkt, tile, uls, ult, lrs, lrt) \
    { DLCmd *_g = (DLCmd *)(pkt); \
      _g->w0 = SHIFTL(0xF2, 24, 8) | SHIFTL(uls, 12, 12) | SHIFTL(ult, 0, 12); \
      _g->w1 = SHIFTL(tile, 24, 3) | SHIFTL(lrs, 12, 12) | SHIFTL(lrt, 0, 12); }
#define SetTextureImage(pkt, fmt, siz, width, i) \
    { DLCmd *_g = (DLCmd *)(pkt); \
      _g->w0 = SHIFTL(0xFD, 24, 8) | SHIFTL(fmt, 21, 3) | SHIFTL(siz, 19, 2) | SHIFTL((width) - 1, 0, 12); \
      _g->w1 = (u32)(i); }
#define NoOpCmd(pkt, c) \
    { DLCmd *_g = (DLCmd *)(pkt); _g->w0 = SHIFTL(c, 24, 8); _g->w1 = 0; }
#define LoadBlock(pkt, tile, uls, ult, lrs, dxt) \
    { DLCmd *_g = (DLCmd *)(pkt); \
      _g->w0 = SHIFTL(0xF3, 24, 8) | SHIFTL(uls, 12, 12) | SHIFTL(ult, 0, 12); \
      _g->w1 = SHIFTL(tile, 24, 3) | SHIFTL((MIN(lrs, 0x7FF)), 12, 12) | SHIFTL(dxt, 0, 12); }
#define LoadTLUTCmd(pkt, tile, count) \
    { DLCmd *_g = (DLCmd *)(pkt); \
      _g->w0 = SHIFTL(0xF0, 24, 8); \
      _g->w1 = SHIFTL(tile, 24, 3) | SHIFTL(count, 14, 10); }
#define Vertex(pkt, v, n, v0) \
    { DLCmd *_g = (DLCmd *)(pkt); \
      _g->w0 = SHIFTL(0x05, 24, 8) | SHIFTL(n, 12, 8) | SHIFTL((v0) + (n), 1, 7); \
      _g->w1 = (u32)(unsigned long)(v); }
#define TRI_W1(v0, v1, v2) (SHIFTL((v0) * 2, 16, 8) | SHIFTL((v1) * 2, 8, 8) | SHIFTL((v2) * 2, 0, 8))
#define Tri1(pkt, a, b, c) \
    { DLCmd *_g = (DLCmd *)(pkt); \
      _g->w0 = SHIFTL(0x05, 24, 8) | TRI_W1(a, b, c); \
      _g->w1 = 0; }
#define Tri2(pkt, a, b, c, d, e, f) \
    { DLCmd *_g = (DLCmd *)(pkt); \
      _g->w0 = SHIFTL(0x06, 24, 8) | TRI_W1(a, b, c); \
      _g->w1 = TRI_W1(d, e, f); }

static inline void flushVertices(MeshVtx *v, DLCmd *g, u32 n)
{
    DLCmd *_g = (DLCmd *)g;
    _g->w0 = SHIFTL(0x01, 24, 8) | SHIFTL(n, 12, 8) | SHIFTL(n, 1, 7);
    _g->w1 = (u32)(unsigned long)v;
}

static inline void loadImage(DLCmd **gp, s32 tex, s16 last, s32 mode)
{
    DLCmd *g = *gp;

    if (tex == last) {
        return;
    }
    if (mode == 1) {
        if (last != -1 && (gLoadedObject[tex].u.word & 0xFFFF0000) == (gLoadedObject[last].u.word & 0xFFFF0000)) {
            SetTextureImage(g++, 0, 3, 1, gLoadedObject[tex].image);
            NoOpCmd(g++, 0xE6);
            LoadBlock(g++, 7, 0, 0, gLoadedObject[tex].u.b.w * gLoadedObject[tex].u.b.h - 1, CALC_DXT(gLoadedObject[tex].u.b.w, 4));
        } else {
            SetTile(g++, 0, 3, 0, 0, 7, 0, 0, gLoadedObject[tex].u.b.mt, 0, 0, gLoadedObject[tex].u.word >> 8, 0);
            SetTile(g++, 0, 3, (gLoadedObject[tex].u.b.w * 2 + 7) >> 3, 0, 0, 0, 0, gLoadedObject[tex].u.b.mt, 0, 0, gLoadedObject[tex].u.word >> 8, 0);
            SetTileSize(g++, 0, 0, 0, (gLoadedObject[tex].u.b.w - 1) << 2, (gLoadedObject[tex].u.b.h - 1) << 2);
            SetTextureImage(g++, 0, 3, 1, gLoadedObject[tex].image);
            NoOpCmd(g++, 0xE6);
            LoadBlock(g++, 7, 0, 0, gLoadedObject[tex].u.b.w * gLoadedObject[tex].u.b.h - 1, CALC_DXT(gLoadedObject[tex].u.b.w, 4));
        }
    } else {
        if (last != -1 && (gLoadedObject[tex].u.word & 0xFFFF0000) == (gLoadedObject[last].u.word & 0xFFFF0000)) {
            SetTextureImage(g++, 0, 2, 1, gLoadedObject[tex].image);
            NoOpCmd(g++, 0xE6);
            LoadBlock(g++, 7, 0, 0, ((gLoadedObject[tex].u.b.w * gLoadedObject[tex].u.b.h + 3) >> 2) - 1, CALC_DXT_4b(gLoadedObject[tex].u.b.w));
            NoOpCmd(g++, 0xE7);
            SetTextureImage(g++, 0, 2, 1, gLoadedObject[tex].pal);
            NoOpCmd(g++, 0xE6);
            LoadTLUTCmd(g++, 6, 15);
        } else {
            SetTile(g++, 0, 2, 0, 0, 7, 0, 0, gLoadedObject[tex].u.b.mt, 0, 0, gLoadedObject[tex].u.word >> 8, 0);
            SetTile(g++, 0, 0, ((gLoadedObject[tex].u.b.w >> 1) + 7) >> 3, 0, 0, 0, 0, gLoadedObject[tex].u.b.mt, 0, 0, gLoadedObject[tex].u.word >> 8, 0);
            SetTileSize(g++, 0, 0, 0, (gLoadedObject[tex].u.b.w - 1) << 2, (gLoadedObject[tex].u.b.h - 1) << 2);
            SetTile(g++, 0, 0, 0, 0x100, 6, 0, 0, 0, 0, 0, 0, 0);
            SetTextureImage(g++, 0, 2, 1, gLoadedObject[tex].image);
            NoOpCmd(g++, 0xE6);
            LoadBlock(g++, 7, 0, 0, ((gLoadedObject[tex].u.b.w * gLoadedObject[tex].u.b.h + 3) >> 2) - 1, CALC_DXT_4b(gLoadedObject[tex].u.b.w));
            NoOpCmd(g++, 0xE7);
            SetTextureImage(g++, 0, 2, 1, gLoadedObject[tex].pal);
            NoOpCmd(g++, 0xE6);
            LoadTLUTCmd(g++, 6, 15);
        }
    }
    *gp = g;
}

static inline void addFaceFixed(DLCmd **gp, MeshVtx **vp, MeshData *mesh, MeshFace *face, u8 base)
{
    DLCmd *g = *gp;
    MeshVtx *v = *vp;
    s32 i;
    s32 n = face->count;
    MeshUV *uvs = (MeshUV *)(unsigned long)mesh->uvs;
    MeshColor *colors = (MeshColor *)(unsigned long)mesh->colors;
    MeshIndex *idx = &((MeshIndex *)(unsigned long)mesh->indices)[face->indexStart];
    MeshPos *p;

    for (i = 0; i < n; i++, idx++, v++) {
        p = &((MeshPos *)(unsigned long)mesh->positions)[idx->pos];
        v->x = p->x;
        v->y = p->y;
        v->z = p->z;
        v->flag = 0;
        v->s = uvs[idx->uv].s;
        v->t = uvs[idx->uv].t;
        v->r = gGammaLut[colors[idx->color].r];
        v->g = gGammaLut[colors[idx->color].g];
        v->b = gGammaLut[colors[idx->color].b];
        v->a = colors[idx->color].a;
    }
    for (i = 1; i <= n - 3; i += 2) {
        Tri2(g++, base, base + i, base + i + 1, base, base + i + 1, base + i + 2);
    }
    if (n & 1) {
        Tri1(g++, base, base + i, base + i + 1);
    }
    *vp = v;
    *gp = g;
}

static inline void addFaceXform(DLCmd **gp, MeshVtx **vp, MeshData *mesh, MeshFace *face, u8 base)
{
    DLCmd *g = *gp;
    MeshVtx *v = *vp;
    s32 i;
    s32 n = face->count;
    MeshUV *uvs = (MeshUV *)(unsigned long)mesh->uvs;
    MeshColor *colors = (MeshColor *)(unsigned long)mesh->colors;
    MeshIndex *idx = &((MeshIndex *)(unsigned long)mesh->indices)[face->indexStart];
    MeshXform *p;

    for (i = 0; i < n; i++, idx++, v++) {
        p = &gTransitionPoints[idx->pos];
        __builtin_sn_round_w_s_to(v->x, p->x);
        __builtin_sn_round_w_s_to(v->y, p->y);
        __builtin_sn_round_w_s_to(v->z, p->z);
        v->flag = 0;
        v->s = uvs[idx->uv].s;
        v->t = uvs[idx->uv].t;
        v->r = gGammaLut[colors[idx->color].r];
        v->g = gGammaLut[colors[idx->color].g];
        v->b = gGammaLut[colors[idx->color].b];
        v->a = colors[idx->color].a;
    }
    for (i = 1; i <= n - 3; i += 2) {
        Tri2(g++, base, base + i, base + i + 1, base, base + i + 1, base + i + 2);
    }
    if (n & 1) {
        Tri1(g++, base, base + i, base + i + 1);
    }
    *vp = v;
    *gp = g;
}

MeshVtx *func_802234F4(DLCmd *gfx, MeshVtx *vtx, MeshData *mesh, MeshFace *face, s32 nfaces, u8 mode, u8 fixed)
{
    register DLCmd *batch;
    MeshVtx *start;
    s16 lastTex;
    u8 count;
    lastTex = -1;
    count = 32;
    batch = NULL;

    for (; nfaces != 0; nfaces--, face++) {
        if (!(face->flags & 4) && (*(u16 *)face & 0x80)) {
            if (count + face->count > 32) {
                if (batch != NULL) {
                    flushVertices(start, batch, count);
                }
                count = 0;
                batch = gfx++;
                start = vtx;
            }
            loadImage(&gfx, face->material, lastTex, mode);
            lastTex = face->material;
            if (fixed) {
                addFaceFixed(&gfx, &vtx, mesh, face, count);
            } else {
                addFaceXform(&gfx, &vtx, mesh, face, count);
            }
            count += face->count;
        }
    }
    {
        DLCmd *_g;
        _g = gfx++;
        _g->w0 = 0xD8380002;
        _g->w1 = 0x40;
    }
    NoOpCmd(gfx++, 0xDF);
    if (batch != NULL) {
        flushVertices(batch, start, count);
    }
    free_buffer((s32)(unsigned long)gfx);
    return vtx;
}
