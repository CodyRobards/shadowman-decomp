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

/**
 * Parses one 8-byte PIF response record per controller from gPifRam into OSContStatus entries: the
 * error code comes from the top bits of rxsize, and only error-free records fill in the controller
 * type (typel:typeh) and status. Bit i of *presentMask is set for each controller that responded
 * without error.
 */
void parse_pif_status_responses(u8 *presentMask, OSContStatus *statuses)
{
    u8 *pifResponse;
    __OSContRequesFormat response;
    int controller;
    u8 presentControllers = 0;

    pifResponse = gPifRam;

    for (controller = 0; controller < gControllerCount.count; controller++, pifResponse += sizeof(response), statuses++) {
        do { do { response = *((__OSContRequesFormat *)pifResponse); } while (0); } while (0);
        statuses->errno = ((response.rxsize & 0xC0) >> 4);

        if (statuses->errno != 0) {
            continue;
        }

        statuses->type = (response.typel << 8) | response.typeh;
        statuses->status = response.status;
        presentControllers |= (1 << controller);
    }
    *presentMask = presentControllers;
}

