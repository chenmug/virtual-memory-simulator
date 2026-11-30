#ifndef DASHBOARD_PANELS_H
#define DASHBOARD_PANELS_H

#include "core/mmu.h"
#include "core/physical_memory.h"
#include "core/tlb.h"
#include "ui/event_log.h"
#include <ncurses.h>


/**
 * @brief Draws the physical memory statistics panel.
 *
 * Displays the physical memory configuration and current usage, including the total memory size, frame size, total number 
 * of frames, allocated frames, free frames, and memory utilization.
 *
 * @param window Pointer to the ncurses window representing the panel.
 * @param physical_memory Pointer to the PhysicalMemory instance.
 *
 * @note The function only reads physical memory statistics.
 */
void draw_system_statistics(WINDOW* window, PhysicalMemory* physical_memory);


/**
 * @brief Draws the Translation Lookaside Buffer (TLB) statistics panel.
 *
 * Displays the TLB capacity, number of hits and misses, total lookups, and the current hit rate.
 *
 * @param window Pointer to the ncurses window representing the panel.
 * @param tlb Pointer to the TLB instance.
 *
 * @note The function only reads TLB statistics.
 */
void draw_tlb_statistics(WINDOW* window, TLB* tlb);


/**
 * @brief Draws a visual representation of the physical memory frames.
 *
 * Displays the allocation state of each physical memory frame, distinguishing between allocated and free frames.
 *
 * @param window Pointer to the ncurses window representing the panel.
 * @param physical_memory Pointer to the PhysicalMemory instance.
 *
 * @note The function only reads the physical memory allocation state.
 */
void draw_memory_map(WINDOW* window, PhysicalMemory* physical_memory);


/**
 * @brief Draws information about the most recent MMU translation.
 *
 * Displays the virtual address, physical address, address decomposition, physical frame number, TLB lookup result, 
 * and translation status.
 *
 * @param window Pointer to the ncurses window representing the panel.
 * @param result Pointer to the result of the most recent MMU translation.
 *
 * @note The result may be NULL if no translation has been performed yet.
 */
void draw_last_translation(WINDOW* window, const MMUTranslationResult* result);


/**
 * @brief Draws the simulator event log.
 *
 * Displays recent simulator events, such as virtual address translations,
 * TLB hits, TLB misses, and memory mapping operations, in chronological order.
 *
 * @param window Pointer to the ncurses window representing the panel.
 * @param log Pointer to the event log containing the recorded simulator events.
 *
 * @note The function only displays events previously recorded by the UI.
 *       Events are displayed from oldest to newest. If either argument is NULL, the function returns without drawing.
 */
void draw_event_log(WINDOW* window, const EventLog* log);


/**
 * @brief Draws the available keyboard controls in the dashboard.
 *
 * Displays the keyboard shortcuts that allow the user to interact with the simulator, including translating virtual addresses,
 * viewing memory information, displaying translation details, and exiting the application.
 *
 * @param window Pointer to the ncurses window representing the controls panel.
 *
 * @note This function only displays the available keyboard shortcuts. Keyboard input handling is implemented separately.
 */
void draw_controls(WINDOW* window);

#endif /* DASHBOARD_PANELS_H */