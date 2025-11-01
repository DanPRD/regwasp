#pragma once

#include "regtypes.h"
#include <stdint.h>
#include <stdbool.h>

char *utf16le_decode(uint16_t *buf, int count);

bool is_cell_type(HCell *cell, const char *test_signature);
