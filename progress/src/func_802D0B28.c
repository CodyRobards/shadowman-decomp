typedef struct { u8 pad[18]; u16 f12; s32 f14,f18,f1C,f20,f24,f28; u8 gap[12]; u16 f38,f3A; u8 gap2[2],state; } Model;
typedef struct { u8 pad[16]; s32 f10; Model *model; u8 gap[4]; u16 f1C; } Dest;
typedef struct { u8 pad[100]; Model *model; s32 gap; Dest *dest; } Obj;
typedef struct { u8 pad[28]; s8 index; u8 gap[3]; Model *model; s32 tail; } Entry;
extern Entry *D_8007BEF0;
extern Obj *D_8005E9EC;
extern Model *gActiveModel;
extern Dest *D_8005E9F0;
extern volatile s32 D_800458D0;
extern u16 D_800458E2;
extern s32 D_8005EA0C,D_8005E9C8,D_8005EA08,D_8005E9F8,D_8005E9DC;
extern s32 D_8007BEF8[],D_8007BF00[],D_8007BF08[],D_8007BF10[],D_8007BF18[],D_8007BF28[],D_8007BF30[];
Obj *func_80233CD8(s32,s32);
s32 func_802D0868(void);
void func_8022265C(void),func_802D1834(void),func_802339EC(void);
void compute_shape_bounds(void *,void *),func_802315A0(void *,void *),func_802D0614(s32,s32,Model *,Dest *);
s32 func_802D0B28(s32 arg0,s32 arg1,u8 mode) {
 Obj *old = D_8005E9EC;
 s32 idx;
 switch(mode) {
 case 2:
    if (D_8007BEF0[arg1].model) {
        switch (D_8007BEF0[arg1].model->state) {
        case 1: case 2: return func_802D0B28(arg0,arg1,0);
        }
    }
    D_8005E9EC = func_80233CD8(arg0,arg1);
    if (!D_8005E9EC) { D_8005E9EC = old; return 0; }
    D_8005E9F0 = D_8005E9EC->dest;
    gActiveModel = NULL;
    D_8005EA0C = arg1;
    D_8005E9C8 = 0;
    D_8005EA08 = 0;
    D_8005E9F8 = 0;
    D_8005E9DC = 0;
    return 1;
 case 0:
    if (!D_8007BEF0[arg1].model) return 0;
    if (!D_8007BEF0[arg1].model->state) return 0;
    if (D_8007BEF0[arg1].model->state == 3) return 0;
    D_8005E9EC = func_80233CD8(arg0,arg1);
    if (!D_8005E9EC) { D_8005E9EC = old; return 0; }
    D_8005EA0C = arg1;
    D_8005E9F0 = D_8005E9EC->dest;
    gActiveModel = D_8005E9EC->model;
    D_8005E9F0->model = gActiveModel;
    D_800458D0 = D_8007BEF0[arg1].index;
    gActiveModel->f18 = D_8007BEF8[D_800458D0];
    gActiveModel->f14 = D_8007BF00[D_800458D0];
    gActiveModel->f1C = D_8007BF08[D_800458D0];
    gActiveModel->f20 = D_8007BF10[D_800458D0];
    gActiveModel->f24 = D_8007BF28[D_800458D0];
    gActiveModel->f28 = D_8007BF30[D_800458D0];
    D_8005E9F0->f10 = D_8007BF18[D_800458D0];
    D_8005E9F0->f1C = D_800458E2;
    gActiveModel->state = 2;
    D_8005E9C8 = gActiveModel->f24;
    D_8005EA08 = gActiveModel->f38;
    D_8005E9F8 = gActiveModel->f28;
    D_8005E9DC = gActiveModel->f3A;
    
    if (!gActiveModel->f12) {
        compute_shape_bounds(gActiveModel,(char *)gActiveModel+12);
        func_802315A0(gActiveModel,gActiveModel);
        func_802339EC();
    }
    return 1;
 case 1:
    if (!D_8007BEF0[arg1].model) return 0;
    switch(D_8007BEF0[arg1].model->state) {
    case 1: case 2: return func_802D0B28(arg0,arg1,0);
    case 3:
        while (D_8007BEF0[arg1].model->state == 3) func_8022265C();
        return func_802D0B28(arg0,arg1,0);
    }
    func_802D1834();
    D_8005E9EC = func_80233CD8(arg0,arg1);
    if (!D_8005E9EC) { D_8005E9EC = old; return 0; }
    D_8005EA0C = arg1;
    D_8005E9F0 = D_8005E9EC->dest;
    gActiveModel = D_8005E9EC->model;
    D_8005E9F0->model = gActiveModel;
    idx = func_802D0868();
    gActiveModel->f18 = D_8007BEF8[idx];
    gActiveModel->f14 = D_8007BF00[idx];
    gActiveModel->f1C = D_8007BF08[idx];
    gActiveModel->f20 = D_8007BF10[idx];
    gActiveModel->f24 = D_8007BF28[idx];
    gActiveModel->f28 = D_8007BF30[idx];
    D_8005E9F0->f10 = D_8007BF18[idx];
    D_8005E9F0->f1C = D_800458E2;
    
    D_8005E9C8 = gActiveModel->f24;
    D_8005EA08 = gActiveModel->f38;
    D_8005E9F8 = gActiveModel->f28;
    D_8005E9DC = gActiveModel->f3A;
    func_802D0614(arg1,idx,gActiveModel,D_8005E9F0); gActiveModel->state = 2;
    if (!gActiveModel->f12) {
        compute_shape_bounds(gActiveModel,(char *)gActiveModel+12);
        func_802315A0(gActiveModel,gActiveModel);
        func_802339EC();
    }
    return 1;
 }
 return 0;
}
