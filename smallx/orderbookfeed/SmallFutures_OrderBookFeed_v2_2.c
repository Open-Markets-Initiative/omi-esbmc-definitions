// smallx/orderbookfeed/SmallFutures_OrderBookFeed_v2_2.c
/*
 * The Small Exchange Order Book Feed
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
 *   - a length prefix framing what follows
 *   - a block whose stated length holds more than its fields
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

/* ---- Packet Header: 10 bytes ------------------------------------------------- */

/* Order Book Feed PacketHeader Header */
typedef struct {
  uint8_t channel_id;           /* byte 0 */
  uint8_t incarnation[2];       /* bytes 1 to 2 */
  uint8_t source;               /* byte 3 */
  uint8_t packet_flags;         /* byte 4 */
  uint8_t message_sequence[4];  /* bytes 5 to 8 */
  uint8_t message_count;        /* byte 9 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  record->channel_id = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->incarnation[i] = arbitrary(); }
  record->source = arbitrary();
  record->packet_flags = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->message_sequence[i] = arbitrary(); }
  record->message_count = arbitrary();
}

/* Packet Header to the wire: 10 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  wire[at++] = record->channel_id;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->incarnation[i]; }
  wire[at++] = record->source;
  wire[at++] = record->packet_flags;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->message_sequence[i]; }
  wire[at++] = record->message_count;

  return at;
}

/* Packet Header off the wire: 10 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  record->channel_id = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->incarnation[i] = wire[at++]; }
  record->source = wire[at++];
  record->packet_flags = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->message_sequence[i] = wire[at++]; }
  record->message_count = wire[at++];

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->channel_id);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 1 + i] == record->incarnation[i]); }
  assert(wire[at + 3] == record->source);
  assert(wire[at + 4] == record->packet_flags);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->message_sequence[i]); }
  assert(wire[at + 9] == record->message_count);
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  assert(read->channel_id == written->channel_id);
  for (size_t i = 0; i < 2; i++) { assert(read->incarnation[i] == written->incarnation[i]); }
  assert(read->source == written->source);
  assert(read->packet_flags == written->packet_flags);
  for (size_t i = 0; i < 4; i++) { assert(read->message_sequence[i] == written->message_sequence[i]); }
  assert(read->message_count == written->message_count);
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[10];
  uint8_t again[10];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 10);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 10);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 10; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 10);
  assert(encode_packet_header(&got, again, 0) == 10);
  for (size_t i = 0; i < 10; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 8 bytes ------------------------------------------------- */

/* SmallX Sbe message header */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t template_id[2];   /* bytes 2 to 3 */
  uint8_t schema_id[2];     /* bytes 4 to 5 */
  uint8_t version[2];       /* bytes 6 to 7 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
}

/* Message Header to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->template_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->schema_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }

  return at;
}

/* Message Header off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->version[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->template_id[i] == written->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->schema_id[i] == written->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[8];
  uint8_t again[8];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 8);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 8);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 8);
  assert(encode_message_header(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instrument Trading Status Incremental Message: 25 bytes ----------------- */

/* Sent on updated instrument trading session status individually for every instrument */
typedef struct {
  uint8_t instrument_id[4];                     /* bytes 0 to 3 */
  uint8_t instrument_message_no[8];             /* bytes 4 to 11 */
  uint8_t transact_time[8];                     /* bytes 12 to 19 */
  uint8_t trading_session_date[2];              /* bytes 20 to 21 */
  uint8_t instrument_trading_status;            /* byte 22 */
  uint8_t incremental_message_instructions[2];  /* bytes 23 to 24 */
} InstrumentTradingStatusIncrementalMessage;

/* any Instrument Trading Status Incremental Message at all: every byte one the checker chooses */
static void any_instrument_trading_status_incremental_message(InstrumentTradingStatusIncrementalMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument_message_no[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = arbitrary(); }
  record->instrument_trading_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->incremental_message_instructions[i] = arbitrary(); }
}

/* Instrument Trading Status Incremental Message to the wire: 25 bytes from at, returning where the next byte goes */
static size_t encode_instrument_trading_status_incremental_message(const InstrumentTradingStatusIncrementalMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_message_no[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_session_date[i]; }
  wire[at++] = record->instrument_trading_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->incremental_message_instructions[i]; }

  return at;
}

/* Instrument Trading Status Incremental Message off the wire: 25 bytes from at, returning where the next byte lies */
static size_t decode_instrument_trading_status_incremental_message(InstrumentTradingStatusIncrementalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument_message_no[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = wire[at++]; }
  record->instrument_trading_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->incremental_message_instructions[i] = wire[at++]; }

  return at;
}

/* every field of Instrument Trading Status Incremental Message lies on the wire at its own offset */
static void lies_instrument_trading_status_incremental_message(const InstrumentTradingStatusIncrementalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->instrument_message_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->trading_session_date[i]); }
  assert(wire[at + 22] == record->instrument_trading_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 23 + i] == record->incremental_message_instructions[i]); }
}

