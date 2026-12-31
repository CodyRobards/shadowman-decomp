s32 alloc_and_unpack_archive_entry(s32 *, s32);
void send_audio_sound_request(s32, s16, s32, s32);
void wait_pi_dma_done(void);
s32 load_and_rebase_archive_entry(s32);
void flush_menu_backdrop_cache(void);
void open_menu_screen(s32);
typedef struct 
{
  s32 unk0;
  s32 unk4;
  s32 unk8;
} Obj;
typedef struct 
{
  u32 h : 16;
  u32 b15 : 1;
  u32 b8 : 7;
  u32 lo : 8;
} BF;
typedef struct 
{
  Obj *ptr;
  s32 unk4;
  s32 unk8;
  BF unkC;
} Global;
typedef struct 
{
  u8 pad0[2];
  u8 f2;
  u8 pad3[1];
  u8 f4;
  u8 pad5[5];
  u8 fA;
  u8 padB[1];
  u8 fC;
  u8 padD[0x7F];
  u8 f8C;
  u8 f8D;
  u8 pad8E[2];
  s32 f90;
} State;
typedef struct 
{
  s32 a;
  s32 b;
  s32 c;
  s32 d;
  s32 e;
} Ent;
Obj *load_and_fixup_asset(s32 *, s32, s32 *);
s32 is_non_pal_tv_type();
s32 set_video_mode(u16);
void start_screen_fade(s32, s32, s32, s32, s32);
void reset_effect_and_node_state(void);
void reset_transition_and_effect_state(void);
void init_viewports_and_camera_ranges(void);
void init_level_gauge_values(void);
void init_acquired_object_table(void);
void open_menu_or_save_menu(void);
void init_menu_wave_tables(void);
typedef struct 
{
  s32 v[5];
} Vec5;
extern Ent D_21A15C[];
extern Vec5 D_2D6D80;
extern s32 D_2D7DD0;
extern s32 D_2D8010;
extern u32 gRamSize;
extern u16 D_80000320;
extern u16 D_80000322;
extern s8 gPendingMenuOpen;
extern s8 gCurrentViewChanged;
extern s32 D_8002D18C;
extern s32 gEffectTableIndex;
extern f32 D_800460D8;
extern s32 gGameArchive;
extern s32 gMenuArchive;
extern s32 gFrameTickCount;
extern s32 gFrameRawTickCount;
extern u16 D_8004DF18;
extern s32 *gCurrentView;
extern u8 D_80059084;
extern s32 gCurrentVideoMode;
extern u8 *gView;
extern u8 gMode0Camera[];
extern s32 D_80075F50;
extern s32 D_8007DAC0[];
extern Global D_8007DB68;
extern State gEffectState;
extern s8 D_8007DB82;
/**
 * Sets up a game mode: waits for the pending PI DMA, loads the mode's assets (0x35, the script
 * object built from gGameArchive and 0x36), resets the effect, level and camera state, points the
 * active view at gMode0Camera and applies the pending video mode. Depending on gEffectState.f90
 * it then picks the script entry point, music and screen fade for that state, starts the script
 * and clears the frame's pending flags.
 */
void init_game_mode(void)
{
  Vec5 bases;
  s32 i;
  bases = D_2D6D80;
  wait_pi_dma_done();
  D_8002D18C = load_and_rebase_archive_entry(0x35);
  flush_menu_backdrop_cache();
  init_menu_wave_tables();
  D_8007DB68.ptr = load_and_fixup_asset(&gGameArchive, 0, bases.v);
  D_8007DB68.unkC.h = 0x708;
  D_8007DB68.unk4 = 0;
  (&D_80000322)[-1] = 0;
  D_8007DB68.unkC.b15 = 0;
  D_8007DB68.unkC.b8 = 0;
  reset_effect_and_node_state();
  if (gEffectState.f90 != 3)
  {
    init_level_gauge_values();
  }
  gEffectState.f4 = 1;
  gEffectState.f8C = 3;
  gEffectState.f8D = 0;
  gEffectTableIndex = 0;
  if (gRamSize > 0x400000U)
  {
    D_800460D8 = *((f32 *) 0x2D6D94);
  }
  else
  {
    D_800460D8 = 0;
  }
  for (i = 0; i < 0x29; i++)
  {
    D_8007DAC0[i] = D_21A15C[i].c;
  }

  reset_transition_and_effect_state();
  init_viewports_and_camera_ranges();
  gView = gMode0Camera;
  *((f32 *) (gMode0Camera + 0x104)) = *((f32 *) 0x2D6D98);
  init_acquired_object_table();
  D_8007DB68.unk8 = alloc_and_unpack_archive_entry(&gMenuArchive, 0x36);
  switch ((u32) gEffectState.f90)
  {
    case 0:
      send_audio_sound_request(0, 0x4B, 0, 0x7F);
      start_screen_fade(1, 0x1E, 0, 0, 0);
      D_80000322 = 0;
      gEffectState.f90 = 1;
      gEffectState.f2 = 1;
      gEffectState.fA = 1;
      gEffectState.f8C = 5;
      if (is_non_pal_tv_type() == 0)
    {
      gPendingMenuOpen = 0;
      D_8007DB68.ptr->unk4 = D_8007DB68.ptr->unk8 + 0x140;
    }
    else
      if (!(D_80059084 & 1))
    {
      gPendingMenuOpen = 0;
      D_8007DB68.ptr->unk4 = D_8007DB68.ptr->unk8 + 0x3C0;
    }
    else
    {
      D_8007DB68.ptr->unk4 = D_8007DB68.ptr->unk8;
    }
      gCurrentViewChanged = 1;
      gCurrentView = &D_2D7DD0;
      D_8007DB82 = 1;
      break;

    case 1:
      (&gEffectState)->f8C = 5;
      gEffectState.f2 = 1;
      gEffectState.fA = 1;
      D_8007DB68.unkC.b8 = 2;
      start_screen_fade(4, 0x3C, 0, 0, 0);
      gCurrentViewChanged = 1;
      gCurrentView = &D_2D7DD0;
      break;

    case 2:
      if ((s16)*(volatile u16 *)&D_8004DF18 != 0x4B)
    {
      send_audio_sound_request(0, 0x4B, 0, 0x7F);
    }
      start_screen_fade(1, 0x1E, 0, 0, 0);
      gCurrentViewChanged = 1;
      gCurrentView = &D_2D7DD0;
      D_8007DB68.ptr->unk4 = D_8007DB68.ptr->unk8 + 0x28;
      break;

    case 3:
      gEffectState.f8C = 1;
      gEffectState.f8D = 1;
      D_80075F50 = 0;
      gCurrentViewChanged = 1;
      gCurrentView = &D_2D8010;
      send_audio_sound_request(0, -1, 0, 0x7F);
      break;

  }

  if (gCurrentVideoMode != D_80000322)
  {
    set_video_mode(D_80000322);
  }
  open_menu_screen(D_8007DB68.ptr->unk4);
  open_menu_or_save_menu();
  gFrameTickCount = 0;
  gFrameRawTickCount = 0;
}
