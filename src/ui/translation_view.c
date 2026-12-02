#include <ncurses.h>
#include <string.h>

#include "ui/translation_view.h"


// ************** DRAW PANEL **************

static void draw_panel(WINDOW* window, int y, int x, int height, int width, const char* title)
{
    if (window == NULL || title == NULL)
    {
        return;
    }

    int bottom = y + height - 1;
    int right = x + width - 1;

    // Horizontal borders
    mvwhline(window, y, x + 1, ACS_HLINE, width - 2);
    mvwhline(window, bottom, x + 1, ACS_HLINE, width - 2);

    // Vertical borders
    mvwvline(window, y + 1, x, ACS_VLINE, height - 2);
    mvwvline(window, y + 1, right, ACS_VLINE, height - 2);

    // Corners
    mvwaddch(window, y, x, ACS_ULCORNER);
    mvwaddch(window, y, right, ACS_URCORNER);
    mvwaddch(window, bottom, x, ACS_LLCORNER);
    mvwaddch(window, bottom, right, ACS_LRCORNER);

    // Panel title
    wattron(window, A_BOLD);
    mvwprintw(window, y, x + 3, " %s ", title);
    wattroff(window, A_BOLD);
}


// ****** DRAW ADDRESS DECOMPOSITION ******

static void draw_address_decomposition(WINDOW* window, const MMUTranslationResult* result)
{
    draw_panel(window, 5, 2, 7, 116, "VIRTUAL ADDRESS DECOMPOSITION");

    mvwprintw(window, 7, 8, "DIRECTORY INDEX");
    mvwprintw(window, 7, 45, "TABLE INDEX");
    mvwprintw(window, 7, 83, "PAGE OFFSET");

    mvwprintw(window, 9, 15, "[ %u ]", (unsigned int)result->address_parts.page_directory_index);
    mvwprintw(window, 9, 52, "[ %u ]", (unsigned int)result->address_parts.page_table_index);
    mvwprintw(window, 9, 90, "[ 0x%03X ]", (unsigned int)result->address_parts.page_offset);
}


// ************ DRAW TLB LOOKUP ***********

static void draw_tlb_lookup(WINDOW* window, const MMUTranslationResult* result)
{
    draw_panel(window, 12, 2, 5, 116, "STEP 1: TLB LOOKUP");

    uint32_t virtual_page_number = result->virtual_address >> PAGE_OFFSET_BITS;
    mvwprintw(window, 14, 6, "VPN: %u", (unsigned int)virtual_page_number);

    if (result->tlb_hit)
    {
        wattron(window, A_BOLD);
        mvwprintw(window, 14, 42, "TLB STATUS: [ HIT ]");
        wattroff(window, A_BOLD);

        mvwprintw(window, 14, 82, "Physical Frame Number: %u", (unsigned int)result->physical_frame_number);
    }
    else
    {
        wattron(window, A_BOLD);
        mvwprintw(window, 14, 42, "TLB STATUS: [ MISS ]");
        wattroff(window, A_BOLD);
    }
}


// ********* DRAW PAGE TABLE WALK *********

static void draw_page_table_walk(WINDOW* window, const MMUTranslationResult* result)
{
    draw_panel(window, 17, 2, 5, 116, "STEP 2: PAGE TABLE WALK");

    if (!result->page_table_walk)
    {
        mvwprintw(window, 19, 6, "SKIPPED - Translation found in TLB.");
        return;
    }

    mvwprintw(window, 19, 6, "Page Directory Index: %u", (unsigned int)result->address_parts.page_directory_index);
    mvwprintw(window, 19, 42, "Page Table Index: %u", (unsigned int)result->address_parts.page_table_index);

    if (result->status != MMU_TRANSLATION_PAGE_FAULT)
    {
        mvwprintw(window, 19, 82, "Translation found - PFN: %u", (unsigned int)result->physical_frame_number);
    }
    else
    {
        mvwprintw(window, 19, 82, "Translation failed");
    }
}


// ***** DRAW MEMORY PROTECTION CHECK *****

