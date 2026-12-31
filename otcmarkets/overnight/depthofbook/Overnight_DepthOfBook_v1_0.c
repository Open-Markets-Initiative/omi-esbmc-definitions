// otcmarkets/overnight/depthofbook/Overnight_DepthOfBook_v1_0.c
/*
 * OTC Markets Group OTC Depth of Book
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
 *   - the dispatch that chooses a message by its type
 *   - a run counted by a field
 *   - the flags of a bit set, which is kept as the whole bytes they share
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

/* ---- Packet Header: 12 bytes ------------------------------------------------- */

typedef struct {
  uint8_t packet_size[2];   /* bytes 0 to 1 */
  uint8_t seq_num[4];       /* bytes 2 to 5 */
  uint8_t packet_flag;      /* byte 6 */
  uint8_t message_count;    /* byte 7 */
  uint8_t packet_milli[4];  /* bytes 8 to 11 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->packet_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  record->packet_flag = arbitrary();
  record->message_count = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->packet_milli[i] = arbitrary(); }
}

/* Packet Header to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->packet_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  wire[at++] = record->packet_flag;
  wire[at++] = record->message_count;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->packet_milli[i]; }

  return at;
}

/* Packet Header off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->packet_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  record->packet_flag = wire[at++];
  record->message_count = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->packet_milli[i] = wire[at++]; }

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->packet_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->seq_num[i]); }
  assert(wire[at + 6] == record->packet_flag);
  assert(wire[at + 7] == record->message_count);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->packet_milli[i]); }
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->packet_size[i] == written->packet_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  assert(read->packet_flag == written->packet_flag);
  assert(read->message_count == written->message_count);
  for (size_t i = 0; i < 4; i++) { assert(read->packet_milli[i] == written->packet_milli[i]); }
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[12];
  uint8_t again[12];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 12);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 12);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 12);
  assert(encode_packet_header(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 3 bytes ------------------------------------------------- */

/* Otc Udp Message Header */
typedef struct {
  uint8_t message_size[2];  /* bytes 0 to 1 */
  uint8_t message_type;     /* byte 2 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->message_size[i] = arbitrary(); }
  record->message_type = arbitrary();
}

/* Message Header to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_size[i]; }
  wire[at++] = record->message_type;

  return at;
}

/* Message Header off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->message_size[i] = wire[at++]; }
  record->message_type = wire[at++];

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->message_size[i]); }
  assert(wire[at + 2] == record->message_type);
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->message_size[i] == written->message_size[i]); }
  assert(read->message_type == written->message_type);
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[3];
  uint8_t again[3];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 3);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 3);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 3);
  assert(encode_message_header(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Start Of Spin Message: 13 bytes ----------------------------------------- */

/* After a Spin Response Message, with status 'S', this message appears on all channels and indicates the beginning of a spin message cycle. */
typedef struct {
  uint8_t spin_type;                 /* byte 0 */
  uint8_t spin_start_time_milli[8];  /* bytes 1 to 8 */
  uint8_t spin_last_seq_num[4];      /* bytes 9 to 12 */
} StartOfSpinMessage;

/* any Start Of Spin Message at all: every byte one the checker chooses */
static void any_start_of_spin_message(StartOfSpinMessage *record) {
  record->spin_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->spin_start_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->spin_last_seq_num[i] = arbitrary(); }
}

/* Start Of Spin Message to the wire: 13 bytes from at, returning where the next byte goes */
static size_t encode_start_of_spin_message(const StartOfSpinMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->spin_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->spin_start_time_milli[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->spin_last_seq_num[i]; }

  return at;
}

/* Start Of Spin Message off the wire: 13 bytes from at, returning where the next byte lies */
static size_t decode_start_of_spin_message(StartOfSpinMessage *record, const uint8_t *wire, size_t at) {
  record->spin_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->spin_start_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->spin_last_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of Start Of Spin Message lies on the wire at its own offset */
static void lies_start_of_spin_message(const StartOfSpinMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->spin_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 1 + i] == record->spin_start_time_milli[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 9 + i] == record->spin_last_seq_num[i]); }
}

