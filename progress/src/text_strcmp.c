/**
 * Case-sensitive strcmp for game text strings.
 */
s32 text_strcmp(u8 *left, u8 *right) {
    u8 left_char;
    u8 right_char;
    while (1) {
        left_char = *left;
        left++;
        right_char = *right;
        right++;
        if (left_char == right_char) {
            if (left_char != 0) continue;
            return 0;
        }
        return left_char - right_char;
    }
}
