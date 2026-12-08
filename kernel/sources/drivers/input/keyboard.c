/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "drivers/input.h"
#include "kernel/printk.h"
#include "arch/i386/io.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                              PROJECT MACROS                             * */
/* *************************************************************************** */

#define PS2_DATA_PORT               0x60
#define PS2_STATUS_PORT             0x64

#define PS2_STATUS_OUTPUT_FULL      0x01    /* Bit 0: a byte is waiting. */
#define PS2_STATUS_AUX_DATA         0x20    /* Bit 5: the byte comes from the mouse. */

#define SC_EXTENDED_PREFIX          0xE0
#define SC_RELEASE_BIT              0x80

#define SC_LEFT_SHIFT               0x2A
#define SC_RIGHT_SHIFT              0x36
#define SC_CTRL                     0x1D
#define SC_ALT                      0x38
#define SC_CAPS_LOCK                0x3A

/* *************************************************************************** */
/* *                                CONSTANTS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/* US QWERTY layout, scan code set 1. */
static const char   g_keymap[128] = {
    [0x02] = '1', [0x03] = '2', [0x04] = '3', [0x05] = '4', [0x06] = '5',
    [0x07] = '6', [0x08] = '7', [0x09] = '8', [0x0A] = '9', [0x0B] = '0',
    [0x0C] = '-', [0x0D] = '=', [0x0E] = '\b', [0x0F] = '\t',
    [0x10] = 'q', [0x11] = 'w', [0x12] = 'e', [0x13] = 'r', [0x14] = 't',
    [0x15] = 'y', [0x16] = 'u', [0x17] = 'i', [0x18] = 'o', [0x19] = 'p',
    [0x1A] = '[', [0x1B] = ']', [0x1C] = '\n',
    [0x1E] = 'a', [0x1F] = 's', [0x20] = 'd', [0x21] = 'f', [0x22] = 'g',
    [0x23] = 'h', [0x24] = 'j', [0x25] = 'k', [0x26] = 'l', [0x27] = ';',
    [0x28] = '\'', [0x29] = '`', [0x2B] = '\\',
    [0x2C] = 'z', [0x2D] = 'x', [0x2E] = 'c', [0x2F] = 'v', [0x30] = 'b',
    [0x31] = 'n', [0x32] = 'm', [0x33] = ',', [0x34] = '.', [0x35] = '/',
    [0x39] = ' ',
};

/* Shifted keys map. */
static const char   g_keymap_shift[128] = {
    [0x02] = '!', [0x03] = '@', [0x04] = '#', [0x05] = '$', [0x06] = '%',
    [0x07] = '^', [0x08] = '&', [0x09] = '*', [0x0A] = '(', [0x0B] = ')',
    [0x0C] = '_', [0x0D] = '+', [0x0E] = '\b', [0x0F] = '\t',
    [0x10] = 'Q', [0x11] = 'W', [0x12] = 'E', [0x13] = 'R', [0x14] = 'T',
    [0x15] = 'Y', [0x16] = 'U', [0x17] = 'I', [0x18] = 'O', [0x19] = 'P',
    [0x1A] = '{', [0x1B] = '}', [0x1C] = '\n',
    [0x1E] = 'A', [0x1F] = 'S', [0x20] = 'D', [0x21] = 'F', [0x22] = 'G',
    [0x23] = 'H', [0x24] = 'J', [0x25] = 'K', [0x26] = 'L', [0x27] = ':',
    [0x28] = '"', [0x29] = '~', [0x2B] = '|',
    [0x2C] = 'Z', [0x2D] = 'X', [0x2E] = 'C', [0x2F] = 'V', [0x30] = 'B',
    [0x31] = 'N', [0x32] = 'M', [0x33] = '<', [0x34] = '>', [0x35] = '?',
    [0x39] = ' ',
};

/* *************************************************************************** */
/* *                             GLOBAL VARIABLES                            * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

static uint8_t  g_modifiers;
static bool     g_extended_pending;

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/* Set or clear a modifier flag. */
static void set_modifier(uint8_t flag, bool pressed)
{
    if (pressed)
        g_modifiers |= flag;
    else
        g_modifiers &= (uint8_t)~flag;
}

/* Update the modifier flags based on the scancode and press state. */
static void update_modifiers(uint8_t scancode, bool extended, bool pressed)
{
    switch (scancode) {
    case SC_LEFT_SHIFT:
    case SC_RIGHT_SHIFT:
        /* Some extended keys send fake shift codes: ignore them. */
        if (!extended)
            set_modifier(KEY_MOD_SHIFT, pressed);
        break;
    case SC_CTRL:
        set_modifier(KEY_MOD_CTRL, pressed);
        break;
    case SC_ALT:
        set_modifier(KEY_MOD_ALT, pressed);
        break;
    case SC_CAPS_LOCK:
        /* Caps Lock toggles on each press. */
        if (pressed)
            g_modifiers ^= KEY_MOD_CAPS_LOCK;
        break;
    default:
        break;
    }
}

/* Check if a character is a letter. */
static bool is_letter(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

/* Swap the case of a character. */
static char swap_case(char c)
{
    if (c >= 'a' && c <= 'z')
        return (char)(c - 'a' + 'A');
    return (char)(c - 'A' + 'a');
}

/* Translate a scancode to a character. */
static char translate(uint8_t scancode, bool extended)
{
    char    c;

    /* Extended keys (arrows, keypad Enter...) produce no character for now. */
    if (extended)
        return '\0';
    if (g_modifiers & KEY_MOD_SHIFT)
        c = g_keymap_shift[scancode];
    else
        c = g_keymap[scancode];
    if ((g_modifiers & KEY_MOD_CAPS_LOCK) && is_letter(c))
        c = swap_case(c);
    return c;
}

/* * =============================== EXTERN ================================ * */

/* Poll the keyboard for a new key event. */
bool    keyboard_poll(struct key_event *event)
{
    const uint8_t   status = inb(PS2_STATUS_PORT);
    uint8_t         data;

    if (!(status & PS2_STATUS_OUTPUT_FULL))
        return false;
    data = inb(PS2_DATA_PORT);
    if (status & PS2_STATUS_AUX_DATA)
        return false;
    if (data == SC_EXTENDED_PREFIX) {
        g_extended_pending = true;
        return false;
    }
    event->extended = g_extended_pending;
    g_extended_pending = false;
    event->pressed = !(data & SC_RELEASE_BIT);
    event->scancode = (uint8_t)(data & ~SC_RELEASE_BIT);
    update_modifiers(event->scancode, event->extended, event->pressed);
    event->modifiers = g_modifiers;
    if (event->pressed)
        event->ascii = translate(event->scancode, event->extended);
    else
        event->ascii = '\0';
    return true;
}
