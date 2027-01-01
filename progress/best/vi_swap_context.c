typedef struct { u32 origin; u32 yScale; u32 vStart; u32 vBurst; u32 vIntr; } FldRegs;
typedef struct { u32 ctrl; u32 width; u32 burst; u32 vSync; u32 hSync; u32 leap; u32 hStart; u32 xScale; u32 vCurrent; } ComRegs;
typedef struct { u8 type; ComRegs comRegs; FldRegs fldRegs[2]; } ViMode;
typedef struct { f32 factor; u16 offset; u32 scale; } ViScale;
typedef struct { u16 state; u16 retraceCount; void *framep; ViMode *modep; u32 control; void *msgq; void *msg; ViScale x; ViScale y; } ViContext;
u32 get_dram_physical_address(void *);
extern ViContext *gCurrentViContextPtr;
extern ViContext *gOsViContext;
extern u32 D_A4400000;
#define VI_REG(off) (*(volatile u32 *)(0xA4400000 | (off)))
void vi_swap_context(void)
{
    ViMode *vm; ViContext *vc;
    u32 origin; u32 hStart; u32 field; u32 t;
    field = VI_REG(0x10) & 1;
    vc = gOsViContext;
    vm = vc->modep;
    origin = get_dram_physical_address(vc->framep) + vm->fldRegs[field].origin;
    if (vc->state & 2) { vc->x.scale |= vm->comRegs.xScale & ~0xFFF; } else { vc->x.scale = vm->comRegs.xScale; }
    if (vc->state & 4) {
        t = vm->fldRegs[field].yScale & 0xFFF;
        { u32 *sp = &vc->y.scale; f64 d = (s32)t; f32 v; f32 lim; u32 r; if ((s32)t < 0) d += *(f64 *)0x102570; v = vc->y.factor * (f32)d; lim = *(f32 *)0x102578; if (!(lim <= v)) { r = (u32)(s32)v; } else { r = (u32)(s32)(v - lim) | 0x80000000u; } *sp = r; }
        vc->y.scale |= vm->fldRegs[field].yScale & ~0xFFF;
    } else { vc->y.scale = vm->fldRegs[field].yScale; }
    hStart = vm->comRegs.hStart;
    if (vc->state & 0x20) { hStart = 0; }
    if (vc->state & 0x40) { vc->y.scale = 0; origin = get_dram_physical_address(vc->framep); }
    if (vc->state & 0x80) { vc->y.scale = (vc->y.offset << 16) & 0x3FF0000; origin = get_dram_physical_address(vc->framep); }
    VI_REG(0x04) = origin;
    VI_REG(0x08) = vm->comRegs.width;
    VI_REG(0x14) = vm->comRegs.burst;
    VI_REG(0x18) = vm->comRegs.vSync;
    VI_REG(0x1C) = vm->comRegs.hSync;
    VI_REG(0x20) = vm->comRegs.leap;
    VI_REG(0x24) = hStart;
    VI_REG(0x28) = vm->fldRegs[field].vStart;
    VI_REG(0x2C) = vm->fldRegs[field].vBurst;
    VI_REG(0x0C) = vm->fldRegs[field].vIntr;
    VI_REG(0x30) = vc->x.scale;
    VI_REG(0x34) = vc->y.scale;
    D_A4400000 = vc->control;
    gOsViContext = *(ViContext **)0x80027780;
    *(ViContext **)0x80027780 = vc;
    *gOsViContext = *(ViContext *)*(ViContext **)0x80027780;
}