/* what was read of Start Of Spin Message is what was written, byte for byte */
static void equal_start_of_spin_message(const StartOfSpinMessage *read, const StartOfSpinMessage *written) {
  assert(read->spin_type == written->spin_type);
  for (size_t i = 0; i < 8; i++) { assert(read->spin_start_time_milli[i] == written->spin_start_time_milli[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->spin_last_seq_num[i] == written->spin_last_seq_num[i]); }
}

/* Start Of Spin Message: written and read back, then read and written back */
static void check_start_of_spin_message(void) {
  StartOfSpinMessage sent;
  StartOfSpinMessage got;
  uint8_t wire[13];
  uint8_t again[13];

  any_start_of_spin_message(&sent);
  assert(encode_start_of_spin_message(&sent, wire, 0) == 13);
  lies_start_of_spin_message(&sent, wire, 0);
  assert(decode_start_of_spin_message(&got, wire, 0) == 13);
  equal_start_of_spin_message(&got, &sent);

  for (size_t i = 0; i < 13; i++) { wire[i] = arbitrary(); }
  assert(decode_start_of_spin_message(&got, wire, 0) == 13);
  assert(encode_start_of_spin_message(&got, again, 0) == 13);
  for (size_t i = 0; i < 13; i++) { assert(again[i] == wire[i]); }
}

/* ---- End Of Spin Message: 17 bytes ------------------------------------------- */

/* This message appears on all channels and indicates the end of a spin message cycle. It will be followed by a Spin Response Message, with status 'E'. */
typedef struct {
  uint8_t spin_type;               /* byte 0 */
  uint8_t spin_msg_ct[4];          /* bytes 1 to 4 */
  uint8_t spin_end_time_milli[8];  /* bytes 5 to 12 */
  uint8_t spin_last_seq_num[4];    /* bytes 13 to 16 */
} EndOfSpinMessage;

/* any End Of Spin Message at all: every byte one the checker chooses */
static void any_end_of_spin_message(EndOfSpinMessage *record) {
  record->spin_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->spin_msg_ct[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->spin_end_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->spin_last_seq_num[i] = arbitrary(); }
}

/* End Of Spin Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_end_of_spin_message(const EndOfSpinMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->spin_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->spin_msg_ct[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->spin_end_time_milli[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->spin_last_seq_num[i]; }

  return at;
}

/* End Of Spin Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_end_of_spin_message(EndOfSpinMessage *record, const uint8_t *wire, size_t at) {
  record->spin_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->spin_msg_ct[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->spin_end_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->spin_last_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of End Of Spin Message lies on the wire at its own offset */
static void lies_end_of_spin_message(const EndOfSpinMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->spin_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->spin_msg_ct[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 5 + i] == record->spin_end_time_milli[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 13 + i] == record->spin_last_seq_num[i]); }
}

/* what was read of End Of Spin Message is what was written, byte for byte */
static void equal_end_of_spin_message(const EndOfSpinMessage *read, const EndOfSpinMessage *written) {
  assert(read->spin_type == written->spin_type);
  for (size_t i = 0; i < 4; i++) { assert(read->spin_msg_ct[i] == written->spin_msg_ct[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->spin_end_time_milli[i] == written->spin_end_time_milli[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->spin_last_seq_num[i] == written->spin_last_seq_num[i]); }
}

/* End Of Spin Message: written and read back, then read and written back */
static void check_end_of_spin_message(void) {
  EndOfSpinMessage sent;
  EndOfSpinMessage got;
  uint8_t wire[17];
  uint8_t again[17];

  any_end_of_spin_message(&sent);
  assert(encode_end_of_spin_message(&sent, wire, 0) == 17);
  lies_end_of_spin_message(&sent, wire, 0);
  assert(decode_end_of_spin_message(&got, wire, 0) == 17);
  equal_end_of_spin_message(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_end_of_spin_message(&got, wire, 0) == 17);
  assert(encode_end_of_spin_message(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trading Session Message: 9 bytes ---------------------------------------- */

/* This message appears on all channels and is sent out at the start of each Overnight OTC IDQS trading session: Order Acceptance at 7:00 PM, Market Open at 8:00 PM, Market Close at 7:45 AM. The message can also be sent mid-day if a technical outage caused a temporary closure of the market. */
typedef struct {
  uint8_t session_time[8];  /* bytes 0 to 7 */
  uint8_t trading_session;  /* byte 8 */
} TradingSessionMessage;

/* any Trading Session Message at all: every byte one the checker chooses */
static void any_trading_session_message(TradingSessionMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->session_time[i] = arbitrary(); }
  record->trading_session = arbitrary();
}

/* Trading Session Message to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_trading_session_message(const TradingSessionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->session_time[i]; }
  wire[at++] = record->trading_session;

  return at;
}

/* Trading Session Message off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_trading_session_message(TradingSessionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->session_time[i] = wire[at++]; }
  record->trading_session = wire[at++];

  return at;
}

/* every field of Trading Session Message lies on the wire at its own offset */
static void lies_trading_session_message(const TradingSessionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->session_time[i]); }
  assert(wire[at + 8] == record->trading_session);
}

/* what was read of Trading Session Message is what was written, byte for byte */
static void equal_trading_session_message(const TradingSessionMessage *read, const TradingSessionMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->session_time[i] == written->session_time[i]); }
  assert(read->trading_session == written->trading_session);
}

