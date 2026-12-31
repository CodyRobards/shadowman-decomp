typedef struct { char pad[4]; int a; int b; char pad2[0x59]; char c; } S;
int __osPfsSelectBank(void *);
int osPfsRawWrite(int, int, int, int, int);

void __osPfsWritePage(S *arg0, int arg1, int arg2, char arg3) {
    int i;
    arg0->c = arg3;
    if (__osPfsSelectBank(arg0) == 0) {
        i = 0;
        arg1 = arg1 * 8;
        do {
            if (osPfsRawWrite(arg0->a, arg0->b, (arg1 + i) & 0xFFFF, arg2, 0) != 0) break;
            i++;
        } while (i < 8);
        arg0->c = 0;
        __osPfsSelectBank(arg0);
    }
}

