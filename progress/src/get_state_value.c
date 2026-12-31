extern int gLevelGaugeState[];
/**
 * Returns word 27 of level gauge-state entry stateIndex — the value stored by set_state_value, read
 * back by camera, trigger, menu and effect code to act on timers and gauges.
 */
int get_state_value(int stateIndex) { int *gaugeState = gLevelGaugeState; int *stateEntry = gaugeState + stateIndex; return stateEntry[27]; }