/* Trading Session Message: written and read back, then read and written back */
static void check_trading_session_message(void) {
  TradingSessionMessage sent;
  TradingSessionMessage got;
  uint8_t wire[9];
  uint8_t again[9];

  any_trading_session_message(&sent);
  assert(encode_trading_session_message(&sent, wire, 0) == 9);
  lies_trading_session_message(&sent, wire, 0);
  assert(decode_trading_session_message(&got, wire, 0) == 9);
  equal_trading_session_message(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_trading_session_message(&got, wire, 0) == 9);
  assert(encode_trading_session_message(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Message: 33 bytes ---------------------------------------------- */

/* The Security Message appears on all channels and provides basic security attribute information for all OTC equity securities. */
typedef struct {
  uint8_t symbol[14];            /* bytes 0 to 13 */
  uint8_t last_update_milli[8];  /* bytes 14 to 21 */
  uint8_t security_action;       /* byte 22 */
  uint8_t asset_class;           /* byte 23 */
  uint8_t security_id[4];        /* bytes 24 to 27 */
  uint8_t security_flags[2];     /* bytes 28 to 29 */
  uint8_t tier;                  /* byte 30 */
  uint8_t reporting_status;      /* byte 31 */
  uint8_t security_status;       /* byte 32 */
} SecurityMessage;

/* any Security Message at all: every byte one the checker chooses */
static void any_security_message(SecurityMessage *record) {
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_update_milli[i] = arbitrary(); }
  record->security_action = arbitrary();
  record->asset_class = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->security_flags[i] = arbitrary(); }
  record->tier = arbitrary();
  record->reporting_status = arbitrary();
  record->security_status = arbitrary();
}

/* Security Message to the wire: 33 bytes from at, returning where the next byte goes */
static size_t encode_security_message(const SecurityMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_update_milli[i]; }
  wire[at++] = record->security_action;
  wire[at++] = record->asset_class;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_flags[i]; }
  wire[at++] = record->tier;
  wire[at++] = record->reporting_status;
  wire[at++] = record->security_status;

  return at;
}

/* Security Message off the wire: 33 bytes from at, returning where the next byte lies */
static size_t decode_security_message(SecurityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_update_milli[i] = wire[at++]; }
  record->security_action = wire[at++];
  record->asset_class = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->security_flags[i] = wire[at++]; }
  record->tier = wire[at++];
  record->reporting_status = wire[at++];
  record->security_status = wire[at++];

  return at;
}

/* every field of Security Message lies on the wire at its own offset */
static void lies_security_message(const SecurityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 0 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->last_update_milli[i]); }
  assert(wire[at + 22] == record->security_action);
  assert(wire[at + 23] == record->asset_class);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 28 + i] == record->security_flags[i]); }
  assert(wire[at + 30] == record->tier);
  assert(wire[at + 31] == record->reporting_status);
  assert(wire[at + 32] == record->security_status);
}

/* what was read of Security Message is what was written, byte for byte */
static void equal_security_message(const SecurityMessage *read, const SecurityMessage *written) {
  for (size_t i = 0; i < 14; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_update_milli[i] == written->last_update_milli[i]); }
  assert(read->security_action == written->security_action);
  assert(read->asset_class == written->asset_class);
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->security_flags[i] == written->security_flags[i]); }
  assert(read->tier == written->tier);
  assert(read->reporting_status == written->reporting_status);
  assert(read->security_status == written->security_status);
}

