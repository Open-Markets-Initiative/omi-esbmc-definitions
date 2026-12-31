// tadawul/saudiexchange/basic/SaudiExchange_Basic_v1_9_Server.c
/*
 * Saudi Exchange Basic Itch
 *
 * Generated from the binary model. Every record is a run of fields, and esbmc checks three
 * claims of each, for every value its bytes can take rather than for chosen ones: that any
 * record written to the wire and read back is that record, that each field written lies at
 * the offset the model gives it, and that any bytes read off the wire and written back are
 * those bytes. Each takes exactly the record's width, and no write or read leaves the
 * buffer it is made on.
 *
 * A field is the bytes it occupies. Nothing is read as an integer, so nothing is read in a
 * byte order, and no rule stated here depends on a value.
 *
 * Check the whole file:   esbmc <file>
 * Check one record:       esbmc <file> --function check_<record>
 *
 * Built with -DCONCRETE it is an ordinary program any C compiler runs: the bytes the
 * checker would choose are drawn from four patterns instead, so the definition can be
 * tried without the checker. That run is a test, and the checker's is the claim.
 *
 * What this definition does not state, and the model does:
 *   - a run filling what frames it
 *   - a length prefix framing what follows
 *
 * License: MIT No Attribution
 */

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

/* ---- Any byte ---------------------------------------------------------------- */

#ifdef CONCRETE

/* which pattern the bytes are drawn from, and how many have been drawn */
static unsigned pattern;
static size_t drawn;

/* a byte of the pattern: zero, a space, every bit set, or one more than the last */
static uint8_t arbitrary(void) {
  drawn++;

  switch (pattern) {
    case 0: return 0;
    case 1: return 32;
    case 2: return 255;
    default: return (uint8_t)(drawn % 256);
  }
}

#else

/* declared and never defined: a value the checker chooses */
unsigned char __VERIFIER_nondet_uchar(void);

/* a byte nobody chose, so what holds of it holds of all of them */
static uint8_t arbitrary(void) {
  return __VERIFIER_nondet_uchar();
}

#endif

/* ---- Server Packet Header: 3 bytes ------------------------------------------- */

/* Packet header of a packet sent by the server */
typedef struct {
  uint8_t packet_length[2];    /* bytes 0 to 1 */
  uint8_t server_packet_type;  /* byte 2 */
} ServerPacketHeader;

/* any Server Packet Header at all: every byte one the checker chooses */
static void any_server_packet_header(ServerPacketHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->packet_length[i] = arbitrary(); }
  record->server_packet_type = arbitrary();
}

/* Server Packet Header to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_server_packet_header(const ServerPacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->packet_length[i]; }
  wire[at++] = record->server_packet_type;

  return at;
}

/* Server Packet Header off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_server_packet_header(ServerPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->packet_length[i] = wire[at++]; }
  record->server_packet_type = wire[at++];

  return at;
}

/* every field of Server Packet Header lies on the wire at its own offset */
static void lies_server_packet_header(const ServerPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->packet_length[i]); }
  assert(wire[at + 2] == record->server_packet_type);
}

/* what was read of Server Packet Header is what was written, byte for byte */
static void equal_server_packet_header(const ServerPacketHeader *read, const ServerPacketHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->packet_length[i] == written->packet_length[i]); }
  assert(read->server_packet_type == written->server_packet_type);
}

