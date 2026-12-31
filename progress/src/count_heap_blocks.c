/* adapted from similar verified C in func_8002D270 in V-RALLY-PAL (matched), with its names changed by decompdecomp */
extern char gHeapBlockHead[];
s32 count_list_nodes(s32);
extern s32 D_8009693C;

/**
 * Returns the number of blocks on the heap block list: counts the linked
 * list starting at the head pointer stored in gHeapBlockHead (the first
 * word of that storage). Callers such as coalesce_heap_blocks and
 * game_main_loop read the count from the return value.
 */
s32 count_heap_blocks(void)
{
    return count_list_nodes(*(s32 *)((u8 *)&gHeapBlockHead));
}
