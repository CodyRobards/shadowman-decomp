typedef struct { s16 id; u8 pad[0x1E]; } Entry;
typedef s32 M2C_UNK;
extern s32 gInputPressed;
extern Entry D_80030630[];
extern u8 gMenuCursorCol, gMenuCursorRow, gMenuCursorIndex;
extern s8 menuActorEntry[];
void clear_menu_equip_slot(s32);
void activate_selected_menu_entry(s32);
void clear_slot_actors(s32);
void handle_menu_grid_input(void) {
 s32 var_a0; s16 temp_v1; s32 *var_v0; s32 temp_v1_2;
 if(gInputPressed&4){if(gMenuCursorCol){gMenuCursorCol--;gMenuCursorIndex--;}else{gMenuCursorCol=4;gMenuCursorIndex+=4;}}
 else if(gInputPressed&8){if(gMenuCursorCol<4){gMenuCursorCol++;gMenuCursorIndex++;}else{gMenuCursorCol=0;gMenuCursorIndex-=4;}}
 if(gInputPressed&1){if(gMenuCursorRow){gMenuCursorRow--;gMenuCursorIndex-=5;}else{gMenuCursorRow=5;gMenuCursorIndex+=0x19;}}
 else if(gInputPressed&2){if(gMenuCursorRow<5){gMenuCursorRow++;gMenuCursorIndex+=5;}else{gMenuCursorRow=0;gMenuCursorIndex-=0x19;}}
 if(gInputPressed&0x400){temp_v1=D_80030630[gMenuCursorIndex].id;if(temp_v1==0||temp_v1==0x16||temp_v1==0x18||temp_v1==0x1D||temp_v1==4){activate_selected_menu_entry(0);var_v0=(s32*)0x80030000;}else if(menuActorEntry[0]!=-1||(menuActorEntry[1]!=menuActorEntry[0])){clear_slot_actors(0);clear_menu_equip_slot(0);clear_menu_equip_slot(1);goto block_27;}else{var_v0=(s32*)&gInputPressed;}}
 else {block_27:var_v0=(s32*)&gInputPressed;}
 temp_v1_2=gInputPressed;var_a0=0;if((temp_v1_2&0x100)||(var_a0=1,(temp_v1_2&0x200)!=0))activate_selected_menu_entry(var_a0);
}
