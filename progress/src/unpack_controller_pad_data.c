typedef struct {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u16 button;
    s8 stick_x;
    s8 stick_y;
} ReadFmt;
typedef struct {
    u16 button;
    s8 stick_x;
    s8 stick_y;
    u8 errnum;
} ContPad;
extern u8 gPifRam[];
extern u8 gControllerCount;

/**
 * Unpacks each controller's buttons and analog stick from its PIF read packet into a ContPad entry,
 * extracting the per-controller error code from the receive size and skipping the button/stick copy
 * when that error is nonzero.
 */
void unpack_controller_pad_data(ContPad *pads)
{
    u8 *pif_ptr = gPifRam;
    u8 *count_ptr = &gControllerCount;
    ReadFmt fmt;
    s32 index;

    for (index = 0; index < *count_ptr; index++, pif_ptr += sizeof(ReadFmt), pads++) {
        fmt = *(ReadFmt *)pif_ptr;
        pads->errnum = (fmt.rxsize & 0xC0) >> 4;
        if (pads->errnum == 0) {
            pads->button = fmt.button;
            pads->stick_x = fmt.stick_x;
            pads->stick_y = fmt.stick_y;
        }
    }
}

