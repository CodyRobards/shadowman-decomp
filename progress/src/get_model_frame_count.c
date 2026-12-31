extern char gModelTable[];

/**
 * Returns the frame count stored at offset 4 of model-table entry modelIndex (0x10-byte entries in
 * gModelTable); particle and spirit code uses it to set animation/lifetime lengths.
 */
s32 get_model_frame_count(s32 modelIndex) {
    char *modelTable = gModelTable;
    return *(s32 *)(modelTable + (modelIndex * 0x10) + 4);
}

