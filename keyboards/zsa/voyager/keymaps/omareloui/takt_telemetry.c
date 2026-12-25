// Copyright 2026 Omar Eloui
// SPDX-License-Identifier: Apache-2.0
//
// See takt_telemetry.h for the protocol.
#include "takt_telemetry.h"

#include <string.h>

#include "raw_hid.h"
#include "usb_descriptor.h" // RAW_EPSIZE

#define TAKT_MAGIC 'T'
#define TAKT_CMD_DISABLE 0
#define TAKT_CMD_ENABLE 1
#define TAKT_MSG_STATUS 0x01
#define TAKT_MSG_EVENT 0x02

#define TAKT_HEARTBEAT_TIMEOUT_MS 3000
#define TAKT_IDLE_TIMEOUT_MS 600000 // 10 minutes without a key event
#define TAKT_QUEUE_LEN 32           // power of two
#define TAKT_SENDS_PER_TASK 2

enum takt_class {
    TAKT_PLAIN     = 0,
    TAKT_MAGIC_KEY = 1,
    TAKT_REPEAT    = 2,
    TAKT_COMBO     = 3,
    TAKT_MOD_TAP   = 4,
    TAKT_LAYER_TAP = 5,
};

static bool     enabled       = false;
static uint32_t heartbeat_at  = 0;
static uint32_t last_event_at = 0;
static uint16_t seq           = 0;
static uint8_t  dropped       = 0;

static uint8_t queue[TAKT_QUEUE_LEN][RAW_EPSIZE];
static uint8_t q_head = 0; // next slot to write
static uint8_t q_tail = 0; // next slot to send

static void put16(uint8_t *p, uint16_t v) {
    p[0] = v & 0xFF;
    p[1] = v >> 8;
}

static void put32(uint8_t *p, uint32_t v) {
    put16(p, v & 0xFFFF);
    put16(p + 2, v >> 16);
}

// event_time widens a 16-bit event time to the 32-bit timer. Hold-tap
// records arrive after the tapping decision but keep their press time.
static uint32_t event_time(uint16_t t) {
    uint32_t now = timer_read32();
    return now - (uint16_t)((uint16_t)now - t);
}

static void send_status(void) {
    uint8_t buf[RAW_EPSIZE] = {TAKT_MAGIC, TAKT_MSG_STATUS, TAKT_TELEMETRY_VERSION, enabled};
    raw_hid_send(buf, RAW_EPSIZE);
}

static void clear_queue(void) {
    q_head = q_tail = 0;
    dropped         = 0;
}

void takt_telemetry_off(void) {
    enabled = false;
    clear_queue();
}

static uint8_t *slot(void) {
    uint8_t next = (q_head + 1) & (TAKT_QUEUE_LEN - 1);
    if (next == q_tail) {
        if (dropped < 255) dropped++;
        return NULL;
    }
    uint8_t *buf = queue[q_head];
    q_head       = next;
    memset(buf, 0, RAW_EPSIZE);
    return buf;
}

static void enqueue(uint8_t source, uint16_t keycode, keyrecord_t *record, uint8_t class, uint16_t term) {
    uint8_t *buf = slot();
    if (buf == NULL) return;
    buf[0] = TAKT_MAGIC;
    buf[1] = TAKT_MSG_EVENT;
    buf[2] = source;
    buf[3] = record->event.key.row;
    buf[4] = record->event.key.col;
    buf[5] = record->event.pressed;
    buf[6] = get_highest_layer(layer_state | default_layer_state);
    buf[7] = class;
#ifndef NO_ACTION_TAPPING
    buf[8] = record->tap.count;
    buf[9] = record->tap.interrupted ? 1 : 0;
#endif
    put32(buf + 10, event_time(record->event.time));
    put16(buf + 14, keycode);
    put16(buf + 16, term);
    put16(buf + 18, seq++);
    buf[20]       = dropped;
    dropped       = 0;
    last_event_at = timer_read32();
}

void takt_telemetry_matrix(uint16_t keycode, keyrecord_t *record) {
    if (!enabled || record->event.type != KEY_EVENT) return;
    enqueue(0, keycode, record, TAKT_PLAIN, 0);
}

void takt_telemetry_record(uint16_t keycode, keyrecord_t *record) {
    if (!enabled) return;
    uint8_t  class = TAKT_PLAIN;
    uint16_t term  = 0;
    int8_t   rep   = get_repeat_key_count();
    if (record->event.type == COMBO_EVENT) {
        class = TAKT_COMBO;
    } else if (rep < 0) {
        class = TAKT_MAGIC_KEY;
    } else if (rep > 0) {
        class = TAKT_REPEAT;
    } else if (IS_QK_MOD_TAP(keycode) || IS_QK_LAYER_TAP(keycode)) {
        class = IS_QK_MOD_TAP(keycode) ? TAKT_MOD_TAP : TAKT_LAYER_TAP;
        term  = get_tapping_term(keycode, record);
    }
    enqueue(1, keycode, record, class, term);
}

void takt_telemetry_task(void) {
    if (!enabled) return;
    uint32_t now = timer_read32();
    if (TIMER_DIFF_32(now, heartbeat_at) > TAKT_HEARTBEAT_TIMEOUT_MS || TIMER_DIFF_32(now, last_event_at) > TAKT_IDLE_TIMEOUT_MS) {
        takt_telemetry_off();
        return;
    }
    for (uint8_t i = 0; i < TAKT_SENDS_PER_TASK && q_tail != q_head; i++) {
        raw_hid_send(queue[q_tail], RAW_EPSIZE);
        q_tail = (q_tail + 1) & (TAKT_QUEUE_LEN - 1);
    }
}

void raw_hid_receive(uint8_t *data, uint8_t length) {
    if (length < 2 || data[0] != TAKT_MAGIC) return;
    switch (data[1]) {
        case TAKT_CMD_ENABLE:
            if (!enabled) {
                clear_queue();
                last_event_at = timer_read32();
            }
            enabled      = true;
            heartbeat_at = timer_read32();
            break;
        case TAKT_CMD_DISABLE:
            takt_telemetry_off();
            break;
        default:
            return;
    }
    send_status();
}
