typedef struct Node9BF8 { u8 unk0[8]; s32 unk8; u8 unkC[8]; u8 unk14; } Node9BF8;
typedef struct { Node9BF8 *stack[10]; Node9BF8 *cur; u8 unk2C[4]; Node9BF8 *next; s16 sp; u16 flags; s16 alpha; } Obj9BF8;
void exit_menu(Obj9BF8 *, Node9BF8 *);
void enter_menu(Obj9BF8 *, Node9BF8 *);
s32 current_menu_item_is_valid(Node9BF8 *);
s32 resolve_current_menu_item(Node9BF8 *);
extern s8 D_8002C1BC;
extern u16 D_80052776;

static inline Node9BF8 *advance9BF8(Obj9BF8 *o) {
    Node9BF8 *n = o->next;
    o->cur = n;
    return n;
}

Node9BF8 *advance_menu_state(Obj9BF8 *o) {
    Node9BF8 *node = o->cur;

    if (o->flags & 0x100) {
        o->alpha += D_80052776 * 16;
        if (o->alpha >= 0xFF) {
            o->alpha = 0xFF;
            o->flags &= ~0x100;
        } else {
            if (node == 0) {
                node = o->next;
            }
            return node;
        }
    }
    if (o->flags & 0x10) {
        exit_menu(o, node);
        o->flags = 0;
        return 0;
    }
    if (o->flags & 0x40) {
        exit_menu(o, node);
        node = advance9BF8(o);
        o->flags &= 0xFF3F;
        if (current_menu_item_is_valid(node) == 0) {
            node->unk8 = resolve_current_menu_item(node);
        }
    } else if (o->flags & 0x20) {
        if (node != 0) {
            exit_menu(o, node);
            if (!(node->unk14 & 2) && !(o->flags & 0x200)) {
                o->stack[o->sp++] = o->cur;
            }
            o->flags &= 0xFDFF;
        }
        node = advance9BF8(o);
        o->flags &= 0xFF5F;
        if (current_menu_item_is_valid(node) == 0) {
            node->unk8 = resolve_current_menu_item(node);
        }
    }
    if (o->flags & 8) {
        if (o->flags & 0x400) {
            o->flags = (o->flags | 0x880) & 0xFBFF;
            D_8002C1BC = 1;
        } else {
            o->flags &= 0xFF77;
            exit_menu(o, node);
            node = advance9BF8(o);
            enter_menu(o, node);
            if (current_menu_item_is_valid(node) == 0) {
                node->unk8 = resolve_current_menu_item(node);
            }
            o->next = 0;
        }
    }
    if (o->flags & 1) {
        o->flags = (o->flags & 0xFFFE) | 0x190;
        o->next = 0;
        o->alpha = 0;
    } else if (o->flags & 4) {
        o->flags = (o->flags & 0xFFFB) | 0x1C0;
        o->next = o->stack[--o->sp];
        enter_menu(o, o->next);
        o->alpha = 0;
    } else if (o->flags & 2) {
        o->flags = (o->flags & 0xFFFD) | 0x1A0;
        enter_menu(o, o->next);
        o->alpha = 0;
    }
    return node;
}

