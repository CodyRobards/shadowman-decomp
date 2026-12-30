extern s32 gPifRamLastChannelWord[];
extern u8 gControllerCount;
extern s32 gPifRam[];
typedef struct { u8 b[8]; } Buf8;

void build_pif_status_request(u8 arg0)
{
    Buf8 pat;
    s32 i;
    s32 *p;
    u8 *dst;
    u8 *cnt;
    s32 *q;

    i = 14;
    p = gPifRamLastChannelWord;
    do {
        *p = 0;
        p--;
        i--;
    } while (i >= 0);
    q = gPifRam;
    q[15] = 1;
    dst = (u8 *)q;
    i = 0;
    cnt = &gControllerCount;
    pat.b[0] = 0xFF;
    pat.b[1] = 1;
    pat.b[2] = 3;
    pat.b[3] = arg0;
    pat.b[4] = 0xFF;
    pat.b[5] = 0xFF;
    pat.b[6] = 0xFF;
    pat.b[7] = 0xFF;
    while (i < *cnt) {
        *(Buf8 *)dst = pat;
        dst += 8;
        i++;
    }
    *dst = 0xFE;
}
