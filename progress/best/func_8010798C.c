extern char D_8004B420[];
typedef struct { s32 w[4]; } Words4;
void func_8010798C(s32 *arg0)
{
    char *base = D_8004B420;
    Words4 *src = (Words4 *)(base + 4);
    Words4 *dst = (Words4 *)arg0;
    do {
        *dst = *src;
        src++;
        dst++;
    } while ((char *)src != base + 0x24);
    *(s32 *)dst = *(s32 *)src;
}
