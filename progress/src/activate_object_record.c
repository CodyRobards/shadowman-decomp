/**
 * Empty stub called by update_object_zone_triggers when an object record's +8 field is clear (caller
 * passes the record pointer in $a0, stride 0x50, then sets +8 itself). Despite the name it does
 * nothing in this build - the activation is just the caller's store.
 */
void activate_object_record(void) {}