/* Security Message: written and read back, then read and written back */
static void check_security_message(void) {
  SecurityMessage sent;
  SecurityMessage got;
  uint8_t wire[33];
  uint8_t again[33];

  any_security_message(&sent);
  assert(encode_security_message(&sent, wire, 0) == 33);
  lies_security_message(&sent, wire, 0);
  assert(decode_security_message(&got, wire, 0) == 33);
  equal_security_message(&got, &sent);

  for (size_t i = 0; i < 33; i++) { wire[i] = arbitrary(); }
  assert(decode_security_message(&got, wire, 0) == 33);
  assert(encode_security_message(&got, again, 0) == 33);
  for (size_t i = 0; i < 33; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Add Message: 52 bytes --------------------------------------------- */

/* This message appears on the DOB channel. Indicates a new order added to the book. */
typedef struct {
  uint8_t time[4];         /* bytes 0 to 3 */
  uint8_t order_id[14];    /* bytes 4 to 17 */
  uint8_t side_indicator;  /* byte 18 */
  uint8_t quantity[4];     /* bytes 19 to 22 */
  uint8_t symbol[14];      /* bytes 23 to 36 */
  uint8_t price[8];        /* bytes 37 to 44 */
  uint8_t firm_id[4];      /* bytes 45 to 48 */
  uint8_t unsolicited;     /* byte 49 */
  uint8_t order_flags[2];  /* bytes 50 to 51 */
} OrderAddMessage;

/* any Order Add Message at all: every byte one the checker chooses */
static void any_order_add_message(OrderAddMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->order_id[i] = arbitrary(); }
  record->side_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->firm_id[i] = arbitrary(); }
  record->unsolicited = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->order_flags[i] = arbitrary(); }
}

/* Order Add Message to the wire: 52 bytes from at, returning where the next byte goes */
static size_t encode_order_add_message(const OrderAddMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->order_id[i]; }
  wire[at++] = record->side_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->firm_id[i]; }
  wire[at++] = record->unsolicited;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_flags[i]; }

  return at;
}

/* Order Add Message off the wire: 52 bytes from at, returning where the next byte lies */
static size_t decode_order_add_message(OrderAddMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->order_id[i] = wire[at++]; }
  record->side_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->firm_id[i] = wire[at++]; }
  record->unsolicited = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->order_flags[i] = wire[at++]; }

  return at;
}

/* every field of Order Add Message lies on the wire at its own offset */
static void lies_order_add_message(const OrderAddMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->time[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  assert(wire[at + 18] == record->side_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 19 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 23 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 37 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 45 + i] == record->firm_id[i]); }
  assert(wire[at + 49] == record->unsolicited);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 50 + i] == record->order_flags[i]); }
}

/* what was read of Order Add Message is what was written, byte for byte */
static void equal_order_add_message(const OrderAddMessage *read, const OrderAddMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->order_id[i] == written->order_id[i]); }
  assert(read->side_indicator == written->side_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  assert(read->unsolicited == written->unsolicited);
  for (size_t i = 0; i < 2; i++) { assert(read->order_flags[i] == written->order_flags[i]); }
}

/* Order Add Message: written and read back, then read and written back */
static void check_order_add_message(void) {
  OrderAddMessage sent;
  OrderAddMessage got;
  uint8_t wire[52];
  uint8_t again[52];

  any_order_add_message(&sent);
  assert(encode_order_add_message(&sent, wire, 0) == 52);
  lies_order_add_message(&sent, wire, 0);
  assert(decode_order_add_message(&got, wire, 0) == 52);
  equal_order_add_message(&got, &sent);

  for (size_t i = 0; i < 52; i++) { wire[i] = arbitrary(); }
  assert(decode_order_add_message(&got, wire, 0) == 52);
  assert(encode_order_add_message(&got, again, 0) == 52);
  for (size_t i = 0; i < 52; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Update Message: 32 bytes ------------------------------------------ */

/* This message appears on the DOB channel. Indicates an existing order has been modified. */
typedef struct {
  uint8_t time[4];         /* bytes 0 to 3 */
  uint8_t order_id[14];    /* bytes 4 to 17 */
  uint8_t quantity[4];     /* bytes 18 to 21 */
  uint8_t price[8];        /* bytes 22 to 29 */
  uint8_t order_flags[2];  /* bytes 30 to 31 */
} OrderUpdateMessage;

/* any Order Update Message at all: every byte one the checker chooses */
static void any_order_update_message(OrderUpdateMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->order_flags[i] = arbitrary(); }
}

/* Order Update Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_order_update_message(const OrderUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_flags[i]; }

  return at;
}

/* Order Update Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_order_update_message(OrderUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->order_flags[i] = wire[at++]; }

  return at;
}

/* every field of Order Update Message lies on the wire at its own offset */
static void lies_order_update_message(const OrderUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->time[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->order_flags[i]); }
}

