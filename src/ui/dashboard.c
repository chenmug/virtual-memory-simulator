#include "ui/dashboard.h"
#include "ui/dashboard_components.h"
#include "ui/dashboard_panels.h"

#include <stddef.h>
#include <string.h>
#include <ncurses.h>


// **************** MACROS *****************

#define MIN_SCREEN_HEIGHT 45
#define MIN_SCREEN_WIDTH  120

#define HEADER_HEIGHT       3
#define COMMAND_HEIGHT      4

#define TOP_PANEL_HEIGHT    12
#define BOTTOM_PANEL_HEIGHT 13
#define MEMORY_MAP_HEIGHT   17

#define PANEL_GAP           1
#define PANEL_MARGIN        2
#define HORIZONTAL_GAP      2




// *********** DASHBOARD WINDOWS ************

/**
 * @brief Holds the ncurses windows used by the dashboard.
 *
 * The dashboard owns these windows and is responsible for creating and destroying them.
 */
typedef struct
{
    WINDOW* system_stats;      // Displays physical memory statistics
    WINDOW* tlb_stats;         // Displays TLB statistics
    WINDOW* memory_map;        // Displays the physical memory frame allocation map
    WINDOW* last_translation;  // Displays information about the latest MMU translation
    WINDOW* event_log;         // Displays recent simulator events
    WINDOW* commands;          // Displays the action and navigation keys

} DashboardWindows;



// ******* DESTROY DASHBOARD WINDOWS ********

static void destroy_dashboard_windows(DashboardWindows* windows)
{
    if (windows == NULL)
    {
        return;
    }

    if (windows->system_stats != NULL)
    {
        delwin(windows->system_stats);
    }

    if (windows->tlb_stats != NULL)
    {
        delwin(windows->tlb_stats);
    }
        
    if (windows->memory_map != NULL)
    {
        delwin(windows->memory_map);
    }
        
    if (windows->last_translation != NULL)
    {
        delwin(windows->last_translation);
    }
        
    if (windows->event_log != NULL)
    {
        delwin(windows->event_log);
    }  

    if (windows->commands != NULL)
    {
        delwin(windows->commands);
    }

    *windows = (DashboardWindows){0};
}


// ******* CREATE DASHBOARD WINDOWS ********

static bool create_dashboard_windows(DashboardWindows* windows)
{
    if (windows == NULL)
    {
        return false;
    }

    *windows = (DashboardWindows){0};

    int screen_height;
    int screen_width;

    getmaxyx(stdscr, screen_height, screen_width);

    if (screen_height < MIN_SCREEN_HEIGHT || screen_width < MIN_SCREEN_WIDTH)
    {
        return false;
    }

    // Calculate the total dashboard content height.
    int content_height = HEADER_HEIGHT + (4 * PANEL_GAP)
                       + TOP_PANEL_HEIGHT
                       + MEMORY_MAP_HEIGHT
                       + BOTTOM_PANEL_HEIGHT
                       + COMMAND_HEIGHT;

    // Center the dashboard vertically.
    int content_y = (screen_height - content_height) / 2;

    // Calculate panel widths.
    int available_width = screen_width - (2 * PANEL_MARGIN) - HORIZONTAL_GAP;

    int left_panel_width = available_width / 2;
    int right_panel_width = available_width - left_panel_width;

    int left_panel_x = PANEL_MARGIN;
    int right_panel_x = left_panel_x + left_panel_width + HORIZONTAL_GAP;

    // Calculate vertical positions.
    int top_panels_y = content_y + HEADER_HEIGHT + PANEL_GAP;
    int memory_map_y = top_panels_y + TOP_PANEL_HEIGHT + PANEL_GAP;
    int bottom_panels_y = memory_map_y + MEMORY_MAP_HEIGHT + PANEL_GAP;
    int commands_y = bottom_panels_y + BOTTOM_PANEL_HEIGHT + PANEL_GAP;

    int full_width = screen_width - (2 * PANEL_MARGIN);

    // Create System Statistics window.
    windows->system_stats = newwin(TOP_PANEL_HEIGHT, left_panel_width, top_panels_y, left_panel_x);

    // Create TLB Statistics window.
    windows->tlb_stats = newwin(TOP_PANEL_HEIGHT, right_panel_width, top_panels_y, right_panel_x);

    // Create Physical Memory Map window.
    windows->memory_map = newwin(MEMORY_MAP_HEIGHT, full_width, memory_map_y, PANEL_MARGIN);

    // Create Last Translation window.
    windows->last_translation = newwin(BOTTOM_PANEL_HEIGHT, left_panel_width, bottom_panels_y, left_panel_x);

    // Create Event Log window.
    windows->event_log = newwin(BOTTOM_PANEL_HEIGHT, right_panel_width, bottom_panels_y, right_panel_x);

    // Create Commands window.
    windows->commands = newwin(COMMAND_HEIGHT, full_width, commands_y, PANEL_MARGIN);

    // Verify that all windows were created successfully.
    if (windows->system_stats == NULL ||
        windows->tlb_stats == NULL ||
        windows->memory_map == NULL ||
        windows->last_translation == NULL ||
        windows->event_log == NULL ||
        windows->commands == NULL)
    {
        destroy_dashboard_windows(windows);
        return false;
    }

    return true;
}


