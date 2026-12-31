extern u8 gAlternatingIdToggle;

/**
 * Toggles the gAlternatingIdToggle byte and returns 0x139 plus its new value, so successive calls (via
 * a function pointer/table, no direct callers found) alternate between 0x13A and 0x139. Only this
 * function accesses the toggle byte.
 */
s32 toggle_alternating_id(void) {
    gAlternatingIdToggle ^= 1;
    return (u8)gAlternatingIdToggle + 0x139;
}