/* what was read of Order Update Message is what was written, byte for byte */
static void equal_order_update_message(const OrderUpdateMessage *read, const OrderUpdateMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->order_flags[i] == written->order_flags[i]); }
}

/* Order Update Message: written and read back, then read and written back */
static void check_order_update_message(void) {
  OrderUpdateMessage sent;
  OrderUpdateMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_order_update_message(&sent);
  assert(encode_order_update_message(&sent, wire, 0) == 32);
  lies_order_update_message(&sent, wire, 0);
  assert(decode_order_update_message(&got, wire, 0) == 32);
  equal_order_update_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_order_update_message(&got, wire, 0) == 32);
  assert(encode_order_update_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Delete Message: 18 bytes ------------------------------------------ */

/* This message appears on the DOB channel. Indicates an existing order has been deleted from the book. */
typedef struct {
  uint8_t time[4];       /* bytes 0 to 3 */
  uint8_t order_id[14];  /* bytes 4 to 17 */
} OrderDeleteMessage;

/* any Order Delete Message at all: every byte one the checker chooses */
static void any_order_delete_message(OrderDeleteMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->order_id[i] = arbitrary(); }
}

/* Order Delete Message to the wire: 18 bytes from at, returning where the next byte goes */
static size_t encode_order_delete_message(const OrderDeleteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->order_id[i]; }

  return at;
}

/* Order Delete Message off the wire: 18 bytes from at, returning where the next byte lies */
static size_t decode_order_delete_message(OrderDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->order_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Delete Message lies on the wire at its own offset */
static void lies_order_delete_message(const OrderDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->time[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
}

/* what was read of Order Delete Message is what was written, byte for byte */
static void equal_order_delete_message(const OrderDeleteMessage *read, const OrderDeleteMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->order_id[i] == written->order_id[i]); }
}

/* Order Delete Message: written and read back, then read and written back */
static void check_order_delete_message(void) {
  OrderDeleteMessage sent;
  OrderDeleteMessage got;
  uint8_t wire[18];
  uint8_t again[18];

  any_order_delete_message(&sent);
  assert(encode_order_delete_message(&sent, wire, 0) == 18);
  lies_order_delete_message(&sent, wire, 0);
  assert(decode_order_delete_message(&got, wire, 0) == 18);
  equal_order_delete_message(&got, &sent);

  for (size_t i = 0; i < 18; i++) { wire[i] = arbitrary(); }
  assert(decode_order_delete_message(&got, wire, 0) == 18);
  assert(encode_order_delete_message(&got, again, 0) == 18);
  for (size_t i = 0; i < 18; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Execution Message: 34 bytes --------------------------------------- */

/* This message appears on the DOB channel. An Order Executed message will be published when all or some of the displayed quantity of a previously published order executes at the published price. */
typedef struct {
  uint8_t time[4];                /* bytes 0 to 3 */
  uint8_t order_id[14];           /* bytes 4 to 17 */
  uint8_t executed_quantity[4];   /* bytes 18 to 21 */
  uint8_t remaining_quantity[4];  /* bytes 22 to 25 */
  uint8_t execution_id[8];        /* bytes 26 to 33 */
} OrderExecutionMessage;

/* any Order Execution Message at all: every byte one the checker chooses */
static void any_order_execution_message(OrderExecutionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->remaining_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = arbitrary(); }
}

/* Order Execution Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_order_execution_message(const OrderExecutionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->remaining_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_id[i]; }

  return at;
}

/* Order Execution Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_order_execution_message(OrderExecutionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->remaining_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Execution Message lies on the wire at its own offset */
static void lies_order_execution_message(const OrderExecutionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->time[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->remaining_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->execution_id[i]); }
}

