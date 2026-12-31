char spawn_effect_from_body(f32, f32, f32);
/**
 * Table-called wrapper that spawns a body-matrix effect at a fixed local offset:
 * spawn_effect_from_body(localX, dropY, 65.0f), with localX and dropY read from the ROM floats at
 * 0x214BBC and 0x214BC0. The absolute-address loads are kept verbatim because that data segment is not
 * loaded in this project, so named globals cannot replace them while still matching.
 */
void spawn_body_effect_at_fixed_offset(void) { spawn_effect_from_body(*(f32 *)0x214BBC, *(f32 *)0x214BC0, 65.0f); }
