extern char *gActor;
int func_80275244(void) {
    if (*(int *)(gActor + 0x10) != 0 && *(unsigned char *)(gActor + 0x3C) == 3) return 1;
    return 0;
}

