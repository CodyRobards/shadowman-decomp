typedef struct Node { struct Node *next; u32 flags; u32 base; u32 flags_size; } Node;
typedef struct Pool { u32 pad0; Node *head; } Pool;
s32 func_80103A48(void);
void coalesce_heap_blocks(void);
Node *take_free_block(void);
void memBlockAppend(Node *, Node *);
extern Pool gHeapBlockHead;
extern s32 gCarvedFromBlock, gLastCarvedBlock;
s32 func_801038FC(u32 arg0, s32 arg1) {
 
 Node *cur, *first, *second;
 s32 temp;
 s32 temp2;
 temp = (arg1 + 3) & -4;
 arg1 = temp;
 if (!arg1) return 0;
 cur = *(Node **)&gHeapBlockHead;
 first = take_free_block();
 second = take_free_block();
 if (!cur) return 0;
 
 do {
   if (arg0 >= cur->base && cur->base + (cur->flags_size & 0xFFFFFF) >= (arg0 + arg1)) {
     first->base = arg0;
     temp2 = arg1 & 0xFFFFFF;
     first->flags_size = (first->flags_size & 0xFF000000) | temp2;
     second->base = (arg0 + arg1);
     second->flags_size = (second->flags_size & 0xFF000000) | ((cur->base + (cur->flags_size & 0xFFFFFF) - (arg0 + arg1)) & 0xFFFFFF);
     cur->flags_size = (cur->flags_size & 0xFF000000) | ((arg0 - cur->base) & 0xFFFFFF);
     do { if (gHeapBlockHead.head == 0) gHeapBlockHead.head = first;
     else memBlockAppend(first, gHeapBlockHead.head); } while (0);
     if (gHeapBlockHead.head != 0) memBlockAppend(second, *(Node **)&gHeapBlockHead);
     gLastCarvedBlock = 0;
     gCarvedFromBlock = 0;
     coalesce_heap_blocks();
     return first->base;
   }
   cur = cur->next;
 } while (cur);
 return 0;
}
