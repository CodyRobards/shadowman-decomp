extern char gTlbPageManager[];
typedef struct { s32 w[9]; } Block;
void func_8010798C(Block *arg0)
{
    char *base = gTlbPageManager;
    *arg0 = *(Block *)(base + 4);
}

