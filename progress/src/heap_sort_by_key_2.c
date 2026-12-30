typedef struct { f32 key; s32 val; } HeapItem;

/**
 * Heap-sorts items[1..count] in place by their float key, largest first,
 * using the classic heapsort sift-down loop. Called to order the visible
 * nodes found within range.
 */
void heap_sort_by_key_2(u32 count, HeapItem *items) {
    u32 left, right, hole, child;
    HeapItem tempItem;

    if (count < 2) return;
    left = (count >> 1) + 1;
    right = count;
    for (;;) {
        if (left > 1) {
            left--;
            tempItem = items[left];
        } else {
            tempItem = items[right];
            items[right] = items[1];
            right--;
            if (right == 1) {
                items[1] = tempItem;
                return;
            }
        }
        hole = left;
        child = left << 1;
        while (child <= right) {
            if (child < right && items[child].key < items[child + 1].key) child++;
            if (tempItem.key < items[child].key) {
                items[hole] = items[child];
                hole = child;
                child <<= 1;
            } else {
                break;
            }
        }
        items[hole] = tempItem;
    }
}
