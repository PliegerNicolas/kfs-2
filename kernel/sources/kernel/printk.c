/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "kernel/printk.h"
#include "lib.h"
#include "drivers/tty.h"

/* Freestanding headers */
#include <stdbool.h>
#include <stdint.h>

/* *************************************************************************** */
/* *                                CONSTANTS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

static const char   g_digits_lower[] = "0123456789abcdef";
static const char   g_digits_upper[] = "0123456789ABCDEF";

/* *************************************************************************** */
/* *                             GLOBAL VARIABLES                            * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

/* Print a single character. */
static int  print_char(char c)
{
    tty_putchar(c);
    return 1;
}

/* Print a string. */
static int  print_string(const char *str)
{
    size_t  len;

    if (str == NULL)
        str = "(null)";
    len = strlen(str);
    tty_write(str, len);
    return (int)len;
}

/* Print n in the given base, with at least min_digits digits (zero-padded). */
static int  print_unsigned(unsigned int n, unsigned int base, bool upper,
                int min_digits)
{
    const char  *digits = upper ? g_digits_upper : g_digits_lower;
    char        buf[32];
    int         len = 0;

    do {
        buf[len++] = digits[n % base];
        n /= base;
    } while (n != 0);
    while (len < min_digits)
        buf[len++] = '0';
    for (int i = len - 1; i >= 0; i--)
        tty_putchar(buf[i]);
    return len;
}

/* Print a signed integer. */
static int  print_signed(int n)
{
    unsigned int    abs_value;
    int             count = 0;

    if (n < 0) {
        count += print_char('-');
        abs_value = 0u - (unsigned int)n;
    } else
        abs_value = (unsigned int)n;
    return count + print_unsigned(abs_value, 10, false, 1);
}

/* Print a pointer. */
static int  print_pointer(const void *ptr)
{
    int count = print_string("0x");

    return count + print_unsigned((unsigned int)(uintptr_t)ptr, 16, false, 8);
}

/* * =============================== EXTERN ================================ * */

/* Print a formatted string to the console. */
int vprintk(const char *fmt, va_list ap)
{
    int count = 0;

    for (size_t i = 0; fmt[i] != '\0'; i++) {
        if (fmt[i] != '%') {
            count += print_char(fmt[i]);
            continue;
        }
        i++;
        switch (fmt[i]) {
        case 'c':
            count += print_char((char)va_arg(ap, int));
            break;
        case 's':
            count += print_string(va_arg(ap, const char *));
            break;
        case 'd':
        case 'i':
            count += print_signed(va_arg(ap, int));
            break;
        case 'u':
            count += print_unsigned(va_arg(ap, unsigned int), 10, false, 1);
            break;
        case 'x':
            count += print_unsigned(va_arg(ap, unsigned int), 16, false, 1);
            break;
        case 'X':
            count += print_unsigned(va_arg(ap, unsigned int), 16, true, 1);
            break;
        case 'p':
            count += print_pointer(va_arg(ap, void *));
            break;
        case '%':
            count += print_char('%');
            break;
        case '\0':
            /* A lone '%' at the end of the format: print it and stop. */
            count += print_char('%');
            return count;
        default:
            /* Unknown specifier: print it as is. */
            count += print_char('%');
            count += print_char(fmt[i]);
            break;
        }
    }
    return count;
}

/* Print a formatted string to the console. */
int printk(const char *fmt, ...)
{
    va_list ap;
    int     count;

    va_start(ap, fmt);
    count = vprintk(fmt, ap);
    va_end(ap);
    return count;
}
