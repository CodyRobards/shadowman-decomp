#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
typedef struct { s32 a; s32 b; s32 c; } Trip;
extern Trip D_80045680;
extern s32 D_80045684;
extern s32 D_80045688;
extern signed char D_800755D9;
s32 func_8023DF7C();
s32 func_80266BA4();
extern char D_002C1034[];
extern char D_8002DBD0[];
extern s32 D_80030C58;
extern f32 D_80044E9C;
extern s32 D_80045678;
extern s32 D_8004567C;
extern char D_8004568C[];
extern char D_80075518[];
extern char D_80075568[];
extern f32 D_8007BDA0;
typedef struct { s32 field_0; s32 field_4; u8 field_8; u8 pad_9[3]; s32 field_C; s32 field_10; s32 field_14; s32 field_18; f32 field_1C; f32 field_20; } Rec;
typedef struct { int field_0; int field_4; unsigned char field_8; unsigned char pad_9[15]; int field_18; float field_1C; float field_20; } __repair_record_var_s0;
struct __rows_D_80030C58_4 { struct { s32 m0; } e[1]; };
void func_802C15D4(s32 arg0) {
 s32 *var_s0; s32 temp_a3; u32 var_s1;
  s32 *temp;
 var_s1=0; var_s0=(s32*)D_8004568C;
 do {
  if (((u8)((__repair_record_var_s0*)var_s0)->field_8==1)&&(*(s32*)D_8002DBD0==((__repair_record_var_s0*)var_s0)->field_0)) {
   D_80045678=0;
   D_8004567C=((__repair_record_var_s0*)var_s0)->field_4;
   D_80044E9C=((__repair_record_var_s0*)var_s0)->field_1C;  D_8007BDA0=((__repair_record_var_s0*)var_s0)->field_20; D_80045680 = *(Trip *)(var_s0 + 3);
   func_80266BA4(*(s32*)(((struct __rows_D_80030C58_4 *)D_80030C58)->e[D_800755D9].m0), 2);
   if((D_80045678!=0)&&(arg0!=0)) func_8023DF7C(D_80075568,D_80075518,((__repair_record_var_s0*)var_s0)->field_18,0xA,0x28,2);
  }
  var_s1+=1; temp = (s32*)D_8004568C+var_s1*9; var_s0=temp;
 } while(var_s1<0xE);
}
