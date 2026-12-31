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

M2C_UNK unlink_and_free_list_node(void *);                      /* extern */
M2C_UNK free_object(s32);                         /* extern */

/**
 * Destroy one queued object node: hand the object stored at node+8 back to the object free list
 * (free_object), then unlink the node from its doubly-linked destroy queue and push the node
 * itself onto the free list (unlink_and_free_list_node). Called by destroy_queued_objects for
 * every node queued for destruction during the frame.
 */
void destroy_object_node(void *node) {
    free_object(*(s32 *)((s8 *)node + 8));
    unlink_and_free_list_node(node);
}
