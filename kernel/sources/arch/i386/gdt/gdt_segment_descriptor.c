/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
# include "arch/i386/gdt.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                              PROJECT MACROS                             * */
/* *************************************************************************** */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== EXTERN ================================ * */

struct seg_desc_view_s  gdt_seg_desc_view(const struct gdt_view_s *gdtv, size_t index)
{
    const struct seg_desc_s *seg_desc;

    if (index >= gdtv->count)
        return (struct seg_desc_view_s){ 0 };

    seg_desc = &gdtv->entries[index];
    return (struct seg_desc_view_s){
        .base = SEG_DESC_GET_BASE(seg_desc),
        .limit = SEG_DESC_GET_LIMIT(seg_desc),
        .attributes = seg_desc->attributes,
        .flags = seg_desc->flags,
    };
}
