/* context.h for Shadowman: shared by every function. Agents grow it with edit_context:
 * add a prototype or struct the moment you work one out, so the next function benefits. */

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile s32 vs32;
typedef int s32_bool;

#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))

typedef struct {
    f32 unk_00;
    u8 pad_04[0x10];
    f32 unk_14;
    u8 pad_18[0x10];
    f32 unk_28;
    f32 unk_2C;
    u8 pad_30[8];
    f32 unk_38;
    s32 unk_3C;
} S_func_8011393C_arg0;

typedef s16 S_func_8011393C_arg1;

/* Object transform: rotation angles at +0x18 (build_rotation_matrix reads
 * the first two), position at +0x24, uniform scale at +0x30, and the 3x3
 * rotation matrix (row-major, translation in the last row) at +0x34. */
typedef struct ObjectTransform ObjectTransform;
struct ObjectTransform {
    u8 pad00[0x18];
    f32 rotationAngles[3];
    f32 position[3];
    f32 scale;
    f32 matrix[9];
};