/* what was read of Instrument Trading Status Incremental Message is what was written, byte for byte */
static void equal_instrument_trading_status_incremental_message(const InstrumentTradingStatusIncrementalMessage *read, const InstrumentTradingStatusIncrementalMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_message_no[i] == written->instrument_message_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trading_session_date[i] == written->trading_session_date[i]); }
  assert(read->instrument_trading_status == written->instrument_trading_status);
  for (size_t i = 0; i < 2; i++) { assert(read->incremental_message_instructions[i] == written->incremental_message_instructions[i]); }
}

/* Instrument Trading Status Incremental Message: written and read back, then read and written back */
static void check_instrument_trading_status_incremental_message(void) {
  InstrumentTradingStatusIncrementalMessage sent;
  InstrumentTradingStatusIncrementalMessage got;
  uint8_t wire[25];
  uint8_t again[25];

  any_instrument_trading_status_incremental_message(&sent);
  assert(encode_instrument_trading_status_incremental_message(&sent, wire, 0) == 25);
  lies_instrument_trading_status_incremental_message(&sent, wire, 0);
  assert(decode_instrument_trading_status_incremental_message(&got, wire, 0) == 25);
  equal_instrument_trading_status_incremental_message(&got, &sent);

  for (size_t i = 0; i < 25; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_trading_status_incremental_message(&got, wire, 0) == 25);
  assert(encode_instrument_trading_status_incremental_message(&got, again, 0) == 25);
  for (size_t i = 0; i < 25; i++) { assert(again[i] == wire[i]); }
}

/* ---- Group Dimension: 3 bytes ------------------------------------------------ */

/* GroupDimension */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t num_in_group;     /* byte 2 */
} GroupDimension;

/* any Group Dimension at all: every byte one the checker chooses */
static void any_group_dimension(GroupDimension *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  record->num_in_group = arbitrary();
}

/* Group Dimension to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_group_dimension(const GroupDimension *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  wire[at++] = record->num_in_group;

  return at;
}

/* Group Dimension off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_group_dimension(GroupDimension *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  record->num_in_group = wire[at++];

  return at;
}

/* every field of Group Dimension lies on the wire at its own offset */
static void lies_group_dimension(const GroupDimension *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  assert(wire[at + 2] == record->num_in_group);
}

/* what was read of Group Dimension is what was written, byte for byte */
static void equal_group_dimension(const GroupDimension *read, const GroupDimension *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  assert(read->num_in_group == written->num_in_group);
}

/* Group Dimension: written and read back, then read and written back */
static void check_group_dimension(void) {
  GroupDimension sent;
  GroupDimension got;
  uint8_t wire[3];
  uint8_t again[3];

  any_group_dimension(&sent);
  assert(encode_group_dimension(&sent, wire, 0) == 3);
  lies_group_dimension(&sent, wire, 0);
  assert(decode_group_dimension(&got, wire, 0) == 3);
  equal_group_dimension(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_group_dimension(&got, wire, 0) == 3);
  assert(encode_group_dimension(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Summary Incremental Message: 75 bytes ---------------------------- */

/* Reflects trading session updated summary information of an instrument */
typedef struct {
  uint8_t instrument_id[4];                     /* bytes 0 to 3 */
  uint8_t instrument_message_no[8];             /* bytes 4 to 11 */
  uint8_t transact_time[8];                     /* bytes 12 to 19 */
  uint8_t trading_session_date[2];              /* bytes 20 to 21 */
  uint8_t instrument_trading_status;            /* byte 22 */
  uint8_t incremental_message_instructions[2];  /* bytes 23 to 24 */
  uint8_t open_price[8];                        /* bytes 25 to 32 */
  uint8_t open_price_type;                      /* byte 33 */
  uint8_t high_price[8];                        /* bytes 34 to 41 */
  uint8_t low_price[8];                         /* bytes 42 to 49 */
  uint8_t close_price[8];                       /* bytes 50 to 57 */
  uint8_t open_interest[8];                     /* bytes 58 to 65 */
  uint8_t settlement_price[8];                  /* bytes 66 to 73 */
  uint8_t settlement_price_type;                /* byte 74 */
} MarketSummaryIncrementalMessage;

/* any Market Summary Incremental Message at all: every byte one the checker chooses */
static void any_market_summary_incremental_message(MarketSummaryIncrementalMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument_message_no[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = arbitrary(); }
  record->instrument_trading_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->incremental_message_instructions[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->open_price[i] = arbitrary(); }
  record->open_price_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->close_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->open_interest[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = arbitrary(); }
  record->settlement_price_type = arbitrary();
}

/* Market Summary Incremental Message to the wire: 75 bytes from at, returning where the next byte goes */
static size_t encode_market_summary_incremental_message(const MarketSummaryIncrementalMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_message_no[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_session_date[i]; }
  wire[at++] = record->instrument_trading_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->incremental_message_instructions[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->open_price[i]; }
  wire[at++] = record->open_price_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->close_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->open_interest[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_price[i]; }
  wire[at++] = record->settlement_price_type;

  return at;
}

/* Market Summary Incremental Message off the wire: 75 bytes from at, returning where the next byte lies */
static size_t decode_market_summary_incremental_message(MarketSummaryIncrementalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument_message_no[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = wire[at++]; }
  record->instrument_trading_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->incremental_message_instructions[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->open_price[i] = wire[at++]; }
  record->open_price_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->close_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->open_interest[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = wire[at++]; }
  record->settlement_price_type = wire[at++];

  return at;
}

/* every field of Market Summary Incremental Message lies on the wire at its own offset */
static void lies_market_summary_incremental_message(const MarketSummaryIncrementalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->instrument_message_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->trading_session_date[i]); }
  assert(wire[at + 22] == record->instrument_trading_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 23 + i] == record->incremental_message_instructions[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 25 + i] == record->open_price[i]); }
  assert(wire[at + 33] == record->open_price_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->high_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->low_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 50 + i] == record->close_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 58 + i] == record->open_interest[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 66 + i] == record->settlement_price[i]); }
  assert(wire[at + 74] == record->settlement_price_type);
}

