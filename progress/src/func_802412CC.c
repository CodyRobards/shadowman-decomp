typedef struct { s32 w[40]; } Blk;
extern Blk gSweepState;
extern Blk D_8006A660;
extern char D_24136C[];
extern void for_each_flagged_object(char *);

void func_802412CC(void) {
    D_8006A660 = gSweepState;
    for_each_flagged_object(D_24136C);
    gSweepState = D_8006A660;
}

