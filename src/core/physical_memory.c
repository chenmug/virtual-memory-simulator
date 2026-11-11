#include "core/physical_memory.h"
#include <stdlib.h>  // For calloc, free


// ************ PHYSICAL MEMORY INIT ************

bool physical_memory_init(PhysicalMemory* pm)
{
    if (pm == NULL)
    {
        return false;
    }

    pm->memory = NULL;
    pm->frame_bitmap = NULL;
    
    pm->memory = calloc(PHYSICAL_MEMORY_SIZE, sizeof(uint8_t));
    if (pm->memory == NULL)
    {
        return false;
    }

    pm->frame_bitmap = calloc(FRAME_COUNT, sizeof(bool));
    if (pm->frame_bitmap == NULL)
    {
        free(pm->memory);
        pm->memory = NULL;

        return false;
    }

    return true;
}


// ********** PHYSICAL MEMORY DESTROY ************

void physical_memory_destroy(PhysicalMemory* pm)
{
    if (pm == NULL)
    {
        return;
    }

    free(pm->memory);
    pm->memory = NULL;

    free(pm->frame_bitmap);
    pm->frame_bitmap = NULL;
}


// ******* PHYSICAL MEMORY ALLOCATE FRAME *******

bool physical_memory_allocate_frame(PhysicalMemory* pm, uint32_t* frame_index)
{
    if (pm == NULL || pm->memory == NULL || pm->frame_bitmap == NULL || frame_index == NULL) // The arguments are invalid
    {
        return false;
    }

    for (uint32_t i = 0; i < FRAME_COUNT; ++i)
    {
        if (!pm->frame_bitmap[i])
        {
            pm->frame_bitmap[i] = true;
            *frame_index = i;

            return true;
        }
    }
    
    return false;
}


// ********* PHYSICAL MEMORY FREE FRAME *********

bool physical_memory_free_frame(PhysicalMemory* pm, uint32_t frame_index)
{
    if (pm == NULL || pm->memory == NULL || pm->frame_bitmap == NULL) // The arguments are invalid
    {
        return false;
    }

    if (frame_index >= FRAME_COUNT) // The frame index is out of range
    {
        return false;
    }

    if (!pm->frame_bitmap[frame_index]) // The frame index already free
    {
        return false;
    }
    
    pm->frame_bitmap[frame_index] = false;

    return true;
}


// *********** PHYSICAL MEMORY GET PTR ***********

uint8_t* physical_memory_get_ptr(PhysicalMemory* pm, uint32_t frame_index, uint32_t offset)
{
    if (pm == NULL || pm->memory == NULL || pm->frame_bitmap == NULL) // The arguments are invalid
    {
        return NULL;
    }

    if (frame_index >= FRAME_COUNT) // The frame index is out of range
    {
        return NULL;
    }

    if (offset >= FRAME_SIZE) // The offset is outside the frame
    {
        return NULL;
    }

    if (!pm->frame_bitmap[frame_index]) // The frame is not allocated
    {
        return NULL;
    }

    uint32_t physical_address = frame_index * FRAME_SIZE + offset;

    return &(pm->memory[physical_address]);
}