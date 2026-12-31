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

/* One node of the default object list (gDefaultListHead), the same placed-object
 * layout initialize_puzzle_objects walks: next node, model at +8, object id at
 * +0x14 (0x176/0x177 = the two elevator platform kinds) and type at +0x18
 * (only type 2 nodes are stepped here). */
typedef struct ElevatorListNode ElevatorListNode;
struct ElevatorListNode {
    ElevatorListNode *next;
    u8 pad04[4];
    void *model;
    u8 pad0C[8];
    s16 id;
    u16 pad16;
    s32 type;
};

void update_elevator(ElevatorListNode *);
extern void *gDefaultListHead;

/**
 * One-time elevator setup at level load (called from load_level): walks the
 * default object list and steps every elevator object (type 2, id 0x176 or
 * 0x177) once with update_elevator, so each platform is initialised before
 * play starts.
 */
void initialize_elevator_objects(void) {
    ElevatorListNode *node;

    node = (ElevatorListNode *)gDefaultListHead;
    if (node != NULL) {
        do {
            if (node->type == 2) {
                if (node->id == 0x176) {
                    update_elevator(node);
                }
                if (node->id == 0x177) {
                    update_elevator(node);
                }
            }
            node = node->next;
        } while (node != NULL);
    }
}
