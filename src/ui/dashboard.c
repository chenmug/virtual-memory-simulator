#include "ui/dashboard.h"
#include "ui/dashboard_components.h"
#include "ui/dashboard_panels.h"
#include "ui/mapping_selector.h"
#include "ui/event_log.h"
#include "ui/translation_view.h"
#include "core/page_table_entry.h"
#include "core/physical_memory.h"
#include "core/page_table_manager.h"
#include "core/tlb.h"

#include <stddef.h>
#include <string.h>
#include <ncurses.h>
#include <stdlib.h>
#include <stdio.h>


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

static void draw_dashboard_layout(DashboardWindows* windows, PhysicalMemory* physical_memory, TLB* tlb, const EventLog* event_log, const MMUTranslationResult* last_translation)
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
    draw_last_translation(windows->last_translation, last_translation);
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


// ******* SHOW MANUAL ADDRESS POPUP ********

static bool show_manual_address_popup(WINDOW* popup, uint32_t* virtual_address, const char* title)
{
    char input[9] = {0};

    werase(popup);
    box(popup, 0, 0);

    mvwprintw(popup, 1, 20, " %s ", title);
    mvwhline(popup, 2, 1, ACS_HLINE, getmaxx(popup) - 2);
    mvwprintw(popup, 4, 3, "Enter Virtual Address (Hex):");
    mvwprintw(popup, 5, 3, "0x");
    mvwprintw(popup, 8, 3, "[ENTER] Confirm");

    wrefresh(popup);

    echo();
    wmove(popup, 5, 5);

    int input_status = wgetnstr(popup, input, 8);

    noecho();

    if (input_status == ERR || input[0] == '\0')
    {
        return false;
    }

    char* end_pointer;
    unsigned long value = strtoul(input, &end_pointer, 16);

    if (*end_pointer != '\0' || value > UINT32_MAX)
    {
        return false;
    }

    *virtual_address = (uint32_t)value;

    return true;
}


// ********* SHOW PAGE OFFSET POPUP *********

static bool show_page_offset_popup(WINDOW* popup, uint32_t page_base_address, uint32_t* virtual_address)
{
    if (popup == NULL || virtual_address == NULL)
    {
        return false;
    }

    char input[4] = {0};

    werase(popup);
    box(popup, 0, 0);

    mvwprintw(popup, 1, 15, " SELECT PAGE OFFSET ");
    mvwhline(popup, 2, 1, ACS_HLINE, getmaxx(popup) - 2);

    mvwprintw(popup, 4, 3, "Selected Page: 0x%08X", (unsigned int)page_base_address);
    mvwprintw(popup, 6, 3, "Enter Offset (Hex, 000-FFF):");
    mvwprintw(popup, 7, 3, "0x");
    mvwprintw(popup, 10, 3, "[ENTER] Confirm");

    wrefresh(popup);

    echo();
    wmove(popup, 7, 5);

    int input_status = wgetnstr(popup, input, 3);

    noecho();

    if (input_status == ERR || input[0] == '\0')
    {
        return false;
    }

    char* end_pointer;
    unsigned long offset = strtoul(input, &end_pointer, 16);

    if (*end_pointer != '\0' || offset > BIT_MASK(PAGE_OFFSET_BITS))
    {
        return false;
    }

    *virtual_address = page_base_address | (uint32_t)offset;

    return true;
}


// ***** SHOW PAGE PERMISSIONS POPUP ******