/* what was read of Order Execution Message is what was written, byte for byte */
static void equal_order_execution_message(const OrderExecutionMessage *read, const OrderExecutionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->remaining_quantity[i] == written->remaining_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->execution_id[i] == written->execution_id[i]); }
}

/* Order Execution Message: written and read back, then read and written back */
static void check_order_execution_message(void) {
  OrderExecutionMessage sent;
  OrderExecutionMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_order_execution_message(&sent);
  assert(encode_order_execution_message(&sent, wire, 0) == 34);
  lies_order_execution_message(&sent, wire, 0);
  assert(decode_order_execution_message(&got, wire, 0) == 34);
  equal_order_execution_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_order_execution_message(&got, wire, 0) == 34);
  assert(encode_order_execution_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Execution With Price Message: 42 bytes ---------------------------- */

/* This message appears on the DOB channel. An Order Executed with Price message will be published when all or some of the displayed quantity of a previously published order executes at a price different than the published price. */
typedef struct {
  uint8_t time[4];                /* bytes 0 to 3 */
  uint8_t order_id[14];           /* bytes 4 to 17 */
  uint8_t executed_quantity[4];   /* bytes 18 to 21 */
  uint8_t remaining_quantity[4];  /* bytes 22 to 25 */
  uint8_t execution_id[8];        /* bytes 26 to 33 */
  uint8_t price[8];               /* bytes 34 to 41 */
} OrderExecutionWithPriceMessage;

/* any Order Execution With Price Message at all: every byte one the checker chooses */
static void any_order_execution_with_price_message(OrderExecutionWithPriceMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->remaining_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
}

/* Order Execution With Price Message to the wire: 42 bytes from at, returning where the next byte goes */
static size_t encode_order_execution_with_price_message(const OrderExecutionWithPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->remaining_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }

  return at;
}

/* Order Execution With Price Message off the wire: 42 bytes from at, returning where the next byte lies */
static size_t decode_order_execution_with_price_message(OrderExecutionWithPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->remaining_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }

  return at;
}

/* every field of Order Execution With Price Message lies on the wire at its own offset */
static void lies_order_execution_with_price_message(const OrderExecutionWithPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->time[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->remaining_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->execution_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->price[i]); }
}

/* what was read of Order Execution With Price Message is what was written, byte for byte */
static void equal_order_execution_with_price_message(const OrderExecutionWithPriceMessage *read, const OrderExecutionWithPriceMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->remaining_quantity[i] == written->remaining_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->execution_id[i] == written->execution_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
}

