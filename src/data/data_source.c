#include <stddef.h>
#include "data_source.h"

/* =========================================================================
 * Static Data Source Implementation (Epic 5)
 * =========================================================================
 */

void static_data_source_init(StaticDataSource *source) {
    if (NULL == source) {
        return;
    }
    
    source->entry_count = 0;
    for (int32_t i = 0; i < MAX_DATA_ENTRIES; i++) {
        source->entries[i].title = NULL;
        source->entries[i].time = NULL;
        source->entries[i].body = NULL;
    }
}

bool static_data_source_add_entry(StaticDataSource *source, 
                                  const char *title, 
                                  const char *time, 
                                  const char *body) {
    if (NULL == source) {
        return false;
    }
    
    if (source->entry_count >= MAX_DATA_ENTRIES) {
        /* Data source is full */
        return false;
    }
    
    /* Add the entry - we store pointers, not copies */
    StaticDataEntry *entry = &source->entries[source->entry_count];
    entry->title = title;
    entry->time = time;
    entry->body = body;
    
    source->entry_count++;
    
    return true;
}

const StaticDataEntry* static_data_source_get_entry(
    const StaticDataSource *source, 
    int32_t index) {
    
    if (NULL == source) {
        return NULL;
    }
    
    if (index < 0 || index >= source->entry_count) {
        return NULL;
    }
    
    return &source->entries[index];
}

int32_t static_data_source_get_entry_count(const StaticDataSource *source) {
    if (NULL == source) {
        return 0;
    }
    
    return source->entry_count;
}
