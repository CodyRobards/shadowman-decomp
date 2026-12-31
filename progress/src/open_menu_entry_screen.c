typedef struct {
    void *extraData;
    s32 unk4[4];
} MenuLoadCfg;

typedef struct MenuNodeData {
    u8 pad[0xC];
    f32 maskFloat;
} MenuNodeData;

typedef struct MenuNode {
    u8 pad[0x28];
    MenuNodeData *data;
    u8 pad2C[8];
    struct MenuNode *next;
} MenuNode;

typedef struct {
    s32 unk0;
    MenuNode *firstNode;
} MenuNodeList;

typedef struct {
    u8 pad[8];
    MenuNodeList *nodeList;
} LoadedMenuObject;

typedef struct {
    u8 pad[0xC];
    s16 state;
    u16 flags;
} MenuEntryDesc;

typedef struct {
    u8 pad[0x8E];
    u8 slotIndex;
} SlotIndexState;

typedef struct {
    u8 pad[0x2C];
    u32 flags;
} EntryTotals;

extern MenuLoadCfg D_202C28;
extern u8 D_202AA8[];
extern u8 D_202C3C[];
extern u8 D_246C08[];
extern u8 gCurrentViewChanged;
extern u8 gKind4MenuEntryDesc[];
extern u8 gGameArchive[];
extern void *gCurrentView;
extern u8 gMenuState[];
extern LoadedMenuObject *gLoadedMenuObject;
extern void *gCurrentMenuEntry;
extern EntryTotals gEntryTotals;
extern SlotIndexState gEffectState;
void sweep_texture_slots(s32);
void *load_and_fixup_asset(s32, s16, void *);
void open_menu_screen(void *);
void rotate_menu_pending_result(void *);

/**
 * Opens the menu screen for a menu entry descriptor (the four descriptors
 * passed by activate_selected_menu_entry for menu kinds 0, 22, 24 and 4).
 * Sweeps unused texture slots, copies the load-config template (with the
 * extra-data pointer set from the entry's flag bit 1), switches the current
 * view, loads and fixups the entry's menu asset (asset id taken from the
 * descriptor at the current slot index), opens it as the current menu
 * screen, and rotates the pending menu result. For the kind-4 descriptor
 * (gKind4MenuEntryDesc) it then walks the loaded object's node list and drops nodes
 * whose mask float converts to bits absent from gEntryTotals.flags,
 * replacing the node's slot pointer with the default table. Finally it
 * clears the entry's state and records it as the current menu entry.
 */
void open_menu_entry_screen(MenuEntryDesc *entry) {
    MenuLoadCfg cfg;
    MenuNode *node;

    cfg = D_202C28;
    sweep_texture_slots(0);
    if (entry->flags & 2) {
        cfg.extraData = D_202AA8;
    } else {
        cfg.extraData = NULL;
    }
    gCurrentViewChanged = 1;
    gCurrentView = D_246C08;
    gLoadedMenuObject = load_and_fixup_asset((s32)gGameArchive, *(s16 *)((s32)entry + (gEffectState.slotIndex << 1)), &cfg);
    open_menu_screen(gLoadedMenuObject->nodeList);
    rotate_menu_pending_result(gMenuState);
    if ((u8 *)entry == gKind4MenuEntryDesc) {
        node = gLoadedMenuObject->nodeList->firstNode;
        if (node != NULL) {
            EntryTotals *totals = &gEntryTotals;
            f32 limit = *(f32 *)0x202C44;
            do {
                if (node->data != NULL) {
                    f32 maskFloat = node->data->maskFloat;
                    u32 maskBits;
                    if (!(limit <= maskFloat)) {
                        maskBits = (s32)maskFloat;
                    } else {
                        maskBits = (s32)(maskFloat - limit);
                        maskBits |= 0x80000000;
                    }
                    if (!(totals->flags & maskBits)) {
                        node->data = NULL;
                        *(void **)((s32)node + (gEffectState.slotIndex << 2)) = D_202C3C;
                    }
                }
                node = node->next;
            } while (node != NULL);
        }
    }
    entry->state = 0;
    gCurrentMenuEntry = entry;
}
