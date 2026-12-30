extern char *gBody;
extern int D_8007AFB0;
extern int gActor;
extern char *D_8007B0AC;

void set_current_actor(char *arg0) {
    D_8007B0AC = gBody;
    gBody = arg0;
    D_8007AFB0 = gActor;
    gActor = ((int *)arg0)[27];
}

