#include "ui/event_log.h"
#include <string.h>


// **************** EVENT LOG INIT ****************

bool event_log_init(EventLog* log)
{
    if (log == NULL)
    {
        return false;
    }

    memset(log, 0, sizeof(EventLog));

    return true;
}


// **************** EVENT LOG ADD ****************

bool event_log_add(EventLog* log, EventType type, const char* message)
{
    if (log == NULL || message == NULL)
    {
        return false;
    }

    // Get the next available event slot
    SimulatorEvent* event = &log->events[log->next_index];

    event->type = type;

    strncpy(event->message, message, EVENT_MESSAGE_MAX_LENGTH - 1);
    event->message[EVENT_MESSAGE_MAX_LENGTH - 1] = '\0';

    // Store the current timestamp
    event->timestamp = time(NULL);

    // Advance the circular buffer index
    log->next_index = (log->next_index + 1) % EVENT_LOG_CAPACITY;
    
    // Check if the array is full and advance start
    if (log->count == EVENT_LOG_CAPACITY)
    {
        log->start = (log->start + 1) % EVENT_LOG_CAPACITY;
    }
    else
    {
        log->count++;
    }

    return true;
}


// **************** EVENT LOG GET ****************

const SimulatorEvent* event_log_get(const EventLog* log, size_t index)
{
    if (log == NULL || index >= log->count)
    {
        return NULL;
    }

    size_t physical_index = (log->start + index) % EVENT_LOG_CAPACITY;

    return &log->events[physical_index];
}


// *************** EVENT LOG CLEAR ***************

void event_log_clear(EventLog* log)
{
    if (log == NULL)
    {
        return;
    }

    log->count = 0;
    log->start = 0;
    log->next_index = 0;
}


// ************* EVENT LOG GET COUNT *************

size_t event_log_get_count(const EventLog* log)
{
    if (log == NULL)
    {
        return 0;
    }

    return log->count;
}