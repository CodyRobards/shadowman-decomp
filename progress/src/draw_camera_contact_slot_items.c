typedef struct Item Item;
typedef struct { u8 pad0[0x24]; void (*draw)(Item *); } ItemOps;
struct Item { u8 pad0[0xC]; ItemOps *ops; u8 pad10[8]; s32 kind; };
typedef struct { u8 pad0[0x1C]; s32 base; } Bank;
typedef struct { u8 pad0[0x88]; Item *item; } Holder;
typedef struct { u8 pad0[8]; u16 index; } Ref;
typedef struct { Bank *bank; Holder *holder; Ref *ref; } Slot;
typedef struct { s32 active; u8 pad4[0x12]; s16 count; s32 pad18; Slot slots[5]; } Group;
extern Group gContacts[];
extern s32 D_8007BE5C;
extern s32 gCurrentContactPlane;

/**
 * Iterates the active camera-contact groups and their slots; for each kind-2 item with a draw
 * callback, it publishes the group index and record address (bank base plus ref index * 0x10) in the
 * draw-context globals and invokes the item's draw callback. Stops a group's slot scan at the first
 * empty (-1) bank.
 */
void draw_camera_contact_slot_items(void) {
    s32 groupIndex;
    s32 slotIndex;
    Group *group;
    Bank *bank;
    Holder *holder;
    Item *item;
    ItemOps *ops;

    for (groupIndex = 0; groupIndex < 15; groupIndex++) {
        group = &gContacts[groupIndex];
        if (group->active != 0 && group->count != 0) {
            for (slotIndex = 0; slotIndex < 5; slotIndex++) {
                bank = group->slots[slotIndex].bank;
                if (bank == (Bank *) -1) {
                    break;
                }
                holder = group->slots[slotIndex].holder;
                if (holder != NULL) {
                    item = holder->item;
                    if (item != NULL && item->kind == 2) {
                        ops = item->ops;
                      if (ops->draw != NULL) {
                        gCurrentContactPlane = bank->base + group->slots[slotIndex].ref->index * 0x10;
                        D_8007BE5C = groupIndex;
                        ops->draw(holder->item);
                      }
                    }
                }
            }
        }
    }
}