static bool show_page_permissions_popup(WINDOW* popup, uint32_t* flags)
{
    if (popup == NULL || flags == NULL)
    {
        return false;
    }

    keypad(popup, TRUE);

    bool read_enabled = false;
    bool write_enabled = false;
    bool execute_enabled = false;
    bool confirmed = false;
    bool running = true;

    while (running)
    {
        werase(popup);
        box(popup, 0, 0);

        mvwprintw(popup, 1, 12, " SELECT PAGE PERMISSIONS ");
        mvwhline(popup, 2, 1, ACS_HLINE, getmaxx(popup) - 2);

        mvwprintw(popup, 4, 3, "[1] READ    : %s", read_enabled ? "ON" : "OFF");
        mvwprintw(popup, 6, 3, "[2] WRITE   : %s", write_enabled ? "ON" : "OFF");
        mvwprintw(popup, 8, 3, "[3] EXECUTE : %s", execute_enabled ? "ON" : "OFF");

        mvwprintw(popup, 11, 3, "[ENTER] Confirm");
        mvwprintw(popup, 11, 25, "[Q] Cancel");

        wrefresh(popup);

        int key = wgetch(popup);
        switch (key)
        {
            case '1':
                read_enabled = !read_enabled;
                break;

            case '2':
                write_enabled = !write_enabled;
                break;

            case '3':
                execute_enabled = !execute_enabled;
                break;

            case '\n':
            case KEY_ENTER:
                if (read_enabled || write_enabled || execute_enabled)
                {
                    *flags = PTE_PRESENT;

                    if (read_enabled)
                    {
                        *flags |= PTE_READ;
                    }

                    if (write_enabled)
                    {
                        *flags |= PTE_WRITE;
                    }

                    if (execute_enabled)
                    {
                        *flags |= PTE_EXECUTE;
                    }

                    confirmed = true;
                    running = false;
                }
                break;

            case 'q':
            case 'Q':
                running = false;
                break;

            default:
                break;
        }
    }

    return confirmed;
}


// ******** SHOW ACCESS TYPE POPUP ********

static bool show_access_type_popup(WINDOW* popup, MemoryAccessType* access_type)
{
    if (popup == NULL || access_type == NULL)
    {
        return false;
    }

    werase(popup);
    box(popup, 0, 0);

    mvwprintw(popup, 1, 18, " SELECT ACCESS TYPE ");
    mvwhline(popup, 2, 1, ACS_HLINE, getmaxx(popup) - 2);

    mvwprintw(popup, 4, 3, "[1] READ");
    mvwprintw(popup, 6, 3, "[2] WRITE");
    mvwprintw(popup, 8, 3, "[3] EXECUTE");
    mvwprintw(popup, 11, 3, "[Q] Cancel");

    wrefresh(popup);

    int key = wgetch(popup);
    switch (key)
    {
        case '1':
            *access_type = MEMORY_ACCESS_READ;
            return true;

        case '2':
            *access_type = MEMORY_ACCESS_WRITE;
            return true;

        case '3':
            *access_type = MEMORY_ACCESS_EXECUTE;
            return true;

        default:
            return false;
    }
}


// ******** TRANSLATION INPUT POPUP *********

static bool show_translation_popup(MMU* mmu, uint32_t* virtual_address, MemoryAccessType* access_type)
{
    if (mmu == NULL || mmu->page_table_manager == NULL || virtual_address == NULL || access_type == NULL)
    {
        return false;
    }

    const int popup_height = 14;
    const int popup_width = 60;

    int start_y = (LINES - popup_height) / 2;
    int start_x = (COLS - popup_width) / 2;

    WINDOW* popup = newwin(popup_height, popup_width, start_y, start_x);

    if (popup == NULL)
    {
        return false;
    }

    keypad(popup, TRUE);
    box(popup, 0, 0);

    mvwprintw(popup, 1, 15, " VIRTUAL ADDRESS TRANSLATION ");
    mvwhline(popup, 2, 1, ACS_HLINE, popup_width - 2);

    mvwprintw(popup, 4, 3, "Select how to provide a virtual address:");
    mvwprintw(popup, 6, 3, "[1] Select a mapped page (page-aligned address)");
    mvwprintw(popup, 8, 3, "[2] Enter a virtual address manually");
    mvwprintw(popup, 11, 3, "[Q] Cancel");

    wrefresh(popup);

    int key = wgetch(popup);
    bool selected = false;

    switch (key)
    {
        case '1':
        {
            uint32_t page_base_address;

            werase(popup);
            box(popup, 0, 0);

            if (show_mapping_selector(popup, mmu->page_table_manager, &page_base_address, "Select a virtual page to translate:"))
            {
                selected = show_page_offset_popup(popup, page_base_address, virtual_address);
            }

            break;
        }

        case '2':
        {
            selected = show_manual_address_popup(popup, virtual_address, "TRANSLATE ADDRESS");
            break;
        }

        case 'q':
        case 'Q':
            break;

        default:
            break;
    }

    // Ask the user to select the type of memory access
    if (selected)
    {
        selected = show_access_type_popup(popup, access_type);
    }

    delwin(popup);
    touchwin(stdscr);
    refresh();

    return selected;
}


