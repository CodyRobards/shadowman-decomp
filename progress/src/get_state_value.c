extern int gLevelGaugeState[];
int get_state_value(int a) { int *b = gLevelGaugeState; int *p = b + a; return p[27]; }

