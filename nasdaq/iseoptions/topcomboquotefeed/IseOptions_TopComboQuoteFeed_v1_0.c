// nasdaq/iseoptions/topcomboquotefeed/IseOptions_TopComboQuoteFeed_v1_0.c
/*
 * National Association of Securities Dealers Automated Quotations (Nasdaq) Ise Top Combo Quote Feed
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

/* ---- Strategy Best Bid And Ask Update: 67 bytes ------------------------------ */

/* The options system uses this administrative message to indicate when an strategy has completed the opening process and is now available for auto execution or when the option has closed and is no longer available for auto execution. */
typedef struct {
  uint8_t timestamp[6];            /* bytes 0 to 5 */
  uint8_t strategy_id[4];          /* bytes 6 to 9 */
  uint8_t quote_condition;         /* byte 10 */
  uint8_t bid_price[4];            /* bytes 11 to 14 */
  uint8_t bid_size[4];             /* bytes 15 to 18 */
  uint8_t bid_cust_size[4];        /* bytes 19 to 22 */
  uint8_t bid_pro_cust_size[4];    /* bytes 23 to 26 */
  uint8_t bid_ntt_size[4];         /* bytes 27 to 30 */
  uint8_t bid_market_size[4];      /* bytes 31 to 34 */
  uint8_t bid_ntt_market_size[4];  /* bytes 35 to 38 */
  uint8_t ask_price[4];            /* bytes 39 to 42 */
  uint8_t ask_size[4];             /* bytes 43 to 46 */
  uint8_t ask_cust_size[4];        /* bytes 47 to 50 */
  uint8_t ask_pro_cust_size[4];    /* bytes 51 to 54 */
  uint8_t ask_ntt_size[4];         /* bytes 55 to 58 */
  uint8_t ask_market_size[4];      /* bytes 59 to 62 */
  uint8_t ask_ntt_market_size[4];  /* bytes 63 to 66 */
} StrategyBestBidAndAskUpdate;

/* any Strategy Best Bid And Ask Update at all: every byte one the checker chooses */
static void any_strategy_best_bid_and_ask_update(StrategyBestBidAndAskUpdate *record) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = arbitrary(); }
  record->quote_condition = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_cust_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_pro_cust_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_ntt_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_market_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_ntt_market_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_cust_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_pro_cust_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_ntt_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_market_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_ntt_market_size[i] = arbitrary(); }
}

/* Strategy Best Bid And Ask Update to the wire: 67 bytes from at, returning where the next byte goes */
static size_t encode_strategy_best_bid_and_ask_update(const StrategyBestBidAndAskUpdate *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strategy_id[i]; }
  wire[at++] = record->quote_condition;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_cust_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_pro_cust_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_ntt_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_market_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_ntt_market_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_cust_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_pro_cust_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_ntt_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_market_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_ntt_market_size[i]; }

  return at;
}

/* Strategy Best Bid And Ask Update off the wire: 67 bytes from at, returning where the next byte lies */
static size_t decode_strategy_best_bid_and_ask_update(StrategyBestBidAndAskUpdate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = wire[at++]; }
  record->quote_condition = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_cust_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_pro_cust_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_ntt_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_market_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_ntt_market_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_cust_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_pro_cust_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_ntt_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_market_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_ntt_market_size[i] = wire[at++]; }

  return at;
}

/* every field of Strategy Best Bid And Ask Update lies on the wire at its own offset */
static void lies_strategy_best_bid_and_ask_update(const StrategyBestBidAndAskUpdate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 6 + i] == record->strategy_id[i]); }
  assert(wire[at + 10] == record->quote_condition);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 11 + i] == record->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 15 + i] == record->bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 19 + i] == record->bid_cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->bid_pro_cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 27 + i] == record->bid_ntt_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->bid_market_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 35 + i] == record->bid_ntt_market_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 39 + i] == record->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 43 + i] == record->ask_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 47 + i] == record->ask_cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 51 + i] == record->ask_pro_cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 55 + i] == record->ask_ntt_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 59 + i] == record->ask_market_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 63 + i] == record->ask_ntt_market_size[i]); }
}

