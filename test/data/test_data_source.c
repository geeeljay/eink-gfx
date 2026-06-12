#include "data/data_source.h"
#include "harness.h"
#include <string.h>

int main(void);

/* Test function declarations */
int test_static_data_source_init_null(void);
int test_static_data_source_init_valid(void);
int test_static_data_source_add_entry_null_source(void);
int test_static_data_source_add_entry_valid(void);
int test_static_data_source_add_entry_full(void);
int test_static_data_source_add_entry_with_null_fields(void);
int test_static_data_source_get_entry_null_source(void);
int test_static_data_source_get_entry_valid_index(void);
int test_static_data_source_get_entry_invalid_index(void);
int test_static_data_source_get_entry_count_null(void);
int test_static_data_source_get_entry_count_empty(void);
int test_static_data_source_get_entry_count_with_entries(void);
int test_static_data_source_multiple_entries(void);

int main(void) {
    int passed = 0;
    int failed = 0;

    if (test_static_data_source_init_null() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_static_data_source_init_valid() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_static_data_source_add_entry_null_source() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_static_data_source_add_entry_valid() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_static_data_source_add_entry_full() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_static_data_source_add_entry_with_null_fields() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_static_data_source_get_entry_null_source() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_static_data_source_get_entry_valid_index() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_static_data_source_get_entry_invalid_index() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_static_data_source_get_entry_count_null() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_static_data_source_get_entry_count_empty() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_static_data_source_get_entry_count_with_entries() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_static_data_source_multiple_entries() == 0) {
        passed++;
    } else {
        failed++;
    }

    printf("\n=== Data Source Tests ===\n");
    printf("Passed: %d\n", passed);
    printf("Failed: %d\n", failed);

    if (failed > 0) {
        return 1;
    }
    return 0;
}

/* =========================================================================
 * Test Implementations
 * =========================================================================
 */

int test_static_data_source_init_null(void) {
    /* Test that passing NULL doesn't crash */
    static_data_source_init(NULL);
    return 0;
}

int test_static_data_source_init_valid(void) {
    StaticDataSource source;
    static_data_source_init(&source);
    
    if (source.entry_count != 0) {
        print_fail("test_static_data_source_init_valid: entry_count should be 0");
        return 1;
    }
    
    for (int32_t i = 0; i < MAX_DATA_ENTRIES; i++) {
        if (source.entries[i].title != NULL || 
            source.entries[i].time != NULL || 
            source.entries[i].body != NULL) {
            print_fail("test_static_data_source_init_valid: entries should be initialized to NULL");
            return 1;
        }
    }
    
    return 0;
}

int test_static_data_source_add_entry_null_source(void) {
    bool result = static_data_source_add_entry(NULL, "Title", "Time", "Body");
    if (result != false) {
        print_fail("test_static_data_source_add_entry_null_source: should return false for NULL source");
        return 1;
    }
    return 0;
}

int test_static_data_source_add_entry_valid(void) {
    StaticDataSource source;
    static_data_source_init(&source);
    
    bool result = static_data_source_add_entry(&source, "Test Title", "10:00 AM", "Test Body");
    if (result != true) {
        print_fail("test_static_data_source_add_entry_valid: should return true");
        return 1;
    }
    
    if (source.entry_count != 1) {
        print_fail("test_static_data_source_add_entry_valid: entry_count should be 1");
        return 1;
    }
    
    if (0 != strcmp(source.entries[0].title, "Test Title") ||
        0 != strcmp(source.entries[0].time, "10:00 AM") ||
        0 != strcmp(source.entries[0].body, "Test Body")) {
        print_fail("test_static_data_source_add_entry_valid: entry fields don't match (title=%s, time=%s, body=%s)", 
                   source.entries[0].title ? source.entries[0].title : "NULL",
                   source.entries[0].time ? source.entries[0].time : "NULL",
                   source.entries[0].body ? source.entries[0].body : "NULL");
        return 1;
    }
    
    return 0;
}

int test_static_data_source_add_entry_full(void) {
    StaticDataSource source;
    static_data_source_init(&source);
    
    /* Fill the source to capacity */
    for (int32_t i = 0; i < MAX_DATA_ENTRIES; i++) {
        bool result = static_data_source_add_entry(&source, "Title", "Time", "Body");
        if (result != true) {
            print_fail("test_static_data_source_add_entry_full: should be able to add entry %d", i);
            return 1;
        }
    }
    
    /* Try to add one more - should fail */
    bool result = static_data_source_add_entry(&source, "Extra", "Time", "Body");
    if (result != false) {
        print_fail("test_static_data_source_add_entry_full: should return false when full");
        return 1;
    }
    
    return 0;
}

int test_static_data_source_add_entry_with_null_fields(void) {
    StaticDataSource source;
    static_data_source_init(&source);
    
    bool result = static_data_source_add_entry(&source, NULL, NULL, NULL);
    if (result != true) {
        print_fail("test_static_data_source_add_entry_with_null_fields: should return true");
        return 1;
    }
    
    if (source.entry_count != 1) {
        print_fail("test_static_data_source_add_entry_with_null_fields: entry_count should be 1");
        return 1;
    }
    
    if (source.entries[0].title != NULL ||
        source.entries[0].time != NULL ||
        source.entries[0].body != NULL) {
        print_fail("test_static_data_source_add_entry_with_null_fields: fields should be NULL");
        return 1;
    }
    
    return 0;
}

