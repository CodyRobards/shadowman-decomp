typedef struct { u32 w0, w1; } Gfx224;
typedef struct { u8 pad[0x12]; } Vtx224;
typedef struct {
    u8 pad0[0x14];
    Vtx224 *verts;
    u8 pad18[0x18];
    u16 unk30;
    u8 pad32[0xA];
    u16 flags;
    u8 pad3E[2];
    u16 lists[3];
    u16 counts[3];
} Rec224;
typedef struct { u8 pad0[0x64]; Rec224 *rec; } Obj224;
Gfx224 *alloc_display_list(u16);
s32 alloc_vertices(s32);
s32 func_802234F4(void *, s32, void *, void *, s32, s32, s32);
s32 select_transition_faces(void *, void *, u16, s16, s32);
void emit_othermode_layer0(s32);
void emit_othermode_layer1(s32);
void emit_othermode_layer2(s32);
void apply_vertex_lighting(void *);
extern s32 gSystemFlags;
extern Gfx224 *gDisplayListPosLayer0;
extern Gfx224 *gDisplayListPos;
extern Gfx224 *gDisplayListPosLayer2;
extern s32 gFixedScaleMatrix;
#define PKT(pkt, a, b) { Gfx224 *_g = (pkt); _g->w0 = (a); _g->w1 = (u32)(uintptr_t)(b); }

/**
 * For each non-empty layer of a model's transition mesh: branches from the layer display-list cursor
 * (0xDE packet) to a new sub-display-list, binds the texture segment (0xDA380002 packet), emits that
 * layer's face packets, and advances the vertex cursor by the layer's vertex count. Skips layers with
 * no selected faces or no vertex allocation.
 */
void build_transition_display_lists(Obj224 *arg0, u8 arg1) {
    Vtx224 *verts;
    s32 r;
    s32 id;
    Gfx224 *g, *dl, *p;

    Rec224 *rec = arg0->rec;

    if (!(gSystemFlags & 4)) {
        return;
    }
    verts = rec->verts;
    id = select_transition_faces(rec, verts, rec->unk30, rec->flags, arg1);
    if (id == 0) {
        return;
    }
    r = alloc_vertices(id);
    if (r == 0) {
        return;
    }
    if (rec->flags & 8) {
        apply_vertex_lighting(arg0);
    }
    if (rec->lists[0] != 0) {
        Gfx224 *dl;
        dl = alloc_display_list(rec->lists[0]);
        g = dl;
        if (dl == NULL) {
            return;
        }
        emit_othermode_layer0(0x3F);
        PKT(gDisplayListPosLayer0++, 0xDE000000, dl);
        PKT(g++, 0xDA380002, &gFixedScaleMatrix);
        r = func_802234F4(g, r, rec, verts, rec->counts[0], 0, 0);
        verts += rec->counts[0];
    }
    if (rec->lists[1] != 0) {
        Gfx224 *dl;
        dl = alloc_display_list(rec->lists[1]);
        g = dl;
        if (dl == NULL) {
            return;
        }
        emit_othermode_layer1(0x3F);
        PKT(gDisplayListPos++, 0xDE000000, dl);
        PKT(g++, 0xDA380002, &gFixedScaleMatrix);
        r = func_802234F4(g, r, rec, verts, rec->counts[1], 1, 0);
        verts += rec->counts[1];
    }
    if (rec->lists[2] != 0) {
        Gfx224 *dl;
        dl = alloc_display_list(rec->lists[2]);
        g = dl;
        if (dl == NULL) {
            return;
        }
        emit_othermode_layer2(0x3F);
        PKT(gDisplayListPosLayer2++, 0xDE000000, dl);
        PKT(g++, 0xDA380002, &gFixedScaleMatrix);
        func_802234F4(g, r, rec, verts, rec->counts[2], 2, 0);
    }
}
