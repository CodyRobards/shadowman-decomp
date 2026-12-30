typedef struct { s32 a; s32 b; s32 c; } Ent;
extern Ent gEffectChangeTriggers[];
extern s32 gLastEffectChangeTrigger;
s32 flag_list_met(s32);

s32 func_802D3708(void) {
    s32 i;
    for (i = 0; gEffectChangeTriggers[i].a != 0; i++) {
        if (flag_list_met(gEffectChangeTriggers[i].a) != 0) {
            return i != gLastEffectChangeTrigger;
        }
    }
    return 0;
}

