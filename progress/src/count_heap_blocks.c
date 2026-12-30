/* adapted from similar verified C in func_8002D270 in V-RALLY-PAL (matched), with its names changed by decompdecomp */
extern char gHeapBlockHead[];
s32 count_list_nodes(s32);
extern s32 D_8009693C;

/* Receives the next message for the order task whose pointer is stored at D_8009693C+0x58F4. */
void count_heap_blocks(void)
{
    count_list_nodes(*(s32 *)((u8 *)&gHeapBlockHead));
}