/* Server Packet Header: written and read back, then read and written back */
static void check_server_packet_header(void) {
  ServerPacketHeader sent;
  ServerPacketHeader got;
  uint8_t wire[3];
  uint8_t again[3];

  any_server_packet_header(&sent);
  assert(encode_server_packet_header(&sent, wire, 0) == 3);
  lies_server_packet_header(&sent, wire, 0);
  assert(decode_server_packet_header(&got, wire, 0) == 3);
  equal_server_packet_header(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_server_packet_header(&got, wire, 0) == 3);
  assert(encode_server_packet_header(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Accepted Packet: 30 bytes ----------------------------------------- */

/* The SoupBinTCP server sends a Login Accepted Packet in response to receiving a valid Login Request from the client */
typedef struct {
  uint8_t accepted_session[10];          /* bytes 0 to 9 */
  uint8_t accepted_sequence_number[20];  /* bytes 10 to 29 */
} LoginAcceptedPacket;

/* any Login Accepted Packet at all: every byte one the checker chooses */
static void any_login_accepted_packet(LoginAcceptedPacket *record) {
  for (size_t i = 0; i < 10; i++) { record->accepted_session[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->accepted_sequence_number[i] = arbitrary(); }
}

/* Login Accepted Packet to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_login_accepted_packet(const LoginAcceptedPacket *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->accepted_session[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->accepted_sequence_number[i]; }

  return at;
}

/* Login Accepted Packet off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_login_accepted_packet(LoginAcceptedPacket *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { record->accepted_session[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->accepted_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Login Accepted Packet lies on the wire at its own offset */
static void lies_login_accepted_packet(const LoginAcceptedPacket *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 0 + i] == record->accepted_session[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 10 + i] == record->accepted_sequence_number[i]); }
}

/* what was read of Login Accepted Packet is what was written, byte for byte */
static void equal_login_accepted_packet(const LoginAcceptedPacket *read, const LoginAcceptedPacket *written) {
  for (size_t i = 0; i < 10; i++) { assert(read->accepted_session[i] == written->accepted_session[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->accepted_sequence_number[i] == written->accepted_sequence_number[i]); }
}

/* Login Accepted Packet: written and read back, then read and written back */
static void check_login_accepted_packet(void) {
  LoginAcceptedPacket sent;
  LoginAcceptedPacket got;
  uint8_t wire[30];
  uint8_t again[30];

  any_login_accepted_packet(&sent);
  assert(encode_login_accepted_packet(&sent, wire, 0) == 30);
  lies_login_accepted_packet(&sent, wire, 0);
  assert(decode_login_accepted_packet(&got, wire, 0) == 30);
  equal_login_accepted_packet(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_login_accepted_packet(&got, wire, 0) == 30);
  assert(encode_login_accepted_packet(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Rejected Packet: 1 byte ------------------------------------------- */

/* The SoupBinTCP server sends this packet in response to an invalid Login Request Packet from the client */
typedef struct {
  uint8_t reject_reason_code;  /* byte 0 */
} LoginRejectedPacket;

/* any Login Rejected Packet at all: every byte one the checker chooses */
static void any_login_rejected_packet(LoginRejectedPacket *record) {
  record->reject_reason_code = arbitrary();
}

/* Login Rejected Packet to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_login_rejected_packet(const LoginRejectedPacket *record, uint8_t *wire, size_t at) {
  wire[at++] = record->reject_reason_code;

  return at;
}

/* Login Rejected Packet off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_login_rejected_packet(LoginRejectedPacket *record, const uint8_t *wire, size_t at) {
  record->reject_reason_code = wire[at++];

  return at;
}

/* every field of Login Rejected Packet lies on the wire at its own offset */
static void lies_login_rejected_packet(const LoginRejectedPacket *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->reject_reason_code);
}

/* what was read of Login Rejected Packet is what was written, byte for byte */
static void equal_login_rejected_packet(const LoginRejectedPacket *read, const LoginRejectedPacket *written) {
  assert(read->reject_reason_code == written->reject_reason_code);
}

/* Login Rejected Packet: written and read back, then read and written back */
static void check_login_rejected_packet(void) {
  LoginRejectedPacket sent;
  LoginRejectedPacket got;
  uint8_t wire[1];
  uint8_t again[1];

  any_login_rejected_packet(&sent);
  assert(encode_login_rejected_packet(&sent, wire, 0) == 1);
  lies_login_rejected_packet(&sent, wire, 0);
  assert(decode_login_rejected_packet(&got, wire, 0) == 1);
  equal_login_rejected_packet(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_login_rejected_packet(&got, wire, 0) == 1);
  assert(encode_login_rejected_packet(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- Timestamp Seconds Message: 4 bytes -------------------------------------- */

/* Number of seconds since midnight of the start of the trading day. */
typedef struct {
  uint8_t second[4];  /* bytes 0 to 3 */
} TimestampSecondsMessage;

/* any Timestamp Seconds Message at all: every byte one the checker chooses */
static void any_timestamp_seconds_message(TimestampSecondsMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->second[i] = arbitrary(); }
}

/* Timestamp Seconds Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_timestamp_seconds_message(const TimestampSecondsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->second[i]; }

  return at;
}

/* Timestamp Seconds Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_timestamp_seconds_message(TimestampSecondsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->second[i] = wire[at++]; }

  return at;
}

/* every field of Timestamp Seconds Message lies on the wire at its own offset */
static void lies_timestamp_seconds_message(const TimestampSecondsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->second[i]); }
}

/* what was read of Timestamp Seconds Message is what was written, byte for byte */
static void equal_timestamp_seconds_message(const TimestampSecondsMessage *read, const TimestampSecondsMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->second[i] == written->second[i]); }
}

/* Timestamp Seconds Message: written and read back, then read and written back */
static void check_timestamp_seconds_message(void) {
  TimestampSecondsMessage sent;
  TimestampSecondsMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_timestamp_seconds_message(&sent);
  assert(encode_timestamp_seconds_message(&sent, wire, 0) == 4);
  lies_timestamp_seconds_message(&sent, wire, 0);
  assert(decode_timestamp_seconds_message(&got, wire, 0) == 4);
  equal_timestamp_seconds_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_timestamp_seconds_message(&got, wire, 0) == 4);
  assert(encode_timestamp_seconds_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Event Message: 29 bytes ------------------------------------------ */

/* Trading system event has been triggered. */
typedef struct {
  uint8_t nanoseconds[4];  /* bytes 0 to 3 */
  uint8_t group[20];       /* bytes 4 to 23 */
  uint8_t event_code;      /* byte 24 */
  uint8_t orderbook[4];    /* bytes 25 to 28 */
} SystemEventMessage;

/* any System Event Message at all: every byte one the checker chooses */
static void any_system_event_message(SystemEventMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->group[i] = arbitrary(); }
  record->event_code = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = arbitrary(); }
}

/* System Event Message to the wire: 29 bytes from at, returning where the next byte goes */
static size_t encode_system_event_message(const SystemEventMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->group[i]; }
  wire[at++] = record->event_code;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook[i]; }

  return at;
}

