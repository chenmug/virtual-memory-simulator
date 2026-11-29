#ifndef PHYSICAL_MEMORY_H
#define PHYSICAL_MEMORY_H

/**
 * @brief Defines the physical memory manager interface.
 *
 * This module simulates physical memory and manages the allocation and deallocation of physical 
 * memory frames.
 */

#include <stdint.h>   // For uint8_t, uint32_t
#include <stdbool.h>  // For bool

// ************** MACROS **************

#define PHYSICAL_MEMORY_SIZE (1024u * 1024u)             // The total size of simulated physical memory in bytes (1MB)
#define FRAME_SIZE 4096u                                 // Size of a physical memory frame in bytes (4KB).
#define FRAME_COUNT (PHYSICAL_MEMORY_SIZE / FRAME_SIZE)  // Total number of physical frames.


/**
 * @brief Represents the simulated physical memory.
 *
 * Contains the physical memory byte array and a bitmap that tracks the allocation
 * status of each physical frame. Each bitmap entry represents one frame:
 * true means allocated, false means free.
 */
typedef struct
{
    uint8_t* memory;     // Pointer to the byte array representing physical memory.
    bool* frame_bitmap;  // Boolean array indicating whether each frame is allocated.

} PhysicalMemory;


/**
 * @brief Represents physical memory allocation statistics.
 */
typedef struct
{
    uint32_t allocated_frames;  // Number of currently allocated frames.
    uint32_t free_frames;       // Number of currently available frames.

} PhysicalMemoryStats;


/**
 * @brief Initializes the physical memory manager.
 *        Allocates the physical memory byte array and the frame bitmap.
 *
 * @param pm Pointer to the PhysicalMemory structure to initialize.
 *
 * @return true if initialization succeeds, false otherwise.
 *         If initialization fails, all resources allocated during the initialization 
 *         attempt must be released.
 */
bool physical_memory_init(PhysicalMemory* pm);


/**
 * @brief Releases all resources owned by the physical memory manager.
 *        Frees the physical memory byte array and the frame bitmap.
 *
 * @param pm Pointer to the PhysicalMemory structure to destroy.
 */
void physical_memory_destroy(PhysicalMemory* pm);


/**
 * @brief Allocates the first available physical memory frame.
 *        Searches the frame bitmap for a free frame, marks it as allocated,
 *        and returns its index through the frame_index parameter.
 *
 * @param pm Pointer to the PhysicalMemory structure.
 * @param frame_index Output parameter receiving the allocated frame index.
 *
 * @return true if a frame was successfully allocated,
 *         false if no free frame is available or the arguments are invalid.
 */
bool physical_memory_allocate_frame(PhysicalMemory* pm, uint32_t* frame_index);


/**
 * @brief Releases an allocated physical memory frame.
 *        Marks the specified frame as free in the frame bitmap.
 *
 * @param pm Pointer to the PhysicalMemory structure.
 * @param frame_index Index of the frame to release.
 *
 * @return true if the frame was successfully released,
 *         false if the arguments are invalid, the frame index is out of range,
 *         or the frame is already free.
 */
bool physical_memory_free_frame(PhysicalMemory* pm, uint32_t frame_index);


/**
 * @brief Returns a pointer to a specific byte within an allocated frame.
 *        Calculates the physical address using the frame index and offset,
 *        then returns a pointer to the corresponding byte in simulated memory.
 *
 * @param pm Pointer to the PhysicalMemory structure.
 * @param frame_index Index of the physical frame.
 * @param offset Byte offset within the frame.
 *
 * @return Pointer to the requested byte, or NULL if:
 *         - The arguments are invalid.
 *         - The frame index is out of range.
 *         - The offset is outside the frame.
 *         - The frame is not allocated.
 */
uint8_t* physical_memory_get_ptr(PhysicalMemory* pm, uint32_t frame_index, uint32_t offset);


/**
 * @brief Retrieves the current physical memory allocation statistics.
 *
 * Iterates through the frame bitmap and counts the number of allocated and free physical memory frames.
 *
 * The retrieved statistics include:
 * - The total number of allocated frames.
 * - The total number of free frames.
 *
 * @param pm Pointer to the initialized PhysicalMemory structure.
 * @param stats Output pointer to a PhysicalMemoryStats structure that receives the allocation statistics.
 *
 * @return true if the statistics are retrieved successfully, false if:
 *         - Any input pointer is NULL.
 *         - The physical memory manager is not initialized.
 */
bool physical_memory_get_stats(const PhysicalMemory* pm, PhysicalMemoryStats* stats);


/**
 * @brief Checks whether a specific physical memory frame is allocated.
 *
 * Reads the allocation status of the specified frame from the frame bitmap without modifying the physical memory state.
 *
 * The allocation status is returned through the is_allocated output parameter:
 * - true means the frame is currently allocated.
 * - false means the frame is currently free.
 *
 * @param pm Pointer to the initialized PhysicalMemory structure.
 * @param frame_index Index of the physical frame to check.
 * @param is_allocated Output pointer receiving the frame allocation status.
 *
 * @return true if the frame allocation status is retrieved successfully, false if:
 *         - Any input pointer is NULL.
 *         - The physical memory manager is not initialized.
 *         - The frame index is out of range.
 */
bool physical_memory_is_frame_allocated(const PhysicalMemory* pm, uint32_t frame_index, bool* is_allocated);

#endif /* PHYSICAL_MEMORY_H */