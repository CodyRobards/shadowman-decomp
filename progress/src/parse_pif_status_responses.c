typedef struct
{
      u8 dummy;
      u8 txsize;
      u8 rxsize;
      u8 cmd;
      u8 typeh;
      u8 typel;
      u8 status;
      u8 dummy1;
} __OSContRequesFormat;

typedef struct {
    u16 type;
    u8  status;
    u8  errno;
} OSContStatus;

typedef struct {
    u8 count;
} Count;

extern u8 gPifRam[];
extern Count gControllerCount;

void parse_pif_status_responses(u8 *pattern, OSContStatus *data)
{
    u8 *ptr;
    __OSContRequesFormat requestformat;
    int i;
    u8 bits = 0;

    ptr = gPifRam;

    for (i = 0; i < gControllerCount.count; i++, ptr += sizeof(requestformat), data++) {
        do { do { requestformat = *((__OSContRequesFormat *)ptr); } while (0); } while (0);
        data->errno = ((requestformat.rxsize & 0xC0) >> 4);

        if (data->errno != 0) {
            continue;
        }

        data->type = (requestformat.typel << 8) | requestformat.typeh;
        data->status = requestformat.status;
        bits |= (1 << i);
    }
    *pattern = bits;
}

