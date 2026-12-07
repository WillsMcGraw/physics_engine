#ifndef RECORD_H
#define RECORD_H

#include "vector.h"

typedef struct {
    vector vec;
    int index;
} record;

record *record_init(vector v, int i);

#endif