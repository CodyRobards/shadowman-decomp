typedef struct { int x, y, z; } V3;
extern char *gBody;
extern char *gActor;
/**
 * Copies the current actor body's position (gBody+0x24, three words) into the current actor node at
 * gActor+0xFC, syncing the node's stored position with the body transform. Used by move_actor and the
 * actor snap/reset helpers.
 */
void copy_body_position_to_actor(void) {
    *(V3 *)(gActor + 0xFC) = *(V3 *)(gBody + 0x24);
}

