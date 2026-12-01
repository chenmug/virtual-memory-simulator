#include "ui/dashboard_panels.h"
#include "ui/dashboard_components.h"

#include <stdint.h>
#include <stdio.h>
#include <stddef.h>
#include <time.h>


// **************** SYSTEM STATISTICS ****************

void draw_system_statistics(WINDOW* window, PhysicalMemory* physical_memory)
{
    if (window == NULL || physical_memory == NULL)
    {
        return;
    }

    PhysicalMemoryStats stats = {0};

    if (!physical_memory_get_stats(physical_memory, &stats))
    {
        return;
    }

    int height, width;
    getmaxyx(window, height, width);

    if (height < 3 || width < 10)
    {
        return;
    }

    // Calculate physical memory utilization
    double usage_percentage = 0.0;

    if (stats.allocated_frames + stats.free_frames > 0)
    {
        usage_percentage = (double)stats.allocated_frames / (stats.allocated_frames + stats.free_frames) * 100.0;
    }

    // Draw panel border and title
    draw_panel(window, "SYSTEM STATISTICS");

    // Physical memory information
    mvwprintw(window, 2, 2, "Physical Memory : 1 MB");
    mvwprintw(window, 3, 2, "Frame Size      : 4 KB");
    mvwprintw(window, 4, 2, "Total Frames    : %u", FRAME_COUNT);

    // Frame allocation information
    mvwprintw(window, 6, 2, "Allocated Frames: %u", stats.allocated_frames);
    mvwprintw(window, 7, 2, "Free Frames     : %u", stats.free_frames);

    // Memory utilization
    mvwprintw(window, 8, 2, "Memory Usage    : %.1f%%", usage_percentage);

    // Draw memory utilization progress bar
    if (height > 10 && width > 12)
    {
        draw_progress_bar(window, 10, 2, width - 4, usage_percentage);
    }
}


// **************** TLB STATISTICS ****************

void draw_tlb_statistics(WINDOW* window, TLB* tlb)
{
    if (window == NULL || tlb == NULL)
    {
        return;
    }

    TLBStats stats = {0};

    if (!tlb_get_stats(tlb, &stats))
    {
        return;
    }

    int height, width;
    getmaxyx(window, height, width);

    if (height < 3 || width < 10)
    {
        return;
    }

    // Calculate total lookups and hit rate
    uint64_t total_lookups = stats.hits + stats.misses;

    double hit_rate = 0.0;

    if (total_lookups > 0)
    {
        hit_rate = (double)stats.hits / (double)total_lookups * 100.0;
    }

    // Draw panel border and title
    draw_panel(window, "TLB STATISTICS");

    // TLB information
    mvwprintw(window, 2, 2, "Capacity : %u entries", TLB_CAPACITY);

    // Cache statistics
    mvwprintw(window, 4, 2, "Hits     : %llu", (unsigned long long)stats.hits);
    mvwprintw(window, 5, 2, "Misses   : %llu", (unsigned long long)stats.misses);
    mvwprintw(window, 7, 2, "Total Lookups: %llu", (unsigned long long)total_lookups);

    // TLB hit rate
    mvwprintw(window, 8, 2, "Hit Rate : %.1f%%", hit_rate);

    // Draw hit rate progress bar
    if (height > 10 && width > 12)
    {
        draw_progress_bar(window, 10, 2, width - 4, hit_rate);
    }
}


// **************** PHYSICAL MEMORY MAP ****************

void draw_memory_map(WINDOW* window, PhysicalMemory* physical_memory)
{
    if (window == NULL || physical_memory == NULL)
    {
        return;
    }

    int height, width;
    getmaxyx(window, height, width);

    if (height < 8 || width < 10)
    {
        return;
    }

    // Draw panel border and title
    draw_panel(window, "PHYSICAL MEMORY MAP");

    // Calculate the maximum number of frame rows that fit in the panel
    int max_rows = (height - 4) / 2 ;

    // Calculate the number of frames displayed in each row
    int columns = (width - 4) / 4;

    // Ensure that all frames fit within the available height
    int required_rows = (FRAME_COUNT + columns - 1) / columns;

    if (required_rows > max_rows)
    {
        columns = (FRAME_COUNT + max_rows - 1) / max_rows;
    }

    // Display all physical memory frames
    for (uint32_t frame = 0; frame < FRAME_COUNT; frame++)
    {
        // Calculate the frame position
        int row = 3 + (frame / columns) * 2;
        int column = 3 + (frame % columns) * 4;

        bool is_allocated = false;

        if (!physical_memory_is_frame_allocated(physical_memory, frame, &is_allocated))
        {
            continue;
        }

        // Display frame allocation status
        if (is_allocated)
        {
            mvwprintw(window, row, column, "##");
        }
        else
        {
            mvwprintw(window, row, column, "..");
        }
    }

    // Display allocation legend
    mvwprintw(window, height - 2, 2, "## Allocated    .. Free");
}