// ************** DRAW DASHBOARD LAYOUT ****************

static void draw_dashboard_layout(DashboardWindows* windows, PhysicalMemory* physical_memory, TLB* tlb, const EventLog* event_log)
{
    if (windows == NULL)
    {
        return;
    }

    int screen_height;
    int screen_width;

    getmaxyx(stdscr, screen_height, screen_width);

    int content_height = HEADER_HEIGHT + (4 * PANEL_GAP)
                       + TOP_PANEL_HEIGHT
                       + MEMORY_MAP_HEIGHT
                       + BOTTOM_PANEL_HEIGHT
                       + COMMAND_HEIGHT;

    int content_y = (screen_height - content_height) / 2;

    werase(stdscr);

    // Draw the outer dashboard border.
    box(stdscr, 0, 0);

    // Display the main title.
    const char* title = "VIRTUAL MEMORY MONITOR";
    int title_x = (screen_width - (int)strlen(title)) / 2;

    mvwprintw(stdscr, content_y + 1, title_x, "%s", title);

    // Display the subtitle.
    const char* subtitle = "MMU SIMULATOR";
    int subtitle_x = (screen_width - (int)strlen(subtitle)) / 2;

    mvwprintw(stdscr, content_y + 2, subtitle_x, "%s", subtitle);

    // Display simulator status.
    mvwprintw(stdscr, content_y + 1, screen_width - 12, "[ACTIVE]");

    // Draw the header separator.
    mvwhline(stdscr, content_y + 3, PANEL_MARGIN, ACS_HLINE, screen_width - (2 * PANEL_MARGIN));

    // Draw all dashboard panels.
    draw_panel(windows->system_stats, "SYSTEM STATISTICS");
    draw_panel(windows->tlb_stats, "TLB STATISTICS");
    draw_panel(windows->memory_map, "PHYSICAL MEMORY MAP");
    draw_panel(windows->last_translation, "LAST TRANSLATION");
    draw_panel(windows->event_log, "EVENT LOG");
    draw_panel(windows->commands, "CONTROLS");

    draw_system_statistics(windows->system_stats, physical_memory);
    draw_tlb_statistics(windows->tlb_stats, tlb);
    draw_memory_map(windows->memory_map, physical_memory);
    draw_last_translation(windows->last_translation, NULL);
    draw_event_log(windows->event_log, event_log);
    draw_controls(windows->commands);

    // Schedule all windows for screen update.
    wnoutrefresh(stdscr);
    wnoutrefresh(windows->system_stats);
    wnoutrefresh(windows->tlb_stats);
    wnoutrefresh(windows->memory_map);
    wnoutrefresh(windows->last_translation);
    wnoutrefresh(windows->event_log);
    wnoutrefresh(windows->commands);

    // Update the physical terminal screen.
    doupdate();
}


// ************* DASHBOARD RUN **************

void dashboard_run(MMU* mmu, PhysicalMemory* physical_memory, TLB* tlb)
{
    if (mmu == NULL || physical_memory == NULL || tlb == NULL)
    {
        return;
    }

    if (!mmu_is_initialized(mmu) || !tlb_is_initialized(tlb))
    {
        return;
    }

    // Initialize the event log
    EventLog event_log = {0};

    if (!event_log_init(&event_log))
    {
        return;
    }

    // Initialize ncurses
    if (initscr() == NULL)
    {
        return;
    }

    // Configure terminal input
    cbreak();
    noecho();
    keypad(stdscr, TRUE);

    // Initialize dashboard windows
    DashboardWindows windows = {0};
    if (!create_dashboard_windows(&windows))
    {
        endwin();
        printf("Terminal is too small to display the dashboard.\n");
        return;
    }

    // Draw the dashboard layout
    draw_dashboard_layout(&windows, physical_memory, tlb, &event_log);

    // Wait for user input
    getch();

    // Release dashboard windows
    destroy_dashboard_windows(&windows);

    // Restore terminal settings
    endwin();
}