/* what was read of Market Summary Incremental Message is what was written, byte for byte */
static void equal_market_summary_incremental_message(const MarketSummaryIncrementalMessage *read, const MarketSummaryIncrementalMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_message_no[i] == written->instrument_message_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trading_session_date[i] == written->trading_session_date[i]); }
  assert(read->instrument_trading_status == written->instrument_trading_status);
  for (size_t i = 0; i < 2; i++) { assert(read->incremental_message_instructions[i] == written->incremental_message_instructions[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->open_price[i] == written->open_price[i]); }
  assert(read->open_price_type == written->open_price_type);
  for (size_t i = 0; i < 8; i++) { assert(read->high_price[i] == written->high_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->low_price[i] == written->low_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->close_price[i] == written->close_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->open_interest[i] == written->open_interest[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_price[i] == written->settlement_price[i]); }
  assert(read->settlement_price_type == written->settlement_price_type);
}

/* Market Summary Incremental Message: written and read back, then read and written back */
static void check_market_summary_incremental_message(void) {
  MarketSummaryIncrementalMessage sent;
  MarketSummaryIncrementalMessage got;
  uint8_t wire[75];
  uint8_t again[75];

  any_market_summary_incremental_message(&sent);
  assert(encode_market_summary_incremental_message(&sent, wire, 0) == 75);
  lies_market_summary_incremental_message(&sent, wire, 0);
  assert(decode_market_summary_incremental_message(&got, wire, 0) == 75);
  equal_market_summary_incremental_message(&got, &sent);

  for (size_t i = 0; i < 75; i++) { wire[i] = arbitrary(); }
  assert(decode_market_summary_incremental_message(&got, wire, 0) == 75);
  assert(encode_market_summary_incremental_message(&got, again, 0) == 75);
  for (size_t i = 0; i < 75; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Summary Snapshot Message: 119 bytes ------------------------------ */

/* MarketSummarySnapshotMessage */
typedef struct {
  uint8_t instrument_id[4];                  /* bytes 0 to 3 */
  uint8_t instrument_message_no[8];          /* bytes 4 to 11 */
  uint8_t transact_time[8];                  /* bytes 12 to 19 */
  uint8_t trading_session_date[2];           /* bytes 20 to 21 */
  uint8_t instrument_trading_status;         /* byte 22 */
  uint8_t snapshot_message_instructions[2];  /* bytes 23 to 24 */
  uint8_t snapshot_instruments_count[4];     /* bytes 25 to 28 */
  uint8_t last_incremental_message_seq[8];   /* bytes 29 to 36 */
  uint8_t last_trade_price[8];               /* bytes 37 to 44 */
  uint8_t last_trade_size[8];                /* bytes 45 to 52 */
  uint8_t last_trade_time[8];                /* bytes 53 to 60 */
  uint8_t total_volume_optional[8];          /* bytes 61 to 68 */
  uint8_t open_price[8];                     /* bytes 69 to 76 */
  uint8_t open_price_type;                   /* byte 77 */
  uint8_t high_price[8];                     /* bytes 78 to 85 */
  uint8_t low_price[8];                      /* bytes 86 to 93 */
  uint8_t close_price[8];                    /* bytes 94 to 101 */
  uint8_t open_interest[8];                  /* bytes 102 to 109 */
  uint8_t settlement_price[8];               /* bytes 110 to 117 */
  uint8_t settlement_price_type;             /* byte 118 */
} MarketSummarySnapshotMessage;

/* any Market Summary Snapshot Message at all: every byte one the checker chooses */
static void any_market_summary_snapshot_message(MarketSummarySnapshotMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument_message_no[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = arbitrary(); }
  record->instrument_trading_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->snapshot_message_instructions[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->snapshot_instruments_count[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_incremental_message_seq[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_trade_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_trade_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->total_volume_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->open_price[i] = arbitrary(); }
  record->open_price_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->close_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->open_interest[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = arbitrary(); }
  record->settlement_price_type = arbitrary();
}

/* Market Summary Snapshot Message to the wire: 119 bytes from at, returning where the next byte goes */
static size_t encode_market_summary_snapshot_message(const MarketSummarySnapshotMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_message_no[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_session_date[i]; }
  wire[at++] = record->instrument_trading_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->snapshot_message_instructions[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snapshot_instruments_count[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_incremental_message_seq[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_trade_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_trade_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_trade_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->total_volume_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->open_price[i]; }
  wire[at++] = record->open_price_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->close_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->open_interest[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_price[i]; }
  wire[at++] = record->settlement_price_type;

  return at;
}

/* Market Summary Snapshot Message off the wire: 119 bytes from at, returning where the next byte lies */
static size_t decode_market_summary_snapshot_message(MarketSummarySnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument_message_no[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = wire[at++]; }
  record->instrument_trading_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->snapshot_message_instructions[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->snapshot_instruments_count[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_incremental_message_seq[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_trade_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_trade_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->total_volume_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->open_price[i] = wire[at++]; }
  record->open_price_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->close_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->open_interest[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = wire[at++]; }
  record->settlement_price_type = wire[at++];

  return at;
}

/* every field of Market Summary Snapshot Message lies on the wire at its own offset */
static void lies_market_summary_snapshot_message(const MarketSummarySnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->instrument_message_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->trading_session_date[i]); }
  assert(wire[at + 22] == record->instrument_trading_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 23 + i] == record->snapshot_message_instructions[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->snapshot_instruments_count[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->last_incremental_message_seq[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 37 + i] == record->last_trade_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 45 + i] == record->last_trade_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 53 + i] == record->last_trade_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 61 + i] == record->total_volume_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 69 + i] == record->open_price[i]); }
  assert(wire[at + 77] == record->open_price_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 78 + i] == record->high_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 86 + i] == record->low_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 94 + i] == record->close_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 102 + i] == record->open_interest[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 110 + i] == record->settlement_price[i]); }
  assert(wire[at + 118] == record->settlement_price_type);
}