// ********** DRAW LAST TRANSLATION ************

void draw_last_translation(WINDOW* window, const MMUTranslationResult* result)
{
    if (window == NULL)
    {
        return;
    }

    int height, width;
    getmaxyx(window, height, width);

    if (height < 4 || width < 10)
    {
        return;
    }

    // Clear previous translation data 
    for (int row = 2; row < height - 1; row++)
    {
        mvwhline(window, row, 2, ' ', width - 4);
    }

    if (result == NULL)
    {
        mvwprintw(window, 2, 2, "No translation performed yet.");
        return;
    }

    mvwhline(window, 2, 2, ' ', width - 4);

    // Display virtual address
    mvwprintw(window, 2, 2, "Virtual Address : 0x%08X", result->virtual_address);

    // Display physical address
    mvwhline(window, 3, 2, ' ', width - 4);

    if (result->success)
    {
        mvwprintw(window, 3, 2, "Physical Address: 0x%08X", result->physical_address);
    }
    else
    {
        mvwprintw(window, 3, 2, "Physical Address: N/A");
    }

    // Display virtual address components
    mvwprintw(window, 5, 2, "Page Directory Index : %u", result->address_parts.page_directory_index);
    mvwprintw(window, 6, 2, "Page Table Index     : %u", result->address_parts.page_table_index);
    mvwprintw(window, 7, 2, "Page Offset          : %u", result->address_parts.page_offset);

    // Display physical frame number
    mvwhline(window, 8, 2, ' ', width - 4);

    if (result->success)
    {
        mvwprintw(window, 8, 2, "Physical Frame Number: %u", result->physical_frame_number);
    }
    else
    {
        mvwprintw(window, 8, 2, "Physical Frame Number: N/A");
    }

    // Display TLB lookup result, page table walk status and translation status
    mvwprintw(window, 9, 2, "TLB Status            : %s", result->tlb_hit ? "HIT" : "MISS");
    mvwprintw(window, 10, 2, "Page Table Walk       : %-3s", result->page_table_walk ? "YES" : "NO");
    mvwprintw(window, 11, 2, "Translation Status    : %s", result->success ? "SUCCESS" : "FAILURE");
}


// ************** DRAW EVENT LOG ****************

void draw_event_log(WINDOW* window, const EventLog* log)
{
    if (window == NULL || log == NULL)
    {
        return;
    }

    int height;
    int width;

    getmaxyx(window, height, width);

    if (height < 4 || width < 10)
    {
        return;
    }

    size_t event_count = event_log_get_count(log);

    if (event_count == 0)
    {
        mvwprintw(window, 2, 2, "No events recorded yet.");
        return;
    }

    // Calculate the maximum number of events that fit inside the panel
    size_t max_visible_events = (size_t)(height - 3);
    size_t first_visible_event = 0;

    if (event_count > max_visible_events)
    {
        first_visible_event = event_count - max_visible_events;
    }

    // Display the most recent events in chronological order
    for (size_t i = first_visible_event; i < event_count; i++)
    {
        const SimulatorEvent* event = event_log_get(log, i);

        if (event == NULL)
        {
            continue;
        }

        struct tm* time_info = localtime(&event->timestamp);
        char timestamp[20] = {0};

        if (time_info != NULL)
        {
            strftime(timestamp, sizeof(timestamp), "%H:%M:%S", time_info);
        }

        int row = 2 + (int)(i - first_visible_event);

        mvwprintw(window, row, 2, "[%s] %s", timestamp, event->message);
    }
}


// ************** DRAW CONTROLS ****************

void draw_controls(WINDOW* window)
{
    if (window == NULL)
    {
        return;
    }

    int height, width;
    getmaxyx(window, height, width);

    if (height < 3 || width < 10)
    {
        return;
    }

    // Display available keyboard shortcuts
    mvwprintw(window, 2, 15, "[A] Add Map");
    mvwprintw(window, 2, 55, "[U] Unmap");
    mvwprintw(window, 2, 95, "[T] Translate");
    mvwprintw(window, 2, 140, "[V] View Translation");
    mvwprintw(window, 2, 185, "[Q] Quit");
}