typedef struct { int x, y, z; } V3;
extern char *gBody;
extern char *gActor;
void func_80273868(void) {
    *(V3 *)(gActor + 0xFC) = *(V3 *)(gBody + 0x24);
}

