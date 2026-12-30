typedef struct { u8 text[0x2F]; } EffectNameTemplate47;
typedef struct { u8 pad00[0x10]; s32 effectCodeIndex; } LevelEffectRow;
typedef struct { s32 cond; s32 flag; u8 code[2]; u8 pad[2]; } EffectChangeTrigger;
s16 resolve_name_id(u8 *, s8 *);
void set_flag(s32);
s32 flag_list_met(s32);
extern EffectChangeTrigger gEffectChangeTriggers[];
extern s8 gEffectChangeNameTable[];
extern EffectNameTemplate47 gEffectChangeNameTemplate;
extern LevelEffectRow D_21A15C[];
extern s32 gEffectTableIndex;
extern u8 *gEffectChangeCodeList[];
extern s32 gEffectChangeCodeIndex;
extern s32 gLastEffectChangeTrigger;
extern s16 gAssetId;
extern u8 gEffectNameBuf[];
extern u8 gEffectState[];

/**
 * Picks the next effect for the trigger-change selector and resolves its name
 * to an asset id. Rebuilds gEffectNameBuf from gEffectChangeNameTemplate,
 * patches the two characters at its first '0' with a code - the level entry's
 * default, the next gEffectChangeCodeList entry, or the first trigger entry
 * whose condition list holds - then stores the id resolve_name_id() finds in
 * gEffectChangeNameTable into gAssetId. Unlike select_next_effect, trigger
 * mode remembers the trigger picked in gLastEffectChangeTrigger and returns
 * 0 when the met trigger is still that same entry.
 * Returns 1 when an effect was chosen, 0 when none (new) was.
 */
s32 select_next_effect_on_change(void)
{
    s32 entryIndex = 0;
    u8 *name;

    *(EffectNameTemplate47 *)gEffectNameBuf = gEffectChangeNameTemplate;
    name = gEffectNameBuf;
    while (*name != '0') {
        name++;
    }
    if ((u32)(gEffectState[0x8C] - 4) < 2U) {
        entryIndex = D_21A15C[gEffectTableIndex].effectCodeIndex;
        name[0] = gEffectChangeCodeList[entryIndex][0];
        name[1] = gEffectChangeCodeList[entryIndex][1];
        gAssetId = resolve_name_id(gEffectNameBuf, gEffectChangeNameTable);
        return 1;
    }
    if (gEffectState[0x8D] == 0) {
        name[0] = gEffectChangeCodeList[gEffectChangeCodeIndex][0];
        name[1] = gEffectChangeCodeList[gEffectChangeCodeIndex][1];
        gEffectChangeCodeIndex++;
        if (gEffectChangeCodeList[gEffectChangeCodeIndex] == 0) {
            gEffectChangeCodeIndex = 0;
        }
        gAssetId = resolve_name_id(gEffectNameBuf, gEffectChangeNameTable);
        return 1;
    }
    while (gEffectChangeTriggers[entryIndex].cond != 0) {
        if (flag_list_met(gEffectChangeTriggers[entryIndex].cond) != 0) {
            if (entryIndex == gLastEffectChangeTrigger) {
                return 0;
            }
            gLastEffectChangeTrigger = entryIndex;
            if (gEffectChangeTriggers[entryIndex].flag != 0) {
                set_flag(gEffectChangeTriggers[entryIndex].flag);
            }
            {
                u8 first = gEffectChangeTriggers[entryIndex].code[0];
                u8 second = gEffectChangeTriggers[entryIndex].code[1];
                name[0] = first;
                name[1] = second;
            }
            gAssetId = resolve_name_id(gEffectNameBuf, gEffectChangeNameTable);
            return 1;
        }
        entryIndex++;
    }
    gAssetId = resolve_name_id(gEffectNameBuf, gEffectChangeNameTable);
    return 0;
}
