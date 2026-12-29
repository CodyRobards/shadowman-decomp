extern char *D_8006A4C0;
int memBlockAllocZeroed(int, int, int);
void setMem(int, int, int);
char *alloc_object(void) {
    char *r = D_8006A4C0;
    if (r != 0) {
        D_8006A4C0 = *(char **)(r + 0x88);
    } else {
        r = (char *)memBlockAllocZeroed(0x8C, 2, 0);
    }
    setMem((int)r, 0, 0x8C);
    return r;
}

