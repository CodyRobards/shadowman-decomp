extern char *gBody;
extern int D_8007AFB0;
extern int gActor;
extern char *D_8007B0AC;

void func_8027003C(char *arg0) {
    D_8007B0AC = gBody;
    gBody = arg0;
    D_8007AFB0 = gActor;
    gActor = ((int *)arg0)[27];
}

