typedef struct { s32 a; s32 b; } T;
extern s32 D_80031114;
extern T D_80031118[];
extern struct { u8 v; } gAreaId;
#define gAreaId gAreaId.v
extern s32 gLevelId;
extern s32 gNextLevelId;
extern void func_80109D80(s32);
extern void func_80275FB8(void);
extern void func_80251E40(void);
extern void func_802D1834(void);
extern void func_802D18FC(void);
extern void start_level_entry(s32);

void func_8026E374(s32 arg0)
{
    T *t;
    T *base;

    func_80109D80(arg0);
    if (D_80031114 != -1) {
        base = D_80031118;
        t = base + arg0;
        gAreaId = t->b;
        if (t->a == gLevelId) {
            func_80275FB8();
            if (gLevelId == 10) {
                func_80251E40();
            }
            func_802D1834();
            func_802D18FC();
            D_80031114 = -1;
            start_level_entry(t->b);
        } else {
            gNextLevelId = t->a;
            D_80031114 = -1;
        }
    }
}
