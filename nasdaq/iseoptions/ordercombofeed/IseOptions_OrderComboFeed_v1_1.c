// nasdaq/iseoptions/ordercombofeed/IseOptions_OrderComboFeed_v1_1.c
/*
 * National Association of Securities Dealers Automated Quotations (Nasdaq) Ise Order Combo Market Data Feed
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

/* ---- Packet Header: 20 bytes ------------------------------------------------- */

/* Itch Mold Udp 64 Packet Header */
typedef struct {
  uint8_t session[10];         /* bytes 0 to 9 */
  uint8_t sequence_number[8];  /* bytes 10 to 17 */
  uint8_t message_count[2];    /* bytes 18 to 19 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  for (size_t i = 0; i < 10; i++) { record->session[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_count[i] = arbitrary(); }
}

/* Packet Header to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->session[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_count[i]; }

  return at;
}

/* Packet Header off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { record->session[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_count[i] = wire[at++]; }

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 0 + i] == record->session[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->message_count[i]); }
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  for (size_t i = 0; i < 10; i++) { assert(read->session[i] == written->session[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_count[i] == written->message_count[i]); }
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[20];
  uint8_t again[20];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 20);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 20);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 20);
  assert(encode_packet_header(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 3 bytes ------------------------------------------------- */

/* Mold Udp 64 Message Header */
typedef struct {
  uint8_t message_length[2];  /* bytes 0 to 1 */
  uint8_t message_type;       /* byte 2 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
  record->message_type = arbitrary();
}

/* Message Header to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }
  wire[at++] = record->message_type;

  return at;
}

/* Message Header off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }
  record->message_type = wire[at++];

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->message_length[i]); }
  assert(wire[at + 2] == record->message_type);
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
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

/* ---- System Event Message: 13 bytes ------------------------------------------ */

/* The system event message type is used to signal a market or data feed handler event. */
typedef struct {
  uint8_t timestamp[6];     /* bytes 0 to 5 */
  uint8_t event_code;       /* byte 6 */
  uint8_t current_year[2];  /* bytes 7 to 8 */
  uint8_t current_month;    /* byte 9 */
  uint8_t current_day;      /* byte 10 */
  uint8_t version;          /* byte 11 */
  uint8_t sub_version;      /* byte 12 */
} SystemEventMessage;

/* any System Event Message at all: every byte one the checker chooses */
static void any_system_event_message(SystemEventMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  record->event_code = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->current_year[i] = arbitrary(); }
  record->current_month = arbitrary();
  record->current_day = arbitrary();
  record->version = arbitrary();
  record->sub_version = arbitrary();
}

/* System Event Message to the wire: 13 bytes from at, returning where the next byte goes */
static size_t encode_system_event_message(const SystemEventMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->event_code;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->current_year[i]; }
  wire[at++] = record->current_month;
  wire[at++] = record->current_day;
  wire[at++] = record->version;
  wire[at++] = record->sub_version;

  return at;
}

/* System Event Message off the wire: 13 bytes from at, returning where the next byte lies */
static size_t decode_system_event_message(SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  record->event_code = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->current_year[i] = wire[at++]; }
  record->current_month = wire[at++];
  record->current_day = wire[at++];
  record->version = wire[at++];
  record->sub_version = wire[at++];

  return at;
}

/* every field of System Event Message lies on the wire at its own offset */
static void lies_system_event_message(const SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 6] == record->event_code);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 7 + i] == record->current_year[i]); }
  assert(wire[at + 9] == record->current_month);
  assert(wire[at + 10] == record->current_day);
  assert(wire[at + 11] == record->version);
  assert(wire[at + 12] == record->sub_version);
}

/* what was read of System Event Message is what was written, byte for byte */
static void equal_system_event_message(const SystemEventMessage *read, const SystemEventMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->event_code == written->event_code);
  for (size_t i = 0; i < 2; i++) { assert(read->current_year[i] == written->current_year[i]); }
  assert(read->current_month == written->current_month);
  assert(read->current_day == written->current_day);
  assert(read->version == written->version);
  assert(read->sub_version == written->sub_version);
}

/* System Event Message: written and read back, then read and written back */
static void check_system_event_message(void) {
  SystemEventMessage sent;
  SystemEventMessage got;
  uint8_t wire[13];
  uint8_t again[13];

  any_system_event_message(&sent);
  assert(encode_system_event_message(&sent, wire, 0) == 13);
  lies_system_event_message(&sent, wire, 0);
  assert(decode_system_event_message(&got, wire, 0) == 13);
  equal_system_event_message(&got, &sent);

  for (size_t i = 0; i < 13; i++) { wire[i] = arbitrary(); }
  assert(decode_system_event_message(&got, wire, 0) == 13);
  assert(encode_system_event_message(&got, again, 0) == 13);
  for (size_t i = 0; i < 13; i++) { assert(again[i] == wire[i]); }
}

/* ---- Strategy Trading Action Message: 11 bytes ------------------------------- */

