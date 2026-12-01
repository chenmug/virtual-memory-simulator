#ifndef TRANSLATION_VIEW_H
#define TRANSLATION_VIEW_H

#include "core/mmu.h"

/*
 * Displays the virtual-to-physical address translation process step by step using an ncurses window.
 *
 * The translation must already have been performed by the MMU.
 * This function only visualizes the provided translation result.
 *
 * Navigation:
 * - ENTER: Advance to the next translation step.
 * - Q: Close the translation view.
 */
void translation_view_show(const MMUTranslationResult* result);

#endif /* TRANSLATION_VIEW_H */ 