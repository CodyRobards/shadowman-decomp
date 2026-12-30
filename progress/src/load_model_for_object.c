/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void *find_object_by_id(s32, s32);                      /* extern */
M2C_UNK load_model_parts(s32, s32, void *, void *);    /* extern */
s32 find_free_model_slot();                                /* extern */
extern s32 gObjectList;
extern M2C_UNK D_8007BEF8;
extern M2C_UNK D_8007BF00;
extern M2C_UNK D_8007BF08;
extern M2C_UNK D_8007BF10;
extern M2C_UNK D_8007BF18;
extern M2C_UNK D_8007BF28;
extern M2C_UNK D_8007BF30;

/**
 * Loads the model for an object id: finds the object in the object list, links its destination record
 * (+0x6C) back to its model record (+0x64), takes a free model slot, fills the model's part-buffer
 * fields (+0x14 triangles, +0x18 delta points, +0x1C float points, +0x20 points, +0x24 UVs, +0x28
 * colours) and the destination effects field (+0x10) from that slot's per-slot buffer tables, then
 * loads the model parts from the stream.
 */
void load_model_for_object(s32 objectId) {
    s32 slot;
    void *model;
    void *dest;
    void *object;

    object = find_object_by_id(gObjectList, objectId);
    dest = M2C_FIELD(object, void **, 0x6C);
    model = M2C_FIELD(object, void **, 0x64);
    M2C_FIELD(dest, void **, 0x14) = model;
    slot = find_free_model_slot();
    M2C_FIELD(model, s32 *, 0x18) = (s32) ((u32 *) &D_8007BEF8)[slot];
    M2C_FIELD(model, s32 *, 0x14) = (s32) ((u32 *) &D_8007BF00)[slot];
    M2C_FIELD(model, s32 *, 0x1C) = (s32) ((u32 *) &D_8007BF08)[slot];
    M2C_FIELD(model, s32 *, 0x20) = (s32) ((u32 *) &D_8007BF10)[slot];
    M2C_FIELD(model, s32 *, 0x24) = (s32) ((u32 *) &D_8007BF28)[slot];
    M2C_FIELD(model, s32 *, 0x28) = (s32) ((u32 *) &D_8007BF30)[slot];
    M2C_FIELD(dest, s32 *, 0x10) = (s32) ((u32 *) &D_8007BF18)[slot];
    load_model_parts(objectId, slot, model, dest);
}

