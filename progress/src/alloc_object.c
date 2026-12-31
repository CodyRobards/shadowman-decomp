extern char *gFreeObjectList;
int mem_block_alloc_zeroed(int, int, int);
void set_mem(int, int, int);
/**
 * Allocates a zeroed 0x8C-byte object: pops the head of the gFreeObjectList free list (unlinking via
 * the next-object pointer at +0x88) if one is available, otherwise allocates a fresh block with
 * mem_block_alloc_zeroed, then zeroes the whole block with set_mem and returns it.
 */
char *alloc_object(void) {
    char *object = gFreeObjectList;
    if (object != 0) {
        gFreeObjectList = *(char **)(object + 0x88);
    } else {
        object = (char *)mem_block_alloc_zeroed(0x8C, 2, 0);
    }
    set_mem((int)object, 0, 0x8C);
    return object;
}