/* what was read of Market Summary Snapshot Message is what was written, byte for byte */
static void equal_market_summary_snapshot_message(const MarketSummarySnapshotMessage *read, const MarketSummarySnapshotMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_message_no[i] == written->instrument_message_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trading_session_date[i] == written->trading_session_date[i]); }
  assert(read->instrument_trading_status == written->instrument_trading_status);
  for (size_t i = 0; i < 2; i++) { assert(read->snapshot_message_instructions[i] == written->snapshot_message_instructions[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->snapshot_instruments_count[i] == written->snapshot_instruments_count[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_incremental_message_seq[i] == written->last_incremental_message_seq[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_trade_price[i] == written->last_trade_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_trade_size[i] == written->last_trade_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_trade_time[i] == written->last_trade_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->total_volume_optional[i] == written->total_volume_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->open_price[i] == written->open_price[i]); }
  assert(read->open_price_type == written->open_price_type);
  for (size_t i = 0; i < 8; i++) { assert(read->high_price[i] == written->high_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->low_price[i] == written->low_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->close_price[i] == written->close_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->open_interest[i] == written->open_interest[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_price[i] == written->settlement_price[i]); }
  assert(read->settlement_price_type == written->settlement_price_type);
}

/* Market Summary Snapshot Message: written and read back, then read and written back */
static void check_market_summary_snapshot_message(void) {
  MarketSummarySnapshotMessage sent;
  MarketSummarySnapshotMessage got;
  uint8_t wire[119];
  uint8_t again[119];

  any_market_summary_snapshot_message(&sent);
  assert(encode_market_summary_snapshot_message(&sent, wire, 0) == 119);
  lies_market_summary_snapshot_message(&sent, wire, 0);
  assert(decode_market_summary_snapshot_message(&got, wire, 0) == 119);
  equal_market_summary_snapshot_message(&got, &sent);

  for (size_t i = 0; i < 119; i++) { wire[i] = arbitrary(); }
  assert(decode_market_summary_snapshot_message(&got, wire, 0) == 119);
  assert(encode_market_summary_snapshot_message(&got, again, 0) == 119);
  for (size_t i = 0; i < 119; i++) { assert(again[i] == wire[i]); }
}

/* ---- Index Value Snapshot Message: 80 bytes ---------------------------------- */

/* Contains the last calculated index value and the most recent Open-High-Low-Close values */
typedef struct {
  uint8_t instrument_id[4];                  /* bytes 0 to 3 */
  uint8_t transact_time[8];                  /* bytes 4 to 11 */
  uint8_t snapshot_message_instructions[2];  /* bytes 12 to 13 */
  uint8_t index_count[4];                    /* bytes 14 to 17 */
  uint8_t index_symbol[20];                  /* bytes 18 to 37 */
  uint8_t value[8];                          /* bytes 38 to 45 */
  uint8_t session_date[2];                   /* bytes 46 to 47 */
  uint8_t open_price[8];                     /* bytes 48 to 55 */
  uint8_t high_price[8];                     /* bytes 56 to 63 */
  uint8_t low_price[8];                      /* bytes 64 to 71 */
  uint8_t close_price[8];                    /* bytes 72 to 79 */
} IndexValueSnapshotMessage;

/* any Index Value Snapshot Message at all: every byte one the checker chooses */
static void any_index_value_snapshot_message(IndexValueSnapshotMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->snapshot_message_instructions[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->index_count[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->index_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->value[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->open_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->close_price[i] = arbitrary(); }
}

/* Index Value Snapshot Message to the wire: 80 bytes from at, returning where the next byte goes */
static size_t encode_index_value_snapshot_message(const IndexValueSnapshotMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->snapshot_message_instructions[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->index_count[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->index_symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->value[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->session_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->open_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->close_price[i]; }

  return at;
}

/* Index Value Snapshot Message off the wire: 80 bytes from at, returning where the next byte lies */
static size_t decode_index_value_snapshot_message(IndexValueSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->snapshot_message_instructions[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->index_count[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->index_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->value[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->open_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->close_price[i] = wire[at++]; }

  return at;
}

/* every field of Index Value Snapshot Message lies on the wire at its own offset */
static void lies_index_value_snapshot_message(const IndexValueSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->snapshot_message_instructions[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->index_count[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 18 + i] == record->index_symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->value[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 46 + i] == record->session_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->open_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->high_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 64 + i] == record->low_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 72 + i] == record->close_price[i]); }
}

/* what was read of Index Value Snapshot Message is what was written, byte for byte */
static void equal_index_value_snapshot_message(const IndexValueSnapshotMessage *read, const IndexValueSnapshotMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->snapshot_message_instructions[i] == written->snapshot_message_instructions[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->index_count[i] == written->index_count[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->index_symbol[i] == written->index_symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->value[i] == written->value[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->session_date[i] == written->session_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->open_price[i] == written->open_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->high_price[i] == written->high_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->low_price[i] == written->low_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->close_price[i] == written->close_price[i]); }
}

/* Index Value Snapshot Message: written and read back, then read and written back */
static void check_index_value_snapshot_message(void) {
  IndexValueSnapshotMessage sent;
  IndexValueSnapshotMessage got;
  uint8_t wire[80];
  uint8_t again[80];

  any_index_value_snapshot_message(&sent);
  assert(encode_index_value_snapshot_message(&sent, wire, 0) == 80);
  lies_index_value_snapshot_message(&sent, wire, 0);
  assert(decode_index_value_snapshot_message(&got, wire, 0) == 80);
  equal_index_value_snapshot_message(&got, &sent);

  for (size_t i = 0; i < 80; i++) { wire[i] = arbitrary(); }
  assert(decode_index_value_snapshot_message(&got, wire, 0) == 80);
  assert(encode_index_value_snapshot_message(&got, again, 0) == 80);
  for (size_t i = 0; i < 80; i++) { assert(again[i] == wire[i]); }
}

/* ---- Single Instrument Definition Incremental V 2 Message: 262 bytes --------- */

/* Sent on added/updated/deleted futures or option instrument on the market */
typedef struct {
  uint8_t instrument_id[4];                     /* bytes 0 to 3 */
  uint8_t instrument_message_no[8];             /* bytes 4 to 11 */
  uint8_t transact_time[8];                     /* bytes 12 to 19 */
  uint8_t trading_session_date[2];              /* bytes 20 to 21 */
  uint8_t instrument_trading_status;            /* byte 22 */
  uint8_t incremental_message_instructions[2];  /* bytes 23 to 24 */
  uint8_t instrument_update_action;             /* byte 25 */
  uint8_t symbol[25];                           /* bytes 26 to 50 */
  uint8_t product[8];                           /* bytes 51 to 58 */
  uint8_t description[120];                     /* bytes 59 to 178 */
  uint8_t instrument_type;                      /* byte 179 */
  uint8_t maturity_date[2];                     /* bytes 180 to 181 */
  uint8_t first_trading_session_date[2];        /* bytes 182 to 183 */
  uint8_t last_trading_session_date[2];         /* bytes 184 to 185 */
  uint8_t expiration_date[2];                   /* bytes 186 to 187 */
  uint8_t cfi_code[6];                          /* bytes 188 to 193 */
  uint8_t currency[3];                          /* bytes 194 to 196 */
  uint8_t price_increment[8];                   /* bytes 197 to 204 */
  uint8_t price_multiplier[8];                  /* bytes 205 to 212 */
  uint8_t underlying_symbol[25];                /* bytes 213 to 237 */
  uint8_t underlying_instrument_id[4];          /* bytes 238 to 241 */
  uint8_t put_or_call;                          /* byte 242 */
  uint8_t strike_price[8];                      /* bytes 243 to 250 */
  uint8_t shares_per_contract[8];               /* bytes 251 to 258 */
  uint8_t expiration_style;                     /* byte 259 */
  uint8_t exercise_style;                       /* byte 260 */
  uint8_t delivery;                             /* byte 261 */
} SingleInstrumentDefinitionIncrementalV2Message;

/* any Single Instrument Definition Incremental V 2 Message at all: every byte one the checker chooses */
static void any_single_instrument_definition_incremental_v2_message(SingleInstrumentDefinitionIncrementalV2Message *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument_message_no[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = arbitrary(); }
  record->instrument_trading_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->incremental_message_instructions[i] = arbitrary(); }
  record->instrument_update_action = arbitrary();
  for (size_t i = 0; i < 25; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->product[i] = arbitrary(); }
  for (size_t i = 0; i < 120; i++) { record->description[i] = arbitrary(); }
  record->instrument_type = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->maturity_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expiration_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->cfi_code[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_increment[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_multiplier[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->underlying_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->underlying_instrument_id[i] = arbitrary(); }
  record->put_or_call = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->shares_per_contract[i] = arbitrary(); }
  record->expiration_style = arbitrary();
  record->exercise_style = arbitrary();
  record->delivery = arbitrary();
}

/* Single Instrument Definition Incremental V 2 Message to the wire: 262 bytes from at, returning where the next byte goes */
static size_t encode_single_instrument_definition_incremental_v2_message(const SingleInstrumentDefinitionIncrementalV2Message *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_message_no[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_session_date[i]; }
  wire[at++] = record->instrument_trading_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->incremental_message_instructions[i]; }
  wire[at++] = record->instrument_update_action;
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->product[i]; }
  for (size_t i = 0; i < 120; i++) { wire[at++] = record->description[i]; }
  wire[at++] = record->instrument_type;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->first_trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->last_trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expiration_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->cfi_code[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_increment[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_multiplier[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->underlying_symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->underlying_instrument_id[i]; }
  wire[at++] = record->put_or_call;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->shares_per_contract[i]; }
  wire[at++] = record->expiration_style;
  wire[at++] = record->exercise_style;
  wire[at++] = record->delivery;

  return at;
}

/* Single Instrument Definition Incremental V 2 Message off the wire: 262 bytes from at, returning where the next byte lies */
static size_t decode_single_instrument_definition_incremental_v2_message(SingleInstrumentDefinitionIncrementalV2Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument_message_no[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = wire[at++]; }
  record->instrument_trading_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->incremental_message_instructions[i] = wire[at++]; }
  record->instrument_update_action = wire[at++];
  for (size_t i = 0; i < 25; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->product[i] = wire[at++]; }
  for (size_t i = 0; i < 120; i++) { record->description[i] = wire[at++]; }
  record->instrument_type = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->maturity_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expiration_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->cfi_code[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_increment[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_multiplier[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->underlying_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->underlying_instrument_id[i] = wire[at++]; }
  record->put_or_call = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->shares_per_contract[i] = wire[at++]; }
  record->expiration_style = wire[at++];
  record->exercise_style = wire[at++];
  record->delivery = wire[at++];

  return at;
}

/* every field of Single Instrument Definition Incremental V 2 Message lies on the wire at its own offset */
static void lies_single_instrument_definition_incremental_v2_message(const SingleInstrumentDefinitionIncrementalV2Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->instrument_message_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->trading_session_date[i]); }
  assert(wire[at + 22] == record->instrument_trading_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 23 + i] == record->incremental_message_instructions[i]); }
  assert(wire[at + 25] == record->instrument_update_action);
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 26 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 51 + i] == record->product[i]); }
  for (size_t i = 0; i < 120; i++) { assert(wire[at + 59 + i] == record->description[i]); }
  assert(wire[at + 179] == record->instrument_type);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 180 + i] == record->maturity_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 182 + i] == record->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 184 + i] == record->last_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 186 + i] == record->expiration_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 188 + i] == record->cfi_code[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 194 + i] == record->currency[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 197 + i] == record->price_increment[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 205 + i] == record->price_multiplier[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 213 + i] == record->underlying_symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 238 + i] == record->underlying_instrument_id[i]); }
  assert(wire[at + 242] == record->put_or_call);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 243 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 251 + i] == record->shares_per_contract[i]); }
  assert(wire[at + 259] == record->expiration_style);
  assert(wire[at + 260] == record->exercise_style);
  assert(wire[at + 261] == record->delivery);
}

