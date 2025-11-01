#include "utility.h"
#include <stddef.h>
#include <wchar.h>

const char *os_info[] = {"ProductName", "InstallDate", "RegisteredOwner", "EditionID", NULL};

const KeyVal notable_keys[] = {
    {"Microsoft\\Windows NT\\CurrentVersion", os_info},
};


const size_t num_notable_keys = sizeof(notable_keys) / sizeof(notable_keys[0]);
