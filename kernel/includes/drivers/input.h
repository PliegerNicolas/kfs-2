#ifndef DRIVERS_INPUT_H
# define DRIVERS_INPUT_H

/* *************************************************************************** */
/* *                              FEATURE MACROS                             * */
/* *************************************************************************** */

/* *************************************************************************** */
/* *                           FORWARD DECLARATIONS                          * */
/* *************************************************************************** */

/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */

/* Freestanding headers */
#include <stdbool.h>
#include <stdint.h>

/* *************************************************************************** */
/* *                              PROJECT MACROS                             * */
/* *************************************************************************** */

/* Scancodes (set 1) of the function keys F1 to F4. */
# define KEY_SC_F1  0x3B
# define KEY_SC_F2  0x3C
# define KEY_SC_F3  0x3D
# define KEY_SC_F4  0x3E

/* Scancodes (set 1, extended: preceded by 0xE0) of the navigation keys. */
# define KEY_SC_ARROW_UP    0x48
# define KEY_SC_ARROW_DOWN  0x50
# define KEY_SC_PAGE_UP     0x49
# define KEY_SC_PAGE_DOWN   0x51

/* *************************************************************************** */
/* *                                  MODELS                                 * */
/* *************************************************************************** */

/* * ================================ ENUMS ================================ * */

/* Modifier flags (can be combined with |). */
enum key_modifier {
    KEY_MOD_SHIFT = 1 << 0,
    KEY_MOD_CTRL = 1 << 1,
    KEY_MOD_ALT = 1 << 2,
    KEY_MOD_CAPS_LOCK = 1 << 3,
};

/* * ========================== STRUCTS & UNIONS =========================== * */

/* One key press or release. */
struct key_event {
    uint8_t scancode;   /* Make code, without the release bit. */
    bool    extended;   /* True if the key was preceded by 0xE0. */
    bool    pressed;    /* True on press, false on release. */
    char    ascii;      /* Character produced, or '\0' if none. */
    uint8_t modifiers;  /* KEY_MOD_* flags active during the event. */
};

/* *************************************************************************** */
/* *                        GLOBAL VARIABLES (EXTERN)                        * */
/* *************************************************************************** */

/* *************************************************************************** */
/* *                                PROTOTYPES                               * */
/* *************************************************************************** */

/* Non-blocking: returns true and fills event if a key event is available. */
bool    keyboard_poll(struct key_event *event);

#endif /* DRIVERS_INPUT_H */