/* what was read of Single Instrument Definition Incremental V 2 Message is what was written, byte for byte */
static void equal_single_instrument_definition_incremental_v2_message(const SingleInstrumentDefinitionIncrementalV2Message *read, const SingleInstrumentDefinitionIncrementalV2Message *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_message_no[i] == written->instrument_message_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trading_session_date[i] == written->trading_session_date[i]); }
  assert(read->instrument_trading_status == written->instrument_trading_status);
  for (size_t i = 0; i < 2; i++) { assert(read->incremental_message_instructions[i] == written->incremental_message_instructions[i]); }
  assert(read->instrument_update_action == written->instrument_update_action);
  for (size_t i = 0; i < 25; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->product[i] == written->product[i]); }
  for (size_t i = 0; i < 120; i++) { assert(read->description[i] == written->description[i]); }
  assert(read->instrument_type == written->instrument_type);
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_date[i] == written->maturity_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->first_trading_session_date[i] == written->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->last_trading_session_date[i] == written->last_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expiration_date[i] == written->expiration_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->cfi_code[i] == written->cfi_code[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_increment[i] == written->price_increment[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_multiplier[i] == written->price_multiplier[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->underlying_symbol[i] == written->underlying_symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->underlying_instrument_id[i] == written->underlying_instrument_id[i]); }
  assert(read->put_or_call == written->put_or_call);
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->shares_per_contract[i] == written->shares_per_contract[i]); }
  assert(read->expiration_style == written->expiration_style);
  assert(read->exercise_style == written->exercise_style);
  assert(read->delivery == written->delivery);
}