static void draw_memory_protection_check(WINDOW* window, const MMUTranslationResult* result)
{
    draw_panel(window, 22, 2, 8, 116, "STEP 3: MEMORY PROTECTION CHECK");

    // Requested access
    mvwprintw(window, 24, 6, "Requested Access:");

    switch (result->access_type)
    {
        case MEMORY_ACCESS_READ:
            mvwprintw(window, 24, 25, "READ");
            break;

        case MEMORY_ACCESS_WRITE:
            mvwprintw(window, 24, 25, "WRITE");
            break;

        case MEMORY_ACCESS_EXECUTE:
            mvwprintw(window, 24, 25, "EXECUTE");
            break;
    }

    // Page fault - permissions cannot be checked
    if (result->status == MMU_TRANSLATION_PAGE_FAULT)
    {
        mvwprintw(window, 26, 6, "Permission Check: NOT PERFORMED - Page not present.");
        return;
    }

    // Page permissions
    mvwprintw(window, 26, 6, "Page Permissions:");

    mvwprintw(window, 26, 30, "READ: %s", (result->flags & PTE_READ) ? "YES" : "NO");
    mvwprintw(window, 26, 55, "WRITE: %s", (result->flags & PTE_WRITE) ? "YES" : "NO");
    mvwprintw(window, 26, 82, "EXECUTE: %s", (result->flags & PTE_EXECUTE) ? "YES" : "NO");

    // Access result
    wattron(window, A_BOLD);

    if (result->status == MMU_TRANSLATION_SUCCESS)
    {
        mvwprintw(window, 28, 6, "ACCESS RESULT: ALLOWED");
    }
    else
    {
        mvwprintw(window, 28, 6, "ACCESS RESULT: DENIED - PROTECTION VIOLATION");
    }

    wattroff(window, A_BOLD);
}


// ********* DRAW PHYSICAL ADDRESS ********

static void draw_physical_address(WINDOW* window, const MMUTranslationResult* result)
{
    draw_panel(window, 30, 2, 5, 116, "STEP 4: PHYSICAL ADDRESS CALCULATION");

    if (!result->success)
    {
        mvwprintw(window, 31, 6, "Not calculated - Translation failed.");

        return;
    }

    mvwprintw(window, 32, 6, "Physical Frame: %u", (unsigned int)result->physical_frame_number);
    mvwprintw(window, 32, 42, "Page Offset: 0x%03X", (unsigned int)result->address_parts.page_offset);
    mvwprintw(window, 32, 78, "Physical Address: 0x%08X", (unsigned int)result->physical_address);
}


// ******** DRAW TRANSLATION RESULT *******

static void draw_translation_result(WINDOW* window, const MMUTranslationResult* result)
{
    draw_panel(window, 35, 2, 4, 116, "TRANSLATION RESULT");

    wattron(window, A_BOLD);

    if (result->success)
    {
        mvwprintw(window, 37, 6,"SUCCESS");
        mvwprintw(window, 37, 55, "VA: 0x%08X", (unsigned int)result->virtual_address);
        mvwprintw(window, 37, 88, "PA: 0x%08X", (unsigned int)result->physical_address);
    }
    else
    {
        mvwprintw(window, 37, 6, "FAILURE - Virtual address translation failed.");
    }

    wattroff(window, A_BOLD);
}


// ********* DRAW TRANSLATION VIEW ********

static void draw_translation_view(WINDOW* window, const MMUTranslationResult* result)
{
    werase(window);
    box(window, 0, 0);

    const char* title = " MMU TRANSLATION TRACE ";

    int title_x = (getmaxx(window) - (int)strlen(title)) / 2;

    wattron(window, A_BOLD);
    mvwprintw(window, 1, title_x, "%s", title);
    wattroff(window, A_BOLD);

    if (result == NULL)
    {
        const char* message = "No translation available. Translate a mapped address first.";

        int message_x = (getmaxx(window) - (int)strlen(message)) / 2;

        wattron(window, A_BOLD);
        mvwprintw(window, getmaxy(window) / 2, message_x, "%s", message);
        wattroff(window, A_BOLD);

        mvwprintw(window, getmaxy(window) - 2, 2, "Q: Close");

        wrefresh(window);
        return;
    }

    mvwprintw(window, 3, 3, "VIRTUAL ADDRESS: 0x%08X", (unsigned int)result->virtual_address);

    draw_address_decomposition(window, result);
    draw_tlb_lookup(window, result);
    draw_page_table_walk(window, result);
    draw_memory_protection_check(window, result);
    draw_physical_address(window, result);
    draw_translation_result(window, result);
    mvwprintw(window, getmaxy(window) - 2, 2, "Q: Close");

    wrefresh(window);
}


// *********** TRANSLATION VIEW ***********

void translation_view_show(const MMUTranslationResult* result)
{
    const int height = 42;
    const int width = 120;

    if (LINES < height || COLS < width)
    {
        mvwprintw(stdscr, 0, 0, "Terminal must be at least %dx%d.", width, height);
        wrefresh(stdscr);
        return;
    }

    int start_y = (LINES - height) / 2;
    int start_x = (COLS - width) / 2;

    WINDOW* window = newwin(height, width, start_y, start_x);

    if (window == NULL)
    {
        return;
    }

    keypad(window, TRUE);

    bool running = true;
    while (running)
    {
        draw_translation_view(window, result);

        int key = wgetch(window);
        switch (key)
        {
            case 'q':
            case 'Q':
                running = false;
                break;

            default:
                break;
        }
    }

    delwin(window);
}