/* what was read of Strategy Best Bid And Ask Update is what was written, byte for byte */
static void equal_strategy_best_bid_and_ask_update(const StrategyBestBidAndAskUpdate *read, const StrategyBestBidAndAskUpdate *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strategy_id[i] == written->strategy_id[i]); }
  assert(read->quote_condition == written->quote_condition);
  for (size_t i = 0; i < 4; i++) { assert(read->bid_price[i] == written->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size[i] == written->bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_cust_size[i] == written->bid_cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_pro_cust_size[i] == written->bid_pro_cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_ntt_size[i] == written->bid_ntt_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_market_size[i] == written->bid_market_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_ntt_market_size[i] == written->bid_ntt_market_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_price[i] == written->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_size[i] == written->ask_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_cust_size[i] == written->ask_cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_pro_cust_size[i] == written->ask_pro_cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_ntt_size[i] == written->ask_ntt_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_market_size[i] == written->ask_market_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_ntt_market_size[i] == written->ask_ntt_market_size[i]); }
}

/* Strategy Best Bid And Ask Update: written and read back, then read and written back */
static void check_strategy_best_bid_and_ask_update(void) {
  StrategyBestBidAndAskUpdate sent;
  StrategyBestBidAndAskUpdate got;
  uint8_t wire[67];
  uint8_t again[67];

  any_strategy_best_bid_and_ask_update(&sent);
  assert(encode_strategy_best_bid_and_ask_update(&sent, wire, 0) == 67);
  lies_strategy_best_bid_and_ask_update(&sent, wire, 0);
  assert(decode_strategy_best_bid_and_ask_update(&got, wire, 0) == 67);
  equal_strategy_best_bid_and_ask_update(&got, &sent);

  for (size_t i = 0; i < 67; i++) { wire[i] = arbitrary(); }
  assert(decode_strategy_best_bid_and_ask_update(&got, wire, 0) == 67);
  assert(encode_strategy_best_bid_and_ask_update(&got, again, 0) == 67);
  for (size_t i = 0; i < 67; i++) { assert(again[i] == wire[i]); }
}

/* ---- Strategy Best Bid Update: 39 bytes -------------------------------------- */

/* The options system will continuously calculate its best bid position for active strategies on the options market during the trading day. Whenever the best bid position changes on one side but not the other side, the options system will send its best bid update via this feed for the affected security. */
typedef struct {
  uint8_t timestamp[6];        /* bytes 0 to 5 */
  uint8_t strategy_id[4];      /* bytes 6 to 9 */
  uint8_t quote_condition;     /* byte 10 */
  uint8_t price[4];            /* bytes 11 to 14 */
  uint8_t size[4];             /* bytes 15 to 18 */
  uint8_t cust_size[4];        /* bytes 19 to 22 */
  uint8_t pro_cust_size[4];    /* bytes 23 to 26 */
  uint8_t ntt_size[4];         /* bytes 27 to 30 */
  uint8_t market_size[4];      /* bytes 31 to 34 */
  uint8_t ntt_market_size[4];  /* bytes 35 to 38 */
} StrategyBestBidUpdate;

/* any Strategy Best Bid Update at all: every byte one the checker chooses */
static void any_strategy_best_bid_update(StrategyBestBidUpdate *record) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = arbitrary(); }
  record->quote_condition = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cust_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pro_cust_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ntt_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ntt_market_size[i] = arbitrary(); }
}

/* Strategy Best Bid Update to the wire: 39 bytes from at, returning where the next byte goes */
static size_t encode_strategy_best_bid_update(const StrategyBestBidUpdate *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strategy_id[i]; }
  wire[at++] = record->quote_condition;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cust_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pro_cust_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ntt_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ntt_market_size[i]; }

  return at;
}

/* Strategy Best Bid Update off the wire: 39 bytes from at, returning where the next byte lies */
static size_t decode_strategy_best_bid_update(StrategyBestBidUpdate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = wire[at++]; }
  record->quote_condition = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cust_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pro_cust_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ntt_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ntt_market_size[i] = wire[at++]; }

  return at;
}

/* every field of Strategy Best Bid Update lies on the wire at its own offset */
static void lies_strategy_best_bid_update(const StrategyBestBidUpdate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 6 + i] == record->strategy_id[i]); }
  assert(wire[at + 10] == record->quote_condition);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 11 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 15 + i] == record->size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 19 + i] == record->cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->pro_cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 27 + i] == record->ntt_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->market_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 35 + i] == record->ntt_market_size[i]); }
}