int test_static_data_source_get_entry_null_source(void) {
    const StaticDataEntry *entry = static_data_source_get_entry(NULL, 0);
    if (entry != NULL) {
        print_fail("test_static_data_source_get_entry_null_source: should return NULL for NULL source");
        return 1;
    }
    return 0;
}

int test_static_data_source_get_entry_valid_index(void) {
    StaticDataSource source;
    static_data_source_init(&source);
    static_data_source_add_entry(&source, "Title", "Time", "Body");
    
    const StaticDataEntry *entry = static_data_source_get_entry(&source, 0);
    if (entry == NULL) {
        print_fail("test_static_data_source_get_entry_valid_index: should return valid entry");
        return 1;
    }
    
    if (0 != strcmp(entry->title, "Title") ||
        0 != strcmp(entry->time, "Time") ||
        0 != strcmp(entry->body, "Body")) {
        print_fail("test_static_data_source_get_entry_valid_index: entry fields don't match (title=%s, time=%s, body=%s)",
                   entry->title ? entry->title : "NULL",
                   entry->time ? entry->time : "NULL",
                   entry->body ? entry->body : "NULL");
        return 1;
    }
    
    return 0;
}

int test_static_data_source_get_entry_invalid_index(void) {
    StaticDataSource source;
    static_data_source_init(&source);
    static_data_source_add_entry(&source, "Title", "Time", "Body");
    
    /* Test negative index */
    const StaticDataEntry *entry1 = static_data_source_get_entry(&source, -1);
    if (entry1 != NULL) {
        print_fail("test_static_data_source_get_entry_invalid_index: should return NULL for negative index");
        return 1;
    }
    
    /* Test index >= count */
    const StaticDataEntry *entry2 = static_data_source_get_entry(&source, 1);
    if (entry2 != NULL) {
        print_fail("test_static_data_source_get_entry_invalid_index: should return NULL for index >= count");
        return 1;
    }
    
    /* Test very large index */
    const StaticDataEntry *entry3 = static_data_source_get_entry(&source, 1000);
    if (entry3 != NULL) {
        print_fail("test_static_data_source_get_entry_invalid_index: should return NULL for large index");
        return 1;
    }
    
    return 0;
}

int test_static_data_source_get_entry_count_null(void) {
    int32_t count = static_data_source_get_entry_count(NULL);
    if (count != 0) {
        print_fail("test_static_data_source_get_entry_count_null: should return 0 for NULL source");
        return 1;
    }
    return 0;
}

int test_static_data_source_get_entry_count_empty(void) {
    StaticDataSource source;
    static_data_source_init(&source);
    
    int32_t count = static_data_source_get_entry_count(&source);
    if (count != 0) {
        print_fail("test_static_data_source_get_entry_count_empty: should return 0 for empty source");
        return 1;
    }
    return 0;
}

int test_static_data_source_get_entry_count_with_entries(void) {
    StaticDataSource source;
    static_data_source_init(&source);
    
    for (int32_t i = 0; i < 5; i++) {
        static_data_source_add_entry(&source, "Title", "Time", "Body");
    }
    
    int32_t count = static_data_source_get_entry_count(&source);
    if (count != 5) {
        print_fail("test_static_data_source_get_entry_count_with_entries: should return 5, got %d", count);
        return 1;
    }
    return 0;
}

int test_static_data_source_multiple_entries(void) {
    StaticDataSource source;
    static_data_source_init(&source);
    
    /* Add multiple entries with different data */
    static_data_source_add_entry(&source, "Title 1", "09:00", "Body 1");
    static_data_source_add_entry(&source, "Title 2", "10:00", "Body 2");
    static_data_source_add_entry(&source, "Title 3", "11:00", "Body 3");
    
    if (source.entry_count != 3) {
        print_fail("test_static_data_source_multiple_entries: entry_count should be 3");
        return 1;
    }
    
    /* Verify each entry */
    for (int32_t i = 0; i < 3; i++) {
        const StaticDataEntry *entry = static_data_source_get_entry(&source, i);
        if (entry == NULL) {
            print_fail("test_static_data_source_multiple_entries: entry %d should not be NULL", i);
            return 1;
        }
    }
    
    /* Verify first entry */
    const StaticDataEntry *entry0 = static_data_source_get_entry(&source, 0);
    if (0 != strcmp(entry0->title, "Title 1") ||
        0 != strcmp(entry0->time, "09:00") ||
        0 != strcmp(entry0->body, "Body 1")) {
        print_fail("test_static_data_source_multiple_entries: entry 0 doesn't match (title=%s, time=%s, body=%s)",
                   entry0->title ? entry0->title : "NULL",
                   entry0->time ? entry0->time : "NULL",
                   entry0->body ? entry0->body : "NULL");
        return 1;
    }
    
    /* Verify last entry */
    const StaticDataEntry *entry2 = static_data_source_get_entry(&source, 2);
    if (0 != strcmp(entry2->title, "Title 3") ||
        0 != strcmp(entry2->time, "11:00") ||
        0 != strcmp(entry2->body, "Body 3")) {
        print_fail("test_static_data_source_multiple_entries: entry 2 doesn't match (title=%s, time=%s, body=%s)",
                   entry2->title ? entry2->title : "NULL",
                   entry2->time ? entry2->time : "NULL",
                   entry2->body ? entry2->body : "NULL");
        return 1;
    }
    
    return 0;
}
