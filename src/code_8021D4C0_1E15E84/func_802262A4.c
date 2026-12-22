#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
typedef struct { u32 w0; u32 w1; } Gwords;
typedef union { Gwords words; long long int force_structure_alignment; } Gfx;
typedef struct { s16 ob[3]; u16 flag; s16 tc[2]; u8 cn[4]; } Vtx;

typedef struct {
    u32 type : 8;
    u32 flag : 1;
    u32 pad : 7;
    u32 next : 16;
    u32 width : 8;
    u32 height : 8;
    u32 pad6 : 4;
    u32 masks : 4;
    u32 pad7 : 4;
    u32 maskt : 4;
    void *palette;
    void *image;
} Material;

typedef struct { u8 num; u8 pad1[3]; s16 next; u16 start; u8 pad8[0xA]; } Face;
typedef struct { u16 pos; u16 st; u16 color; } FaceVtx;
typedef struct { u16 x, y, z; } Pos;
typedef struct { u16 s, t; } TexCoord;
typedef struct { u8 pad0[4]; u8 r, g, b, a; } Color;
typedef struct {
    u8 pad0[0x14];
    Face *faces;
    Pos *positions;
    u8 pad1C[4];
    FaceVtx *faceVtx;
    TexCoord *texCoords;
    Color *colors;
} Model;

extern Material *D_8002C1B0;
extern u16 D_8002C290;
extern u16 D_8002C292;
extern s16 D_80059200[];
extern u8 D_80059540[];
extern u8 D_8006A820[];
void func_802421A4(u8, Material *);
void func_8021E3BC(Gfx *gfx);

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define gCmd(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (a); _g->words.w1 = (u32)(b); }
#define gDPSetTextureImage(pkt, f, s, w, i) gCmd(pkt, _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w) - 1, 0, 12), i)
#define gDPLoadSync(pkt) gCmd(pkt, _SHIFTL(0xE6, 24, 8), 0)
#define gDPPipeSync(pkt) gCmd(pkt, _SHIFTL(0xE7, 24, 8), 0)
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) \
    gCmd(pkt, _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9), \
         _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | \
         _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4))
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) \
    gCmd(pkt, _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12), \
         _SHIFTL(tile, 24, 3) | _SHIFTL(MIN(lrs, 2047), 12, 12) | _SHIFTL(dxt, 0, 12))
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) \
    gCmd(pkt, _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12), \
         _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12))
#define gDPLoadTLUTCmd(pkt, tile, count) gCmd(pkt, _SHIFTL(0xF0, 24, 8), _SHIFTL(tile, 24, 3) | _SHIFTL(count, 14, 10))
#define gSPVertex(pkt, v, n, v0) gCmd(pkt, _SHIFTL(0x01, 24, 8) | _SHIFTL((n), 12, 8) | _SHIFTL((v0) + (n), 1, 7), v)
#define TRI(v0, v1, v2) (_SHIFTL((v0) * 2, 16, 8) | _SHIFTL((v1) * 2, 8, 8) | _SHIFTL((v2) * 2, 0, 8))
#define gSP1Triangle(pkt, v0, v1, v2) gCmd(pkt, _SHIFTL(0x05, 24, 8) | TRI(v0, v1, v2), 0)
#define gSP2Triangles(pkt, v00, v01, v02, v10, v11, v12) gCmd(pkt, _SHIFTL(0x06, 24, 8) | TRI(v00, v01, v02), TRI(v10, v11, v12))
#define gSPPopMatrix(pkt, n) gCmd(pkt, 0xD8380002, (n) * 64)
#define gSPEndDisplayList(pkt) gCmd(pkt, 0xDF000000, 0)

#define TXL2WORDS(txls, b) MAX(1, ((txls) * (b) / 8))
#define CALC_DXT(w, b) (((1 << 11) + TXL2WORDS(w, b) - 1) / TXL2WORDS(w, b))
#define TXL2WORDS_4b(txls) MAX(1, ((txls) / 16))
#define CALC_DXT_4b(w) (((1 << 11) + TXL2WORDS_4b(w) - 1) / TXL2WORDS_4b(w))

#define TILES_32(g, m) \
    gDPSetTile(g++, 0, 3, 0, 0, 7, 0, 0, (((u8 *)(m))[7] & 0xF), 0, 0, m->masks, 0); \
    gDPSetTile(g++, 0, 3, ((m->width * 2) + 7) >> 3, 0, 0, 0, 0, (((u8 *)(m))[7] & 0xF), 0, 0, m->masks, 0); \
    gDPSetTileSize(g++, 0, 0, 0, (m->width - 1) << 2, (m->height - 1) << 2);

#define LOAD_32_AT(g, m, first) \
    gDPSetTextureImage(first, 0, 3, 1, m->image); \
    gDPLoadSync(g++); \
    gDPLoadBlock(g++, 7, 0, 0, (m->width * m->height) - 1, CALC_DXT(m->width, 4));

