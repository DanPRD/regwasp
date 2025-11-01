#include "utility.h"
#include <stddef.h>
#include <wchar.h>

const char *os_info[] = {"ProductName", "InstallDate", "RegisteredOwner", "EditionID", NULL};
const char *computer_name[] = {"ComputerName", NULL};

const KeyVal notable_keys[] = {
    {"Microsoft\\Windows NT\\CurrentVersion", os_info},
    {"ControlSet001\\Control\\ComputerName\\ComputerName", computer_name},
    {"ControlSet002\\Control\\ComputerName\\ComputerName", computer_name},
    {"SAM\\Domains\\Account\\Users"}
};


const size_t num_notable_keys = sizeof(notable_keys) / sizeof(notable_keys[0]);
