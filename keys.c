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
	{"RegisteredOrganization", UTF16LE},
        {"EditionID", UTF16LE},
	{"CurrentVersion", UTF16LE},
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
    },
    NOTABLE_KEY(
        "Microsoft\\Windows\\CurrentVersion\\Authentication\\LogonUI",
        {"LastLoggedOnUser", UTF16LE},
        {"LastLoggedOnSAMUser", UTF16LE},
        {"LastLoggedOnDisplayName", UTF16LE}
    ),
    NOTABLE_KEY(
        "ControlSet001\\Control\\Session Manager\\Configuration Manager",
        {"LastKnownGood", WINDOWS_FILETIME}
    ),
    NOTABLE_KEY(
        "ControlSet001\\Control\\Session Manager\\Memory Management\\PrefetchParameters",
        {"EnablePrefetcher", NUMBER},
        {"EnableSuperfetch", NUMBER}
    ),
    NOTABLE_KEY(
        "Microsoft\\Windows\\CurrentVersion\\Uninstall\\*",
        {"DisplayName", UTF16LE},
        {"DisplayVersion", UTF16LE},
        {"InstallDate", UTF16LE},
        {"Publisher", UTF16LE},
        {"InstallLocation", UTF16LE}
    ),
    NOTABLE_KEY(
        "ControlSet001\\Control\\TimeZoneInformation",
        {"TimeZoneKeyName", UTF16LE},
        {"Bias", NUMBER},
        {"ActiveTimeBias", NUMBER}
    ),
    NOTABLE_KEY(
        "Microsoft\\Windows NT\\CurrentVersion\\NetworkList\\Profiles\\*",
        {"ProfileName", UTF16LE},
        {"Description", UTF16LE},
        {"DateCreated", WINDOWS_SYSTEMTIME},
        {"DateLastConnected", WINDOWS_SYSTEMTIME}
    ),
    NOTABLE_KEY(
	"Microsoft\\Windows NT\\CurrentVersion\\NetworkList\\Signatures\\Unmanaged\\*",
	{"DnsSuffix", UTF16LE},
	{"DefaultGatewayMac", HEX},
	{"ProfileGuid", UTF16LE},
    ),
    NOTABLE_KEY(
        "ControlSet001\\Services\\Tcpip\\Parameters\\Interfaces\\*",
	{"EnableDHCP", NUMBER},
        {"DhcpIPAddress", UTF16LE},
        {"DhcpSubnetMask", UTF16LE},
        {"DhcpServer", UTF16LE},
        {"DhcpDefaultGateway", UTF16LE},
	{"DhcpDomain", UTF16LE},
	{"DhcpNameServer", UTF16LE},
        {"LeaseObtainedTime", UNIX_TIME},
        {"LeaseTerminatesTime", UNIX_TIME}
    ),
};
// TODO: add custom function for USB device keys, they are intricate like SAM entries
// TODO: add recent document keys
// TODO: cann add a description field to each of the notable key structs, so people who may not know what each key means will know

const size_t num_notable_keys = sizeof(notable_keys) / sizeof(notable_keys[0]);
