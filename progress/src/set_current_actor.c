extern char *gBody;
extern int gSavedActor;
extern int gActor;
extern char *gSavedBody;

/**
 * Switches the current body/actor to those of the given body object, saving the previous pair in
 * gSavedBody/gSavedActor so restore_current_actor can swap back; the new actor pointer is the word at
 * body+0x6C.
 */
void set_current_actor(char *body) {
    gSavedBody = gBody;
    gBody = body;
    gSavedActor = gActor;
    gActor = ((int *)body)[27];
}

