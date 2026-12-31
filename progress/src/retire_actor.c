typedef struct { char pad[0x16]; s16 a; s32 b; } S;
s32 move_node_to_list_tail();
extern s32 gImmediateRetireListHead;
extern s32 gDestroyQueueNextHead;

void retire_actor(S *arg0) {
    s32 v;
    arg0->a = 0x10;
    if (arg0->b == 1) {
        v = gImmediateRetireListHead;
    } else {
        v = gDestroyQueueNextHead;
    }
    move_node_to_list_tail(arg0, v);
}

