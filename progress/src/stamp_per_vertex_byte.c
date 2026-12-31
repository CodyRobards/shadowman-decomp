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

/**
 * Stamps a byte onto every entry of a model's vertex/entry array (the model at handle+0x64, entryCount
 * entries at model+0x30, array at model+0x14, 0x12 bytes stride): writes vertexByte to the byte at
 * entry+2 of each. Effect draw helpers call it after rippling a model - with 0 or 2 from
 * update_effect_channel_visuals, or the passed vertexByte from draw_model_instance.
 */
void stamp_per_vertex_byte(void *handle, s8 vertexByte) {
    u16 entryCount;
    u32 index;
    void *model;
    void *entry;

    model = M2C_FIELD(handle, void **, 0x64);
    entryCount = M2C_FIELD(model, u16 *, 0x30);
    entry = M2C_FIELD(model, void **, 0x14);
    index = 0;
    if (entryCount != 0) {
        do {
            M2C_FIELD(entry, s8 *, 2) = vertexByte;/*__repair_loop_weight*/do {
            index += 1;} while (0);
            entry += 0x12;
        } while (index < entryCount);
    }
}