/* what was read of Strategy Best Bid Update is what was written, byte for byte */
static void equal_strategy_best_bid_update(const StrategyBestBidUpdate *read, const StrategyBestBidUpdate *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strategy_id[i] == written->strategy_id[i]); }
  assert(read->quote_condition == written->quote_condition);
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cust_size[i] == written->cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pro_cust_size[i] == written->pro_cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ntt_size[i] == written->ntt_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_size[i] == written->market_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ntt_market_size[i] == written->ntt_market_size[i]); }
}

/* Strategy Best Bid Update: written and read back, then read and written back */
static void check_strategy_best_bid_update(void) {
  StrategyBestBidUpdate sent;
  StrategyBestBidUpdate got;
  uint8_t wire[39];
  uint8_t again[39];

  any_strategy_best_bid_update(&sent);
  assert(encode_strategy_best_bid_update(&sent, wire, 0) == 39);
  lies_strategy_best_bid_update(&sent, wire, 0);
  assert(decode_strategy_best_bid_update(&got, wire, 0) == 39);
  equal_strategy_best_bid_update(&got, &sent);

  for (size_t i = 0; i < 39; i++) { wire[i] = arbitrary(); }
  assert(decode_strategy_best_bid_update(&got, wire, 0) == 39);
  assert(encode_strategy_best_bid_update(&got, again, 0) == 39);
  for (size_t i = 0; i < 39; i++) { assert(again[i] == wire[i]); }
}

/* ---- Strategy Best Ask Update: 39 bytes -------------------------------------- */

/* The options system will continuously calculate its best offer position for active strategies on the options market during the trading day. Whenever the best ask position changes on one side but not the other side, the options system will send its best ask update via this feed for the affected security */
typedef struct {
  uint8_t timestamp[6];        /* bytes 0 to 5 */
  uint8_t strategy_id[4];      /* bytes 6 to 9 */
  uint8_t quote_condition;     /* byte 10 */
  uint8_t price[4];            /* bytes 11 to 14 */
  uint8_t size[4];             /* bytes 15 to 18 */
  uint8_t cust_size[4];        /* bytes 19 to 22 */
  uint8_t pro_cust_size[4];    /* bytes 23 to 26 */
  uint8_t ntt_size[4];         /* bytes 27 to 30 */
  uint8_t market_size[4];      /* bytes 31 to 34 */
  uint8_t ntt_market_size[4];  /* bytes 35 to 38 */
} StrategyBestAskUpdate;

/* any Strategy Best Ask Update at all: every byte one the checker chooses */
static void any_strategy_best_ask_update(StrategyBestAskUpdate *record) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = arbitrary(); }
  record->quote_condition = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cust_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pro_cust_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ntt_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ntt_market_size[i] = arbitrary(); }
}

/* Strategy Best Ask Update to the wire: 39 bytes from at, returning where the next byte goes */
static size_t encode_strategy_best_ask_update(const StrategyBestAskUpdate *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strategy_id[i]; }
  wire[at++] = record->quote_condition;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cust_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pro_cust_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ntt_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ntt_market_size[i]; }

  return at;
}

/* Strategy Best Ask Update off the wire: 39 bytes from at, returning where the next byte lies */
static size_t decode_strategy_best_ask_update(StrategyBestAskUpdate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = wire[at++]; }
  record->quote_condition = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cust_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pro_cust_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ntt_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ntt_market_size[i] = wire[at++]; }

  return at;
}

/* every field of Strategy Best Ask Update lies on the wire at its own offset */
static void lies_strategy_best_ask_update(const StrategyBestAskUpdate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 6 + i] == record->strategy_id[i]); }
  assert(wire[at + 10] == record->quote_condition);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 11 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 15 + i] == record->size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 19 + i] == record->cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->pro_cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 27 + i] == record->ntt_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->market_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 35 + i] == record->ntt_market_size[i]); }
}

/* what was read of Strategy Best Ask Update is what was written, byte for byte */
static void equal_strategy_best_ask_update(const StrategyBestAskUpdate *read, const StrategyBestAskUpdate *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strategy_id[i] == written->strategy_id[i]); }
  assert(read->quote_condition == written->quote_condition);
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cust_size[i] == written->cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pro_cust_size[i] == written->pro_cust_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ntt_size[i] == written->ntt_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_size[i] == written->market_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ntt_market_size[i] == written->ntt_market_size[i]); }
}

