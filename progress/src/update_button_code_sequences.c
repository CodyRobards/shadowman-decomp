extern s32 gButtonCodeSequences;
extern s32 gPadPressed;
extern u8 gButtonCodeToggleFlags[];

/**
 * Advances the two hidden button-code sequences in gButtonCodeSequences (12-byte entries: code table pointer,
 * gate mask at +8, progress index at +0xA). While the entry's mask matches the caller's gate button
 * and a pad button was just pressed (gPadPressed), a correctly pressed code advances the progress;
 * completing a sequence (next code 0xFFFF) resets it and toggles that slot's byte in gButtonCodeToggleFlags, while
 * a wrong code resets progress.
 */
void update_button_code_sequences(u32 gateButton) {
    s32 pressedCode = gPadPressed;
    s32 *entry = &gButtonCodeSequences;
    u16 *progress;
    s32 index = 0;
    u32 step;
    u8 *toggleFlag;
    u8 flagValue;

    do {
        progress = (u16 *)((u8 *)entry + 0xA);
        if ((progress[-1] & gateButton) && (pressedCode != 0)) {
            step = *progress;
            if (pressedCode == *(s32 *)(step * 4 + *entry)) {
                *progress = step + 1;
                if (*(s32 *)(((u16)(step + 1)) * 4 + *entry) == 0xFFFF) {
                    *progress = 0;
                    toggleFlag = (u8 *)(index + gButtonCodeToggleFlags);
                    flagValue = *toggleFlag;
                    switch (flagValue) {
                        case 0:
                            *toggleFlag = 1;
                            break;
                        case 1:
                            *toggleFlag = 0;
                            break;
                    }
                }
            } else {
                do {*progress = 0;}while(0);
            }
        }
        index++;
        entry += 3;
    } while (index < 2);
}

