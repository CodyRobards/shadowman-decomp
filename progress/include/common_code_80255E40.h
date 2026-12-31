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

typedef struct S_D_80044EB0 S_D_80044EB0;
f32 sqrtf(f32);
extern f32 gFrameDelta;

typedef struct S_func_8029706C_arg1 {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    u8 unk_0C[0x40];
    f32 unk_4C;
    f32 unk_50;
    f32 unk_54;
    f32 unk_58;
    u8 unk_5C[0x10];
    s32 unk_6C;
    s16 unk_70;
    u8 unk_72;
    s8 unk_73;
} S_func_8029706C_arg1;

typedef struct S_func_80118D24_arg0 {
    s32 unk_00;
    s32 unk_04;
    u8 *unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    u8 unk_34;
    u8 pad_35[1];
    u16 unk_36;
} S_func_80118D24_arg0;
void format_convert(S_func_80118D24_arg0 *, s32 *, u8, u8 *);
s32 str_len(u8 *);
void format_number(S_func_80118D24_arg0 *, u8);
void format_float_stub();

extern void (*jtbl_218A50[])(void *);
extern void *jtbl_1026B8[];
extern f32 D_0021428C;
extern f32 D_202E88;
extern f32 D_202E8C;
extern f32 D_202E90;
extern f32 D_202E94;

typedef struct S_D_80058F4C { s32 unk_00; s32 unk_04; s32 unk_08; s8 unk_0C; u8 unk_0D[0x3F]; s32 unk_4C; s32 unk_50; s32 unk_54; s32 unk_58; s32 unk_5C; s32 unk_60; u8 unk_64; u8 unk_65; } S_D_80058F4C;

extern s32 gTraceAnyHitOnly;
void update_camera_mode0(void *);

extern f32 D_001020E0;
extern f32 D_00102458;

extern s32 D_001005F0[];

extern s32 jtbl_1006A0[];
extern void (*jtbl_202420[])(void *);

typedef struct S_func_8024727C_arg0 {
    u8 unk_00[0x18];
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    u8 unk_34[0x30];
    void *unk_64;
    u8 unk_68[0x18];
    void *unk_80;
} S_func_8024727C_arg0;

extern s32 jtbl_202E18[];

extern s16 D_80044EB0_unk_16;

extern f32 D_1005E0;
extern f32 D_1005E4;
extern f32 D_1005E8;
f32 compute_slerp_sin_weight(f32, f32);

extern void (*jtbl_203008[])(void *);

/* Screen transition state at gScreenFadeState. */
typedef struct {
    u8 mode, requestedMode;
    u8 red, green, blue;
    s8 hold, trigger;
    u8 unk07;
    s16 remaining, duration;
    u8 *image;
} ScreenFadeState;

typedef struct {
    f32 x, y, z;
} S_D_80075568_Position;

typedef struct {
    u8 pad00[4];
    f32 unk04;
    u8 pad08[8];
    f32 unk10;
    u8 pad14[0x10];
    S_D_80075568_Position pos;
} S_D_80075568_Layout;

typedef unsigned long uintptr_t;

/* Current-level header: model index in the first word, then a list of
 * 0x1C-byte boxes (s16 type, s16 model index, axis-aligned box) and its count. */
typedef struct LevelBoxEntry LevelBoxEntry;
struct LevelBoxEntry {
    s16 type;
    s16 modelIndex;
    f32 minX;
    f32 maxX;
    f32 minY;
    f32 maxY;
    f32 minZ;
    f32 maxZ;
};
typedef struct LevelHeader LevelHeader;
struct LevelHeader {
    u8 pad00[0xC];
    LevelBoxEntry *boxList;
    u8 pad10[0x12];
    s16 boxCount;
};

/* Spawn-table record read by spawn_task_object_from_record (same layout
 * spawn_actor_from_object reads as its Obj): position floats at +0x04,
 * integer rotation pair at +0x10/+0x14 (passed to the spawner as floats
 * with z = 0), two task words at +0x18/+0x1C, model/object id at +0x24
 * passed to set_active_model. The word at +0x00 is not read by this
 * spawner variant. */
typedef struct {
    s32 field00;
    f32 position[3];
    s32 rotationX;
    s32 rotationY;
    s32 field18;
    s32 field1C;
    u8 pad20[4];
    s16 modelId;
} ObjectSpawnTaskRecord;

/* One object in the flagged-callback lists walked by
 * invoke_callback_on_flagged_objects: next object at +0x00 (NULL ends the
 * list) and a flag word at +0x18; the callback runs on an object when its
 * flags share any bit with the caller's mask. Callers pass the list's
 * first object. */
typedef struct FlaggedCallbackObject FlaggedCallbackObject;
struct FlaggedCallbackObject {
    FlaggedCallbackObject *next;
    u8 pad04[0x14];
    s32 flags;
};

/* Object record handed to the spawn-from-record behaviour handlers
 * (spawn_area_task_from_object_record, and its neighbour
 * set_active_model_and_spawn_queued_task, which reads the same
 * position at +4/+8/+0xC and object id at +0x24):
 *   valueSource first word is a pointer; its first u16 is passed as
 *               the spawned task's value (+0xC of the task record)
 *   position    world position triple copied into the spawn call
 *   auxValue    s16 at +0x24 (the neighbour handler's object id),
 *               passed as the task's aux value */
typedef struct S_func_8026194C_arg0 {
    u16 *valueSource;
    f32 position[3];
    u8 pad10[0x14];
    s16 auxValue;
} S_func_8026194C_arg0;
