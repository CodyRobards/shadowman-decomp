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

M2C_UNK free_texture_heap_slots_for_owner(s32);                         /* extern */

/* Texture entry referenced by a TextureListNode: flags at +0x0E (bit0: free
 * using altOwner instead of owner; bits1-2: skip freeing; bit3: keep the
 * owner words instead of clearing them), then the two owner ids handed to
 * free_texture_heap_slots_for_owner. Kept candidate-local: putting these in
 * the shared header broke acquire_object's match. */
typedef struct TextureListEntry TextureListEntry;
struct TextureListEntry {
    u8 pad00[0x0E];
    u16 flags;
    s32 owner;
    s32 altOwner;
};
#define TEXTURE_ENTRY_ALT_OWNER   0x1
#define TEXTURE_ENTRY_SKIP_FREE   0x6
#define TEXTURE_ENTRY_KEEP_OWNERS 0x8

/* Node of a texture list: the texture entry at +0x0C, next node at +0x10. */
typedef struct TextureListNode TextureListNode;
struct TextureListNode {
    u8 pad00[0x0C];
    TextureListEntry *entry;
    TextureListNode *next;
};

/**
 * Walks a texture list and frees the texture-heap slots of each entry that
 * has an owner: entries with flags bits1-2 set keep their slots, flag bit0
 * selects the alternate owner id, and unless flag bit3 is set both owner
 * words of the entry are cleared afterwards.
 */
void free_texture_entries_in_list(TextureListNode *listHead) {
    TextureListNode *node;
    TextureListEntry *entry;
    s32 owner;
    u16 flags;

    node = listHead;
    if (node != NULL) {
        do {
            entry = node->entry;
            owner = entry->owner;
            if (owner != 0) {
                flags = entry->flags;
                if (!(flags & TEXTURE_ENTRY_SKIP_FREE)) {
                    if (flags & TEXTURE_ENTRY_ALT_OWNER) {
                        owner = entry->altOwner;
                    }
                    free_texture_heap_slots_for_owner(owner);
                }
                if (!(entry->flags & TEXTURE_ENTRY_KEEP_OWNERS)) {
                    entry->altOwner = 0;
                    entry->owner = 0;
                }
            }
            node = node->next;
        } while (node != NULL);
    }
}