// ************ SHOW MAP POPUP ************

static bool show_map_popup(uint32_t* virtual_address, uint32_t* flags)
{
    if (virtual_address == NULL || flags == NULL)
    {
        return false;
    }

    const int popup_height = 14;
    const int popup_width = 60;

    int start_y = (LINES - popup_height) / 2;
    int start_x = (COLS - popup_width) / 2;

    WINDOW* popup = newwin(popup_height, popup_width, start_y, start_x);

    if (popup == NULL)
    {
        return false;
    }

    keypad(popup, TRUE);

    bool selected = show_manual_address_popup(popup,virtual_address,"MAP VIRTUAL PAGE");
    if (selected)
    {
        selected = show_page_permissions_popup(popup, flags);
    }

    delwin(popup);
    touchwin(stdscr);
    refresh();

    return selected;
}


// ************ SHOW UNMAP POPUP ************

static bool show_unmap_popup(MMU* mmu, uint32_t* virtual_address)
{
    if (mmu == NULL || mmu->page_table_manager == NULL || virtual_address == NULL)
    {
        return false;
    }

    const int popup_height = 14;
    const int popup_width = 60;

    int start_y = (LINES - popup_height) / 2;
    int start_x = (COLS - popup_width) / 2;

    WINDOW* popup = newwin(popup_height, popup_width, start_y, start_x);

    if (popup == NULL)
    {
        return false;
    }

    box(popup, 0, 0);
    mvwprintw(popup, 0, 20, " UNMAP PAGE ");

    bool selected = show_mapping_selector(popup, mmu->page_table_manager, virtual_address, "Select a virtual page to unmap:");

    delwin(popup);
    touchwin(stdscr);
    refresh();

    return selected;
}


// ************* DASHBOARD RUN **************

