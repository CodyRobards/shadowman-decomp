typedef struct { u32 w0; u32 w1; } LGfx;
#define SH(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define PKT(p, a, b) { LGfx *_g = (LGfx *)(p); _g->w0 = (a); _g->w1 = (u32)(b); }
#define SETIMG(p, f, s, w, i) PKT(p, SH(0xFD, 24, 8) | SH(f, 21, 3) | SH(s, 19, 2) | SH((w) - 1, 0, 12), i)
#define SETTILE(p, f, s, l, m, t, pal, cmt, mt, st, cms, ms, ss) PKT(p, \
    SH(0xF5, 24, 8) | SH(f, 21, 3) | SH(s, 19, 2) | SH(l, 9, 9) | SH(m, 0, 9), \
    SH(t, 24, 3) | SH(pal, 20, 4) | SH(cmt, 18, 2) | SH(mt, 14, 4) | SH(st, 10, 4) | SH(cms, 8, 2) | SH(ms, 4, 4) | SH(ss, 0, 4))
#define SYNC(p, c) PKT(p, SH(c, 24, 8), 0)
#define TILESIZE(p, t, x, y) PKT(p, SH(0xF2, 24, 8), SH(t, 24, 3) | SH(x, 12, 12) | SH(y, 0, 12))
#define MAXI(a, b) (((a) > (b)) ? (a) : (b))
#define MINI(a, b) (((a) < (b)) ? (a) : (b))
#define TXL2WORDS(w, b) MAXI(1, (w) * (b) / 8)
#define CALC_DXT(w, b) (((1 << 11) + TXL2WORDS(w, b) - 1) / TXL2WORDS(w, b))
#define TXL2WORDS_4b(w) MAXI(1, (w) / 16)
#define CALC_DXT_4b(w) (((1 << 11) + TXL2WORDS_4b(w) - 1) / TXL2WORDS_4b(w))
#define LOADBLOCK(p, t, n, dxt) PKT(p, SH(0xF3, 24, 8), SH(t, 24, 3) | SH(MINI(n, 2047), 12, 12) | SH(dxt, 0, 12))
#define LOADTLUT(p, t, n) PKT(p, SH(0xF0, 24, 8), SH(t, 24, 3) | SH(n, 14, 10))
#define SPVERTEX(p, v, n, v0) PKT(p, SH(1, 24, 8) | SH(n, 12, 8) | SH((v0) + (n), 1, 7), v)
#define TRI(a, b, c) (SH((a) * 2, 16, 8) | SH((b) * 2, 8, 8) | SH((c) * 2, 0, 8))
#define TRI1(p, a, b, c) PKT(p, SH(5, 24, 8) | TRI(a, b, c), 0)
#define TRI2(p, a, b, c, d, e, f) PKT(p, SH(6, 24, 8) | TRI(a, b, c), TRI(d, e, f))

typedef struct { f32 x, y, z; } LVec;
typedef struct { u8 type; u8 pad1[3]; u32 w : 8; u32 h : 8; u32 unk6 : 4; u32 masks : 4; u32 maskt : 8; void *pal; void *image; } LTex;
typedef struct { u8 pad0[0x3C]; f32 rot[9]; LVec pos; } LCam;
typedef struct { u8 b[16]; } LVtx;

extern LGfx *gDisplayListPosLayer0;
extern LGfx *gDisplayListPos;
extern LGfx *gDisplayListPosLayer2;
extern f32 D_80058EA8[4][4];
extern LCam *gView;
void convert_float_matrix_to_fixed(f32 (*)[4], void *);
void *alloc_fixed_matrix(void);
void *alloc_display_list(s32);
void free_buffer(void *);
s32 build_view_matrix(f32 *, f32 (*)[4]);
void emit_othermode_layer0(s32);
void emit_othermode_layer1(s32);
void emit_othermode_layer2(s32);

static inline void rotate(LVec *out, f32 *m, LVec *in)
{
    f32 x = in->x;
    f32 y = in->y;
    f32 z = in->z;
    out->x = x * m[0] + y * m[1] + z * m[2];
    out->y = x * m[3] + y * m[4] + z * m[5];
    out->z = x * m[6] + y * m[7] + z * m[8];
}

/**
 * Builds and queues a display list that draws a textured strip of quads/polygons from a vertex buffer:
 * converts an optional world offset into a fixed-point view matrix, emits the texture load commands
 * for the texture type (8-bit or 4-bit with palette), then SPVERTEX/TRI commands in batches of up to
 * 32/sides vertices, and finally branches to the list on the render layer matching the texture type.
 */