#define TILES_4(g, m) \
    gDPSetTile(g++, 0, 2, 0, 0, 7, 0, 0, (((u8 *)(m))[7] & 0xF), 0, 0, m->masks, 0); \
    gDPSetTile(g++, 0, 0, ((m->width >> 1) + 7) >> 3, 0, 0, 0, 0, (((u8 *)(m))[7] & 0xF), 0, 0, m->masks, 0); \
    gDPSetTileSize(g++, 0, 0, 0, (m->width - 1) << 2, (m->height - 1) << 2); \
    gDPSetTile(g++, 0, 0, 0, 0x100, 6, 0, 0, 0, 0, 0, 0, 0);

#define LOAD_4_AT(g, m, first) \
    gDPSetTextureImage(first, 0, 2, 1, m->image); \
    gDPLoadSync(g++); \
    gDPLoadBlock(g++, 7, 0, 0, ((m->width * m->height + 3) >> 2) - 1, CALC_DXT_4b(m->width)); \
    gDPPipeSync(g++); \
    gDPSetTextureImage(g++, 0, 2, 1, m->palette); \
    gDPLoadSync(g++); \
    gDPLoadTLUTCmd(g++, 6, 15);

inline static void drawFace(Gfx **gfxp, Vtx **vtxp, Model *model, Face *face, u8 base, u16 uoff, u16 voff) {
    Gfx *gfx = *gfxp;
    Vtx *vtx = *vtxp;
    FaceVtx *fv = &model->faceVtx[face->start];
    s32 num = face->num;
    TexCoord *tc = model->texCoords;
    Color *col = model->colors;
    s32 i;

    for (i = 0; i < num;) {
        Pos *p = &model->positions[fv->pos];

        vtx->ob[0] = p->x;
        vtx->ob[1] = p->y;
        vtx->ob[2] = p->z;
        vtx->flag = 0;
        vtx->tc[0] = tc[fv->st].s + uoff;
        vtx->tc[1] = tc[fv->st].t + voff;
        vtx->cn[0] = D_80059540[col[fv->color].r];
        vtx->cn[1] = D_80059540[col[fv->color].g];
        vtx->cn[2] = D_80059540[col[fv->color].b];
        vtx->cn[3] = col[fv->color].a;
        i++;
        fv++;
        vtx++;
    }
    {
    s32 last = num - 3;
    i = 1;
    if (last > 0) {
        do {
            gSP2Triangles(gfx++, base, base + i, base + i + 1, base, base + i + 1, base + i + 2);
            i += 2;
        } while (last >= i);
    }
    }
    if (num & 1) {
        gSP1Triangle(gfx++, base, base + i, base + i + 1);
    }
    *vtxp = vtx;
    *gfxp = gfx;
}

Vtx *func_802262A4(Gfx *gfx, Vtx *vtx, Model *model, s16 index) {
    Material *prev = NULL;
    Gfx *vtxCmd = NULL;
    u8 count = 32;
    Vtx *vtxStart;

    D_8002C292 = 0;
    D_8002C290 = 0;
    while (index != -1) {
        u8 id = D_8006A820[index];
        Material *mat = &D_8002C1B0[id];
        Gfx *g = gfx;
        u16 uoff;
        u16 voff;
        s16 tri;
        Face *face;

        Gfx *first = g;

        if (prev != NULL && mat->width == prev->width && mat->height == prev->height) {
            g++;
            if (mat->type == 1) {
                LOAD_32_AT(g, mat, first);
            } else {
                LOAD_4_AT(g, mat, first);
            }
        } else {
            if (mat->type == 1) {
                TILES_32(g, mat);
                LOAD_32_AT(g, mat, g++);
            } else {
                TILES_4(g, mat);
                LOAD_4_AT(g, mat, g++);
            }
        }
        if (*(u32 *)(void *)mat & 0x800000) {
            func_802421A4(id, mat);
        } else if (prev != NULL && (*(u32 *)(void *)prev & 0x800000)) {
            D_8002C292 = 0;
            D_8002C290 = 0;
        }
        prev = mat;
        gfx = g;

        uoff = D_8002C290;
        voff = D_8002C292;
        tri = D_80059200[index];
        D_80059200[index] = -1;
        index = D_8002C1B0[index].next;
        do {
            face = &model->faces[tri];

            if (count + face->num > 32) {
                if (vtxCmd != NULL) {
                    gSPVertex(vtxCmd, vtxStart, count, 0);
                }
                count = 0;
                vtxCmd = gfx;
                vtxStart = vtx;
                gfx++;
            }
            drawFace(&gfx, &vtx, model, face, count, uoff, voff);
            tri = face->next;
            count += face->num;
        } while (face->next != -1);
    }
    if (vtxCmd != NULL) {
        gSPVertex(vtxCmd, vtxStart, count, 0);
    }
    gSPPopMatrix(gfx++, 1);
    gSPEndDisplayList(gfx++);
    func_8021E3BC(gfx);
    return vtx;
}


