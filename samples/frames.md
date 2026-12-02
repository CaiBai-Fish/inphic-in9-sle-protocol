# Captured frames

All frames are 64-byte HID reports (report ID `0x20` first). Requests use the fixed
prefix `20 11 5D 29 01 00 01 00`; responses start with `20 12`.

## Battery 0x02 (81%)

```
request : 20 11 5D 29 01 00 01 00 02 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 ...
response: 20 12 60 29 01 00 01 00 02 14 30 03 00 00 0C 51 00 00 00 00 ...
                                                  ^^ ^^ ^^
                                          [14]=0x0C [15]=0x51 [16]=0x00
                                          rate=120Hz pct=81%   state
```

## Battery 0x02 (100%, full)

```
response: 20 12 68 29 01 00 01 00 02 14 30 03 00 00 00 64 01 ...
                                                  [15]=0x64 = 100%
```

## DPI level and light 0x04

```
request : 20 11 5D 29 01 00 01 00 04 ...
response: 20 12 49 29 01 00 01 00 04 75 99 03 60 17 00 03 00 00 ...
                                    ^^
                              [11]=0x03 = current DPI level
```

## Light register 0x10 (not battery)

```
request : 20 11 5D 29 01 00 01 00 10 ...
response: 20 12 51 29 01 00 01 00 10 02 00 05 80 00 ...
                                    ^^ ^^ ^^ ^^ ^^
                              `02 00 05 80 00` - overwritten by 0x90 writes
```

## Sensor / DPI registers 0x01

```
response: 20 12 42 29 01 00 01 00 01 75 99 00 70 04 00 03 00 01 ...
```

## Key table 0x09

```
response: 20 12 E7 29 01 00 01 00 09 06 03 F8 07 F8 07 FF 00 00 08 07 08 07 ...
```

## Write: report rate 0x82, 500 Hz

```
request : 20 11 5D 29 01 00 01 00 82 14 30 03 00 00 32 01 ...
                                          payload[5]=0x32 -> 50  (500 Hz)
```

## Write: report rate 0x82, 1000 Hz

```
request : 20 11 5D 29 01 00 01 00 82 14 30 03 00 00 64 01 ...
                                          payload[5]=0x64 -> 100 (1000 Hz)
```

## Write: key configuration 0x88

Captured from the vendor app. Payload mirrors the 0x08 read, with byte 3 changed
from `04` (read) to `01` (write):

```
request : 20 11 2B 29 01 00 01 00 88 04 01 01 7F 00 02 08 32 64 00 14 00 01 01 03 ...
```

## Write: light parameters 0x90

Captured from the vendor app while dragging the sliders. Payload is
`02 00 <field> <value> FF`; field `0x02` is speed, `0x05` is brightness.

```
brightness: 20 11 3B 29 01 00 01 00 90 02 00 05 49 FF ...
speed     : 20 11 5F 29 01 00 01 00 90 02 00 02 70 FF ...
```

## Note on the prefix

`[2][3]` differ between vendor requests (`5D 29`, `60 29`, `B5 28`, `64 29`,
`74 38`) and the receiver does not validate them. `5D 29` works for every command
above.
