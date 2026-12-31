s32 randomNext(void);

s16 maybe_return_one_in_five(s16 arg0) {
    s32 temp;
    s32 q;
    s16 var;

    temp = randomNext();
    q = temp / 5;
    if (temp == q * 5) {
        return arg0;
    }
    return -1;
}
