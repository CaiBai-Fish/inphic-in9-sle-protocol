# Inphic IN9 StarFlash (SLE) battery protocol

Reverse-engineered HID protocol for the Inphic IN9 StarFlash (SLE) wireless mouse,
`VID_9975 PID_7000`. This repository only contains the protocol itself: the frame
format, command table, battery field, and captured sample frames. It is not a fork
of any application.

The reference implementation was written for
[Wireless-Device-Battery-Monitor](https://github.com/fuyue521/Wireless-Device-Battery-Monitor-CN)
(a GPLv3 C++ tray app) and lives in `code/inphic_sle.cpp`.

## What is known

- The vendor collection is `mi_02&col04`, UsagePage `0xFF10`, Usage `0x10`,
  64-byte input and 64-byte output reports, **no feature report** (`feat=0`).
- Frames start with report ID `0x20`; the command byte is `[8]`, the payload
  starts at `[9]`. The fixed prefix `20 11 5D 29 01 00 01 00` works for every
  read command (the receiver does not validate `[2][3]`).
- Supported commands: `0x00`, `0x01`, `0x02`, `0x04`, `0x08`, `0x09`, `0x10`;
  everything else answers `F1`.
- **Battery percent is `0x02 [15]`** (0-100). Report rate is `0x02 [14]` in
  units of Hz/10. `0x02 [16]` is an unexplained status flag.
- Write commands are read commands with bit 7 set: `0x82` report rate, `0x88`
  key configuration, `0x90` light parameters. `0x81` (DPI) ACKs but the payload
  layout is unconfirmed.
- `0x10` is **not** battery: it is a light register shared with `0x90`, and the
  vendor app overwrites it when brightness/speed changes.
- `0x04 [12]` looks like a percentage (`0x60` = 96) but does not move with charge.

## Layout

```
docs/PROTOCOL.zh.md    full Chinese write-up (frame, commands, battery, pitfalls)
docs/PROTOCOL.en.md    English version
code/inphic_sle.cpp    reference driver (reads 0x02, never writes)
samples/frames.md      captured request/response frames
samples/frames.json    the same samples, machine readable
```

## Reading the battery

```
request : 20 11 5D 29 01 00 01 00 02 00 00 ...      (64 bytes, ID + 63)
response: 20 12 .. 29 01 00 01 00 02 14 30 03 00 00 [14] [15] [16] ...
                                               rate  pct  state
```

Verified over several days: 100% (full) → 88% → 81% → 80%, matching real drain;
`0x10` and `0x04 [12]` stayed constant while the battery dropped.

## License

The protocol documentation and sample frames are released under GPLv3 to match the
reference implementation they came from. See `LICENSE`.
