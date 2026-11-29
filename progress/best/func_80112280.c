/* Draft from identical target func_80110C1C, retargeted and judged independently. */
int func_80112280(char *arg0, int arg1, int arg2) {
    char *q = *(char **)(arg0 + 0x1C);
    if (arg1 == 2) {
        int n = *(int *)(arg0 + 0x14);
        int m = n << 2;
        int c = n + 1;
        do { *(int *)(q + m) = arg2;
        *(int *)(arg0 + 0x14) = c; } while (0);
    }
    return 0;
}
