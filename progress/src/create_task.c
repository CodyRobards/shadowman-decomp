void append_new_task_node(s32 a, s32 b, s32 c, s32 d, s32 e);

/**
 * Walks the task list from listHead through each node's +0 next link to the tail node, then appends a
 * new task node after that tail via append_new_task_node with the given payload word, payload id,
 * handler word and node size.
 */
void create_task(s32 *listHead, s32 initialPayloadWord, s32 payloadIdWord, s32 handlerWord, s32 nodeSize) {
    while (*listHead != 0) {
        listHead = (s32 *)*listHead;
    }
    append_new_task_node((s32)listHead, initialPayloadWord, payloadIdWord, handlerWord, nodeSize);
}

