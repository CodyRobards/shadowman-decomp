typedef struct { u8 pad0[0xB]; u8 unkB; u8 padC[4]; } Slot6C34;
typedef struct { s32 unk0; u32 src; s32 size; s16 type; s16 page; void *slot; void *thread; u8 *entry; } Msg6C34;
typedef struct { u8 pad0[4]; u16 first; u8 pad6[2]; s32 compressed; u32 base; u8 *table; u32 offs[1]; } Ent6C34;
typedef struct {
    s32 unk0;
    s32 faults;
    s32 packed;
    s32 raw;
    u32 addr;
    u8 pad14[0x928 - 0x14];
    Slot6C34 slots[(0x1228 - 0x928) / 0x10];
    u8 queue[0x1378 - 0x1228];
    u8 list[8];
} State6C34;
typedef struct { u8 pad0[0x12]; u16 flags; u8 pad14[3]; u8 id; u8 pad18[0x108]; u32 cause; u32 badvaddr; } Thread6C34;

extern State6C34 gTlbPageManager;
extern u8 D_8004C680[];
Thread6C34 *get_current_thread(void);
Ent6C34 *find_overlay_entry_for_page(u32);
void unlink_list_node(void *, void *);
void map_pages_to_tlb_slot(s16, void *, u8, u8 *);
void link_list_node(void *, void *);
void resume_thread(void *);
void receiveMessage(void *, void *, s32);
void *acquire_free_tlb_slot();
void sendMessage(void *, void *, s32);
void handle_unexpected_exception(void *);

void handle_tlb_page_fault(void) {
    Thread6C34 *t;
    Ent6C34 *e;
    Msg6C34 *msg;
    Slot6C34 *slot;
    u32 page;
    u8 *p;
    s32 compressed;
    s32 cause;

    t = get_current_thread();
    cause = t->cause & 0x7C;
    if (cause == 4 || cause == 8) {
        gTlbPageManager.faults++;
        page = t->badvaddr >> 12;
        e = find_overlay_entry_for_page(page);
        if (e != 0) {
            gTlbPageManager.addr = t->badvaddr;
            p = e->table + (page - e->first);
            compressed = e->compressed;
            if (*p != 0xFF) {
                slot = &gTlbPageManager.slots[*p];
                if (slot->unkB == 0xFF) {
                    unlink_list_node(gTlbPageManager.list, slot);
                    map_pages_to_tlb_slot(page, slot, t->id, p);
                    link_list_node(gTlbPageManager.list, slot);
                }
                t->flags = 2;
                resume_thread(t);
            } else {
                receiveMessage(gTlbPageManager.queue, &msg, 1);
                if (compressed) {
                    gTlbPageManager.packed++;
                    {
                        u32 start = e->offs[page - e->first];
                        s32 prev = e->first - 1;
                        u32 end = e->offs[page - prev];
                        msg->type = 1;
                        msg->src = start & ~1;
                        msg->size = (end & ~1) - start;
                    }
                } else {
                    gTlbPageManager.raw++;
                    msg->src = e->base + ((page - e->first) << 12);
                    msg->size = 0x1000;
                    msg->type = 0;
                }
                msg->slot = acquire_free_tlb_slot();
                msg->page = page;
                msg->entry = p;
                msg->thread = t;
                sendMessage(D_8004C680, msg, 1);
            }
            return;
        }
    }
    handle_unexpected_exception(t);
}