/* System Event Message off the wire: 29 bytes from at, returning where the next byte lies */
static size_t decode_system_event_message(SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->group[i] = wire[at++]; }
  record->event_code = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = wire[at++]; }

  return at;
}

/* every field of System Event Message lies on the wire at its own offset */
static void lies_system_event_message(const SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 4 + i] == record->group[i]); }
  assert(wire[at + 24] == record->event_code);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->orderbook[i]); }
}

/* what was read of System Event Message is what was written, byte for byte */
static void equal_system_event_message(const SystemEventMessage *read, const SystemEventMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->group[i] == written->group[i]); }
  assert(read->event_code == written->event_code);
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook[i] == written->orderbook[i]); }
}

/* System Event Message: written and read back, then read and written back */
static void check_system_event_message(void) {
  SystemEventMessage sent;
  SystemEventMessage got;
  uint8_t wire[29];
  uint8_t again[29];

  any_system_event_message(&sent);
  assert(encode_system_event_message(&sent, wire, 0) == 29);
  lies_system_event_message(&sent, wire, 0);
  assert(decode_system_event_message(&got, wire, 0) == 29);
  equal_system_event_message(&got, &sent);

  for (size_t i = 0; i < 29; i++) { wire[i] = arbitrary(); }
  assert(decode_system_event_message(&got, wire, 0) == 29);
  assert(encode_system_event_message(&got, again, 0) == 29);
  for (size_t i = 0; i < 29; i++) { assert(again[i] == wire[i]); }
}

/* ---- Price Tick Size Message: 16 bytes --------------------------------------- */

/* Price tick table for one or more Orderbooks. */
typedef struct {
  uint8_t nanoseconds[4];               /* bytes 0 to 3 */
  uint8_t price_tick_size_table_id[4];  /* bytes 4 to 7 */
  uint8_t price_tick_size[4];           /* bytes 8 to 11 */
  uint8_t price_start[4];               /* bytes 12 to 15 */
} PriceTickSizeMessage;

/* any Price Tick Size Message at all: every byte one the checker chooses */
static void any_price_tick_size_message(PriceTickSizeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_tick_size_table_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_tick_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_start[i] = arbitrary(); }
}

/* Price Tick Size Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_price_tick_size_message(const PriceTickSizeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_tick_size_table_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_tick_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_start[i]; }

  return at;
}

/* Price Tick Size Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_price_tick_size_message(PriceTickSizeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_tick_size_table_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_tick_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_start[i] = wire[at++]; }

  return at;
}

/* every field of Price Tick Size Message lies on the wire at its own offset */
static void lies_price_tick_size_message(const PriceTickSizeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->price_tick_size_table_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->price_tick_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->price_start[i]); }
}

/* what was read of Price Tick Size Message is what was written, byte for byte */
static void equal_price_tick_size_message(const PriceTickSizeMessage *read, const PriceTickSizeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_tick_size_table_id[i] == written->price_tick_size_table_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_tick_size[i] == written->price_tick_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_start[i] == written->price_start[i]); }
}

