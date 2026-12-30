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
s32 func_80224820();
s32 func_802228F0();
s32 func_8021D4C0();
LGfx *alloc_display_list();
s32 func_802234F4();
extern s32 D_8002C0F0;
extern LGfx *D_8005387C;
extern LGfx *gDisplayListPos;
extern LGfx *D_800569A4;
extern s32 gView;

#define CMD(pkt, a, b) { LGfx *_g = (pkt); _g->w0 = (a); _g->w1 = (u32)(b); }

void draw_model_with_view_matrix(LObj *obj, u8 arg1)
{
  f32 mf[4][4];
  LRec *rec = obj->rec;
  u8 *verts;
  s32 r;
  s32 data;
  s32 m;
  LGfx *gfx;

  if (!(D_8002C0F0 & 4)) {
    return;
  }
  if (rec->flags.w & 0x7F) {
    func_802245B8(obj, rec);
    return;
  }
  if (arg1) {
    s32 r = func_80224820(rec, 0, rec->m32);
    if (r == 0) {
      return;
    }
    if (r == 1) {
      arg1 = 0;
    }
  }
  verts = rec->verts;
  r = update_mesh_face_visibility(obj, rec, verts, rec->m30, rec->flags.h, arg1);
  if (r == 0) {
    return;
  }
  data = alloc_vertices(r);
  if (data == 0) {
    return;
  }
  if (rec->flags.uh & 8) {
    func_802387D8(obj);
  }
  if (func_802228F0(gView + 0x3C, mf) == 0) {
    return;
  }
  m = func_8021D4C0();
  if (m == 0) {
    freeBuffer(data);
    return;
  }
  convert_float_matrix_to_fixed(mf, m);
  if (rec->m40) { LGfx *dl; dl = alloc_display_list(rec->m40); gfx = dl; if (dl == 0) { return; } func_80225910(0x3F); CMD(D_8005387C++, 0xDE000000, dl); CMD(gfx++, 0xDA380000, m); data = func_802234F4(gfx, data, rec, verts, rec->m46, 0, 1); verts += rec->m46 * 0x12; }
  if (rec->m42) { LGfx *dl; dl = alloc_display_list(rec->m42); gfx = dl; if (dl == 0) { return; } func_802259B0(0x3F); CMD(gDisplayListPos++, 0xDE000000, dl); CMD(gfx++, 0xDA380000, m); data = func_802234F4(gfx, data, rec, verts, rec->m48, 1, 1); verts += rec->m48 * 0x12; }
  if (rec->m44) { LGfx *dl; dl = alloc_display_list(rec->m44); gfx = dl; if (dl == 0) { return; } func_80225A50(0x3F); CMD(D_800569A4++, 0xDE000000, dl); CMD(gfx++, 0xDA380000, m); data = func_802234F4(gfx, data, rec, verts, rec->m4A, 2, 1); verts += rec->m4A * 0x12; }
}
