void func_801073C8(void);

/**
 * Remove node from a doubly linked list: node links to its neighbours through +0 (next) and +4 (prev),
 * and list holds the head at +0 and tail at +4. Splices the neighbours together, updating the head or
 * tail when the removed node was an end of the list.
 */
void unlink_list_node(void *list, void *node) {
    if (*(void **)((char *)node + 4) != 0) {
        *(void **)(*(void **)((char *)node + 4)) = *(void **)((char *)node + 0);
    } else {
        *(void **)((char *)list + 0) = *(void **)((char *)node + 0);
        *(void **)((char *)(*(void **)((char *)node + 0)) + 4) = 0;
    }
    if (*(void **)((char *)node + 0) != 0) {
        *(void **)((char *)(*(void **)((char *)node + 0)) + 4) = *(void **)((char *)node + 4);
        return;
    }
    *(void **)((char *)list + 4) = *(void **)((char *)node + 4);
    *(void **)(*(void **)((char *)node + 4)) = 0;
}