/* Strategy Best Ask Update: written and read back, then read and written back */
static void check_strategy_best_ask_update(void) {
  StrategyBestAskUpdate sent;
  StrategyBestAskUpdate got;
  uint8_t wire[39];
  uint8_t again[39];

  any_strategy_best_ask_update(&sent);
  assert(encode_strategy_best_ask_update(&sent, wire, 0) == 39);
  lies_strategy_best_ask_update(&sent, wire, 0);
  assert(decode_strategy_best_ask_update(&got, wire, 0) == 39);
  equal_strategy_best_ask_update(&got, &sent);

  for (size_t i = 0; i < 39; i++) { wire[i] = arbitrary(); }
  assert(decode_strategy_best_ask_update(&got, wire, 0) == 39);
  assert(encode_strategy_best_ask_update(&got, again, 0) == 39);
  for (size_t i = 0; i < 39; i++) { assert(again[i] == wire[i]); }
}

/* ---- Complex Strategy Ticker Message: 51 bytes ------------------------------- */

/* The ticker message is used to send real time trade information */
typedef struct {
  uint8_t timestamp[6];     /* bytes 0 to 5 */
  uint8_t strategy_id[4];   /* bytes 6 to 9 */
  uint8_t last_price[8];    /* bytes 10 to 17 */
  uint8_t size[4];          /* bytes 18 to 21 */
  uint8_t volume[4];        /* bytes 22 to 25 */
  uint8_t high[8];          /* bytes 26 to 33 */
  uint8_t low[8];           /* bytes 34 to 41 */
  uint8_t first[8];         /* bytes 42 to 49 */
  uint8_t trade_condition;  /* byte 50 */
} ComplexStrategyTickerMessage;

/* any Complex Strategy Ticker Message at all: every byte one the checker chooses */
static void any_complex_strategy_ticker_message(ComplexStrategyTickerMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->high[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->low[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->first[i] = arbitrary(); }
  record->trade_condition = arbitrary();
}

/* Complex Strategy Ticker Message to the wire: 51 bytes from at, returning where the next byte goes */
static size_t encode_complex_strategy_ticker_message(const ComplexStrategyTickerMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strategy_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->first[i]; }
  wire[at++] = record->trade_condition;

  return at;
}

/* Complex Strategy Ticker Message off the wire: 51 bytes from at, returning where the next byte lies */
static size_t decode_complex_strategy_ticker_message(ComplexStrategyTickerMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->high[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->low[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->first[i] = wire[at++]; }
  record->trade_condition = wire[at++];

  return at;
}

/* every field of Complex Strategy Ticker Message lies on the wire at its own offset */
static void lies_complex_strategy_ticker_message(const ComplexStrategyTickerMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 6 + i] == record->strategy_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->last_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->high[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->low[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->first[i]); }
  assert(wire[at + 50] == record->trade_condition);
}

/* what was read of Complex Strategy Ticker Message is what was written, byte for byte */
static void equal_complex_strategy_ticker_message(const ComplexStrategyTickerMessage *read, const ComplexStrategyTickerMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strategy_id[i] == written->strategy_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_price[i] == written->last_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume[i] == written->volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->high[i] == written->high[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->low[i] == written->low[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->first[i] == written->first[i]); }
  assert(read->trade_condition == written->trade_condition);
}

/* Complex Strategy Ticker Message: written and read back, then read and written back */
static void check_complex_strategy_ticker_message(void) {
  ComplexStrategyTickerMessage sent;
  ComplexStrategyTickerMessage got;
  uint8_t wire[51];
  uint8_t again[51];

  any_complex_strategy_ticker_message(&sent);
  assert(encode_complex_strategy_ticker_message(&sent, wire, 0) == 51);
  lies_complex_strategy_ticker_message(&sent, wire, 0);
  assert(decode_complex_strategy_ticker_message(&got, wire, 0) == 51);
  equal_complex_strategy_ticker_message(&got, &sent);

  for (size_t i = 0; i < 51; i++) { wire[i] = arbitrary(); }
  assert(decode_complex_strategy_ticker_message(&got, wire, 0) == 51);
  assert(encode_complex_strategy_ticker_message(&got, again, 0) == 51);
  for (size_t i = 0; i < 51; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_system_event_message();
  check_strategy_open_closed_message();
  check_strategy_trading_action_message();
  check_strategy_best_bid_and_ask_update();
  check_strategy_best_bid_update();
  check_strategy_best_ask_update();
  check_complex_strategy_ticker_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
