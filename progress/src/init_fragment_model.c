typedef struct {
    char pad[0x12];
    u16 radius;
    s32 meshes;
    s32 verts;
    s32 field1C;
    s32 tris;
    s32 field24;
    s32 field28;
    char pad2[4];
    u16 meshCount;
    char pad3[8];
    u16 field3A;
    u16 field3C;
    u8 field3E;
} FragmentModel;
extern s32 mem_block_alloc_zeroed(s32, s32, s32);
extern s32 gFragLifeTicks;
extern FragmentModel gFragmentModel;

/**
 * Initialise the scratch fragment model (gFragmentModel) at startup.
 * Zero-allocates its buffers through mem_block_alloc_zeroed(size, 2, 0):
 * 8 bytes into +0x28 first (held in a local until the model pointer is
 * taken), then 0x900 bytes for the meshes at +0x14, 0xC00 for the
 * verts at +0x18, 0xC00 for the tris at +0x20 and 0x800 at +0x24, with
 * +0x1C zeroed. Defaults: radius (+0x12) 0x190, meshCount (+0x30)
 * 0x80, field3A 1, field3C 6 and field3E 2, then the low 7 bits of the
 * word at +0x3C are cleared. Also resets gFragLifeTicks to 0. Later,
 * the fragment-breakup code copies a destroyed object's meshes, verts
 * and tris into these buffers and points the object at this model.
 */
void init_fragment_model(void) {
    FragmentModel *model;
    s32 firstBlock = mem_block_alloc_zeroed(8, 2, 0);
    model = &gFragmentModel;
    model->field28 = firstBlock;
    model->field3A = 1;
    model->meshes = mem_block_alloc_zeroed(0x900, 2, 0);
    model->verts = mem_block_alloc_zeroed(0xC00, 2, 0);
    model->field1C = 0;
    model->tris = mem_block_alloc_zeroed(0xC00, 2, 0);
    model->field24 = mem_block_alloc_zeroed(0x800, 2, 0);
    model->meshCount = 0x80;
    model->field3C = 6;
    model->field3E = 2;
    model->radius = 0x190;
    gFragLifeTicks = 0;
    *(s32 *)&model->field3C &= ~0x7F;
}
