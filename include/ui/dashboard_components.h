#ifndef DASHBOARD_COMPONENTS_H
#define DASHBOARD_COMPONENTS_H

#include <ncurses.h>


/**
 * @brief Draws a bordered dashboard panel with a centered title.
 *
 * Clears no content inside the window. Draws a border around the window and places the specified title at the top center.
 *
 * @param window Pointer to the ncurses window representing the panel.
 * @param title Title to display at the top of the panel.
 *
 * @note If either argument is NULL, the function returns without modifying the window.
 */
void draw_panel(WINDOW* window, const char* title);


/**
 * @brief Draws a horizontal progress bar inside an ncurses window.
 *
 * Displays a visual representation of a percentage value using a sequence of characters.
 *
 * @param window Pointer to the ncurses window.
 * @param y Vertical position of the progress bar inside the window.
 * @param x Horizontal starting position of the progress bar.
 * @param width Total width of the progress bar in characters.
 * @param percentage Progress value, expected to be between 0.0 and 100.0.
 *
 * @note The percentage should be clamped to the range [0.0, 100.0].
 */
void draw_progress_bar(WINDOW* window, int y, int x, int width, double percentage);

#endif /* DASHBOARD_COMPONENTS_H */