/* Order Execution With Price Message: written and read back, then read and written back */
static void check_order_execution_with_price_message(void) {
  OrderExecutionWithPriceMessage sent;
  OrderExecutionWithPriceMessage got;
  uint8_t wire[42];
  uint8_t again[42];

  any_order_execution_with_price_message(&sent);
  assert(encode_order_execution_with_price_message(&sent, wire, 0) == 42);
  lies_order_execution_with_price_message(&sent, wire, 0);
  assert(decode_order_execution_with_price_message(&got, wire, 0) == 42);
  equal_order_execution_with_price_message(&got, &sent);

  for (size_t i = 0; i < 42; i++) { wire[i] = arbitrary(); }
  assert(decode_order_execution_with_price_message(&got, wire, 0) == 42);
  assert(encode_order_execution_with_price_message(&got, again, 0) == 42);
  for (size_t i = 0; i < 42; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 47 bytes ------------------------------------------------- */

/* This message appears on the DOB channel. A Trade message will be published when non-displayed quantity of a previously published reserve order executes or when an order executes that is less than Min Quote Size and does not currently have an active Order Add message. */
typedef struct {
  uint8_t time[4];                    /* bytes 0 to 3 */
  uint8_t side_indicator;             /* byte 4 */
  uint8_t quantity[4];                /* bytes 5 to 8 */
  uint8_t symbol[14];                 /* bytes 9 to 22 */
  uint8_t price[8];                   /* bytes 23 to 30 */
  uint8_t execution_id[8];            /* bytes 31 to 38 */
  uint8_t reserved_binary_long_8[8];  /* bytes 39 to 46 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = arbitrary(); }
  record->side_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_binary_long_8[i] = arbitrary(); }
}

/* Trade Message to the wire: 47 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->time[i]; }
  wire[at++] = record->side_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_binary_long_8[i]; }

  return at;
}

/* Trade Message off the wire: 47 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = wire[at++]; }
  record->side_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_binary_long_8[i] = wire[at++]; }

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->time[i]); }
  assert(wire[at + 4] == record->side_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 9 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 23 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 31 + i] == record->execution_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 39 + i] == record->reserved_binary_long_8[i]); }
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->time[i] == written->time[i]); }
  assert(read->side_indicator == written->side_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->execution_id[i] == written->execution_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_binary_long_8[i] == written->reserved_binary_long_8[i]); }
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[47];
  uint8_t again[47];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 47);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 47);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 47; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 47);
  assert(encode_trade_message(&got, again, 0) == 47);
  for (size_t i = 0; i < 47; i++) { assert(again[i] == wire[i]); }
}

/* ---- Imbalance Message: 52 bytes --------------------------------------------- */

/* This message appears on all channels. This message is not available in the Overnight TradingSession. */
typedef struct {
  uint8_t time[4];                               /* bytes 0 to 3 */
  uint8_t symbol[14];                            /* bytes 4 to 17 */
  uint8_t current_inside_paired_shares[4];       /* bytes 18 to 21 */
  uint8_t current_inside_closing_price[8];       /* bytes 22 to 29 */
  uint8_t current_inside_imbalance_quantity[4];  /* bytes 30 to 33 */
  uint8_t current_inside_imbalance_side;         /* byte 34 */
  uint8_t full_closing_price[8];                 /* bytes 35 to 42 */
  uint8_t ocio_only_closing_price[8];            /* bytes 43 to 50 */
  uint8_t moc_shares_unmatched;                  /* byte 51 */
} ImbalanceMessage;

/* any Imbalance Message at all: every byte one the checker chooses */
static void any_imbalance_message(ImbalanceMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->current_inside_paired_shares[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->current_inside_closing_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->current_inside_imbalance_quantity[i] = arbitrary(); }
  record->current_inside_imbalance_side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->full_closing_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ocio_only_closing_price[i] = arbitrary(); }
  record->moc_shares_unmatched = arbitrary();
}

/* Imbalance Message to the wire: 52 bytes from at, returning where the next byte goes */
static size_t encode_imbalance_message(const ImbalanceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->current_inside_paired_shares[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->current_inside_closing_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->current_inside_imbalance_quantity[i]; }
  wire[at++] = record->current_inside_imbalance_side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->full_closing_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ocio_only_closing_price[i]; }
  wire[at++] = record->moc_shares_unmatched;

  return at;
}

/* Imbalance Message off the wire: 52 bytes from at, returning where the next byte lies */
static size_t decode_imbalance_message(ImbalanceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->current_inside_paired_shares[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->current_inside_closing_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->current_inside_imbalance_quantity[i] = wire[at++]; }
  record->current_inside_imbalance_side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->full_closing_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ocio_only_closing_price[i] = wire[at++]; }
  record->moc_shares_unmatched = wire[at++];

  return at;
}

/* every field of Imbalance Message lies on the wire at its own offset */
static void lies_imbalance_message(const ImbalanceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->time[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->current_inside_paired_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->current_inside_closing_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->current_inside_imbalance_quantity[i]); }
  assert(wire[at + 34] == record->current_inside_imbalance_side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 35 + i] == record->full_closing_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 43 + i] == record->ocio_only_closing_price[i]); }
  assert(wire[at + 51] == record->moc_shares_unmatched);
}

/* what was read of Imbalance Message is what was written, byte for byte */
static void equal_imbalance_message(const ImbalanceMessage *read, const ImbalanceMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->current_inside_paired_shares[i] == written->current_inside_paired_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->current_inside_closing_price[i] == written->current_inside_closing_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->current_inside_imbalance_quantity[i] == written->current_inside_imbalance_quantity[i]); }
  assert(read->current_inside_imbalance_side == written->current_inside_imbalance_side);
  for (size_t i = 0; i < 8; i++) { assert(read->full_closing_price[i] == written->full_closing_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ocio_only_closing_price[i] == written->ocio_only_closing_price[i]); }
  assert(read->moc_shares_unmatched == written->moc_shares_unmatched);
}

