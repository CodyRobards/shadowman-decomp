/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_FIELD_PTR(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern u16 D_800591F0;
extern s16 D_800591F2;
extern s16 D_800591F4;
extern s16 D_80059400;
extern s16 D_80059402;
extern s16 D_80059404;
extern f32 gActiveObjectViewPos[];
extern s16 D_8005941C;
extern void *gActiveObject;
extern void *gView;

/**
 * Prepare the view state for a round of BSP visible-region collection
 * (called by collect_and_emit_active_object before
 * traverse_bsp_collect_faces). First it resets the culling-state words:
 * the three shorts at 0x800591F0 and D_8005941C to 0, and the three
 * index-like shorts at 0x80059400 to -1 (their exact roles in later
 * culling passes were not traced). Then it transforms the active
 * object's position (at gActiveObject + 0x24) by the 3x3 matrix at
 * gView + 0x3C into gActiveObjectViewPos and adds that view-space
 * position into the accumulated offset at gView + 0x60.
 */
void prepare_view_culling_state(void) {
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 *objectPos;
    f32 *viewMatrix;

    D_800591F4 = 0;
    D_800591F2 = 0;
    D_800591F0 = 0;
    D_80059404 = -1;
    D_80059402 = -1;
    D_80059400 = -1;
    D_8005941C = 0;
    posX = *(f32 *)((s8 *)gActiveObject + 0x24);
    objectPos = (f32 *)((s8 *)gActiveObject + 0x24);
    viewMatrix = (f32 *)((s8 *)gView + 0x3C);
    posY = objectPos[1];
    posZ = objectPos[2];
    gActiveObjectViewPos[0] = (posX * viewMatrix[0]) + (posY * viewMatrix[1]) + (posZ * viewMatrix[2]);
    gActiveObjectViewPos[1] = (f32)((posX * viewMatrix[3]) + (posY * viewMatrix[4]) + (posZ * viewMatrix[5]));
    gActiveObjectViewPos[2] = (f32)((posX * viewMatrix[6]) + (posY * viewMatrix[7]) + (posZ * viewMatrix[8]));
    *(f32 *)((s8 *)gView + 0x60) = (f32)(*(f32 *)((s8 *)gView + 0x60) + gActiveObjectViewPos[0]);
    *(f32 *)((s8 *)gView + 0x64) = (f32)(*(f32 *)((s8 *)gView + 0x64) + gActiveObjectViewPos[1]);
    *(f32 *)((s8 *)gView + 0x68) = (f32)(*(f32 *)((s8 *)gView + 0x68) + gActiveObjectViewPos[2]);
}
