typedef struct { u32 w0; u32 w1; } LGfx;
typedef struct {
  char pad0[0x14];
  u8 *verts;
  char pad18[0x18];
  u16 m30;
  u16 m32;
  char pad34[8];
  union { s32 w; s16 h; u16 uh; } flags;
  u16 m40; u16 m42; u16 m44; u16 m46; u16 m48; u16 m4A;
} LRec;
typedef struct { char pad0[0x64]; LRec *rec; } LObj;
s32 alloc_vertices();
s32 update_mesh_face_visibility();
s32 test_model_against_view_frustum();
s32 build_view_matrix();
s32 alloc_fixed_matrix();
LGfx *alloc_display_list();
s32 func_802234F4();
extern s32 gSystemFlags;
extern LGfx *gDisplayListPosLayer0;
extern LGfx *gDisplayListPos;
extern LGfx *gDisplayListPosLayer2;
extern s32 gView;

#define CMD(pkt, a, b) { LGfx *_g = (pkt); _g->w0 = (a); _g->w1 = (u32)(b); }

/**
 * Draw a model through the flag-4 path: unless the record's flags select the
 * other draw path or visibility rejects it, allocate the visible vertices,
 * build a float matrix from the view (gView+0x3C), convert it to fixed
 * point, then emit up to three display-list passes (the counts at
 * rec+0x40/0x42/0x44), each branching to its own list and loading the
 * fixed matrix (G_MTX 0xDA...) before building its triangles.
 */
void draw_model_with_view_matrix(LObj *obj, u8 mode)
{
  f32 mf[4][4];
  LRec *rec = obj->rec;
  u8 *vertCursor;
  s32 visibleCount;
  s32 vertexBuffer;
  s32 fixedMatrix;
  LGfx *gfxCursor;

  if (!(gSystemFlags & 4)) {
    return;
  }
  if (rec->flags.w & 0x7F) {
    build_and_enqueue_model_display_list(obj, rec);
    return;
  }
  if (mode) {
    s32 checkResult = test_model_against_view_frustum(rec, 0, rec->m32);
    if (checkResult == 0) {
      return;
    }
    if (checkResult == 1) {
      mode = 0;
    }
  }
  vertCursor = rec->verts;
  visibleCount = update_mesh_face_visibility(obj, rec, vertCursor, rec->m30, rec->flags.h, mode);
  if (visibleCount == 0) {
    return;
  }
  vertexBuffer = alloc_vertices(visibleCount);
  if (vertexBuffer == 0) {
    return;
  }
  if (rec->flags.uh & 8) {
    apply_vertex_lighting(obj);
  }
  if (build_view_matrix(gView + 0x3C, mf) == 0) {
    return;
  }
  fixedMatrix = alloc_fixed_matrix();
  if (fixedMatrix == 0) {
    free_buffer(vertexBuffer);
    return;
  }
  convert_float_matrix_to_fixed(mf, fixedMatrix);
  if (rec->m40) { LGfx *dl; dl = alloc_display_list(rec->m40); gfxCursor = dl; if (dl == 0) { return; } emit_othermode_layer0(0x3F); CMD(gDisplayListPosLayer0++, 0xDE000000, dl); CMD(gfxCursor++, 0xDA380000, fixedMatrix); vertexBuffer = func_802234F4(gfxCursor, vertexBuffer, rec, vertCursor, rec->m46, 0, 1); vertCursor += rec->m46 * 0x12; }
  if (rec->m42) { LGfx *dl; dl = alloc_display_list(rec->m42); gfxCursor = dl; if (dl == 0) { return; } emit_othermode_layer1(0x3F); CMD(gDisplayListPos++, 0xDE000000, dl); CMD(gfxCursor++, 0xDA380000, fixedMatrix); vertexBuffer = func_802234F4(gfxCursor, vertexBuffer, rec, vertCursor, rec->m48, 1, 1); vertCursor += rec->m48 * 0x12; }
  if (rec->m44) { LGfx *dl; dl = alloc_display_list(rec->m44); gfxCursor = dl; if (dl == 0) { return; } emit_othermode_layer2(0x3F); CMD(gDisplayListPosLayer2++, 0xDE000000, dl); CMD(gfxCursor++, 0xDA380000, fixedMatrix); vertexBuffer = func_802234F4(gfxCursor, vertexBuffer, rec, vertCursor, rec->m4A, 2, 1); vertCursor += rec->m4A * 0x12; }
}
