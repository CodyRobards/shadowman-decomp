/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

/**
 * Marks a menu/view object finished: sets bits 0x81 (0x80|0x01) in its flags
 * word at +0x36 (MenuTransitionState.flags; the stack depth s16 sits at
 * +0x34). Called when leaving a screen - activate_menu_item's finish bit,
 * the exit-fade callbacks, and request_menu_stack_pop_or_finish when the
 * menu stack is empty (with entries left it sets 0x84 instead, to pop back
 * to the previous menu).
 */
void mark_object_finished(MenuTransitionState *object) {
    object->flags |= 0x81;
}
