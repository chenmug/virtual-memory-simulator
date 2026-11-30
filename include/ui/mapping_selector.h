#ifndef MAPPING_SELECTOR_H
#define MAPPING_SELECTOR_H

#include "core/page_table_manager.h"

#include <stdbool.h>
#include <ncurses.h>


// ************** MACRO **************

#define VISIBLE_MAPPINGS 7  // The number of visible mapping 


/**
 * @brief Displays a selectable list of existing virtual memory mappings.
 *
 * Allows the user to navigate through the available mappings using the arrow keys and select one using Enter.
 *
 * @param popup The ncurses window in which the mappings are displayed.
 * @param manager The page table manager providing the existing mappings.
 * @param selected_virtual_address Output parameter for the selected virtual address.
 * @param instruction The instruction text displayed above the list of mappings.
 *
 * @return true if a mapping was selected, false otherwise.
 */
bool show_mapping_selector(WINDOW* popup, const PageTableManager* manager, uint32_t* selected_virtual_address, const char* instruction);

#endif /* MAPPING_SELECTOR_H */