# About
Regwasp is a tool to parse windows registry hives like SOFTWARE, SYSTEM and SAM, and extracts useful forensic information stored inside of them like user, OS, network and software information.

It was made with the goal to learn more about the windows registry, further knowledge in C, aswell a quick and easy tool to use.

Main source of information used can be found [here](https://github.com/msuhanov/regf/blob/master/Windows%20registry%20file%20format%20specification.md)

# Building
Clone the repository and run the following build command
```sh
gcc regwasp.c utility.c keys.c -o regwasp -std=gnu99
```

# Usage
Simply add the fileapath of the hive you want to scan as the first argument, and extracted information along with the keys will be printed to stdout
```sh
regwasp hives/SYSTEM
```
