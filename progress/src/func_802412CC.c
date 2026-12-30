typedef struct { s32 w[40]; } Blk;
extern Blk gSweepState;
extern Blk gSavedWorldSweepState;
extern char D_24136C[];
extern void for_each_flagged_object(char *);

void func_802412CC(void) {
    gSavedWorldSweepState = gSweepState;
    for_each_flagged_object(D_24136C);
    gSweepState = gSavedWorldSweepState;
}