/* Single Instrument Definition Incremental V 2 Message: written and read back, then read and written back */
static void check_single_instrument_definition_incremental_v2_message(void) {
  SingleInstrumentDefinitionIncrementalV2Message sent;
  SingleInstrumentDefinitionIncrementalV2Message got;
  uint8_t wire[262];
  uint8_t again[262];

  any_single_instrument_definition_incremental_v2_message(&sent);
  assert(encode_single_instrument_definition_incremental_v2_message(&sent, wire, 0) == 262);
  lies_single_instrument_definition_incremental_v2_message(&sent, wire, 0);
  assert(decode_single_instrument_definition_incremental_v2_message(&got, wire, 0) == 262);
  equal_single_instrument_definition_incremental_v2_message(&got, &sent);

  for (size_t i = 0; i < 262; i++) { wire[i] = arbitrary(); }
  assert(decode_single_instrument_definition_incremental_v2_message(&got, wire, 0) == 262);
  assert(encode_single_instrument_definition_incremental_v2_message(&got, again, 0) == 262);
  for (size_t i = 0; i < 262; i++) { assert(again[i] == wire[i]); }
}

/* ---- Single Instrument Definition Snapshot V 2 Message: 273 bytes ------------ */

/* Single futures or option instrument definition */
typedef struct {
  uint8_t instrument_id[4];                  /* bytes 0 to 3 */
  uint8_t instrument_message_no[8];          /* bytes 4 to 11 */
  uint8_t transact_time[8];                  /* bytes 12 to 19 */
  uint8_t trading_session_date[2];           /* bytes 20 to 21 */
  uint8_t instrument_trading_status;         /* byte 22 */
  uint8_t snapshot_message_instructions[2];  /* bytes 23 to 24 */
  uint8_t snapshot_instruments_count[4];     /* bytes 25 to 28 */
  uint8_t last_incremental_message_seq[8];   /* bytes 29 to 36 */
  uint8_t symbol[25];                        /* bytes 37 to 61 */
  uint8_t product[8];                        /* bytes 62 to 69 */
  uint8_t description[120];                  /* bytes 70 to 189 */
  uint8_t instrument_type;                   /* byte 190 */
  uint8_t maturity_date[2];                  /* bytes 191 to 192 */
  uint8_t first_trading_session_date[2];     /* bytes 193 to 194 */
  uint8_t last_trading_session_date[2];      /* bytes 195 to 196 */
  uint8_t expiration_date[2];                /* bytes 197 to 198 */
  uint8_t cfi_code[6];                       /* bytes 199 to 204 */
  uint8_t currency[3];                       /* bytes 205 to 207 */
  uint8_t price_increment[8];                /* bytes 208 to 215 */
  uint8_t price_multiplier[8];               /* bytes 216 to 223 */
  uint8_t underlying_symbol[25];             /* bytes 224 to 248 */
  uint8_t underlying_instrument_id[4];       /* bytes 249 to 252 */
  uint8_t put_or_call;                       /* byte 253 */
  uint8_t strike_price[8];                   /* bytes 254 to 261 */
  uint8_t shares_per_contract[8];            /* bytes 262 to 269 */
  uint8_t expiration_style;                  /* byte 270 */
  uint8_t exercise_style;                    /* byte 271 */
  uint8_t delivery;                          /* byte 272 */
} SingleInstrumentDefinitionSnapshotV2Message;

