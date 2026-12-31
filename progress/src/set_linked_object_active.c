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

typedef struct Q { char pad[0x1C]; f32 value1C; } Q;
typedef struct P {
    char pad[0xC];
    s32 activeFlag;
    Q *linked;
} P;
typedef struct O2 {
    char pad[0x20];
    f32 f20;
    char pad24[0x44];
    P *p;
    s32 *sequence;
    char pad3[0xA];
    s16 state;
} O2;
typedef struct A { char pad[8]; O2 *node; } A;

/**
 * Actor sequence handler (dispatched through a table, no direct callers;
 * sibling of run_delayed_actor_spawn_sequence / run_silent_... using the
 * same entry->node->p chain): sets the control word at +0xC of the node's
 * linked control object (entry->node->p) to 1, presumably activating it.
 * The neighbouring handlers read p->linked (+0x10) and animate its float
 * at +0x1C.
 */
void set_linked_object_active(A *entry) {
    entry->node->p->activeFlag = 1;
}
