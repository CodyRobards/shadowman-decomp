#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
extern s16 gGauge1Green; extern u16 gGauge1Blue; extern s16 gGauge2Red; extern s16 gGauge2Green; extern s16 gGauge2Blue; extern s16 gGauge3Red; extern s16 gGauge3Green; extern s16 gGauge3Blue; extern M2C_UNK D_80052770; extern f32 gSpritePulseTimer; extern f32 gSpritePulseScale;
void tick_gauge_colour_fade(void) {
 f32 t; s16 a,b,c,d,e,f,g;
 if(gSpritePulseTimer!=0.0f){t=gSpritePulseTimer-(f32)M2C_FIELD(&D_80052770,s32*,4);gSpritePulseTimer=t;if(t<0.0f)gSpritePulseTimer=0.0f;gSpritePulseScale=gSpritePulseTimer**(f32*)0x20E1E0;}else gSpritePulseScale=0.0f;
 if(gGauge1Green>0){a=gGauge1Green-M2C_FIELD(&D_80052770,s32*,4)*3;gGauge1Green=a;if(a<0)gGauge1Green=0;gGauge1Blue=gGauge1Green;}
 if(gGauge2Red>=0x3B){b=gGauge2Red-M2C_FIELD(&D_80052770,s32*,4)*3;gGauge2Red=b;if(b<0x3A)gGauge2Red=0x3A;}
 if(gGauge2Green>0){c=gGauge2Green-M2C_FIELD(&D_80052770,s32*,4)*3;gGauge2Green=c;if(c<0)gGauge2Green=0;}
 if(gGauge2Blue>=0x53){d=gGauge2Blue-M2C_FIELD(&D_80052770,s32*,4)*3;gGauge2Blue=d;if(d<0x52)gGauge2Blue=0x52;}
 if(gGauge3Red>=0xC9){e=gGauge3Red-M2C_FIELD(&D_80052770,s32*,4)*3;gGauge3Red=e;if(e<0xC8)gGauge3Red=0xC8;}
 if(gGauge3Green>=0x78){f=gGauge3Green-M2C_FIELD(&D_80052770,s32*,4)*3;gGauge3Green=f;if(f<0x77)gGauge3Green=0x77;}
 if(gGauge3Blue>=3){g=gGauge3Blue-M2C_FIELD(&D_80052770,s32*,4)*3;gGauge3Blue=g;if(g<2)gGauge3Blue=2;}
}
