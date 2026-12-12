# MAC-Address-Analyzer

A simple C console tool that validates MAC address formatting and analyzes the first octet to identify Unicast/Multicast and UAA/LAA types.

## Features
- Validates standard 17-character MAC address format (`XX:XX:XX:XX:XX:XX` or `XX-XX-XX-XX-XX-XX`)
- Checks hexadecimal characters (`0-9`, `A-F`)
- Identifies Unicast vs. Multicast transmission type
- Identifies Universally Administered (UAA) vs. Locally Administered (LAA) addresses

## Compile and Run
```bash
gcc mac_analyzer.c -o mac_analyzer
./mac_analyzer
