extern s32 gActorSlots[];
extern char D_2C4380[];
extern s32 D_8007BEE4;
void for_each_object(void *);

s32 func_802C43C0(void) {
    if (gActorSlots[3] == 0 && gActorSlots[7] == 0) {
        D_8007BEE4 = 0;
        for_each_object(D_2C4380);
        return D_8007BEE4 == 0;
    }
    return 0;
}

