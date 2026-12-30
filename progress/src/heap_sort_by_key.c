typedef struct { f32 sortKey; s32 value; } HeapItem;

/**
 * In-place heapsort of the 1-indexed array items[1]..items[lastIndex]
 * in ascending order of sortKey (the value field rides along).
 * items[0] is unused scratch space. Used by find_nearest_visible_node
 * to order candidate nodes nearest-first by squared distance.
 */
void heap_sort_by_key(u32 lastIndex, HeapItem *items) {
    u32 leftBoundary, rightBoundary, parentIndex, childIndex;
    HeapItem heldItem;

    if (lastIndex < 2) return;
    leftBoundary = (lastIndex >> 1) + 1;
    rightBoundary = lastIndex;
    for (;;) {
        if (leftBoundary > 1) {
            leftBoundary--;
            heldItem = items[leftBoundary];
        } else {
            heldItem = items[rightBoundary];
            items[rightBoundary] = items[1];
            rightBoundary--;
            if (rightBoundary == 1) {
                items[1] = heldItem;
                return;
            }
        }
        parentIndex = leftBoundary;
        childIndex = leftBoundary << 1;
        while (childIndex <= rightBoundary) {
            if (childIndex < rightBoundary && items[childIndex].sortKey < items[childIndex + 1].sortKey) childIndex++;
            if (heldItem.sortKey < items[childIndex].sortKey) {
                items[parentIndex] = items[childIndex];
                parentIndex = childIndex;
                childIndex <<= 1;
            } else {
                break;
            }
        }
        items[parentIndex] = heldItem;
    }
}