/* any Single Instrument Definition Snapshot V 2 Message at all: every byte one the checker chooses */
static void any_single_instrument_definition_snapshot_v2_message(SingleInstrumentDefinitionSnapshotV2Message *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument_message_no[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = arbitrary(); }
  record->instrument_trading_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->snapshot_message_instructions[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->snapshot_instruments_count[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_incremental_message_seq[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->product[i] = arbitrary(); }
  for (size_t i = 0; i < 120; i++) { record->description[i] = arbitrary(); }
  record->instrument_type = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->maturity_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expiration_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->cfi_code[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_increment[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_multiplier[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->underlying_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->underlying_instrument_id[i] = arbitrary(); }
  record->put_or_call = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->shares_per_contract[i] = arbitrary(); }
  record->expiration_style = arbitrary();
  record->exercise_style = arbitrary();
  record->delivery = arbitrary();
}

/* Single Instrument Definition Snapshot V 2 Message to the wire: 273 bytes from at, returning where the next byte goes */
static size_t encode_single_instrument_definition_snapshot_v2_message(const SingleInstrumentDefinitionSnapshotV2Message *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_message_no[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_session_date[i]; }
  wire[at++] = record->instrument_trading_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->snapshot_message_instructions[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snapshot_instruments_count[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_incremental_message_seq[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->product[i]; }
  for (size_t i = 0; i < 120; i++) { wire[at++] = record->description[i]; }
  wire[at++] = record->instrument_type;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->first_trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->last_trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expiration_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->cfi_code[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_increment[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_multiplier[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->underlying_symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->underlying_instrument_id[i]; }
  wire[at++] = record->put_or_call;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->shares_per_contract[i]; }
  wire[at++] = record->expiration_style;
  wire[at++] = record->exercise_style;
  wire[at++] = record->delivery;

  return at;
}

/* Single Instrument Definition Snapshot V 2 Message off the wire: 273 bytes from at, returning where the next byte lies */
static size_t decode_single_instrument_definition_snapshot_v2_message(SingleInstrumentDefinitionSnapshotV2Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument_message_no[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = wire[at++]; }
  record->instrument_trading_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->snapshot_message_instructions[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->snapshot_instruments_count[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_incremental_message_seq[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->product[i] = wire[at++]; }
  for (size_t i = 0; i < 120; i++) { record->description[i] = wire[at++]; }
  record->instrument_type = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->maturity_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expiration_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->cfi_code[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_increment[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_multiplier[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->underlying_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->underlying_instrument_id[i] = wire[at++]; }
  record->put_or_call = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->shares_per_contract[i] = wire[at++]; }
  record->expiration_style = wire[at++];
  record->exercise_style = wire[at++];
  record->delivery = wire[at++];

  return at;
}

/* every field of Single Instrument Definition Snapshot V 2 Message lies on the wire at its own offset */
static void lies_single_instrument_definition_snapshot_v2_message(const SingleInstrumentDefinitionSnapshotV2Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->instrument_message_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->trading_session_date[i]); }
  assert(wire[at + 22] == record->instrument_trading_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 23 + i] == record->snapshot_message_instructions[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->snapshot_instruments_count[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->last_incremental_message_seq[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 37 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 62 + i] == record->product[i]); }
  for (size_t i = 0; i < 120; i++) { assert(wire[at + 70 + i] == record->description[i]); }
  assert(wire[at + 190] == record->instrument_type);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 191 + i] == record->maturity_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 193 + i] == record->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 195 + i] == record->last_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 197 + i] == record->expiration_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 199 + i] == record->cfi_code[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 205 + i] == record->currency[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 208 + i] == record->price_increment[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 216 + i] == record->price_multiplier[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 224 + i] == record->underlying_symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 249 + i] == record->underlying_instrument_id[i]); }
  assert(wire[at + 253] == record->put_or_call);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 254 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 262 + i] == record->shares_per_contract[i]); }
  assert(wire[at + 270] == record->expiration_style);
  assert(wire[at + 271] == record->exercise_style);
  assert(wire[at + 272] == record->delivery);
}