void dashboard_run(MMU* mmu, PhysicalMemory* physical_memory, TLB* tlb, PageFaultHandler* page_fault_handler)
{
    if (mmu == NULL || physical_memory == NULL || tlb == NULL || page_fault_handler == NULL)
    {
        return;
    }

    if (!mmu_is_initialized(mmu) || !tlb_is_initialized(tlb) || !page_fault_handler_is_initialized(page_fault_handler))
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

    MMUTranslationResult last_translation = {0};
    bool has_translation = false;
    bool running = true;
    char message[128];

    // Main dashboard event loop
    while (running)
    {
        if (has_translation)
        {
            draw_dashboard_layout(&windows, physical_memory, tlb, &event_log, &last_translation);
        }
        else
        {
            draw_dashboard_layout(&windows, physical_memory, tlb, &event_log, NULL);
        }

        int key = getch(); // Wait for user input

        switch (key)
        {
            case 'a':
            case 'A':
            {
                uint32_t virtual_address;
                uint32_t flags;

                if (show_map_popup(&virtual_address, &flags))
                {
                    if (mmu_map_page(mmu, virtual_address, flags))
                    {
                        snprintf(message, sizeof(message), "Mapped VA 0x%08X", virtual_address);
                        event_log_add(&event_log, EVENT_PAGE_MAPPED, message);
                    }
                    else
                    {
                        snprintf(message, sizeof(message), "Failed to map VA 0x%08X", virtual_address);
                        event_log_add(&event_log, EVENT_PAGE_MAP_FAILED, message);
                    }
                }

                break;
            }

            case 'u':
            case 'U':
            {
                uint32_t virtual_address;

                if (show_unmap_popup(mmu, &virtual_address))
                {
                    if (mmu_unmap_page(mmu, virtual_address))
                    {
                        snprintf(message, sizeof(message), "Unmapped VA 0x%08X", virtual_address);
                        event_log_add(&event_log, EVENT_PAGE_UNMAPPED, message);
                    }
                    else
                    {
                        snprintf(message, sizeof(message), "Failed to unmap VA 0x%08X", virtual_address);
                        event_log_add(&event_log, EVENT_PAGE_UNMAP_FAILED, message);
                    }
                }

                break;
            }
            
            case 't':
            case 'T':
            {
                uint32_t virtual_address;
                MemoryAccessType access_type;

                if (show_translation_popup(mmu, &virtual_address, &access_type))
                {
                    if (mmu_translate_info(mmu, virtual_address, access_type, &last_translation))
                    {
                        has_translation = true;

                        // Handle page faults
                        if (last_translation.status == MMU_TRANSLATION_PAGE_FAULT)
                        {
                            MMUTranslationResult fault = last_translation;
                            snprintf(message, sizeof(message), "Page Fault detected at VA 0x%08X", virtual_address);
                            event_log_add(&event_log, EVENT_PAGE_FAULT_DETECTED, message);

                            PageFaultHandlerStatus handler_status = page_fault_handler_handle(page_fault_handler, &fault);

                            if (handler_status == PAGE_FAULT_HANDLER_RESOLVED)
                            {
                                snprintf(message, sizeof(message), "Page Fault resolved at VA 0x%08X", virtual_address);
                                event_log_add(&event_log, EVENT_PAGE_FAULT_RESOLVED, message);

                                // Retry the original translation.
                                if (!mmu_translate_info(mmu, virtual_address, access_type, &last_translation))
                                {
                                    has_translation = false;

                                    snprintf(message, sizeof(message), "Failed to retry translation for VA 0x%08X", virtual_address);
                                    event_log_add(&event_log, EVENT_TRANSLATION_FAILED, message);
                                    break;
                                }
                            }
                            else
                            {
                                last_translation = fault;

                                snprintf(message, sizeof(message), "Page Fault handling failed for VA 0x%08X", virtual_address);
                                event_log_add(&event_log, EVENT_PAGE_FAULT_HANDLING_FAILED, message);
                            }
                        }

                        // Log the final translation result
                        switch (last_translation.status)
                        {
                            case MMU_TRANSLATION_SUCCESS:
                            {
                                snprintf(message, sizeof(message), "Successfully translated VA 0x%08X", virtual_address);
                                event_log_add(&event_log, EVENT_TRANSLATION_SUCCESS, message);
                                break;
                            }

                            case MMU_TRANSLATION_PAGE_FAULT:
                            {
                                // The fault could not be resolved
                                break;
                            }

                            case MMU_TRANSLATION_PROTECTION_VIOLATION:
                            {
                                snprintf(message, sizeof(message), "Protection Violation at VA 0x%08X", virtual_address);
                                event_log_add(&event_log, EVENT_TRANSLATION_FAILED, message);
                                break;
                            }
                        }

                        // Log TLB statistics only after successful translation
                        if (last_translation.status == MMU_TRANSLATION_SUCCESS)
                        {
                            if (last_translation.tlb_hit)
                            {
                                snprintf(message, sizeof(message), "TLB Hit VA 0x%08X", virtual_address);
                                event_log_add(&event_log, EVENT_TLB_HIT, message);
                            }
                            else
                            {
                                snprintf(message, sizeof(message), "TLB Miss VA 0x%08X", virtual_address);
                                event_log_add(&event_log, EVENT_TLB_MISS, message);
                            }
                        }
                    }
                    else
                    {
                        has_translation = false;

                        snprintf(message, sizeof(message), "Failed to process VA 0x%08X", virtual_address);
                        event_log_add(&event_log, EVENT_TRANSLATION_FAILED, message);
                    }
                }

                break;
            }

            case 'v':
            case 'V':
            {
                if (has_translation)
                {
                    translation_view_show(&last_translation);
                }
                else
                {
                    translation_view_show(NULL);
                }

                break;
            }
            
            case 'q':
            case 'Q':
                running = false;
                break;

            default:
                break;
        }
    }

    // Release dashboard windows
    destroy_dashboard_windows(&windows);
    endwin(); // Restore terminal settings
}