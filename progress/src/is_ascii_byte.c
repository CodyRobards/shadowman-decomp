/* Returns whether value is < 128, i.e. in the ASCII range. sscanf_inner calls
 * it on the next input byte (loaded with lbu) while scanning its input. */
unsigned int is_ascii_byte(unsigned int value) { return value < (unsigned int)(128); }