/* Imbalance Message: written and read back, then read and written back */
static void check_imbalance_message(void) {
  ImbalanceMessage sent;
  ImbalanceMessage got;
  uint8_t wire[52];
  uint8_t again[52];

  any_imbalance_message(&sent);
  assert(encode_imbalance_message(&sent, wire, 0) == 52);
  lies_imbalance_message(&sent, wire, 0);
  assert(decode_imbalance_message(&got, wire, 0) == 52);
  equal_imbalance_message(&got, &sent);

  for (size_t i = 0; i < 52; i++) { wire[i] = arbitrary(); }
  assert(decode_imbalance_message(&got, wire, 0) == 52);
  assert(encode_imbalance_message(&got, again, 0) == 52);
  for (size_t i = 0; i < 52; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Recovery Event Message: 17 bytes --------------------------------- */

/* In case of a catastrophic issue at the exchange, the system sends a System Recovery Event. The first event (type 'S') instructs clients to prepare and reset caches; clients must clean all cached state. A second event (type 'B') indicates recovery begins, after which the system performs a spin for all symbols and open orders. */
typedef struct {
  uint8_t deprecated[4];            /* bytes 0 to 3 */
  uint8_t recovery_type;            /* byte 4 */
  uint8_t next_sequence_number[4];  /* bytes 5 to 8 */
  uint8_t recovery_start_time[8];   /* bytes 9 to 16 */
} SystemRecoveryEventMessage;

/* any System Recovery Event Message at all: every byte one the checker chooses */
static void any_system_recovery_event_message(SystemRecoveryEventMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->deprecated[i] = arbitrary(); }
  record->recovery_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->next_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->recovery_start_time[i] = arbitrary(); }
}

/* System Recovery Event Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_system_recovery_event_message(const SystemRecoveryEventMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->deprecated[i]; }
  wire[at++] = record->recovery_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->next_sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->recovery_start_time[i]; }

  return at;
}

/* System Recovery Event Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_system_recovery_event_message(SystemRecoveryEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->deprecated[i] = wire[at++]; }
  record->recovery_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->next_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->recovery_start_time[i] = wire[at++]; }

  return at;
}

/* every field of System Recovery Event Message lies on the wire at its own offset */
static void lies_system_recovery_event_message(const SystemRecoveryEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->deprecated[i]); }
  assert(wire[at + 4] == record->recovery_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->next_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->recovery_start_time[i]); }
}

/* what was read of System Recovery Event Message is what was written, byte for byte */
static void equal_system_recovery_event_message(const SystemRecoveryEventMessage *read, const SystemRecoveryEventMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->deprecated[i] == written->deprecated[i]); }
  assert(read->recovery_type == written->recovery_type);
  for (size_t i = 0; i < 4; i++) { assert(read->next_sequence_number[i] == written->next_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->recovery_start_time[i] == written->recovery_start_time[i]); }
}

/* System Recovery Event Message: written and read back, then read and written back */
static void check_system_recovery_event_message(void) {
  SystemRecoveryEventMessage sent;
  SystemRecoveryEventMessage got;
  uint8_t wire[17];
  uint8_t again[17];

  any_system_recovery_event_message(&sent);
  assert(encode_system_recovery_event_message(&sent, wire, 0) == 17);
  lies_system_recovery_event_message(&sent, wire, 0);
  assert(decode_system_recovery_event_message(&got, wire, 0) == 17);
  equal_system_recovery_event_message(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_system_recovery_event_message(&got, wire, 0) == 17);
  assert(encode_system_recovery_event_message(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_start_of_spin_message();
  check_end_of_spin_message();
  check_trading_session_message();
  check_security_message();
  check_order_add_message();
  check_order_update_message();
  check_order_delete_message();
  check_order_execution_message();
  check_order_execution_with_price_message();
  check_trade_message();
  check_imbalance_message();
  check_system_recovery_event_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
