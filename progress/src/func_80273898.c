typedef struct { int x, y, z; } V3;
extern char *gBody;
extern char *gActor;
void func_80273898(void) {
    *(V3 *)(gBody + 0x24) = *(V3 *)(gActor + 0xFC);
}

