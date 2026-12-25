// Copyright 2026 Omar Eloui
// SPDX-License-Identifier: Apache-2.0
//
// Takt telemetry: while the Takt typing trainer has the keyboard open over
// WebHID and asks for it, report each key event (physical row/col, layer,
// tap/hold decision, magic/repeat/combo class, firmware time) over Raw HID.
//
// Off by default. Takt turns it on with an "enable" report and keeps it on
// with a heartbeat; it turns off on "disable", 3 s without a heartbeat, 10
// minutes without a key event, or USB suspend. While off, the hooks only
// check one bool, so typing behaves exactly as without this file.
//
// Reports are 32 bytes (RAW_EPSIZE), little-endian. Host → keyboard:
//   [0] 'T'  [1] cmd: 0 disable, 1 enable/heartbeat
// Keyboard → host:
//   [0] 'T'  [1] 0x01 status: [2] protocol version, [3] enabled
//   [0] 'T'  [1] 0x02 event:
//     [2] source: 0 matrix (before combos/tapping), 1 record (resolved)
//     [3] row  [4] col  [5] pressed  [6] layer
//     [7] class: 0 plain, 1 magic, 2 repeat, 3 combo, 4 mod-tap, 5 layer-tap
//     [8] tap count (hold-taps: 0 = hold)  [9] flags: bit0 interrupted
//     [10..13] time, ms (u32, the event's own press/release time)
//     [14..15] keycode  [16..17] tapping term, ms  [18..19] sequence
//     [20] dropped reports since the last one (saturates at 255)
#pragma once

#include "quantum.h"

#define TAKT_TELEMETRY_VERSION 1

// Call first thing in pre_process_record_user and process_record_user.
void takt_telemetry_matrix(uint16_t keycode, keyrecord_t *record);
void takt_telemetry_record(uint16_t keycode, keyrecord_t *record);
// Call from housekeeping_task_user: sends queued reports and runs timeouts.
void takt_telemetry_task(void);
// Call from suspend_power_down_user.
void takt_telemetry_off(void);
