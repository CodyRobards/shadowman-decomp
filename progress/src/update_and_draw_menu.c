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

s32 cancel_menu(s32 *);
s32 activate_menu_item(s32 *, void *);
s32 adjust_menu_item_value(void *, f32);
void *advance_menu_state(s32 *);
void *move_menu_selection_to_prev_item(void *, void *);
void *move_menu_selection_to_next_item(void *, void *);
s32 draw_menu_text(s32 *, s16, s16, s32, void *, s32);
s32 draw_menu_sprites(s32 *, s32, s16);
s32 draw_menu_text_list(s32 *, s32, s16);
extern s32 gPadState;
extern s32 gPadPressed;
extern s32 gMenuState;

/**
 * Updates the active menu (selection movement, activation, value adjustment) and draws the current and
 * incoming menus with fade alpha; advances the menu state machine at the end.
 */
void *update_and_draw_menu(void) {
    s32 *menuState;
    s32 (*temp_v0)(s32 *);
    s32 (*temp_v0_2)(s32 *);
    f32 var_a1;
    s16 var_a2;
    s32 var_v0_2;
    u16 temp_s1;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_s0;
    void *temp_s0_2;
    void *var_s1;
    void *var_v0;
    void *entryNode;

    var_s1 = NULL;
    menuState = &gMenuState;
    if ((*(u16 *)((s8 *)menuState + 0x36)) & 0x800) {
        (*(u16 *)((s8 *)menuState + 0x36)) &= 0xF7FF;
        if (advance_menu_state(menuState) == NULL) return var_s1;
    }
    {
        temp_s0 = (*(void **)((s8 *)menuState + 0x28));
        if (temp_s0 != NULL) {
            temp_v0 = (*(s32 (**)(s32 *))((s8 *)temp_s0 + 0x18));
            if (temp_v0 != NULL) temp_v0(menuState);
            if ((*(s32 *)((s8 *)temp_s0 + 4)) != 0) {
                var_s1 = (*(void **)((s8 *)temp_s0 + 8));
                if (!((*(u16 *)((s8 *)menuState + 0x36)) & 0x80)) {
                    if (gPadPressed & 0x40800) var_s1 = move_menu_selection_to_next_item(temp_s0, var_s1);
                    else if (gPadPressed & 0x80400) var_s1 = move_menu_selection_to_prev_item(temp_s0, var_s1);
                    (*(void **)((s8 *)temp_s0 + 8)) = var_s1;
                    if ((gPadPressed & 0x4000) && !((*(u16 *)((s8 *)menuState + 0x36)) & 0x80) && !((*(u8 *)((s8 *)temp_s0 + 0x14)) & 1)) cancel_menu(menuState);
                    if (!((*(u16 *)((s8 *)var_s1 + 0x1E)) & 0x80)) {
                        if ((gPadPressed & 0x9000) && !((*(u16 *)((s8 *)menuState + 0x36)) & 0x80)) do { activate_menu_item(menuState, var_s1); } while (0);
                        temp_a0 = (*(void **)((s8 *)var_s1 + 0x28));
                        if (temp_a0 != NULL) {
                            u8 *padStateBytes;
                            if ((*(u16 *)((s8 *)temp_a0 + 8)) & 0x10) {
                                padStateBytes = (u8 *) &gPadState;
                                if ((*(s32 *)((s8 *)padStateBytes + 0x1A8)) & 0x10200) adjust_menu_item_value(temp_a0, -(*(f32 *)((s8 *)temp_a0 + 0xC)));
                                var_v0_2 = 0x20100 & (*(s32 *)((s8 *)padStateBytes + 0x1A8));
                            } else {
                                u8 *padStateBytesElse;
                                padStateBytesElse = (u8 *) &gPadState;
                                if ((*(s32 *)((s8 *)padStateBytesElse + 0x1B8)) & 0x10200) adjust_menu_item_value(temp_a0, -(*(f32 *)((s8 *)temp_a0 + 0xC)));
                                var_v0_2 = 0x20100 & (*(s32 *)((s8 *)padStateBytesElse + 0x1B8));
                            }
                            if (var_v0_2) {
                                temp_a0_2 = (*(void **)((s8 *)var_s1 + 0x28));
                                adjust_menu_item_value(temp_a0_2, (*(f32 *)((s8 *)temp_a0_2 + 0xC)));
                            }
                            if (gPadPressed & 1) {
                                var_a1 = (*(f32 *)((s8 *)(*(void **)((s8 *)var_s1 + 0x28)) + 0xC));
                                adjust_menu_item_value((*(void **)((s8 *)var_s1 + 0x28)), var_a1);
                            } else if (gPadPressed & 2) {
                                var_a1 = -(*(f32 *)((s8 *)(*(void **)((s8 *)var_s1 + 0x28)) + 0xC));
                                adjust_menu_item_value((*(void **)((s8 *)var_s1 + 0x28)), var_a1);
                            }
                        }
                    }
                }
            }
            if ((*(u16 *)((s8 *)menuState + 0x36)) & 0x100) {
                draw_menu_sprites(menuState, (*(s32 *)((s8 *)temp_s0 + 0xC)), (*(s16 *)((s8 *)menuState + 0x38)));
                draw_menu_text(menuState, (*(s16 *)((s8 *)temp_s0 + 0x10)), (*(s16 *)((s8 *)temp_s0 + 0x12)), (*(s32 *)((s8 *)temp_s0 + 4)), var_s1, (s32) (*(s16 *)((s8 *)menuState + 0x38)));
                var_a2 = (*(s16 *)((s8 *)menuState + 0x38));
              draw_menu_text_list(menuState, (*(s32 *)((s8 *)temp_s0 + 0)), var_a2);
            } else {
                draw_menu_sprites(menuState, (*(s32 *)((s8 *)temp_s0 + 0xC)), 0);
                draw_menu_text(menuState, (*(s16 *)((s8 *)temp_s0 + 0x10)), (*(s16 *)((s8 *)temp_s0 + 0x12)), (*(s32 *)((s8 *)temp_s0 + 4)), var_s1, 0);
                var_a2 = 0;
              draw_menu_text_list(menuState, (*(s32 *)((s8 *)temp_s0 + 0)), var_a2);
            }
        }
        temp_s0_2 = (*(void **)((s8 *)menuState + 0x30));
        if ((temp_s0_2 != NULL) && ((*(u16 *)((s8 *)menuState + 0x36)) & 0x100)) {
            temp_s1 = (u16) (*(s16 *)((s8 *)menuState + 0x38));
            (*(s16 *)((s8 *)menuState + 0x38)) = (s16) (0xFF - temp_s1);
            temp_v0_2 = (*(s32 (**)(s32 *))((s8 *)temp_s0_2 + 0x18));
            if (temp_v0_2 != NULL) temp_v0_2(menuState);
            draw_menu_sprites(menuState, (*(s32 *)((s8 *)temp_s0_2 + 0xC)), (*(s16 *)((s8 *)menuState + 0x38)));
            draw_menu_text(menuState, (*(s16 *)((s8 *)temp_s0_2 + 0x10)), (*(s16 *)((s8 *)temp_s0_2 + 0x12)), (*(s32 *)((s8 *)temp_s0_2 + 4)), (*(void **)((s8 *)temp_s0_2 + 8)), (s32) (*(s16 *)((s8 *)menuState + 0x38)));
            draw_menu_text_list(menuState, (*(s32 *)((s8 *)temp_s0_2 + 0)), (*(s16 *)((s8 *)menuState + 0x38)));
            (*(s16 *)((s8 *)menuState + 0x38)) = (s16) temp_s1;
        }
        var_v0 = advance_menu_state(menuState);
    }
    return;
}

