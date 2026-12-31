extern char *gBody;
extern int gSavedActor;
extern int gActor;
extern char *gSavedBody;

void set_current_actor(char *arg0) {
    gSavedBody = gBody;
    gBody = arg0;
    gSavedActor = gActor;
    gActor = ((int *)arg0)[27];
}

