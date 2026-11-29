/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "arch/i386/stack.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

static inline uint32_t  esp_read(void)
{
    uint32_t    esp_val;

    __asm__ volatile ("mov %%esp, %0" : "=r"(esp_val));
    return esp_val;
}

/* * =============================== EXTERN ================================ * */

struct stack_view_s stack_view(void)
{
    return (struct stack_view_s){
        .bottom = (uint32_t)stack_bottom,
        .top    = (uint32_t)stack_top,
        .esp    = esp_read(),
    };
}
