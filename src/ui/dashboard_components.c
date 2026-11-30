#include "ui/dashboard_components.h"
#include <string.h>


// ************** DRAW PANEL ****************

void draw_panel(WINDOW* window, const char* title)
{
    if (window == NULL || title == NULL)
    {
        return;
    }

    int height;
    int width;

    getmaxyx(window, height, width);

    if (height < 2 || width < 3)
    {
        return;
    }

    box(window, 0, 0); // Draw the window border

    // Calculate the centered title position.
    int title_length = (int)strlen(title);
    int x = (width - title_length - 2) / 2;

    // Display the title if it fits inside the border
    if (title_length <= width - 2)
    {
        mvwprintw(window, 0, x, " %s ", title);
    }
}


// *********** DRAW PROGRESS BAR ************

void draw_progress_bar(WINDOW* window, int y, int x, int width, double percentage)
{
    if (window == NULL || width <= 0)
    {
        return;
    }

    int height;
    int window_width;

    getmaxyx(window, height, window_width);

    // Validate the requested position and dimensions
    if (y < 0 || y >= height || x < 0 || x + width > window_width)
    {
        return;
    }

    // Clamp the percentage to the valid range
    if (percentage < 0.0)
    {
        percentage = 0.0;
    }
    else if (percentage > 100.0)
    {
        percentage = 100.0;
    }

    // Calculate the number of filled characters
    int filled_width = (int)((width - 2) * percentage / 100.0);

    // Draw the progress bar
    mvwaddch(window, y, x, '[');

    for (int i = 0; i < width - 2; i++)
    {
        if (i < filled_width)
        {
            mvwaddch(window, y, x + 1 + i, '#');
        }
        else
        {
            mvwaddch(window, y, x + 1 + i, '-');
        }
    }

    mvwaddch(window, y, x + width - 1, ']');
}