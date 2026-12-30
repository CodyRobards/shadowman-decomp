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

/* One node of object list 6 (gObjectListHeads[6]), the list load_level
 * walks for puzzle objects: next node, model at +8, object id at +0x14
 * (0x130 = puzzle part, 0x131 = puzzle controller) and type at +0x18
 * (only type 2 nodes are puzzle objects). */
typedef struct PuzzleListNode PuzzleListNode;
struct PuzzleListNode {
    PuzzleListNode *next;
    u8 pad04[4];
    void *model;
    u8 pad0C[8];
    s16 id;
    u16 pad16;
    s32 type;
};

void update_puzzle_part_height(PuzzleListNode *);
void update_puzzle_controller(PuzzleListNode *);
extern void *gObjectListHeads;

/**
 * One-time puzzle setup at level load: walks object list 6 and steps
 * every puzzle part (id 0x130, type 2) once with
 * update_puzzle_part_height, then walks it again and steps every
 * puzzle controller (id 0x131, type 2) twice with
 * update_puzzle_controller, so each controller advances past its
 * initial mode before play starts.
 */
void initialize_puzzle_objects(void) {
    PuzzleListNode *node;

    node = *((PuzzleListNode ***)gObjectListHeads)[6];
    if (node != NULL) {
        do {
            if ((node->type == 2) && (node->id == 0x130)) {
                update_puzzle_part_height(node);
            }
            node = node->next;
        } while (node != NULL);
    }
    node = *((PuzzleListNode ***)gObjectListHeads)[6];
    if (node != NULL) {
        do {
            if ((node->type == 2) && (node->id == 0x131)) {
                update_puzzle_controller(node);
                update_puzzle_controller(node);
            }
            node = node->next;
        } while (node != NULL);
    }
}
