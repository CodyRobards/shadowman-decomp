typedef struct { u16 type; u8 status; u8 errnum; } ContStat;
typedef struct { u16 button; s8 stick_x; s8 stick_y; u8 errnum; } ContPad;
typedef struct { ContStat status[4]; ContPad pad[4]; } ContData;
typedef struct {
    u8 unk_00[0x1C];
    ContData next;
    u8 unk_44[0x17E - 0x44];
    ContData cur;
    s32 held[4];
    s32 pressed[4];
} ContState;

extern ContState gPadState;
extern u8 gPadThreadMessages[];
extern u8 gSineToggleQueue[];
s32 set_interrupt_mask(s32);
s32 send_message(void *, void *, s32);

/**
 * Per-frame controller poll called from the main loop: copies the freshly read controller data (next)
 * into cur with interrupts disabled (set_interrupt_mask saves/restores the status register), folds
 * analog-stick deflections past +/-0x1F into dpad-style bits 0x10000-0x80000, updates each pad's held
 * and just-pressed buttons, then posts the two gPadThreadMessages messages to the gSineToggleQueue queue to request
 * the next read.
 */
void poll_controller_pads(void) {
    s32 mask;
    s32 padIndex;
    s32 buttons;

    mask = set_interrupt_mask(1);
    *(struct Sa { ContStat s[4]; } *)gPadState.cur.status = *(struct Sa *)gPadState.next.status;
    *(struct Pa { ContPad p[4]; } *)gPadState.cur.pad = *(struct Pa *)gPadState.next.pad;
    set_interrupt_mask(mask);

    for (padIndex = 0; padIndex < 4; padIndex++) {
        buttons = gPadState.cur.pad[padIndex].button;
        if (gPadState.cur.pad[padIndex].stick_x >= 0x1F) {
            buttons |= 0x20000;
        } else if (gPadState.cur.pad[padIndex].stick_x < -0x1E) {
            buttons |= 0x10000;
        }
        if (gPadState.cur.pad[padIndex].stick_y >= 0x1F) {
            buttons |= 0x40000;
        } else if (gPadState.cur.pad[padIndex].stick_y < -0x1E) {
            buttons |= 0x80000;
        }
        gPadState.pressed[padIndex] = buttons & ~gPadState.held[padIndex];
        gPadState.held[padIndex] = buttons;
    }
    send_message(gSineToggleQueue, gPadThreadMessages, 1);
    send_message(gSineToggleQueue, gPadThreadMessages + 0xC, 1);
}

