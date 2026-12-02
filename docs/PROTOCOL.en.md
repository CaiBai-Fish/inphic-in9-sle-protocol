# Inphic IN9 StarFlash (SLE) wireless mouse

## Scope and hardware validation

This driver supports the Inphic IN9 StarFlash (SLE) mouse behind the
`9975:7000` receiver pair. Only the vendor collection is used: usage page
`FF10`, usage `0010`, 64-byte input and 64-byte output reports. The mouse and
keyboard collections of the same receiver belong to the OS and cannot be
opened by third-party code.

The protocol was measured on hardware on Windows 11 with the vendor app
`INPHIC IN9星闪` installed. The reported percentage tracked the real drain
over several days:

```
Inphic IN9 (SLE)  [SLE (StarFlash)]  100%   (2026-11-23)
Inphic IN9 (SLE)  [SLE (StarFlash)]   88%   (2026-12-02, charging)
Inphic IN9 (SLE)  [SLE (StarFlash)]   81%   (2026-12-02, after ~1.5 h)
```

## Frames

Unnumbered HID interface, but the receiver expects report ID `0x20` in the
first byte of every write. The command sits at `[8]`, the payload starts at
`[9]`. Both a 64-byte write (ID + 63 bytes) and a 65-byte write (ID + 64 bytes)
are accepted; this driver sends 65 bytes through the shared `HidDev::Write`
helper, which zero-pads to the 64-byte report length.

Request prefix (fixed in every read): `20 11 5D 29 01 00 01 00 <cmd>`.
The two bytes at `[2][3]` change between vendor requests and the receiver does
not validate them; `5D 29` works for every command below.

Commands that answer:

| Command | Meaning | Sample payload (from `[9]`) |
| --- | --- | --- |
| `0x00` | device info | `33 00 00 ...` |
| `0x01` | sensor / DPI registers | `75 99 00 70 04 00 03 00 01 ...` |
| `0x02` | status / battery | `14 30 03 00 00 [14] [15] [16]` |
| `0x04` | DPI level and light | `75 99 03 60 17 00 03 00 00` |
| `0x08` | key configuration | `04 01 04 7F 00 02 08 32 64 ...` |
| `0x09` | key table | `06 03 F8 07 F8 07 FF ...` |
| `0x10` | light register | `02 00 <level> 80 00` |

Every other command from `0x00` to `0x7F` answers `F1` (unsupported).

## Battery

`0x02` reply:

```
20 12 <ck> 29 01 00 01 00 02 | 14 30 03 00 00 [14] [15] [16]
                                       rate     pct   state
```

* `[14]` - report rate, stored as Hz / 10 (writing `0x64` gives 1000 Hz,
  `0x32` gives 500 Hz; the vendor app changes it too).
* `[15]` - **battery percent, 0-100**. This is the only value that moves with
  the real charge level.
* `[16]` - status flag; `0` and `1` were both observed while the mouse was
  discharging, so it is not interpreted.

## Pitfalls

* `0x10` is a light register, not a battery register. The vendor app writes
  the light brightness/speed through `0x90`, which overwrites the same data;
  its third byte then reads as a light level (for example `02` -> "40%") and
  must not be used for battery.
* `0x04 [12]` looks like a percentage (`0x60` = 96) but stayed at 96 while
  the mouse was charging and while `0x02 [15]` dropped from 88 to 81, so it
  is configuration, not battery.
* The vendor collection has **no feature report** (`FeatureReportByteLength == 0`),
  so the `0x0C` feature protocol used by the older 2.4 GHz IN9 does not apply.
* Write commands are read commands with bit 7 set (`0x82`, `0x88`, `0x90`).
  Only `0x82` (report rate) was verified as persistent; this driver never
  writes anything.
