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


// ********** PHYSICAL MEMORY GET STATS **********

bool physical_memory_get_stats(const PhysicalMemory* pm, PhysicalMemoryStats* stats)
{
    if (pm == NULL || pm->frame_bitmap == NULL || pm->memory == NULL || stats == NULL)
    {
        return false;
    }

    stats->allocated_frames = 0;
    stats->free_frames = 0;

    for (size_t i = 0; i < FRAME_COUNT; ++i)
    {
        if (pm->frame_bitmap[i])
        {
            stats->allocated_frames++;
        }
        else
        {
            stats->free_frames++;
        }
    }

    return true;
}


// ****** PHYSICAL MEMORY IS FRAME ALLOCATED *****

bool physical_memory_is_frame_allocated(const PhysicalMemory* pm, uint32_t frame_index, bool* is_allocated)
{
    if (pm == NULL || pm->frame_bitmap == NULL || pm->memory == NULL
        || is_allocated == NULL || frame_index >= FRAME_COUNT)
    {
        return false;
    }

    *is_allocated = pm->frame_bitmap[frame_index];

    return true;
}