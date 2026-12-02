# Reference implementation

`inphic_sle.cpp` is the driver used by
[Wireless-Device-Battery-Monitor](https://github.com/fuyue521/Wireless-Device-Battery-Monitor-CN).
It expects that project's `HidDev` wrapper (open/read/write on an enumerated HID
collection); the protocol logic itself is just:

1. build a 64-byte frame `20 11 5D 29 01 00 01 00 02` + zero padding,
2. send it to the collection with usage page `0xFF10` / usage `0x10`,
3. read one 64-byte input report,
4. check `report[0] == 0x20 && report[1] == 0x12 && report[8] == 0x02`,
5. battery percent is `report[15]`, report rate is `report[14] * 10` Hz.

The driver only reads `0x02`; it never sends write commands.
