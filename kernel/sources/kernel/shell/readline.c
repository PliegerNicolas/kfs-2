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

/* Lines moved by Page Up / Page Down: one screen, minus one line kept for context. */
#define SCROLL_PAGE_LINES   (VGA_HEIGHT - 1)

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

static bool is_arrow_up_key(const struct key_event *event)
{
    return event->extended && event->scancode == KEY_SC_ARROW_UP;
}

static bool is_arrow_down_key(const struct key_event *event)
{
    return event->extended && event->scancode == KEY_SC_ARROW_DOWN;
}

static bool is_page_up_key(const struct key_event *event)
{
    return event->extended && event->scancode == KEY_SC_PAGE_UP;
}

static bool is_page_down_key(const struct key_event *event)
{
    return event->extended && event->scancode == KEY_SC_PAGE_DOWN;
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

bool    shell_readline(struct shell_session_s *session)
{
    struct key_event    event;

    while (42)
    {
        await_key_press(&event);

        if (is_console_switch_key(&event))
        {
            tty_switch_screen(event.scancode - KEY_SC_F1);
            return false;
        }
        else if (is_arrow_up_key(&event))
            tty_scroll_back(1);
        else if (is_arrow_down_key(&event))
            tty_scroll_forward(1);
        else if (is_page_up_key(&event))
            tty_scroll_back(SCROLL_PAGE_LINES);
        else if (is_page_down_key(&event))
            tty_scroll_forward(SCROLL_PAGE_LINES);
        else if (is_newline(&event))
            break;
        else if (is_backspace(&event) && session->line_length > 0)
        {
            session->line_length--;
            tty_putchar('\b');
        }
        else if (is_ascii_printable(&event) && session->line_length < SHELL_LINE_MAX - 1)
        {
            session->line[session->line_length++] = event.ascii;
            tty_putchar(event.ascii);
        }
    }

    tty_putchar('\n');
    session->line[session->line_length] = '\0';
    session->line_length = 0;
    return true;
}
