extern char gSaveMenuState[];
s32 receive_reply_is_zero(void *);

/**
 * Maps a raw save/load Pak reply status to a result code for the save menu:
 * statuses 2 and 10 check for a nonzero follow-up reply on gSaveMenuState
 * (result 7 if nonzero, else 3 or 5); 1 maps to 2, 5 to 6, statuses
 * 3/4/6/11 to 4, and anything else to 0.
 */
s32 map_save_reply(s32 replyStatus) {
    switch (replyStatus) {
    case 2:
        if (receive_reply_is_zero(gSaveMenuState) != 0) {
            return 7;
        }
        return 3;
    case 10:
        if (receive_reply_is_zero(gSaveMenuState) != 0) {
            return 7;
        }
        return 5;
    case 1:
        return 2;
    case 5:
        return 6;
    case 3:
    case 4:
    case 6:
    case 11:
        return 4;
    }
    return 0;
}
