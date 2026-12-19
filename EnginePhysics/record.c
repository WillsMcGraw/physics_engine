#include "record.h"
#include <stdlib.h>

/**
 * A basic init function for record
 */
record *record_init(vector v, int i) {
    record* new_record = malloc(sizeof(record));
    new_record->index = i;
    new_record->vec = v;
    return new_record;
}