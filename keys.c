#include "utility.h"
#include <stddef.h>
#include <wchar.h>

#define NOTABLE_KEY(key_name, ...) \
    { \
        key_name, \
        (const NotableValue[]){__VA_ARGS__}, \
        sizeof((const NotableValue[]){__VA_ARGS__}) / sizeof(NotableValue) \
    }

const NotableKey notable_keys[] = {
    NOTABLE_KEY(
        "ControlSet001\\Control\\Windows",
        {"ShutdownTime", WINDOWS_FILETIME}
    ),
    NOTABLE_KEY(
        "Microsoft\\Windows NT\\CurrentVersion",
        {"ProductName", UTF16LE},
        {"InstallDate", UNIX_TIME},
        {"RegisteredOwner", UTF16LE},
        {"EditionID", UTF16LE}
    ),
    NOTABLE_KEY(
	"ControlSet001\\Control\\ComputerName\\ComputerName",
	{"ComputerName", UTF16LE}
    ),
    NOTABLE_KEY(
	"ControlSet001\\Control\\ComputerName\\ActiveComputerName",
	{"ComputerName", UTF16LE}
    ),
    {
	"SAM\\Domains\\Account\\Users",
	NULL,
	0
    }
};


const size_t num_notable_keys = sizeof(notable_keys) / sizeof(notable_keys[0]);
