/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "kernel/shell.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

// /* Block until Enter is pressed. Returns the line's length. */
// static size_t read_line(char *line, size_t size)
// {
//     struct key_event    event;
//     size_t              length = 0;

//     while (42)
//     {
//         if (!keyboard_poll(&event) || !event.pressed)
//             continue;
//         if (!event.extended
//             && event.scancode >= KEY_SC_F1 && event.scancode <= KEY_SC_F4)
//             tty_switch_screen(event.scancode - KEY_SC_F1);
//         else if (event.ascii == '\n')
//         {
//             tty_putchar('\n');
//             line[length] = '\0';
//             return length;
//         }
//         else if (event.ascii == '\b')
//         {
//             if (length > 0)
//             {
//                 length--;
//                 tty_putchar('\b');
//             }
//         }
//         else if (event.ascii >= ' ' && length < size - 1)
//         {
//             line[length++] = event.ascii;
//             tty_putchar(event.ascii);
//         }
//     }
// }

/**
 * @warning This is a busy loop. This spins the CPU at nearly 100%.
 * We do not have an `interrupt table` yet so we cannot rely on `hlt`.
*/
static void await_key_press(struct key_event *event)
{
    while (!keyboard_poll(event) || !event->pressed)
        __asm__ volatile ("pause");
}

static bool is_console_switch_key(const struct key_event *event)
{
    return !event->extended && event->scancode >= KEY_SC_F1 && event->scancode <= KEY_SC_F4;
}

static bool is_ascii_printable(const struct key_event *event)
{
    return event->ascii >= ' ' && event->ascii <= '~';
}

static bool is_newline(const struct key_event *event)
{
    return event->ascii == '\n';
}

static bool is_backspace(const struct key_event *event)
{
    return event->ascii == '\b';
}

/* * =============================== EXTERN ================================ * */

size_t  shell_readline(char *line, size_t max_size)
{
    struct key_event    event;
    size_t              length = 0;

    while (42)
    {
        await_key_press(&event);

        if (is_console_switch_key(&event))
            tty_switch_screen(event.scancode - KEY_SC_F1);
        else if (is_newline(&event))
            break;
        else if (is_backspace(&event) && length > 0)
        {
            length--;
            tty_putchar('\b');
        }
        else if (is_ascii_printable(&event) && length < max_size - 1)
        {
            line[length++] = event.ascii;
            tty_putchar(event.ascii);
        }
    }

    tty_putchar('\n');
    line[length] = '\0';
    return length;
}