void emit_textured_strip(LVtx *vtx, s32 count, s32 sides, LTex *tex, LVec *offset)
{
    f32 viewMatrix[4][4];
    LVec delta;
    LVec saved;
    LGfx *dlStart;
    LGfx *dlPos;
    void *mtx;
    s32 polys;
    u16 perLoad;
    u16 idx;
    u16 j;
    u16 cmdCount;
    s32 n;

    if (count == 0) {
        return;
    }
    polys = count / sides;
    n = (tex->type == 1) ? 10 : 16;
    perLoad = 32 / sides;
    perLoad *= sides;
    cmdCount = n + (count + perLoad - 1) / perLoad;
    if (sides >= 4) {
        cmdCount += polys * ((sides - 4) / 2 + 1);
    }
    if (sides & 1) {
        cmdCount += polys;
    }
    dlPos = alloc_display_list((u16) cmdCount);
    dlStart = dlPos;
    if (dlPos == NULL) {
        return;
    }
    mtx = alloc_fixed_matrix();
    if (mtx == NULL) {
        free_buffer(dlStart);
        return;
    }
    if (offset != NULL) {
        saved.x = gView->pos.x;
        saved.y = gView->pos.y;
        saved.z = gView->pos.z;
        rotate(&delta, gView->rot, offset);
        gView->pos.x += delta.x;
        gView->pos.y += delta.y;
        gView->pos.z += delta.z;
        if (build_view_matrix(gView->rot, viewMatrix) == 0) {
            return;
        }
        gView->pos.x = saved.x;
        gView->pos.y = saved.y;
        gView->pos.z = saved.z;
        convert_float_matrix_to_fixed(viewMatrix, mtx);
    } else {
        convert_float_matrix_to_fixed(D_80058EA8, mtx);
    }
    PKT(dlPos++, 0xDA380000, mtx);
    if (tex->type == 1) {
        SETTILE(dlPos++, 0, 3, 0, 0, 7, 0, 0, tex->maskt, 0, 0, tex->masks, 0);
        SETTILE(dlPos++, 0, 3, ((tex->w * 2) + 7) >> 3, 0, 0, 0, 0, tex->maskt, 0, 0, tex->masks, 0);
        TILESIZE(dlPos++, 0, (tex->w - 1) << 2, (tex->h - 1) << 2);
        SETIMG(dlPos++, 0, 3, 1, tex->image);
        SYNC(dlPos++, 0xE6);
        LOADBLOCK(dlPos++, 7, tex->w * tex->h - 1, CALC_DXT(tex->w, 4));
    } else {
        SETTILE(dlPos++, 0, 2, 0, 0, 7, 0, 0, tex->maskt, 0, 0, tex->masks, 0);
        SETTILE(dlPos++, 0, 0, ((tex->w >> 1) + 7) >> 3, 0, 0, 0, 0, tex->maskt, 0, 0, tex->masks, 0);
        TILESIZE(dlPos++, 0, (tex->w - 1) << 2, (tex->h - 1) << 2);
        SETTILE(dlPos++, 0, 0, 0, 256, 6, 0, 0, 0, 0, 0, 0, 0);
        SETIMG(dlPos++, 0, 2, 1, tex->image);
        SYNC(dlPos++, 0xE6);
        LOADBLOCK(dlPos++, 7, ((tex->w * tex->h + 3) >> 2) - 1, CALC_DXT_4b(tex->w));
        SYNC(dlPos++, 0xE7);
        SETIMG(dlPos++, 0, 2, 1, tex->pal);
        SYNC(dlPos++, 0xE6);
        LOADTLUT(dlPos++, 6, 15);
    }
    idx = perLoad;
    while (polys--) {
        if (idx >= perLoad) {
            if (count < perLoad) {
                SPVERTEX(dlPos++, vtx, count, 0);
            } else {
                SPVERTEX(dlPos++, vtx, perLoad, 0);
            }
            idx = 0;
        }
        for (j = 1; j <= sides - 3; j += 2) {
            TRI2(dlPos++, idx, idx + j, idx + j + 1, idx, idx + j + 1, idx + j + 2);
        }
        if (sides & 1) {
            TRI1(dlPos++, idx, idx + j, idx + j + 1);
        }
        count -= sides;
        idx += sides;
        vtx += sides;
    }
    PKT(dlPos++, 0xD8380002, 0x40);
    PKT(dlPos++, 0xDF000000, 0);
    switch (tex->type) {
    case 0:
        emit_othermode_layer0(9);
        PKT(gDisplayListPosLayer0++, 0xDE000000, dlStart);
        break;
    case 1:
        emit_othermode_layer1(0x12);
        PKT(gDisplayListPos++, 0xDE000000, dlStart);
        break;
    case 2:
        emit_othermode_layer2(0x24);
        PKT(gDisplayListPosLayer2++, 0xDE000000, dlStart);
        break;
    }
}
