extern int gLevelGaugeState[];
void func_80268AC0(int a, int b) {
    if (b) gLevelGaugeState[5] |= a;
    else gLevelGaugeState[5] &= ~a;
}

