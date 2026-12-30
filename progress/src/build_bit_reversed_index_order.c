/**
 * Fills indices[0..count-1] with 0..count-1, then swaps pairs of entries at positions (j-1)/2 and
 * (i-1)/2 as i steps through the odd numbers up to 2*count and j is advanced by subtracting successive
 * powers-of-two block sizes. For a power-of-two count the result is the bit-reversed ordering of the
 * indices (e.g. count 8 gives 0,4,2,6,1,5,3,7).
 */
void build_bit_reversed_index_order(s32 *indices, s32 count) {
    s32 *elemA;
    s32 *elemB;
    s32 swappedValue;
    s32 doubleCount;
    s32 reversedIndex1Based;
    s32 oddIndex1Based;
    s32 blockSize;
    char *cursor;

    oddIndex1Based = 0;
    doubleCount = count * 2;
    if (count > 0) {
        cursor = (char *)indices;
        do {
            *(s32 *)cursor = oddIndex1Based;
            oddIndex1Based += 1;
            cursor += 4;
        } while (oddIndex1Based < count);
    }
    reversedIndex1Based = 1;
    oddIndex1Based = 1;
    if (doubleCount > 0) {
        do {
            if (oddIndex1Based < reversedIndex1Based) {
                elemA = (void *)(((((s32)(reversedIndex1Based - 1) / 2) * 4)) + (s32)indices);
                elemB = (void *)(((((s32)(oddIndex1Based - 1) / 2) * 4)) + (s32)indices);
                swappedValue = *elemA;
                *elemA = *elemB;
                *elemB = swappedValue;
            }
            blockSize = count;
            while (blockSize >= 2 && blockSize < reversedIndex1Based) {
                reversedIndex1Based -= blockSize;
                blockSize = blockSize >> 1;
            }
            oddIndex1Based += 2;
            reversedIndex1Based += blockSize;
        } while (doubleCount >= oddIndex1Based);
    }
}

