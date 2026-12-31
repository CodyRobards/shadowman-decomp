extern char *gFreeObjectList;
int memBlockAllocZeroed(int, int, int);
void setMem(int, int, int);
/**
 * Allocates a zeroed 0x8C-byte object: pops the head of the gFreeObjectList free list (unlinking via
 * the next-object pointer at +0x88) if one is available, otherwise allocates a fresh block with
 * memBlockAllocZeroed, then zeroes the whole block with setMem and returns it.
 */
char *alloc_object(void) {
    char *object = gFreeObjectList;
    if (object != 0) {
        gFreeObjectList = *(char **)(object + 0x88);
    } else {
        object = (char *)memBlockAllocZeroed(0x8C, 2, 0);
    }
    setMem((int)object, 0, 0x8C);
    return object;
}

