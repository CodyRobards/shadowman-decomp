typedef struct { int x, y, z; } V3;
extern char *gBody;
extern char *gActor;
/**
 * Restores the actor body's world position (gBody+0x24) from the triple saved in the current actor
 * node at gActor+0xFC. move_actor calls it after a fall past the step height or a wall hit in the
 * line-of-sight trace, undoing that frame's move before zeroing the body's velocity.
 */
void copy_actor_position_to_body(void) {
    *(V3 *)(gBody + 0x24) = *(V3 *)(gActor + 0xFC);
}

