// Inphic IN9 StarFlash (SLE) wireless mouse behind the 9975:7000 receiver.
//
// The vendor collection is a 64-byte output / 64-byte input pair on usage page 0xFF10 (usage 0x10).
// Frames carry report ID 0x20, the command at byte [8] and the payload from [9]. A 64-byte write
// (ID + 63 bytes) and a 65-byte write (ID + 64 bytes) are both accepted by the receiver.
//
// Reverse-engineered on hardware (2026-11/12, see docs/inphic-sle.md):
//   0x02 -> 14 30 03 00 00 [14]=report rate/10 [15]=battery percent (0-100) [16]=state
//   0x04 -> [11]=current DPI level, 0x01/0x04/0x08/0x09 carry sensor / key configuration
//   0x10 -> light register. The vendor app writes it, so it is never used for battery.
// Only 0x02 is queried here; the driver never writes configuration back.
#include "drivers.h"

namespace {
constexpr USHORT kVid = 0x9975;
constexpr USHORT kPid = 0x7000;

// Queries one command and validates the echoed command byte. Retries once on a stale reply.
bool Query(HidDev& d, BYTE command, std::vector<BYTE>& reply) {
    std::vector<BYTE> frame(65, 0);
    frame[0] = 0x20;  // report ID
    frame[1] = 0x11;
    frame[2] = 0x5D;
    frame[3] = 0x29;
    frame[4] = 0x01;
    frame[6] = 0x01;
    frame[8] = command;

    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!d.Write(frame)) return false;
        if (d.Read(reply, 500) >= 16 &&
            reply[0] == 0x20 && reply[1] == 0x12 && reply[8] == command) {
            return true;
        }
        d.Flush();
    }
    return false;
}
}  // namespace

void PollInphicSle(PollContext& ctx) {
    for (const auto& product : ctx.Products(kVid)) {
        if (product.second != kPid) continue;

        for (const HidColl* c : ctx.Find(kVid, kPid, [](const HidColl& c) {
                 return c.page() == 0xFF10 && c.usage() == 0x10 &&
                        c.inLen() >= 64 && c.outLen() >= 64;
             })) {
            HidDev d;
            if (!d.Open(*c)) continue;

            std::vector<BYTE> reply;
            if (!Query(d, 0x02, reply) || reply[15] > 100) continue;

            DeviceStatus s;
            s.key = L"inphic-sle:" + c->path;
            s.name = L"Inphic IN9 (SLE)";
            s.kind = DeviceKind::Mouse;
            s.via = L"SLE (StarFlash)";
            s.percent = reply[15];
            s.graceSec = 1800;
            ctx.Add(s, kVid, kPid);
            break;
        }
    }
}
