#define _SHIFTL(v, s, w) ((unsigned int)(((unsigned int)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gDPNoParam(pkt, cmd) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(cmd, 24, 8); _g->words.w1 = 0; }
#define gDPPipeSync(pkt) gDPNoParam(pkt, 0xE7)
#define gDPSetCombine(pkt, muxs0, muxs1) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xFC, 24, 8) | _SHIFTL(muxs0, 0, 24); _g->words.w1 = (unsigned int)(muxs1); }
#define gSPSetOtherMode(pkt, cmd, sft, len, data) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(cmd, 24, 8) | _SHIFTL(32 - (sft) - (len), 8, 8) | _SHIFTL((len) - 1, 0, 8)); _g->words.w1 = (unsigned int)(data); }
typedef union { struct { unsigned int w0,w1; } words; long long force_structure_alignment; } Gfx;
/* Overlay pulse state at D_8007DB68: spriteAsset is the lazily loaded
 * overlay sprite (asset 0x3B) and pulsePhase is the wrapping u16 phase
 * whose distance from 0x7F (doubled) gives the overlay text alpha. */
typedef struct { u8 pad0[4]; s32 spriteAsset; u8 pad8[4]; u16 pulsePhase; } EffectOverlayPulse;
/* Effect-state flags at gEffectState (0x8007DB78): overlayActive turns on
 * the pulsing text/sprite overlay (and suppresses the menu ticker in
 * advance_and_draw_text_lines); overlayTextIndex selects its string from D_80045F90. */
typedef struct { u8 pad0[2]; u8 overlayActive; u8 pad3[0x8B]; u8 overlayTextIndex; } EffectOverlayFlags;
s32 alloc_and_unpack_archive_entry(void *, s32);
void scroll_display_entries_y(s32);
void reset_display_nodes(void);
void build_node_display_list(void);
void queue_sprite(s16,s16,s16,s16,s32,s32,s32,f32,s32,s32,u8,u8,u8,u8);
void reset_sprite_queue_state(void);
void render_sprite_queue(void);
void draw_centered_text(void*,s32,s32,u8,u8,u8,u8);
void func_8022ECC0(s32,s32);
void emit_pending_effect_mode_commands(void);
void advance_and_draw_text_lines(void);
void draw_sprite_queue_and_effect_overlay(s32);
extern char statsFont[];
extern u8 D_8002C1BD;
extern f32 screenScaleX;
extern f32 screenScaleY;
extern s32 gCurrentActorIndex;
extern s32 D_80045F90[];
extern char gMenuArchive[];
extern u16 D_80052776;
extern Gfx *gDisplayListPos;
extern s32 gCameraModeIndex;
extern s32 gScriptActorEntries;
extern EffectOverlayPulse D_8007DB68;
extern EffectOverlayFlags gEffectState;
extern u8 D_8007DB7A;
int abs(int);
/**
 * Frame render pass, called from the main frame dispatcher when
 * D_800458F0 is non-zero. Sets the RDP state for sprites, scrolls a
 * sprite-list entry in camera mode 4 when the current 0x14-byte entry
 * in gScriptActorEntries has byte 0x11 set, then builds the node display list,
 * renders and resets the sprite queue, clears the node list and
 * updates the menu ticker (advance_and_draw_text_lines). D_8007DB7A is kept as its
 * own extern: it aliases gEffectState.overlayActive, but folding it
 * into the struct changes register allocation (see project notes).
 * Finally, if the effect overlay is active, advances its pulse phase,
 * draws the selected string centred with a pulsing alpha, lazily loads
 * overlay sprite asset 0x3B, queues that sprite at the scaled pool
 * position, and flushes the sprite queue via draw_sprite_queue_and_effect_overlay(0).
 */
void render_frame_sprites_and_effect_overlay(void)
{
  s32 textAlpha;
  if (D_8002C1BD != 0) emit_pending_effect_mode_commands();
  gDPPipeSync(gDisplayListPos++);
  gSPSetOtherMode(gDisplayListPos++,0xe3,19,1,0);
  gSPSetOtherMode(gDisplayListPos++,0xe2,2,1,4);
  gDPSetCombine(gDisplayListPos++,0x119623,0xFF2FFFFF);
  if (gCameraModeIndex==4 && D_8007DB7A==0 && *(u8 *)((char *)(gCurrentActorIndex*0x14+gScriptActorEntries)+0x11)) scroll_display_entries_y(0xF);
  build_node_display_list(); render_sprite_queue(); func_8022ECC0(0,0); reset_sprite_queue_state(); reset_display_nodes(); advance_and_draw_text_lines();
  if (gEffectState.overlayActive) {
    D_8007DB68.pulsePhase -= D_80052776*2;
    if ((s16)D_8007DB68.pulsePhase < 0) D_8007DB68.pulsePhase += 0xFE;
    textAlpha = abs((s16)D_8007DB68.pulsePhase - 0x7F)*2;
    draw_centered_text(statsFont, D_80045F90[gEffectState.overlayTextIndex], 0xBE, 0xFF, 0xFF, 0xFF, textAlpha);
    if (D_8007DB68.spriteAsset == 0) D_8007DB68.spriteAsset = alloc_and_unpack_archive_entry(gMenuArchive, 0x3B);
    queue_sprite((s16)(screenScaleX * *(f32 *)0x21D4A4), (s16)(screenScaleY * *(f32 *)0x21D4A8), (s16)(screenScaleX * *(f32 *)0x21D4AC), (s16)(screenScaleY * *(f32 *)0x21D4B0), 0xA0, 0x40, D_8007DB68.spriteAsset, 0.0f, 0, 3, 0xFF, 0xFF, 0xFF, 0xA0);
    draw_sprite_queue_and_effect_overlay(0);
  }
}
