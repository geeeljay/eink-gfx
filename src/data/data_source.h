#ifndef DATA_SOURCE_H
#define DATA_SOURCE_H

#include <stdint.h>
#include <stdbool.h>

/* =========================================================================
 * Static Data Source Component (Epic 5)
 * 
 * DIVERGENCE NOTE: Per docs/plan.md Section 1, the Static Data Source provides
 * "Pointers to raw, un-allocated event data strings." This component implements
 * that concept by providing compile-time string data that UI elements can point
 * to without requiring any dynamic memory allocation.
 * 
 * The key principle is that all string data is stored in read-only memory (typically
 * .rodata section) and UI elements simply hold pointers to this data. This is
 * critical for embedded systems where:
 * - Dynamic memory allocation is expensive or unavailable
 * - Data integrity must be guaranteed (read-only)
 * - Startup time must be minimized (data pre-initialized)
 * =========================================================================
 */

/**
 * Maximum length for a single event data string.
 * This is a safety limit to prevent excessively long strings that could
 * cause rendering issues or overflow buffers.
 */
#define MAX_DATA_STRING_LENGTH 512

/**
 * Maximum number of data entries in a static data source.
 * This limits the total number of events/items that can be stored.
 */
#define MAX_DATA_ENTRIES 64

/**
 * Static data entry structure.
 * 
 * Holds a pointer to a string literal (or other read-only data) that can be
 * used by UI elements. The data is not owned by this struct - it points to
 * existing string literals or statically allocated memory.
 */
typedef struct {
    const char *title;    /**< Event/entry title (can be NULL) */
    const char *time;     /**< Time string (e.g., "09:30 AM") (can be NULL) */
    const char *body;     /**< Main content text (can be NULL) */
} StaticDataEntry;

/**
 * Static data source structure.
 * 
 * A container for static data entries. This is the top-level data source
 * that feeds into the UI system. All data is read-only and stored in
 * contiguous memory.
 */
typedef struct {
    StaticDataEntry entries[MAX_DATA_ENTRIES];  /**< Array of data entries */
    int32_t entry_count;                          /**< Number of valid entries */
} StaticDataSource;

/* =========================================================================
 * Static Data Source Functions
 * =========================================================================
 */

/**
 * Initialize a static data source.
 * 
 * Sets all fields to default/zero values.
 * 
 * @param source The StaticDataSource to initialize
 */
void static_data_source_init(StaticDataSource *source);

/**
 * Add an entry to a static data source.
 * 
 * Copies the provided string pointers into the data source. The caller
 * must ensure the strings remain valid for the lifetime of the data source
 * (typically string literals or other static data).
 * 
 * @param source The StaticDataSource to add to
 * @param title The title string (can be NULL)
 * @param time The time string (can be NULL)
 * @param body The body text string (can be NULL)
 * @return true if the entry was added successfully, false if source is full
 */
bool static_data_source_add_entry(StaticDataSource *source, 
                                  const char *title, 
                                  const char *time, 
                                  const char *body);

/**
 * Get an entry from a static data source.
 * 
 * Returns a pointer to the entry at the specified index, or NULL if
 * the index is out of range.
 * 
 * @param source The StaticDataSource to query
 * @param index The index of the entry to retrieve
 * @return Pointer to the StaticDataEntry, or NULL if index is invalid
 */
const StaticDataEntry* static_data_source_get_entry(
    const StaticDataSource *source, 
    int32_t index);

/**
 * Get the number of entries in a static data source.
 * 
 * @param source The StaticDataSource to query
 * @return The number of entries (0 if source is NULL)
 */
int32_t static_data_source_get_entry_count(const StaticDataSource *source);

#endif // DATA_SOURCE_H
