#include "ui/mapping_selector.h"
#include "core/physical_memory.h"

#include <stdint.h>


// *********** SHOW MAPPING SELECTOR ************

bool show_mapping_selector(WINDOW* popup, const PageTableManager* manager, uint32_t* selected_virtual_address, const char* instruction)
{
    if (popup == NULL || manager == NULL || selected_virtual_address == NULL || instruction == NULL)
    {
        return false;
    }

    PageMapping mappings[FRAME_COUNT];

    uint32_t selected_index = 0;
    uint32_t first_visible_index = 0;

    bool selected = false;
    bool running = true;

    uint32_t mapping_count = page_table_manager_get_mappings(manager, mappings, FRAME_COUNT);

    keypad(popup, TRUE);

    while (running)
    {
        werase(popup);
        box(popup, 0, 0);

        if (mapping_count == 0)
        {
            mvwprintw(popup, 5, 2, "No active mappings found.");
            mvwprintw(popup, 11, 2, "[Q] Close");
        }
        else
        {
            mvwprintw(popup, 2, 2, "%s", instruction);

            for (uint32_t i = 0; i < VISIBLE_MAPPINGS && first_visible_index + i < mapping_count; ++i)
            {
                uint32_t mapping_index = first_visible_index + i;

                if (mapping_index == selected_index)
                {
                    mvwprintw(popup, 4 + (int)i, 2, "> 0x%08X  -> Frame %u", mappings[mapping_index].virtual_address, mappings[mapping_index].physical_frame_number);
                }
                else
                {
                    mvwprintw(popup, 4 + (int)i, 2, "  0x%08X  -> Frame %u", mappings[mapping_index].virtual_address, mappings[mapping_index].physical_frame_number);
                }
            }

            mvwprintw(popup, 12, 2, "[UP/DOWN] Navigate    [ENTER] Select    [Q] Cancel");
        }

        wrefresh(popup);

        int key = wgetch(popup);
        switch (key)
        {
            case KEY_UP:
            {
                if (selected_index > 0)
                {
                    selected_index--;

                    if (selected_index < first_visible_index)
                    {
                        first_visible_index--;
                    }
                }
                break;
            }

            case KEY_DOWN:
            {
                if (selected_index + 1 < mapping_count)
                {
                    selected_index++;

                    if (selected_index >= first_visible_index + VISIBLE_MAPPINGS)
                    {
                        first_visible_index++;
                    }
                }
                break;
            }

            case '\n':
            case KEY_ENTER:
            {
                if (mapping_count > 0)
                {
                    *selected_virtual_address = mappings[selected_index].virtual_address;

                    selected = true;
                    running = false;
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

    return selected;
}