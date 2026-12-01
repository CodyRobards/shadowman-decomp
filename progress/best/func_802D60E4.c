s32 func_8011BFB0();
s32 func_8011C070();
s32 func_802D5FA4();
extern char D_21B1B8[], D_21B1C0[], D_21B1C4[], D_21B1CC[];
void func_802D60E4(s32 arg0, s32 arg1) {
 char buf[0x28]; s32 n,n_b1,__repair_result_n_b1,__repair_result_n; u8 pad[0x18]; s32 *temp;
 if (0) pad[0]=0;
 temp=(s32 *)buf;
 do { struct S { char x[6]; }; *(struct S *)temp = *(struct S *)D_21B1B8;
 do { n=str_len(buf); } while(0);
 func_8011C070(&buf[n],arg1+1,2); buf[n+2]=0;
 __repair_result_n_b1=str_len(buf);
 { struct S { char x[2]; }; *(struct S *)&buf[__repair_result_n_b1]=*(struct S *)D_21B1C0; } n=str_len(buf); } while(0);
 { struct S { char x[6]; }; *(struct S *)&buf[n]=*(struct S *)D_21B1C4; }
 n=str_len(buf); func_8011C070(&buf[n],arg1+3,2); buf[n+2]=0;
 n_b1=str_len(buf); { struct S { char x[2]; }; *(struct S *)&buf[n_b1]=*(struct S *)D_21B1C0; }
 do {func_8011BFB0(&buf[str_len(buf)],arg1+1);} while(0);
 __repair_result_n=str_len(buf);
 do { { struct S { char x[5]; }; *(struct S *)&buf[__repair_result_n]=*(struct S *)D_21B1CC; } func_802D5FA4(); } while(0);
}
