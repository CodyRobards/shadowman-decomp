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

extern void *gActiveObject;

typedef struct { float field_0; float field_4; float field_8; float field_C; float field_10; float field_14; unsigned char pad_18[104]; float field_80; float field_84; float field_88; } __repair_record_arg0;
/**
 * Converts a sweep state from the active object's local space back to world space: adds the position
 * of gActiveObject (floats at +0x24/+0x28/+0x2C) to each of the state's three float triples - start
 * (+0x00), end (+0x0C) and hit position (+0x80). Called by trace_sweep and trace_line_of_sight right
 * after sweep_level_bsp, before they copy the state out / read the hit flag.
 */
void offset_sweep_by_object_position(void *sweepState) {
    void **activeObjectPtr;
    activeObjectPtr = &gActiveObject;
    ((__repair_record_arg0*)sweepState)->field_0 = (f32) (((__repair_record_arg0*)sweepState)->field_0 + M2C_FIELD((*activeObjectPtr), f32 *, 0x24));
    ((__repair_record_arg0*)sweepState)->field_C = (f32) (((__repair_record_arg0*)sweepState)->field_C + M2C_FIELD((*activeObjectPtr), f32 *, 0x24));
    ((__repair_record_arg0*)sweepState)->field_80 = (f32) (((__repair_record_arg0*)sweepState)->field_80 + M2C_FIELD((*activeObjectPtr), f32 *, 0x24));
    ((__repair_record_arg0*)sweepState)->field_4 = (f32) (((__repair_record_arg0*)sweepState)->field_4 + M2C_FIELD((*activeObjectPtr), f32 *, 0x28));
    ((__repair_record_arg0*)sweepState)->field_10 = (f32) (((__repair_record_arg0*)sweepState)->field_10 + M2C_FIELD((*activeObjectPtr), f32 *, 0x28));
    ((__repair_record_arg0*)sweepState)->field_84 = (f32) (((__repair_record_arg0*)sweepState)->field_84 + M2C_FIELD((*activeObjectPtr), f32 *, 0x28));
    ((__repair_record_arg0*)sweepState)->field_8 = (f32) (((__repair_record_arg0*)sweepState)->field_8 + M2C_FIELD((*activeObjectPtr), f32 *, 0x2C));
    ((__repair_record_arg0*)sweepState)->field_14 = (f32) (((__repair_record_arg0*)sweepState)->field_14 + M2C_FIELD((*activeObjectPtr), f32 *, 0x2C));
    ((__repair_record_arg0*)sweepState)->field_88 = (f32) (((__repair_record_arg0*)sweepState)->field_88 + M2C_FIELD((*activeObjectPtr), f32 *, 0x2C));
}