/* Price Tick Size Message: written and read back, then read and written back */
static void check_price_tick_size_message(void) {
  PriceTickSizeMessage sent;
  PriceTickSizeMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_price_tick_size_message(&sent);
  assert(encode_price_tick_size_message(&sent, wire, 0) == 16);
  lies_price_tick_size_message(&sent, wire, 0);
  assert(decode_price_tick_size_message(&got, wire, 0) == 16);
  equal_price_tick_size_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_price_tick_size_message(&got, wire, 0) == 16);
  assert(encode_price_tick_size_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quantity Tick Size Message: 24 bytes ------------------------------------ */

/* Quantity tick table for one or more Orderbooks. */
typedef struct {
  uint8_t nanoseconds[4];                  /* bytes 0 to 3 */
  uint8_t quantity_tick_size_table_id[4];  /* bytes 4 to 7 */
  uint8_t quantity_tick_size[8];           /* bytes 8 to 15 */
  uint8_t quantity_start[8];               /* bytes 16 to 23 */
} QuantityTickSizeMessage;

/* any Quantity Tick Size Message at all: every byte one the checker chooses */
static void any_quantity_tick_size_message(QuantityTickSizeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity_tick_size_table_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity_tick_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity_start[i] = arbitrary(); }
}

/* Quantity Tick Size Message to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_quantity_tick_size_message(const QuantityTickSizeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity_tick_size_table_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity_tick_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity_start[i]; }

  return at;
}

/* Quantity Tick Size Message off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_quantity_tick_size_message(QuantityTickSizeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity_tick_size_table_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity_tick_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity_start[i] = wire[at++]; }

  return at;
}

/* every field of Quantity Tick Size Message lies on the wire at its own offset */
static void lies_quantity_tick_size_message(const QuantityTickSizeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->quantity_tick_size_table_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->quantity_tick_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->quantity_start[i]); }
}

/* what was read of Quantity Tick Size Message is what was written, byte for byte */
static void equal_quantity_tick_size_message(const QuantityTickSizeMessage *read, const QuantityTickSizeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity_tick_size_table_id[i] == written->quantity_tick_size_table_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity_tick_size[i] == written->quantity_tick_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity_start[i] == written->quantity_start[i]); }
}