/* what was read of Single Instrument Definition Snapshot V 2 Message is what was written, byte for byte */
static void equal_single_instrument_definition_snapshot_v2_message(const SingleInstrumentDefinitionSnapshotV2Message *read, const SingleInstrumentDefinitionSnapshotV2Message *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_message_no[i] == written->instrument_message_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trading_session_date[i] == written->trading_session_date[i]); }
  assert(read->instrument_trading_status == written->instrument_trading_status);
  for (size_t i = 0; i < 2; i++) { assert(read->snapshot_message_instructions[i] == written->snapshot_message_instructions[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->snapshot_instruments_count[i] == written->snapshot_instruments_count[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_incremental_message_seq[i] == written->last_incremental_message_seq[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->product[i] == written->product[i]); }
  for (size_t i = 0; i < 120; i++) { assert(read->description[i] == written->description[i]); }
  assert(read->instrument_type == written->instrument_type);
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_date[i] == written->maturity_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->first_trading_session_date[i] == written->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->last_trading_session_date[i] == written->last_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expiration_date[i] == written->expiration_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->cfi_code[i] == written->cfi_code[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_increment[i] == written->price_increment[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_multiplier[i] == written->price_multiplier[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->underlying_symbol[i] == written->underlying_symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->underlying_instrument_id[i] == written->underlying_instrument_id[i]); }
  assert(read->put_or_call == written->put_or_call);
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->shares_per_contract[i] == written->shares_per_contract[i]); }
  assert(read->expiration_style == written->expiration_style);
  assert(read->exercise_style == written->exercise_style);
  assert(read->delivery == written->delivery);
}

/* Single Instrument Definition Snapshot V 2 Message: written and read back, then read and written back */
static void check_single_instrument_definition_snapshot_v2_message(void) {
  SingleInstrumentDefinitionSnapshotV2Message sent;
  SingleInstrumentDefinitionSnapshotV2Message got;
  uint8_t wire[273];
  uint8_t again[273];

  any_single_instrument_definition_snapshot_v2_message(&sent);
  assert(encode_single_instrument_definition_snapshot_v2_message(&sent, wire, 0) == 273);
  lies_single_instrument_definition_snapshot_v2_message(&sent, wire, 0);
  assert(decode_single_instrument_definition_snapshot_v2_message(&got, wire, 0) == 273);
  equal_single_instrument_definition_snapshot_v2_message(&got, &sent);

  for (size_t i = 0; i < 273; i++) { wire[i] = arbitrary(); }
  assert(decode_single_instrument_definition_snapshot_v2_message(&got, wire, 0) == 273);
  assert(encode_single_instrument_definition_snapshot_v2_message(&got, again, 0) == 273);
  for (size_t i = 0; i < 273; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_instrument_trading_status_incremental_message();
  check_group_dimension();
  check_market_summary_incremental_message();
  check_market_summary_snapshot_message();
  check_index_value_snapshot_message();
  check_single_instrument_definition_incremental_v2_message();
  check_single_instrument_definition_snapshot_v2_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
