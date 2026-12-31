extern char gSaveMenuState[];
s32 receive_reply_is_zero(void *);

s32 mapSaveReply(s32 arg0) {
    switch (arg0) {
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

