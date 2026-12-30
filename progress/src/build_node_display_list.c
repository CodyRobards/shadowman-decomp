#define GCMD(pkt, a, b) { GfxF1FC *_g = (GfxF1FC *)(pkt); _g->w0 = (a); _g->w1 = (b); }
typedef struct 
{
  u32 w0;
  u32 w1;
} GfxF1FC;
typedef struct Node_8021F4D0
{
  u16 flags;
  u8 pad02[2];
  u8 unk04;
  u8 unk05;
  u8 pad06[2];
  struct Node_8021F4D0 *next;
  s32 unk0C;
} Node_8021F4D0;
void convert_float_matrix_to_fixed(s32 *, s32);
s32 alloc_fixed_matrix(void);
GfxF1FC *alloc_display_list(s32);
GfxF1FC *load_texture_tile(GfxF1FC *, s32, s32, s32, s32, s32);
GfxF1FC *emit_lit_display_list_entries(GfxF1FC *, Node_8021F4D0 *);
GfxF1FC *emit_textured_display_list_entries(GfxF1FC *, Node_8021F4D0 *);
extern GfxF1FC *gDisplayListPos;
extern Node_8021F4D0 *gDisplayNodeListHead;
extern s32 gDisplayEntryCount;
extern s32 D_80058E0C;
extern s32 D_80058E10;
extern s32 gLoadedEntryMatrix;
extern s32 D_80058EA8;
inline static int inline_fn(int arg0)
{
  return D_80058E0C + (D_80058E10 + arg0);
}

/**
 * Builds one frame's display list for the linked node list (head gDisplayNodeListHead): allocates a display-list
 * block and a matrix block, converts the float matrix at D_80058EA8 to fixed point, loads it, then
 * walks the nodes. Each node's texture tile is loaded, and node flags select the pass: flag 2 emits
 * textured-rect entries, flag 1 emits lit geometry entries, with render-state commands emitted
 * whenever the pass switches (activePass 2 = textured, 1 = lit). Ends by restoring the textured state
 * if needed and popping the matrix. No-op when gDisplayEntryCount is clear or no matrix block could be
 * allocated.
 */
void build_node_display_list(void)
{
  s32 matrix;
  s32 activePass;
  GfxF1FC *gdl;
  Node_8021F4D0 *node;
  if (gDisplayEntryCount == 0)
  {
    return;
  }
  matrix = alloc_fixed_matrix();
  if (matrix == 0)
  {
    return;
  }
  gdl = alloc_display_list(inline_fn(4));
  if (gdl == NULL)
  {
    return;
  }
  GCMD(gDisplayListPos++, 0xDE000000, (u32) gdl);
  GCMD(gdl++, 0xE200001C, 0x504A50);
  convert_float_matrix_to_fixed(&D_80058EA8, matrix);
  activePass = 2;
  GCMD(gdl++, 0xDA380000, matrix);
  gLoadedEntryMatrix = 0;
  for (node = gDisplayNodeListHead; node != NULL; node = node->next)
  {
    gdl = load_texture_tile(gdl, 3, 0, node->unk0C, node->unk04, node->unk05);
    if (activePass == 2)
    {
      if (node->flags & 2)
      {
        gdl = emit_textured_display_list_entries(gdl, node);
      }
      if (node->flags & 1)
      {
        GCMD(gdl++, 0xE7000000, 0);
        GCMD(gdl++, 0xE3000C00, 0x80000);
        GCMD(gdl++, 0xE2001D00, 0);
        GCMD(gdl++, 0xFC121824, 0xFF33FFFF);
        activePass = 1;
        gdl = emit_lit_display_list_entries(gdl, node);
      }
    }
    else
    {
      if (node->flags & 1)
      {
        gdl = emit_lit_display_list_entries(gdl, node);
      }
      if (node->flags & 2)
      {
        GCMD(gdl++, 0xE7000000, 0);
        GCMD(gdl++, 0xFC119623, 0xFF2FFFFF);
        GCMD(gdl++, 0xE3000C00, 0);
        GCMD(gdl++, 0xE2001D00, 4);
        activePass = 2;
        gdl = emit_textured_display_list_entries(gdl, node);
      }
    }
  }

  if (activePass == 1)
  {
    GCMD(gdl++, 0xE7000000, 0);
    GCMD(gdl++, 0xFC119623, 0xFF2FFFFF);
    GCMD(gdl++, 0xE3000C00, 0);
    GCMD(gdl++, 0xE2001D00, 4);
  }
  if (gLoadedEntryMatrix != 0)
  {
    GCMD(gdl++, 0xD8380002, 0x40);
  }
  GCMD(gdl++, 0xD8380002, 0x40);
  GCMD(gdl++, 0xDF000000, 0);
}