/* ISE uses this administrative message to indicate the current trading status of a strategy within the ISE Options Market. */
typedef struct {
  uint8_t timestamp[6];           /* bytes 0 to 5 */
  uint8_t strategy_id[4];         /* bytes 6 to 9 */
  uint8_t current_trading_state;  /* byte 10 */
} StrategyTradingActionMessage;

/* any Strategy Trading Action Message at all: every byte one the checker chooses */
static void any_strategy_trading_action_message(StrategyTradingActionMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = arbitrary(); }
  record->current_trading_state = arbitrary();
}

/* Strategy Trading Action Message to the wire: 11 bytes from at, returning where the next byte goes */
static size_t encode_strategy_trading_action_message(const StrategyTradingActionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strategy_id[i]; }
  wire[at++] = record->current_trading_state;

  return at;
}

/* Strategy Trading Action Message off the wire: 11 bytes from at, returning where the next byte lies */
static size_t decode_strategy_trading_action_message(StrategyTradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = wire[at++]; }
  record->current_trading_state = wire[at++];

  return at;
}

/* every field of Strategy Trading Action Message lies on the wire at its own offset */
static void lies_strategy_trading_action_message(const StrategyTradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 6 + i] == record->strategy_id[i]); }
  assert(wire[at + 10] == record->current_trading_state);
}

/* what was read of Strategy Trading Action Message is what was written, byte for byte */
static void equal_strategy_trading_action_message(const StrategyTradingActionMessage *read, const StrategyTradingActionMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strategy_id[i] == written->strategy_id[i]); }
  assert(read->current_trading_state == written->current_trading_state);
}

/* Strategy Trading Action Message: written and read back, then read and written back */
static void check_strategy_trading_action_message(void) {
  StrategyTradingActionMessage sent;
  StrategyTradingActionMessage got;
  uint8_t wire[11];
  uint8_t again[11];

  any_strategy_trading_action_message(&sent);
  assert(encode_strategy_trading_action_message(&sent, wire, 0) == 11);
  lies_strategy_trading_action_message(&sent, wire, 0);
  assert(decode_strategy_trading_action_message(&got, wire, 0) == 11);
  equal_strategy_trading_action_message(&got, &sent);

  for (size_t i = 0; i < 11; i++) { wire[i] = arbitrary(); }
  assert(decode_strategy_trading_action_message(&got, wire, 0) == 11);
  assert(encode_strategy_trading_action_message(&got, again, 0) == 11);
  for (size_t i = 0; i < 11; i++) { assert(again[i] == wire[i]); }
}

/* ---- Strategy Open Closed Message: 11 bytes ---------------------------------- */

/* The options system uses this administrative message to indicate when an strategy has completed the opening process and is now available for auto execution or when the option has closed and is no longer available for auto execution. */
typedef struct {
  uint8_t timestamp[6];    /* bytes 0 to 5 */
  uint8_t strategy_id[4];  /* bytes 6 to 9 */
  uint8_t open_state;      /* byte 10 */
} StrategyOpenClosedMessage;

/* any Strategy Open Closed Message at all: every byte one the checker chooses */
static void any_strategy_open_closed_message(StrategyOpenClosedMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = arbitrary(); }
  record->open_state = arbitrary();
}

/* Strategy Open Closed Message to the wire: 11 bytes from at, returning where the next byte goes */
static size_t encode_strategy_open_closed_message(const StrategyOpenClosedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strategy_id[i]; }
  wire[at++] = record->open_state;

  return at;
}

/* Strategy Open Closed Message off the wire: 11 bytes from at, returning where the next byte lies */
static size_t decode_strategy_open_closed_message(StrategyOpenClosedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = wire[at++]; }
  record->open_state = wire[at++];

  return at;
}

/* every field of Strategy Open Closed Message lies on the wire at its own offset */
static void lies_strategy_open_closed_message(const StrategyOpenClosedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 6 + i] == record->strategy_id[i]); }
  assert(wire[at + 10] == record->open_state);
}

/* what was read of Strategy Open Closed Message is what was written, byte for byte */
static void equal_strategy_open_closed_message(const StrategyOpenClosedMessage *read, const StrategyOpenClosedMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strategy_id[i] == written->strategy_id[i]); }
  assert(read->open_state == written->open_state);
}

/* Strategy Open Closed Message: written and read back, then read and written back */
static void check_strategy_open_closed_message(void) {
  StrategyOpenClosedMessage sent;
  StrategyOpenClosedMessage got;
  uint8_t wire[11];
  uint8_t again[11];

  any_strategy_open_closed_message(&sent);
  assert(encode_strategy_open_closed_message(&sent, wire, 0) == 11);
  lies_strategy_open_closed_message(&sent, wire, 0);
  assert(decode_strategy_open_closed_message(&got, wire, 0) == 11);
  equal_strategy_open_closed_message(&got, &sent);

  for (size_t i = 0; i < 11; i++) { wire[i] = arbitrary(); }
  assert(decode_strategy_open_closed_message(&got, wire, 0) == 11);
  assert(encode_strategy_open_closed_message(&got, again, 0) == 11);
  for (size_t i = 0; i < 11; i++) { assert(again[i] == wire[i]); }
}

