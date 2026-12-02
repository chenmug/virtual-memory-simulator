#ifndef EVENT_LOG_H
#define EVENT_LOG_H

#include <stdbool.h>
#include <stddef.h>
#include <time.h>


// *************** CONFIGURATION ***************

#define EVENT_LOG_CAPACITY 32         // Maximum number of events stored in the event logs
#define EVENT_MESSAGE_MAX_LENGTH 128  // Maximum length of an event message, including the null terminator.



/**
 * @brief Defines the types of events that can occur in the simulator.
 */
typedef enum
{
    EVENT_TRANSLATION_SUCCESS,
    EVENT_TRANSLATION_FAILED,
    EVENT_TLB_HIT,
    EVENT_TLB_MISS,
    EVENT_PAGE_MAPPED,
    EVENT_PAGE_UNMAPPED,
    EVENT_PAGE_MAP_FAILED,
    EVENT_PAGE_UNMAP_FAILED,
    EVENT_PAGE_FAULT_DETECTED,
    EVENT_PAGE_FAULT_RESOLVED,
    EVENT_PAGE_FAULT_HANDLING_FAILED

} EventType;


/**
 * @brief Represents a single event recorded by the simulator UI.
 *
 * Stores the event type, its description, and the time at which the event occurred.
 */
typedef struct
{
    EventType type;                          // Type of the recorded event
    char message[EVENT_MESSAGE_MAX_LENGTH];  // Human-readable event description
    time_t timestamp;                        // Time at which the event occurred

} SimulatorEvent;


/**
 * @brief Manages a fixed-size circular buffer of simulator events.
 *
 * Stores the most recent events using a circular buffer. When the buffer becomes full, new events overwrite the oldest ones.
 */
typedef struct
{
    SimulatorEvent events[EVENT_LOG_CAPACITY];  // Array containing the stored events
    size_t start;                               // Physical index of the oldest stored event
    size_t next_index;                          // Physical index where the next event will be inserted
    size_t count;                               // Number of currently stored events

} EventLog;


/**
 * @brief Initializes an event log.
 *
 * Resets the event buffer and initializes its internal counters.
 *
 * @param log Pointer to the EventLog instance.
 *
 * @return true if initialization succeeds, false if log is NULL.
 */
bool event_log_init(EventLog* log);


/**
 * @brief Adds a new event to the event log.
 *
 * Records the event type, message, and current system timestamp.
 * If the buffer is full, the oldest event is overwritten.
 *
 * @param log Pointer to the EventLog instance.
 * @param type Type of the event being recorded.
 * @param message Description of the event.
 *
 * @return true if the event was successfully added, false otherwise.
 */
bool event_log_add(EventLog* log, EventType type, const char* message);


/**
 * @brief Retrieves an event from the event log by chronological index.
 *
 * Events are accessed from oldest to newest, regardless of their physical position in the circular buffer.
 *
 * @param log Pointer to the EventLog instance.
 * @param index Chronological index of the requested event (0 is oldest).
 *
 * @return Pointer to the requested event, or NULL if the log is NULL or the index is out of range.
 */
const SimulatorEvent* event_log_get(const EventLog* log, size_t index);


/**
 * @brief Clears all events from the event log.
 *
 * Resets the event count, start index and insertion index.
 *
 * @param log Pointer to the EventLog instance.
 *
 * @note If log is NULL, the function does nothing.
 */
void event_log_clear(EventLog* log);


/**
 * @brief Returns the number of events currently stored in the log.
 *
 * @param log Pointer to the EventLog instance.
 *
 * @return Number of stored events, or 0 if log is NULL.
 */
size_t event_log_get_count(const EventLog* log);


#endif /* EVENT_LOG_H */