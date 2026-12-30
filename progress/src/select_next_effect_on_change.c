typedef struct { u8 b[0x2F]; } Str47;
typedef struct { u8 pad[0x10]; s32 m10; } Row20;
typedef struct { s32 f0; s32 f4; u8 b8; u8 b9; u8 pad[2]; } Ent12;
s16 resolve_name_id(u8 *, s8 *);
void set_flag(s32);
s32 flag_list_met(s32);
extern Ent12 gEffectChangeTriggers[];
extern s8 gEffectChangeNameTable[];
extern Str47 gEffectChangeNameTemplate;
extern Row20 D_21A15C[];
extern s32 D_800305B8;
extern u8 *gEffectChangeCodeList[];
extern s32 gEffectChangeCodeIndex;
extern s32 gLastEffectChangeTrigger;
extern s16 gAssetId;
extern u8 gEffectNameBuf[];
extern u8 gEffectState[];

s32 select_next_effect_on_change(void)
{
    s32 idx = 0;
    u8 *s;

    *(Str47 *)gEffectNameBuf = gEffectChangeNameTemplate;
    s = gEffectNameBuf;
    while (*s != '0') {
        s++;
    }
    if ((u32)(gEffectState[0x8C] - 4) < 2U) {
        idx = D_21A15C[D_800305B8].m10;
        s[0] = gEffectChangeCodeList[idx][0];
        s[1] = gEffectChangeCodeList[idx][1];
        gAssetId = resolve_name_id(gEffectNameBuf, gEffectChangeNameTable);
        return 1;
    }
    if (gEffectState[0x8D] == 0) {
        s[0] = gEffectChangeCodeList[gEffectChangeCodeIndex][0];
        s[1] = gEffectChangeCodeList[gEffectChangeCodeIndex][1];
        gEffectChangeCodeIndex++;
        if (gEffectChangeCodeList[gEffectChangeCodeIndex] == 0) {
            gEffectChangeCodeIndex = 0;
        }
        gAssetId = resolve_name_id(gEffectNameBuf, gEffectChangeNameTable);
        return 1;
    }
    while (gEffectChangeTriggers[idx].f0 != 0) {
        if (flag_list_met(gEffectChangeTriggers[idx].f0) != 0) {
            if (idx == gLastEffectChangeTrigger) {
                return 0;
            }
            gLastEffectChangeTrigger = idx;
            if (gEffectChangeTriggers[idx].f4 != 0) {
                set_flag(gEffectChangeTriggers[idx].f4);
            }
            {
                u8 c0 = gEffectChangeTriggers[idx].b8;
                u8 c1 = gEffectChangeTriggers[idx].b9;
                s[0] = c0;
                s[1] = c1;
            }
            gAssetId = resolve_name_id(gEffectNameBuf, gEffectChangeNameTable);
            return 1;
        }
        idx++;
    }
    gAssetId = resolve_name_id(gEffectNameBuf, gEffectChangeNameTable);
    return 0;
}