/* ---- Complex Strategy Order On Book Message: 41 bytes ------------------------ */

/* An Order on Book message is generated for all the following situations whenever an order free from any display restrictions is reported by the matching engine. In all such cases the order size to be displayed is as reported by the matching engine */
typedef struct {
  uint8_t timestamp[6];    /* bytes 0 to 5 */
  uint8_t strategy_id[4];  /* bytes 6 to 9 */
  uint8_t order_type;      /* byte 10 */
  uint8_t side;            /* byte 11 */
  uint8_t price[4];        /* bytes 12 to 15 */
  uint8_t size[4];         /* bytes 16 to 19 */
  uint8_t exec_flag;       /* byte 20 */
  uint8_t order_capacity;  /* byte 21 */
  uint8_t scope;           /* byte 22 */
  uint8_t owner_id[6];     /* bytes 23 to 28 */
  uint8_t giveup[6];       /* bytes 29 to 34 */
  uint8_t cmta[6];         /* bytes 35 to 40 */
} ComplexStrategyOrderOnBookMessage;

/* any Complex Strategy Order On Book Message at all: every byte one the checker chooses */
static void any_complex_strategy_order_on_book_message(ComplexStrategyOrderOnBookMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = arbitrary(); }
  record->order_type = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  record->exec_flag = arbitrary();
  record->order_capacity = arbitrary();
  record->scope = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->owner_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->giveup[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->cmta[i] = arbitrary(); }
}

/* Complex Strategy Order On Book Message to the wire: 41 bytes from at, returning where the next byte goes */
static size_t encode_complex_strategy_order_on_book_message(const ComplexStrategyOrderOnBookMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strategy_id[i]; }
  wire[at++] = record->order_type;
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  wire[at++] = record->exec_flag;
  wire[at++] = record->order_capacity;
  wire[at++] = record->scope;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->owner_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->giveup[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->cmta[i]; }

  return at;
}

/* Complex Strategy Order On Book Message off the wire: 41 bytes from at, returning where the next byte lies */
static size_t decode_complex_strategy_order_on_book_message(ComplexStrategyOrderOnBookMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = wire[at++]; }
  record->order_type = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  record->exec_flag = wire[at++];
  record->order_capacity = wire[at++];
  record->scope = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->owner_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->giveup[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->cmta[i] = wire[at++]; }

  return at;
}

/* every field of Complex Strategy Order On Book Message lies on the wire at its own offset */
static void lies_complex_strategy_order_on_book_message(const ComplexStrategyOrderOnBookMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 6 + i] == record->strategy_id[i]); }
  assert(wire[at + 10] == record->order_type);
  assert(wire[at + 11] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->size[i]); }
  assert(wire[at + 20] == record->exec_flag);
  assert(wire[at + 21] == record->order_capacity);
  assert(wire[at + 22] == record->scope);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 23 + i] == record->owner_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 29 + i] == record->giveup[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 35 + i] == record->cmta[i]); }
}

/* what was read of Complex Strategy Order On Book Message is what was written, byte for byte */
static void equal_complex_strategy_order_on_book_message(const ComplexStrategyOrderOnBookMessage *read, const ComplexStrategyOrderOnBookMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strategy_id[i] == written->strategy_id[i]); }
  assert(read->order_type == written->order_type);
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  assert(read->exec_flag == written->exec_flag);
  assert(read->order_capacity == written->order_capacity);
  assert(read->scope == written->scope);
  for (size_t i = 0; i < 6; i++) { assert(read->owner_id[i] == written->owner_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->giveup[i] == written->giveup[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->cmta[i] == written->cmta[i]); }
}

/* Complex Strategy Order On Book Message: written and read back, then read and written back */
static void check_complex_strategy_order_on_book_message(void) {
  ComplexStrategyOrderOnBookMessage sent;
  ComplexStrategyOrderOnBookMessage got;
  uint8_t wire[41];
  uint8_t again[41];

  any_complex_strategy_order_on_book_message(&sent);
  assert(encode_complex_strategy_order_on_book_message(&sent, wire, 0) == 41);
  lies_complex_strategy_order_on_book_message(&sent, wire, 0);
  assert(decode_complex_strategy_order_on_book_message(&got, wire, 0) == 41);
  equal_complex_strategy_order_on_book_message(&got, &sent);

  for (size_t i = 0; i < 41; i++) { wire[i] = arbitrary(); }
  assert(decode_complex_strategy_order_on_book_message(&got, wire, 0) == 41);
  assert(encode_complex_strategy_order_on_book_message(&got, again, 0) == 41);
  for (size_t i = 0; i < 41; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_system_event_message();
  check_strategy_trading_action_message();
  check_strategy_open_closed_message();
  check_complex_strategy_order_on_book_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