/* Quantity Tick Size Message: written and read back, then read and written back */
static void check_quantity_tick_size_message(void) {
  QuantityTickSizeMessage sent;
  QuantityTickSizeMessage got;
  uint8_t wire[24];
  uint8_t again[24];

  any_quantity_tick_size_message(&sent);
  assert(encode_quantity_tick_size_message(&sent, wire, 0) == 24);
  lies_quantity_tick_size_message(&sent, wire, 0);
  assert(decode_quantity_tick_size_message(&got, wire, 0) == 24);
  equal_quantity_tick_size_message(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_quantity_tick_size_message(&got, wire, 0) == 24);
  assert(encode_quantity_tick_size_message(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Orderbook Directory Message: 214 bytes ---------------------------------- */

/* Reference data for an Orderbook. */
typedef struct {
  uint8_t nanoseconds[4];                  /* bytes 0 to 3 */
  uint8_t orderbook[4];                    /* bytes 4 to 7 */
  uint8_t isin[12];                        /* bytes 8 to 19 */
  uint8_t sec_code[100];                   /* bytes 20 to 119 */
  uint8_t currency[3];                     /* bytes 120 to 122 */
  uint8_t group[20];                       /* bytes 123 to 142 */
  uint8_t minimum_quantity[8];             /* bytes 143 to 150 */
  uint8_t quantity_tick_size_table_id[4];  /* bytes 151 to 154 */
  uint8_t price_tick_size_table_id[4];     /* bytes 155 to 158 */
  uint8_t price_decimals[4];               /* bytes 159 to 162 */
  uint8_t delisting_or_maturity_date[4];   /* bytes 163 to 166 */
  uint8_t quotation_basis[10];             /* bytes 167 to 176 */
  uint8_t instrument[12];                  /* bytes 177 to 188 */
  uint8_t underlying_orderbook[4];         /* bytes 189 to 192 */
  uint8_t strike_price[4];                 /* bytes 193 to 196 */
  uint8_t strike_interval[4];              /* bytes 197 to 200 */
  uint8_t strike_price_decimal[4];         /* bytes 201 to 204 */
  uint8_t put_call;                        /* byte 205 */
  uint8_t yield_decimals[4];               /* bytes 206 to 209 */
  uint8_t open_interest[4];                /* bytes 210 to 213 */
} OrderbookDirectoryMessage;

/* any Orderbook Directory Message at all: every byte one the checker chooses */
static void any_orderbook_directory_message(OrderbookDirectoryMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 100; i++) { record->sec_code[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->group[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->minimum_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity_tick_size_table_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_tick_size_table_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_decimals[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->delisting_or_maturity_date[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->quotation_basis[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->underlying_orderbook[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_interval[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price_decimal[i] = arbitrary(); }
  record->put_call = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->yield_decimals[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->open_interest[i] = arbitrary(); }
}

/* Orderbook Directory Message to the wire: 214 bytes from at, returning where the next byte goes */
static size_t encode_orderbook_directory_message(const OrderbookDirectoryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 100; i++) { wire[at++] = record->sec_code[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->group[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->minimum_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity_tick_size_table_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_tick_size_table_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_decimals[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->delisting_or_maturity_date[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->quotation_basis[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->underlying_orderbook[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_interval[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price_decimal[i]; }
  wire[at++] = record->put_call;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->yield_decimals[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->open_interest[i]; }

  return at;
}

/* Orderbook Directory Message off the wire: 214 bytes from at, returning where the next byte lies */
static size_t decode_orderbook_directory_message(OrderbookDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 100; i++) { record->sec_code[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->group[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->minimum_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity_tick_size_table_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_tick_size_table_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_decimals[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->delisting_or_maturity_date[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->quotation_basis[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->underlying_orderbook[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_interval[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price_decimal[i] = wire[at++]; }
  record->put_call = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->yield_decimals[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->open_interest[i] = wire[at++]; }

  return at;
}

/* every field of Orderbook Directory Message lies on the wire at its own offset */
static void lies_orderbook_directory_message(const OrderbookDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->orderbook[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 8 + i] == record->isin[i]); }
  for (size_t i = 0; i < 100; i++) { assert(wire[at + 20 + i] == record->sec_code[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 120 + i] == record->currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 123 + i] == record->group[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 143 + i] == record->minimum_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 151 + i] == record->quantity_tick_size_table_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 155 + i] == record->price_tick_size_table_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 159 + i] == record->price_decimals[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 163 + i] == record->delisting_or_maturity_date[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 167 + i] == record->quotation_basis[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 177 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 189 + i] == record->underlying_orderbook[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 193 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 197 + i] == record->strike_interval[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 201 + i] == record->strike_price_decimal[i]); }
  assert(wire[at + 205] == record->put_call);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 206 + i] == record->yield_decimals[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 210 + i] == record->open_interest[i]); }
}

/* what was read of Orderbook Directory Message is what was written, byte for byte */
static void equal_orderbook_directory_message(const OrderbookDirectoryMessage *read, const OrderbookDirectoryMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook[i] == written->orderbook[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 100; i++) { assert(read->sec_code[i] == written->sec_code[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->group[i] == written->group[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->minimum_quantity[i] == written->minimum_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity_tick_size_table_id[i] == written->quantity_tick_size_table_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_tick_size_table_id[i] == written->price_tick_size_table_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_decimals[i] == written->price_decimals[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->delisting_or_maturity_date[i] == written->delisting_or_maturity_date[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->quotation_basis[i] == written->quotation_basis[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->underlying_orderbook[i] == written->underlying_orderbook[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_interval[i] == written->strike_interval[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price_decimal[i] == written->strike_price_decimal[i]); }
  assert(read->put_call == written->put_call);
  for (size_t i = 0; i < 4; i++) { assert(read->yield_decimals[i] == written->yield_decimals[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->open_interest[i] == written->open_interest[i]); }
}

/* Orderbook Directory Message: written and read back, then read and written back */
static void check_orderbook_directory_message(void) {
  OrderbookDirectoryMessage sent;
  OrderbookDirectoryMessage got;
  uint8_t wire[214];
  uint8_t again[214];

  any_orderbook_directory_message(&sent);
  assert(encode_orderbook_directory_message(&sent, wire, 0) == 214);
  lies_orderbook_directory_message(&sent, wire, 0);
  assert(decode_orderbook_directory_message(&got, wire, 0) == 214);
  equal_orderbook_directory_message(&got, &sent);

  for (size_t i = 0; i < 214; i++) { wire[i] = arbitrary(); }
  assert(decode_orderbook_directory_message(&got, wire, 0) == 214);
  assert(encode_orderbook_directory_message(&got, again, 0) == 214);
  for (size_t i = 0; i < 214; i++) { assert(again[i] == wire[i]); }
}

/* ---- Orderbook Trading Action Message: 10 bytes ------------------------------ */

/* Suspension/unsuspension of an Orderbook. */
typedef struct {
  uint8_t nanoseconds[4];         /* bytes 0 to 3 */
  uint8_t orderbook[4];           /* bytes 4 to 7 */
  uint8_t trading_state;          /* byte 8 */
  uint8_t trading_action_reason;  /* byte 9 */
} OrderbookTradingActionMessage;

/* any Orderbook Trading Action Message at all: every byte one the checker chooses */
static void any_orderbook_trading_action_message(OrderbookTradingActionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = arbitrary(); }
  record->trading_state = arbitrary();
  record->trading_action_reason = arbitrary();
}

/* Orderbook Trading Action Message to the wire: 10 bytes from at, returning where the next byte goes */
static size_t encode_orderbook_trading_action_message(const OrderbookTradingActionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook[i]; }
  wire[at++] = record->trading_state;
  wire[at++] = record->trading_action_reason;

  return at;
}

/* Orderbook Trading Action Message off the wire: 10 bytes from at, returning where the next byte lies */
static size_t decode_orderbook_trading_action_message(OrderbookTradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = wire[at++]; }
  record->trading_state = wire[at++];
  record->trading_action_reason = wire[at++];

  return at;
}

/* every field of Orderbook Trading Action Message lies on the wire at its own offset */
static void lies_orderbook_trading_action_message(const OrderbookTradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->orderbook[i]); }
  assert(wire[at + 8] == record->trading_state);
  assert(wire[at + 9] == record->trading_action_reason);
}

/* what was read of Orderbook Trading Action Message is what was written, byte for byte */
static void equal_orderbook_trading_action_message(const OrderbookTradingActionMessage *read, const OrderbookTradingActionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook[i] == written->orderbook[i]); }
  assert(read->trading_state == written->trading_state);
  assert(read->trading_action_reason == written->trading_action_reason);
}

/* Orderbook Trading Action Message: written and read back, then read and written back */
static void check_orderbook_trading_action_message(void) {
  OrderbookTradingActionMessage sent;
  OrderbookTradingActionMessage got;
  uint8_t wire[10];
  uint8_t again[10];

  any_orderbook_trading_action_message(&sent);
  assert(encode_orderbook_trading_action_message(&sent, wire, 0) == 10);
  lies_orderbook_trading_action_message(&sent, wire, 0);
  assert(decode_orderbook_trading_action_message(&got, wire, 0) == 10);
  equal_orderbook_trading_action_message(&got, &sent);

  for (size_t i = 0; i < 10; i++) { wire[i] = arbitrary(); }
  assert(decode_orderbook_trading_action_message(&got, wire, 0) == 10);
  assert(encode_orderbook_trading_action_message(&got, again, 0) == 10);
  for (size_t i = 0; i < 10; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 34 bytes ------------------------------------------------- */

/* A trade has occurred. */
typedef struct {
  uint8_t nanoseconds[4];        /* bytes 0 to 3 */
  uint8_t executed_quantity[8];  /* bytes 4 to 11 */
  uint8_t orderbook[4];          /* bytes 12 to 15 */
  uint8_t printable;             /* byte 16 */
  uint8_t execution_price[4];    /* bytes 17 to 20 */
  uint8_t match_number[8];       /* bytes 21 to 28 */
  uint8_t trade_indicator;       /* byte 29 */
  uint8_t execution_yield[4];    /* bytes 30 to 33 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = arbitrary(); }
  record->printable = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->execution_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = arbitrary(); }
  record->trade_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->execution_yield[i] = arbitrary(); }
}

/* Trade Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook[i]; }
  wire[at++] = record->printable;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_number[i]; }
  wire[at++] = record->trade_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_yield[i]; }

  return at;
}

/* Trade Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = wire[at++]; }
  record->printable = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->execution_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = wire[at++]; }
  record->trade_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->execution_yield[i] = wire[at++]; }

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->orderbook[i]); }
  assert(wire[at + 16] == record->printable);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->execution_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->match_number[i]); }
  assert(wire[at + 29] == record->trade_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->execution_yield[i]); }
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook[i] == written->orderbook[i]); }
  assert(read->printable == written->printable);
  for (size_t i = 0; i < 4; i++) { assert(read->execution_price[i] == written->execution_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_number[i] == written->match_number[i]); }
  assert(read->trade_indicator == written->trade_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->execution_yield[i] == written->execution_yield[i]); }
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 34);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 34);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 34);
  assert(encode_trade_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Best Bid Offer Message: 32 bytes ---------------------------------------- */

/* The top-of-book has changed for an Orderbook. */
typedef struct {
  uint8_t nanoseconds[4];      /* bytes 0 to 3 */
  uint8_t orderbook[4];        /* bytes 4 to 7 */
  uint8_t best_bid[4];         /* bytes 8 to 11 */
  uint8_t best_bid_size[8];    /* bytes 12 to 19 */
  uint8_t best_offer[4];       /* bytes 20 to 23 */
  uint8_t best_offer_size[8];  /* bytes 24 to 31 */
} BestBidOfferMessage;

/* any Best Bid Offer Message at all: every byte one the checker chooses */
static void any_best_bid_offer_message(BestBidOfferMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_bid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_offer[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_offer_size[i] = arbitrary(); }
}

/* Best Bid Offer Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_best_bid_offer_message(const BestBidOfferMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_bid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_bid_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_offer[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_offer_size[i]; }

  return at;
}

/* Best Bid Offer Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_best_bid_offer_message(BestBidOfferMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_bid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_offer[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_offer_size[i] = wire[at++]; }

  return at;
}

/* every field of Best Bid Offer Message lies on the wire at its own offset */
static void lies_best_bid_offer_message(const BestBidOfferMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->orderbook[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->best_bid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->best_bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->best_offer[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->best_offer_size[i]); }
}

/* what was read of Best Bid Offer Message is what was written, byte for byte */
static void equal_best_bid_offer_message(const BestBidOfferMessage *read, const BestBidOfferMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook[i] == written->orderbook[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_bid[i] == written->best_bid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_bid_size[i] == written->best_bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_offer[i] == written->best_offer[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_offer_size[i] == written->best_offer_size[i]); }
}

/* Best Bid Offer Message: written and read back, then read and written back */
static void check_best_bid_offer_message(void) {
  BestBidOfferMessage sent;
  BestBidOfferMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_best_bid_offer_message(&sent);
  assert(encode_best_bid_offer_message(&sent, wire, 0) == 32);
  lies_best_bid_offer_message(&sent, wire, 0);
  assert(decode_best_bid_offer_message(&got, wire, 0) == 32);
  equal_best_bid_offer_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_best_bid_offer_message(&got, wire, 0) == 32);
  assert(encode_best_bid_offer_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Orderbook Price Message: 14 bytes --------------------------------------- */

/* A reference/close/settlement price has changed for a book. */
typedef struct {
  uint8_t nanoseconds[4];          /* bytes 0 to 3 */
  uint8_t orderbook[4];            /* bytes 4 to 7 */
  uint8_t price[4];                /* bytes 8 to 11 */
  uint8_t price_type;              /* byte 12 */
  uint8_t orderbook_price_reason;  /* byte 13 */
} OrderbookPriceMessage;

/* any Orderbook Price Message at all: every byte one the checker chooses */
static void any_orderbook_price_message(OrderbookPriceMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  record->price_type = arbitrary();
  record->orderbook_price_reason = arbitrary();
}

/* Orderbook Price Message to the wire: 14 bytes from at, returning where the next byte goes */
static size_t encode_orderbook_price_message(const OrderbookPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->price_type;
  wire[at++] = record->orderbook_price_reason;

  return at;
}

/* Orderbook Price Message off the wire: 14 bytes from at, returning where the next byte lies */
static size_t decode_orderbook_price_message(OrderbookPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  record->price_type = wire[at++];
  record->orderbook_price_reason = wire[at++];

  return at;
}

/* every field of Orderbook Price Message lies on the wire at its own offset */
static void lies_orderbook_price_message(const OrderbookPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->orderbook[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->price[i]); }
  assert(wire[at + 12] == record->price_type);
  assert(wire[at + 13] == record->orderbook_price_reason);
}

/* what was read of Orderbook Price Message is what was written, byte for byte */
static void equal_orderbook_price_message(const OrderbookPriceMessage *read, const OrderbookPriceMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook[i] == written->orderbook[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->price_type == written->price_type);
  assert(read->orderbook_price_reason == written->orderbook_price_reason);
}

/* Orderbook Price Message: written and read back, then read and written back */
static void check_orderbook_price_message(void) {
  OrderbookPriceMessage sent;
  OrderbookPriceMessage got;
  uint8_t wire[14];
  uint8_t again[14];

  any_orderbook_price_message(&sent);
  assert(encode_orderbook_price_message(&sent, wire, 0) == 14);
  lies_orderbook_price_message(&sent, wire, 0);
  assert(decode_orderbook_price_message(&got, wire, 0) == 14);
  equal_orderbook_price_message(&got, &sent);

  for (size_t i = 0; i < 14; i++) { wire[i] = arbitrary(); }
  assert(decode_orderbook_price_message(&got, wire, 0) == 14);
  assert(encode_orderbook_price_message(&got, again, 0) == 14);
  for (size_t i = 0; i < 14; i++) { assert(again[i] == wire[i]); }
}

/* ---- Index Member Directory Message: 16 bytes -------------------------------- */

/* Provides a member of an Index. */
typedef struct {
  uint8_t nanoseconds[4];       /* bytes 0 to 3 */
  uint8_t index_orderbook[4];   /* bytes 4 to 7 */
  uint8_t member_orderbook[4];  /* bytes 8 to 11 */
  uint8_t weight[4];            /* bytes 12 to 15 */
} IndexMemberDirectoryMessage;

/* any Index Member Directory Message at all: every byte one the checker chooses */
static void any_index_member_directory_message(IndexMemberDirectoryMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->index_orderbook[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->member_orderbook[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->weight[i] = arbitrary(); }
}

/* Index Member Directory Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_index_member_directory_message(const IndexMemberDirectoryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->index_orderbook[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->member_orderbook[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->weight[i]; }

  return at;
}

/* Index Member Directory Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_index_member_directory_message(IndexMemberDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->index_orderbook[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->member_orderbook[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->weight[i] = wire[at++]; }

  return at;
}

/* every field of Index Member Directory Message lies on the wire at its own offset */
static void lies_index_member_directory_message(const IndexMemberDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->index_orderbook[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->member_orderbook[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->weight[i]); }
}

/* what was read of Index Member Directory Message is what was written, byte for byte */
static void equal_index_member_directory_message(const IndexMemberDirectoryMessage *read, const IndexMemberDirectoryMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->index_orderbook[i] == written->index_orderbook[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->member_orderbook[i] == written->member_orderbook[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->weight[i] == written->weight[i]); }
}

/* Index Member Directory Message: written and read back, then read and written back */
static void check_index_member_directory_message(void) {
  IndexMemberDirectoryMessage sent;
  IndexMemberDirectoryMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_index_member_directory_message(&sent);
  assert(encode_index_member_directory_message(&sent, wire, 0) == 16);
  lies_index_member_directory_message(&sent, wire, 0);
  assert(decode_index_member_directory_message(&got, wire, 0) == 16);
  equal_index_member_directory_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_index_member_directory_message(&got, wire, 0) == 16);
  assert(encode_index_member_directory_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Index Value Message: 16 bytes ------------------------------------------- */

/* The value of an Index has been updated. */
typedef struct {
  uint8_t nanoseconds[4];  /* bytes 0 to 3 */
  uint8_t orderbook[4];    /* bytes 4 to 7 */
  uint8_t value[8];        /* bytes 8 to 15 */
} IndexValueMessage;

/* any Index Value Message at all: every byte one the checker chooses */
static void any_index_value_message(IndexValueMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->value[i] = arbitrary(); }
}

/* Index Value Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_index_value_message(const IndexValueMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->value[i]; }

  return at;
}

/* Index Value Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_index_value_message(IndexValueMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->orderbook[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->value[i] = wire[at++]; }

  return at;
}

/* every field of Index Value Message lies on the wire at its own offset */
static void lies_index_value_message(const IndexValueMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->orderbook[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->value[i]); }
}

/* what was read of Index Value Message is what was written, byte for byte */
static void equal_index_value_message(const IndexValueMessage *read, const IndexValueMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook[i] == written->orderbook[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->value[i] == written->value[i]); }
}

/* Index Value Message: written and read back, then read and written back */
static void check_index_value_message(void) {
  IndexValueMessage sent;
  IndexValueMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_index_value_message(&sent);
  assert(encode_index_value_message(&sent, wire, 0) == 16);
  lies_index_value_message(&sent, wire, 0);
  assert(decode_index_value_message(&got, wire, 0) == 16);
  equal_index_value_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_index_value_message(&got, wire, 0) == 16);
  assert(encode_index_value_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_server_packet_header();
  check_login_accepted_packet();
  check_login_rejected_packet();
  check_timestamp_seconds_message();
  check_system_event_message();
  check_price_tick_size_message();
  check_quantity_tick_size_message();
  check_orderbook_directory_message();
  check_orderbook_trading_action_message();
  check_trade_message();
  check_best_bid_offer_message();
  check_orderbook_price_message();
  check_index_member_directory_message();
  check_index_value_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
