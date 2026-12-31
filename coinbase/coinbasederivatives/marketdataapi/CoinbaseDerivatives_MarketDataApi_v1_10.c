// coinbase/coinbasederivatives/marketdataapi/CoinbaseDerivatives_MarketDataApi_v1_10.c
/*
 * Coinbase Market Data Api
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
 *   - a run counted by a field
 *   - a block whose stated length holds more than its fields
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

/* ---- Packet Header: 24 bytes ------------------------------------------------- */

/* Coinbase Udp Common Header */
typedef struct {
  uint8_t sending_time[8];            /* bytes 0 to 7 */
  uint8_t seq_num[8];                 /* bytes 8 to 15 */
  uint8_t channel_id[2];              /* bytes 16 to 17 */
  uint8_t packet_flags;               /* byte 18 */
  uint8_t message_count;              /* byte 19 */
  uint8_t snapshot_instrument_id[4];  /* bytes 20 to 23 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->channel_id[i] = arbitrary(); }
  record->packet_flags = arbitrary();
  record->message_count = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->snapshot_instrument_id[i] = arbitrary(); }
}

/* Packet Header to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->channel_id[i]; }
  wire[at++] = record->packet_flags;
  wire[at++] = record->message_count;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snapshot_instrument_id[i]; }

  return at;
}

/* Packet Header off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->channel_id[i] = wire[at++]; }
  record->packet_flags = wire[at++];
  record->message_count = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->snapshot_instrument_id[i] = wire[at++]; }

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->channel_id[i]); }
  assert(wire[at + 18] == record->packet_flags);
  assert(wire[at + 19] == record->message_count);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->snapshot_instrument_id[i]); }
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->channel_id[i] == written->channel_id[i]); }
  assert(read->packet_flags == written->packet_flags);
  assert(read->message_count == written->message_count);
  for (size_t i = 0; i < 4; i++) { assert(read->snapshot_instrument_id[i] == written->snapshot_instrument_id[i]); }
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[24];
  uint8_t again[24];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 24);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 24);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 24);
  assert(encode_packet_header(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 10 bytes ------------------------------------------------ */

/* Coinbase Sbe Market Data message header — frame length plus standard SBE header */
typedef struct {
  uint8_t frame_length[2];  /* bytes 0 to 1 */
  uint8_t block_length[2];  /* bytes 2 to 3 */
  uint8_t template_id[2];   /* bytes 4 to 5 */
  uint8_t schema_id[2];     /* bytes 6 to 7 */
  uint8_t version[2];       /* bytes 8 to 9 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->frame_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
}

/* Message Header to the wire: 10 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->frame_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->template_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->schema_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }

  return at;
}

/* Message Header off the wire: 10 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->frame_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->frame_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->version[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->frame_length[i] == written->frame_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->template_id[i] == written->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->schema_id[i] == written->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[10];
  uint8_t again[10];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 10);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 10);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 10; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 10);
  assert(encode_message_header(&got, again, 0) == 10);
  for (size_t i = 0; i < 10; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instr Header: 22 bytes -------------------------------------------------- */

/* Instrument Header */
typedef struct {
  uint8_t instrument_flags;         /* byte 0 */
  uint8_t instrument_side;          /* byte 1 */
  uint8_t instrument_id[4];         /* bytes 2 to 5 */
  uint8_t instr_seq_num[4];         /* bytes 6 to 9 */
  uint8_t trading_session_date[2];  /* bytes 10 to 11 */
  uint8_t reserved[2];              /* bytes 12 to 13 */
  uint8_t transact_time[8];         /* bytes 14 to 21 */
} InstrHeader;

/* any Instr Header at all: every byte one the checker chooses */
static void any_instr_header(InstrHeader *record) {
  record->instrument_flags = arbitrary();
  record->instrument_side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instr_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
}

/* Instr Header to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_instr_header(const InstrHeader *record, uint8_t *wire, size_t at) {
  wire[at++] = record->instrument_flags;
  wire[at++] = record->instrument_side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instr_seq_num[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }

  return at;
}

/* Instr Header off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_instr_header(InstrHeader *record, const uint8_t *wire, size_t at) {
  record->instrument_flags = wire[at++];
  record->instrument_side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instr_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }

  return at;
}

/* every field of Instr Header lies on the wire at its own offset */
static void lies_instr_header(const InstrHeader *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->instrument_flags);
  assert(wire[at + 1] == record->instrument_side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 6 + i] == record->instr_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->reserved[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->transact_time[i]); }
}

/* what was read of Instr Header is what was written, byte for byte */
static void equal_instr_header(const InstrHeader *read, const InstrHeader *written) {
  assert(read->instrument_flags == written->instrument_flags);
  assert(read->instrument_side == written->instrument_side);
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instr_seq_num[i] == written->instr_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trading_session_date[i] == written->trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved[i] == written->reserved[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
}

/* Instr Header: written and read back, then read and written back */
static void check_instr_header(void) {
  InstrHeader sent;
  InstrHeader got;
  uint8_t wire[22];
  uint8_t again[22];

  any_instr_header(&sent);
  assert(encode_instr_header(&sent, wire, 0) == 22);
  lies_instr_header(&sent, wire, 0);
  assert(decode_instr_header(&got, wire, 0) == 22);
  equal_instr_header(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_instr_header(&got, wire, 0) == 22);
  assert(encode_instr_header(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logical Expiry: 8 bytes ------------------------------------------------- */

/* OutrightInstrumentDefinitionMessage */
typedef struct {
  uint8_t year[2];           /* bytes 0 to 1 */
  uint8_t month[2];          /* bytes 2 to 3 */
  uint8_t week_of_month[2];  /* bytes 4 to 5 */
  uint8_t day_of_month[2];   /* bytes 6 to 7 */
} LogicalExpiry;

/* any Logical Expiry at all: every byte one the checker chooses */
static void any_logical_expiry(LogicalExpiry *record) {
  for (size_t i = 0; i < 2; i++) { record->year[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->month[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->week_of_month[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->day_of_month[i] = arbitrary(); }
}

/* Logical Expiry to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_logical_expiry(const LogicalExpiry *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->year[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->month[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->week_of_month[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->day_of_month[i]; }

  return at;
}

/* Logical Expiry off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_logical_expiry(LogicalExpiry *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->year[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->month[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->week_of_month[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->day_of_month[i] = wire[at++]; }

  return at;
}

/* every field of Logical Expiry lies on the wire at its own offset */
static void lies_logical_expiry(const LogicalExpiry *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->year[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->month[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->week_of_month[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->day_of_month[i]); }
}

/* what was read of Logical Expiry is what was written, byte for byte */
static void equal_logical_expiry(const LogicalExpiry *read, const LogicalExpiry *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->year[i] == written->year[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->month[i] == written->month[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->week_of_month[i] == written->week_of_month[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->day_of_month[i] == written->day_of_month[i]); }
}

/* Logical Expiry: written and read back, then read and written back */
static void check_logical_expiry(void) {
  LogicalExpiry sent;
  LogicalExpiry got;
  uint8_t wire[8];
  uint8_t again[8];

  any_logical_expiry(&sent);
  assert(encode_logical_expiry(&sent, wire, 0) == 8);
  lies_logical_expiry(&sent, wire, 0);
  assert(decode_logical_expiry(&got, wire, 0) == 8);
  equal_logical_expiry(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_logical_expiry(&got, wire, 0) == 8);
  assert(encode_logical_expiry(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Outright Instrument Definition Message: 182 bytes ----------------------- */

/* OutrightInstrumentDefinitionMessage */
typedef struct {
  InstrHeader instr_header;                    /* bytes 0 to 21 */
  uint8_t symbol[24];                          /* bytes 22 to 45 */
  uint8_t product_code[8];                     /* bytes 46 to 53 */
  uint8_t description[32];                     /* bytes 54 to 85 */
  uint8_t tick_size[8];                        /* bytes 86 to 93 */
  uint8_t cfi_code[8];                         /* bytes 94 to 101 */
  uint8_t currency[8];                         /* bytes 102 to 109 */
  uint8_t first_trading_session_date[2];       /* bytes 110 to 111 */
  uint8_t last_trading_session_date[2];        /* bytes 112 to 113 */
  uint8_t old_contract_size[4];                /* bytes 114 to 117 */
  uint8_t prior_settlement_price_optional[8];  /* bytes 118 to 125 */
  uint8_t settlement_price[8];                 /* bytes 126 to 133 */
  uint8_t limit_down_price[8];                 /* bytes 134 to 141 */
  uint8_t limit_up_price[8];                   /* bytes 142 to 149 */
  uint8_t product_id[4];                       /* bytes 150 to 153 */
  uint8_t product_group;                       /* byte 154 */
  uint8_t trading_status;                      /* byte 155 */
  uint8_t definition_flags[2];                 /* bytes 156 to 157 */
  uint8_t contract_size[8];                    /* bytes 158 to 165 */
  LogicalExpiry logical_expiry;                /* bytes 166 to 173 */
  uint8_t funding_interval_minutes[4];         /* bytes 174 to 177 */
  uint8_t fair_value_limit[4];                 /* bytes 178 to 181 */
} OutrightInstrumentDefinitionMessage;

/* any Outright Instrument Definition Message at all: every byte one the checker chooses */
static void any_outright_instrument_definition_message(OutrightInstrumentDefinitionMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 24; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->product_code[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->description[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cfi_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->old_contract_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->prior_settlement_price_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_down_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_up_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  record->product_group = arbitrary();
  record->trading_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->definition_flags[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->contract_size[i] = arbitrary(); }
  any_logical_expiry(&record->logical_expiry);
  for (size_t i = 0; i < 4; i++) { record->funding_interval_minutes[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->fair_value_limit[i] = arbitrary(); }
}

/* Outright Instrument Definition Message to the wire: 182 bytes from at, returning where the next byte goes */
static size_t encode_outright_instrument_definition_message(const OutrightInstrumentDefinitionMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 24; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->product_code[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->description[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->tick_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cfi_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->first_trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->last_trading_session_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->old_contract_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->prior_settlement_price_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_down_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_up_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  wire[at++] = record->product_group;
  wire[at++] = record->trading_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->definition_flags[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->contract_size[i]; }
  at = encode_logical_expiry(&record->logical_expiry, wire, at);
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->funding_interval_minutes[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fair_value_limit[i]; }

  return at;
}

/* Outright Instrument Definition Message off the wire: 182 bytes from at, returning where the next byte lies */
static size_t decode_outright_instrument_definition_message(OutrightInstrumentDefinitionMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 24; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->product_code[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->description[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cfi_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->old_contract_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->prior_settlement_price_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_down_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_up_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  record->product_group = wire[at++];
  record->trading_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->definition_flags[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->contract_size[i] = wire[at++]; }
  at = decode_logical_expiry(&record->logical_expiry, wire, at);
  for (size_t i = 0; i < 4; i++) { record->funding_interval_minutes[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->fair_value_limit[i] = wire[at++]; }

  return at;
}

/* every field of Outright Instrument Definition Message lies on the wire at its own offset */
static void lies_outright_instrument_definition_message(const OutrightInstrumentDefinitionMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 24; i++) { assert(wire[at + 22 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->product_code[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 54 + i] == record->description[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 86 + i] == record->tick_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 94 + i] == record->cfi_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 102 + i] == record->currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 110 + i] == record->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 112 + i] == record->last_trading_session_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 114 + i] == record->old_contract_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 118 + i] == record->prior_settlement_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 126 + i] == record->settlement_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 134 + i] == record->limit_down_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 142 + i] == record->limit_up_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 150 + i] == record->product_id[i]); }
  assert(wire[at + 154] == record->product_group);
  assert(wire[at + 155] == record->trading_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 156 + i] == record->definition_flags[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 158 + i] == record->contract_size[i]); }
  lies_logical_expiry(&record->logical_expiry, wire, at + 166);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 174 + i] == record->funding_interval_minutes[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 178 + i] == record->fair_value_limit[i]); }
}

/* what was read of Outright Instrument Definition Message is what was written, byte for byte */
static void equal_outright_instrument_definition_message(const OutrightInstrumentDefinitionMessage *read, const OutrightInstrumentDefinitionMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 24; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->product_code[i] == written->product_code[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->description[i] == written->description[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->tick_size[i] == written->tick_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cfi_code[i] == written->cfi_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->first_trading_session_date[i] == written->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->last_trading_session_date[i] == written->last_trading_session_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->old_contract_size[i] == written->old_contract_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->prior_settlement_price_optional[i] == written->prior_settlement_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_price[i] == written->settlement_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_down_price[i] == written->limit_down_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_up_price[i] == written->limit_up_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  assert(read->product_group == written->product_group);
  assert(read->trading_status == written->trading_status);
  for (size_t i = 0; i < 2; i++) { assert(read->definition_flags[i] == written->definition_flags[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->contract_size[i] == written->contract_size[i]); }
  equal_logical_expiry(&read->logical_expiry, &written->logical_expiry);
  for (size_t i = 0; i < 4; i++) { assert(read->funding_interval_minutes[i] == written->funding_interval_minutes[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->fair_value_limit[i] == written->fair_value_limit[i]); }
}

/* Outright Instrument Definition Message: written and read back, then read and written back */
static void check_outright_instrument_definition_message(void) {
  OutrightInstrumentDefinitionMessage sent;
  OutrightInstrumentDefinitionMessage got;
  uint8_t wire[182];
  uint8_t again[182];

  any_outright_instrument_definition_message(&sent);
  assert(encode_outright_instrument_definition_message(&sent, wire, 0) == 182);
  lies_outright_instrument_definition_message(&sent, wire, 0);
  assert(decode_outright_instrument_definition_message(&got, wire, 0) == 182);
  equal_outright_instrument_definition_message(&got, &sent);

  for (size_t i = 0; i < 182; i++) { wire[i] = arbitrary(); }
  assert(decode_outright_instrument_definition_message(&got, wire, 0) == 182);
  assert(encode_outright_instrument_definition_message(&got, again, 0) == 182);
  for (size_t i = 0; i < 182; i++) { assert(again[i] == wire[i]); }
}

/* ---- Spread Instrument Definition Message: 175 bytes ------------------------- */

/* SpreadInstrumentDefinitionMessage */
typedef struct {
  InstrHeader instr_header;                    /* bytes 0 to 21 */
  uint8_t symbol[24];                          /* bytes 22 to 45 */
  uint8_t product_code[8];                     /* bytes 46 to 53 */
  uint8_t description[32];                     /* bytes 54 to 85 */
  uint8_t tick_size[8];                        /* bytes 86 to 93 */
  uint8_t cfi_code[8];                         /* bytes 94 to 101 */
  uint8_t currency[8];                         /* bytes 102 to 109 */
  uint8_t first_trading_session_date[2];       /* bytes 110 to 111 */
  uint8_t last_trading_session_date[2];        /* bytes 112 to 113 */
  uint8_t old_contract_size[4];                /* bytes 114 to 117 */
  uint8_t prior_settlement_price_optional[8];  /* bytes 118 to 125 */
  uint8_t settlement_price[8];                 /* bytes 126 to 133 */
  uint8_t limit_down_price[8];                 /* bytes 134 to 141 */
  uint8_t limit_up_price[8];                   /* bytes 142 to 149 */
  uint8_t product_id[4];                       /* bytes 150 to 153 */
  uint8_t product_group;                       /* byte 154 */
  uint8_t trading_status;                      /* byte 155 */
  uint8_t leg_1_instrument_id[4];              /* bytes 156 to 159 */
  uint8_t leg_2_instrument_id[4];              /* bytes 160 to 163 */
  uint8_t spread_buy_convention;               /* byte 164 */
  uint8_t definition_flags[2];                 /* bytes 165 to 166 */
  LogicalExpiry logical_expiry;                /* bytes 167 to 174 */
} SpreadInstrumentDefinitionMessage;

/* any Spread Instrument Definition Message at all: every byte one the checker chooses */
static void any_spread_instrument_definition_message(SpreadInstrumentDefinitionMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 24; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->product_code[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->description[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cfi_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->old_contract_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->prior_settlement_price_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_down_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_up_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  record->product_group = arbitrary();
  record->trading_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->leg_1_instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leg_2_instrument_id[i] = arbitrary(); }
  record->spread_buy_convention = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->definition_flags[i] = arbitrary(); }
  any_logical_expiry(&record->logical_expiry);
}

/* Spread Instrument Definition Message to the wire: 175 bytes from at, returning where the next byte goes */
static size_t encode_spread_instrument_definition_message(const SpreadInstrumentDefinitionMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 24; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->product_code[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->description[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->tick_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cfi_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->first_trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->last_trading_session_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->old_contract_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->prior_settlement_price_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_down_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_up_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  wire[at++] = record->product_group;
  wire[at++] = record->trading_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leg_1_instrument_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leg_2_instrument_id[i]; }
  wire[at++] = record->spread_buy_convention;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->definition_flags[i]; }
  at = encode_logical_expiry(&record->logical_expiry, wire, at);

  return at;
}

/* Spread Instrument Definition Message off the wire: 175 bytes from at, returning where the next byte lies */
static size_t decode_spread_instrument_definition_message(SpreadInstrumentDefinitionMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 24; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->product_code[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->description[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cfi_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->old_contract_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->prior_settlement_price_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_down_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_up_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  record->product_group = wire[at++];
  record->trading_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->leg_1_instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leg_2_instrument_id[i] = wire[at++]; }
  record->spread_buy_convention = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->definition_flags[i] = wire[at++]; }
  at = decode_logical_expiry(&record->logical_expiry, wire, at);

  return at;
}

/* every field of Spread Instrument Definition Message lies on the wire at its own offset */
static void lies_spread_instrument_definition_message(const SpreadInstrumentDefinitionMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 24; i++) { assert(wire[at + 22 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->product_code[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 54 + i] == record->description[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 86 + i] == record->tick_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 94 + i] == record->cfi_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 102 + i] == record->currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 110 + i] == record->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 112 + i] == record->last_trading_session_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 114 + i] == record->old_contract_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 118 + i] == record->prior_settlement_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 126 + i] == record->settlement_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 134 + i] == record->limit_down_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 142 + i] == record->limit_up_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 150 + i] == record->product_id[i]); }
  assert(wire[at + 154] == record->product_group);
  assert(wire[at + 155] == record->trading_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 156 + i] == record->leg_1_instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 160 + i] == record->leg_2_instrument_id[i]); }
  assert(wire[at + 164] == record->spread_buy_convention);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 165 + i] == record->definition_flags[i]); }
  lies_logical_expiry(&record->logical_expiry, wire, at + 167);
}

/* what was read of Spread Instrument Definition Message is what was written, byte for byte */
static void equal_spread_instrument_definition_message(const SpreadInstrumentDefinitionMessage *read, const SpreadInstrumentDefinitionMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 24; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->product_code[i] == written->product_code[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->description[i] == written->description[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->tick_size[i] == written->tick_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cfi_code[i] == written->cfi_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->first_trading_session_date[i] == written->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->last_trading_session_date[i] == written->last_trading_session_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->old_contract_size[i] == written->old_contract_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->prior_settlement_price_optional[i] == written->prior_settlement_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_price[i] == written->settlement_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_down_price[i] == written->limit_down_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_up_price[i] == written->limit_up_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  assert(read->product_group == written->product_group);
  assert(read->trading_status == written->trading_status);
  for (size_t i = 0; i < 4; i++) { assert(read->leg_1_instrument_id[i] == written->leg_1_instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leg_2_instrument_id[i] == written->leg_2_instrument_id[i]); }
  assert(read->spread_buy_convention == written->spread_buy_convention);
  for (size_t i = 0; i < 2; i++) { assert(read->definition_flags[i] == written->definition_flags[i]); }
  equal_logical_expiry(&read->logical_expiry, &written->logical_expiry);
}

/* Spread Instrument Definition Message: written and read back, then read and written back */
static void check_spread_instrument_definition_message(void) {
  SpreadInstrumentDefinitionMessage sent;
  SpreadInstrumentDefinitionMessage got;
  uint8_t wire[175];
  uint8_t again[175];

  any_spread_instrument_definition_message(&sent);
  assert(encode_spread_instrument_definition_message(&sent, wire, 0) == 175);
  lies_spread_instrument_definition_message(&sent, wire, 0);
  assert(decode_spread_instrument_definition_message(&got, wire, 0) == 175);
  equal_spread_instrument_definition_message(&got, &sent);

  for (size_t i = 0; i < 175; i++) { wire[i] = arbitrary(); }
  assert(decode_spread_instrument_definition_message(&got, wire, 0) == 175);
  assert(encode_spread_instrument_definition_message(&got, again, 0) == 175);
  for (size_t i = 0; i < 175; i++) { assert(again[i] == wire[i]); }
}

/* ---- Option Instrument Definition Message: 167 bytes ------------------------- */

/* OptionInstrumentDefinitionMessage */
typedef struct {
  InstrHeader instr_header;               /* bytes 0 to 21 */
  uint8_t symbol[24];                     /* bytes 22 to 45 */
  uint8_t product_code[8];                /* bytes 46 to 53 */
  uint8_t description[32];                /* bytes 54 to 85 */
  uint8_t small_tick[8];                  /* bytes 86 to 93 */
  uint8_t cfi_code[8];                    /* bytes 94 to 101 */
  uint8_t large_tick[8];                  /* bytes 102 to 109 */
  uint8_t large_tick_threshold[8];        /* bytes 110 to 117 */
  uint8_t strike_price[8];                /* bytes 118 to 125 */
  uint8_t first_trading_session_date[2];  /* bytes 126 to 127 */
  uint8_t last_trading_session_date[2];   /* bytes 128 to 129 */
  uint8_t prior_settlement_price[8];      /* bytes 130 to 137 */
  uint8_t settlement_price[8];            /* bytes 138 to 145 */
  uint8_t product_id[4];                  /* bytes 146 to 149 */
  uint8_t underlying_instrument_id[4];    /* bytes 150 to 153 */
  uint8_t product_group;                  /* byte 154 */
  uint8_t trading_status;                 /* byte 155 */
  uint8_t definition_flags[2];            /* bytes 156 to 157 */
  uint8_t option_expiry_type;             /* byte 158 */
  LogicalExpiry logical_expiry;           /* bytes 159 to 166 */
} OptionInstrumentDefinitionMessage;

/* any Option Instrument Definition Message at all: every byte one the checker chooses */
static void any_option_instrument_definition_message(OptionInstrumentDefinitionMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 24; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->product_code[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->description[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->small_tick[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cfi_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->large_tick[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->large_tick_threshold[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->prior_settlement_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->underlying_instrument_id[i] = arbitrary(); }
  record->product_group = arbitrary();
  record->trading_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->definition_flags[i] = arbitrary(); }
  record->option_expiry_type = arbitrary();
  any_logical_expiry(&record->logical_expiry);
}

/* Option Instrument Definition Message to the wire: 167 bytes from at, returning where the next byte goes */
static size_t encode_option_instrument_definition_message(const OptionInstrumentDefinitionMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 24; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->product_code[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->description[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->small_tick[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cfi_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->large_tick[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->large_tick_threshold[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->first_trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->last_trading_session_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->prior_settlement_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->underlying_instrument_id[i]; }
  wire[at++] = record->product_group;
  wire[at++] = record->trading_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->definition_flags[i]; }
  wire[at++] = record->option_expiry_type;
  at = encode_logical_expiry(&record->logical_expiry, wire, at);

  return at;
}

/* Option Instrument Definition Message off the wire: 167 bytes from at, returning where the next byte lies */
static size_t decode_option_instrument_definition_message(OptionInstrumentDefinitionMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 24; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->product_code[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->description[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->small_tick[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cfi_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->large_tick[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->large_tick_threshold[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->prior_settlement_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->underlying_instrument_id[i] = wire[at++]; }
  record->product_group = wire[at++];
  record->trading_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->definition_flags[i] = wire[at++]; }
  record->option_expiry_type = wire[at++];
  at = decode_logical_expiry(&record->logical_expiry, wire, at);

  return at;
}

/* every field of Option Instrument Definition Message lies on the wire at its own offset */
static void lies_option_instrument_definition_message(const OptionInstrumentDefinitionMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 24; i++) { assert(wire[at + 22 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->product_code[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 54 + i] == record->description[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 86 + i] == record->small_tick[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 94 + i] == record->cfi_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 102 + i] == record->large_tick[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 110 + i] == record->large_tick_threshold[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 118 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 126 + i] == record->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 128 + i] == record->last_trading_session_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 130 + i] == record->prior_settlement_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 138 + i] == record->settlement_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 146 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 150 + i] == record->underlying_instrument_id[i]); }
  assert(wire[at + 154] == record->product_group);
  assert(wire[at + 155] == record->trading_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 156 + i] == record->definition_flags[i]); }
  assert(wire[at + 158] == record->option_expiry_type);
  lies_logical_expiry(&record->logical_expiry, wire, at + 159);
}

/* what was read of Option Instrument Definition Message is what was written, byte for byte */
static void equal_option_instrument_definition_message(const OptionInstrumentDefinitionMessage *read, const OptionInstrumentDefinitionMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 24; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->product_code[i] == written->product_code[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->description[i] == written->description[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->small_tick[i] == written->small_tick[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cfi_code[i] == written->cfi_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->large_tick[i] == written->large_tick[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->large_tick_threshold[i] == written->large_tick_threshold[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->first_trading_session_date[i] == written->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->last_trading_session_date[i] == written->last_trading_session_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->prior_settlement_price[i] == written->prior_settlement_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_price[i] == written->settlement_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->underlying_instrument_id[i] == written->underlying_instrument_id[i]); }
  assert(read->product_group == written->product_group);
  assert(read->trading_status == written->trading_status);
  for (size_t i = 0; i < 2; i++) { assert(read->definition_flags[i] == written->definition_flags[i]); }
  assert(read->option_expiry_type == written->option_expiry_type);
  equal_logical_expiry(&read->logical_expiry, &written->logical_expiry);
}

/* Option Instrument Definition Message: written and read back, then read and written back */
static void check_option_instrument_definition_message(void) {
  OptionInstrumentDefinitionMessage sent;
  OptionInstrumentDefinitionMessage got;
  uint8_t wire[167];
  uint8_t again[167];

  any_option_instrument_definition_message(&sent);
  assert(encode_option_instrument_definition_message(&sent, wire, 0) == 167);
  lies_option_instrument_definition_message(&sent, wire, 0);
  assert(decode_option_instrument_definition_message(&got, wire, 0) == 167);
  equal_option_instrument_definition_message(&got, &sent);

  for (size_t i = 0; i < 167; i++) { wire[i] = arbitrary(); }
  assert(decode_option_instrument_definition_message(&got, wire, 0) == 167);
  assert(encode_option_instrument_definition_message(&got, again, 0) == 167);
  for (size_t i = 0; i < 167; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trading Status Update Message: 40 bytes --------------------------------- */

/* TradingStatusUpdateMessage */
typedef struct {
  InstrHeader instr_header;     /* bytes 0 to 21 */
  uint8_t limit_down_price[8];  /* bytes 22 to 29 */
  uint8_t limit_up_price[8];    /* bytes 30 to 37 */
  uint8_t trading_status;       /* byte 38 */
  uint8_t halt_reason;          /* byte 39 */
} TradingStatusUpdateMessage;

/* any Trading Status Update Message at all: every byte one the checker chooses */
static void any_trading_status_update_message(TradingStatusUpdateMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 8; i++) { record->limit_down_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_up_price[i] = arbitrary(); }
  record->trading_status = arbitrary();
  record->halt_reason = arbitrary();
}

/* Trading Status Update Message to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_trading_status_update_message(const TradingStatusUpdateMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_down_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_up_price[i]; }
  wire[at++] = record->trading_status;
  wire[at++] = record->halt_reason;

  return at;
}

/* Trading Status Update Message off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_trading_status_update_message(TradingStatusUpdateMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { record->limit_down_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_up_price[i] = wire[at++]; }
  record->trading_status = wire[at++];
  record->halt_reason = wire[at++];

  return at;
}

/* every field of Trading Status Update Message lies on the wire at its own offset */
static void lies_trading_status_update_message(const TradingStatusUpdateMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->limit_down_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->limit_up_price[i]); }
  assert(wire[at + 38] == record->trading_status);
  assert(wire[at + 39] == record->halt_reason);
}

/* what was read of Trading Status Update Message is what was written, byte for byte */
static void equal_trading_status_update_message(const TradingStatusUpdateMessage *read, const TradingStatusUpdateMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 8; i++) { assert(read->limit_down_price[i] == written->limit_down_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_up_price[i] == written->limit_up_price[i]); }
  assert(read->trading_status == written->trading_status);
  assert(read->halt_reason == written->halt_reason);
}

/* Trading Status Update Message: written and read back, then read and written back */
static void check_trading_status_update_message(void) {
  TradingStatusUpdateMessage sent;
  TradingStatusUpdateMessage got;
  uint8_t wire[40];
  uint8_t again[40];

  any_trading_status_update_message(&sent);
  assert(encode_trading_status_update_message(&sent, wire, 0) == 40);
  lies_trading_status_update_message(&sent, wire, 0);
  assert(decode_trading_status_update_message(&got, wire, 0) == 40);
  equal_trading_status_update_message(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_trading_status_update_message(&got, wire, 0) == 40);
  assert(encode_trading_status_update_message(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Put Message: 42 bytes --------------------------------------------- */

/* OrderPutMessage */
typedef struct {
  InstrHeader instr_header;  /* bytes 0 to 21 */
  uint8_t order_id[8];       /* bytes 22 to 29 */
  uint8_t price[8];          /* bytes 30 to 37 */
  uint8_t quantity[4];       /* bytes 38 to 41 */
} OrderPutMessage;

/* any Order Put Message at all: every byte one the checker chooses */
static void any_order_put_message(OrderPutMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
}

/* Order Put Message to the wire: 42 bytes from at, returning where the next byte goes */
static size_t encode_order_put_message(const OrderPutMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }

  return at;
}

/* Order Put Message off the wire: 42 bytes from at, returning where the next byte lies */
static size_t decode_order_put_message(OrderPutMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }

  return at;
}

/* every field of Order Put Message lies on the wire at its own offset */
static void lies_order_put_message(const OrderPutMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 38 + i] == record->quantity[i]); }
}

/* what was read of Order Put Message is what was written, byte for byte */
static void equal_order_put_message(const OrderPutMessage *read, const OrderPutMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
}

/* Order Put Message: written and read back, then read and written back */
static void check_order_put_message(void) {
  OrderPutMessage sent;
  OrderPutMessage got;
  uint8_t wire[42];
  uint8_t again[42];

  any_order_put_message(&sent);
  assert(encode_order_put_message(&sent, wire, 0) == 42);
  lies_order_put_message(&sent, wire, 0);
  assert(decode_order_put_message(&got, wire, 0) == 42);
  equal_order_put_message(&got, &sent);

  for (size_t i = 0; i < 42; i++) { wire[i] = arbitrary(); }
  assert(decode_order_put_message(&got, wire, 0) == 42);
  assert(encode_order_put_message(&got, again, 0) == 42);
  for (size_t i = 0; i < 42; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Delete Message: 30 bytes ------------------------------------------ */

/* OrderDeleteMessage */
typedef struct {
  InstrHeader instr_header;  /* bytes 0 to 21 */
  uint8_t order_id[8];       /* bytes 22 to 29 */
} OrderDeleteMessage;

/* any Order Delete Message at all: every byte one the checker chooses */
static void any_order_delete_message(OrderDeleteMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
}

/* Order Delete Message to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_order_delete_message(const OrderDeleteMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }

  return at;
}

/* Order Delete Message off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_order_delete_message(OrderDeleteMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Delete Message lies on the wire at its own offset */
static void lies_order_delete_message(const OrderDeleteMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->order_id[i]); }
}

/* what was read of Order Delete Message is what was written, byte for byte */
static void equal_order_delete_message(const OrderDeleteMessage *read, const OrderDeleteMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
}

/* Order Delete Message: written and read back, then read and written back */
static void check_order_delete_message(void) {
  OrderDeleteMessage sent;
  OrderDeleteMessage got;
  uint8_t wire[30];
  uint8_t again[30];

  any_order_delete_message(&sent);
  assert(encode_order_delete_message(&sent, wire, 0) == 30);
  lies_order_delete_message(&sent, wire, 0);
  assert(decode_order_delete_message(&got, wire, 0) == 30);
  equal_order_delete_message(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_order_delete_message(&got, wire, 0) == 30);
  assert(encode_order_delete_message(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Implied Order Update Message: 46 bytes ---------------------------------- */

/* ImpliedOrderUpdateMessage */
typedef struct {
  InstrHeader instr_header;  /* bytes 0 to 21 */
  uint8_t best_price[8];     /* bytes 22 to 29 */
  uint8_t next_price[8];     /* bytes 30 to 37 */
  uint8_t best_qty[4];       /* bytes 38 to 41 */
  uint8_t next_qty[4];       /* bytes 42 to 45 */
} ImpliedOrderUpdateMessage;

/* any Implied Order Update Message at all: every byte one the checker chooses */
static void any_implied_order_update_message(ImpliedOrderUpdateMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 8; i++) { record->best_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->next_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->next_qty[i] = arbitrary(); }
}

/* Implied Order Update Message to the wire: 46 bytes from at, returning where the next byte goes */
static size_t encode_implied_order_update_message(const ImpliedOrderUpdateMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->next_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->next_qty[i]; }

  return at;
}

/* Implied Order Update Message off the wire: 46 bytes from at, returning where the next byte lies */
static size_t decode_implied_order_update_message(ImpliedOrderUpdateMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { record->best_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->next_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->next_qty[i] = wire[at++]; }

  return at;
}

/* every field of Implied Order Update Message lies on the wire at its own offset */
static void lies_implied_order_update_message(const ImpliedOrderUpdateMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->best_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->next_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 38 + i] == record->best_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 42 + i] == record->next_qty[i]); }
}

/* what was read of Implied Order Update Message is what was written, byte for byte */
static void equal_implied_order_update_message(const ImpliedOrderUpdateMessage *read, const ImpliedOrderUpdateMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 8; i++) { assert(read->best_price[i] == written->best_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->next_price[i] == written->next_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_qty[i] == written->best_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->next_qty[i] == written->next_qty[i]); }
}

/* Implied Order Update Message: written and read back, then read and written back */
static void check_implied_order_update_message(void) {
  ImpliedOrderUpdateMessage sent;
  ImpliedOrderUpdateMessage got;
  uint8_t wire[46];
  uint8_t again[46];

  any_implied_order_update_message(&sent);
  assert(encode_implied_order_update_message(&sent, wire, 0) == 46);
  lies_implied_order_update_message(&sent, wire, 0);
  assert(decode_implied_order_update_message(&got, wire, 0) == 46);
  equal_implied_order_update_message(&got, &sent);

  for (size_t i = 0; i < 46; i++) { wire[i] = arbitrary(); }
  assert(decode_implied_order_update_message(&got, wire, 0) == 46);
  assert(encode_implied_order_update_message(&got, again, 0) == 46);
  for (size_t i = 0; i < 46; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Summary Message: 58 bytes ----------------------------------------- */

/* TradeSummaryMessage */
typedef struct {
  InstrHeader instr_header;           /* bytes 0 to 21 */
  uint8_t aggressor_order_id[8];      /* bytes 22 to 29 */
  uint8_t aggressor_receive_time[8];  /* bytes 30 to 37 */
  uint8_t vwap_price[8];              /* bytes 38 to 45 */
  uint8_t deepest_price[8];           /* bytes 46 to 53 */
  uint8_t quantity[4];                /* bytes 54 to 57 */
} TradeSummaryMessage;

/* any Trade Summary Message at all: every byte one the checker chooses */
static void any_trade_summary_message(TradeSummaryMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 8; i++) { record->aggressor_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->aggressor_receive_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->vwap_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->deepest_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
}

/* Trade Summary Message to the wire: 58 bytes from at, returning where the next byte goes */
static size_t encode_trade_summary_message(const TradeSummaryMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->aggressor_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->aggressor_receive_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->vwap_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->deepest_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }

  return at;
}

/* Trade Summary Message off the wire: 58 bytes from at, returning where the next byte lies */
static size_t decode_trade_summary_message(TradeSummaryMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { record->aggressor_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->aggressor_receive_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->vwap_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->deepest_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }

  return at;
}

/* every field of Trade Summary Message lies on the wire at its own offset */
static void lies_trade_summary_message(const TradeSummaryMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->aggressor_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->aggressor_receive_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->vwap_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->deepest_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 54 + i] == record->quantity[i]); }
}

/* what was read of Trade Summary Message is what was written, byte for byte */
static void equal_trade_summary_message(const TradeSummaryMessage *read, const TradeSummaryMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 8; i++) { assert(read->aggressor_order_id[i] == written->aggressor_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->aggressor_receive_time[i] == written->aggressor_receive_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->vwap_price[i] == written->vwap_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->deepest_price[i] == written->deepest_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
}

/* Trade Summary Message: written and read back, then read and written back */
static void check_trade_summary_message(void) {
  TradeSummaryMessage sent;
  TradeSummaryMessage got;
  uint8_t wire[58];
  uint8_t again[58];

  any_trade_summary_message(&sent);
  assert(encode_trade_summary_message(&sent, wire, 0) == 58);
  lies_trade_summary_message(&sent, wire, 0);
  assert(decode_trade_summary_message(&got, wire, 0) == 58);
  equal_trade_summary_message(&got, &sent);

  for (size_t i = 0; i < 58; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_summary_message(&got, wire, 0) == 58);
  assert(encode_trade_summary_message(&got, again, 0) == 58);
  for (size_t i = 0; i < 58; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 58 bytes ------------------------------------------------- */

/* TradeMessage */
typedef struct {
  InstrHeader instr_header;  /* bytes 0 to 21 */
  uint8_t match_id[8];       /* bytes 22 to 29 */
  uint8_t buy_order_id[8];   /* bytes 30 to 37 */
  uint8_t sell_order_id[8];  /* bytes 38 to 45 */
  uint8_t price[8];          /* bytes 46 to 53 */
  uint8_t quantity[4];       /* bytes 54 to 57 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->buy_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sell_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
}

/* Trade Message to the wire: 58 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->buy_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sell_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }

  return at;
}

/* Trade Message off the wire: 58 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->buy_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sell_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->buy_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->sell_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 54 + i] == record->quantity[i]); }
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 8; i++) { assert(read->match_id[i] == written->match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->buy_order_id[i] == written->buy_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sell_order_id[i] == written->sell_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[58];
  uint8_t again[58];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 58);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 58);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 58; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 58);
  assert(encode_trade_message(&got, again, 0) == 58);
  for (size_t i = 0; i < 58; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Amend Message: 62 bytes ------------------------------------------- */

/* TradeAmendMessage */
typedef struct {
  InstrHeader instr_header;  /* bytes 0 to 21 */
  uint8_t match_id[8];       /* bytes 22 to 29 */
  uint8_t buy_order_id[8];   /* bytes 30 to 37 */
  uint8_t sell_order_id[8];  /* bytes 38 to 45 */
  uint8_t old_price[8];      /* bytes 46 to 53 */
  uint8_t new_price[8];      /* bytes 54 to 61 */
} TradeAmendMessage;

/* any Trade Amend Message at all: every byte one the checker chooses */
static void any_trade_amend_message(TradeAmendMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->buy_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sell_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->old_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->new_price[i] = arbitrary(); }
}

/* Trade Amend Message to the wire: 62 bytes from at, returning where the next byte goes */
static size_t encode_trade_amend_message(const TradeAmendMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->buy_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sell_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->old_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->new_price[i]; }

  return at;
}

/* Trade Amend Message off the wire: 62 bytes from at, returning where the next byte lies */
static size_t decode_trade_amend_message(TradeAmendMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->buy_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sell_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->old_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->new_price[i] = wire[at++]; }

  return at;
}

/* every field of Trade Amend Message lies on the wire at its own offset */
static void lies_trade_amend_message(const TradeAmendMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->buy_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->sell_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->old_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 54 + i] == record->new_price[i]); }
}

/* what was read of Trade Amend Message is what was written, byte for byte */
static void equal_trade_amend_message(const TradeAmendMessage *read, const TradeAmendMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 8; i++) { assert(read->match_id[i] == written->match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->buy_order_id[i] == written->buy_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sell_order_id[i] == written->sell_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->old_price[i] == written->old_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->new_price[i] == written->new_price[i]); }
}

/* Trade Amend Message: written and read back, then read and written back */
static void check_trade_amend_message(void) {
  TradeAmendMessage sent;
  TradeAmendMessage got;
  uint8_t wire[62];
  uint8_t again[62];

  any_trade_amend_message(&sent);
  assert(encode_trade_amend_message(&sent, wire, 0) == 62);
  lies_trade_amend_message(&sent, wire, 0);
  assert(decode_trade_amend_message(&got, wire, 0) == 62);
  equal_trade_amend_message(&got, &sent);

  for (size_t i = 0; i < 62; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_amend_message(&got, wire, 0) == 62);
  assert(encode_trade_amend_message(&got, again, 0) == 62);
  for (size_t i = 0; i < 62; i++) { assert(again[i] == wire[i]); }
}

/* ---- Spread Trade Amend Message: 94 bytes ------------------------------------ */

/* SpreadTradeAmendMessage */
typedef struct {
  InstrHeader instr_header;    /* bytes 0 to 21 */
  uint8_t match_id[8];         /* bytes 22 to 29 */
  uint8_t buy_order_id[8];     /* bytes 30 to 37 */
  uint8_t sell_order_id[8];    /* bytes 38 to 45 */
  uint8_t old_price[8];        /* bytes 46 to 53 */
  uint8_t new_price[8];        /* bytes 54 to 61 */
  uint8_t old_leg_1_price[8];  /* bytes 62 to 69 */
  uint8_t new_leg_1_price[8];  /* bytes 70 to 77 */
  uint8_t old_leg_2_price[8];  /* bytes 78 to 85 */
  uint8_t new_leg_2_price[8];  /* bytes 86 to 93 */
} SpreadTradeAmendMessage;

/* any Spread Trade Amend Message at all: every byte one the checker chooses */
static void any_spread_trade_amend_message(SpreadTradeAmendMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->buy_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sell_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->old_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->new_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->old_leg_1_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->new_leg_1_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->old_leg_2_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->new_leg_2_price[i] = arbitrary(); }
}

/* Spread Trade Amend Message to the wire: 94 bytes from at, returning where the next byte goes */
static size_t encode_spread_trade_amend_message(const SpreadTradeAmendMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->buy_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sell_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->old_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->new_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->old_leg_1_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->new_leg_1_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->old_leg_2_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->new_leg_2_price[i]; }

  return at;
}

/* Spread Trade Amend Message off the wire: 94 bytes from at, returning where the next byte lies */
static size_t decode_spread_trade_amend_message(SpreadTradeAmendMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->buy_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sell_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->old_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->new_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->old_leg_1_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->new_leg_1_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->old_leg_2_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->new_leg_2_price[i] = wire[at++]; }

  return at;
}

/* every field of Spread Trade Amend Message lies on the wire at its own offset */
static void lies_spread_trade_amend_message(const SpreadTradeAmendMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->buy_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->sell_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->old_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 54 + i] == record->new_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 62 + i] == record->old_leg_1_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 70 + i] == record->new_leg_1_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 78 + i] == record->old_leg_2_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 86 + i] == record->new_leg_2_price[i]); }
}

/* what was read of Spread Trade Amend Message is what was written, byte for byte */
static void equal_spread_trade_amend_message(const SpreadTradeAmendMessage *read, const SpreadTradeAmendMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 8; i++) { assert(read->match_id[i] == written->match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->buy_order_id[i] == written->buy_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sell_order_id[i] == written->sell_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->old_price[i] == written->old_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->new_price[i] == written->new_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->old_leg_1_price[i] == written->old_leg_1_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->new_leg_1_price[i] == written->new_leg_1_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->old_leg_2_price[i] == written->old_leg_2_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->new_leg_2_price[i] == written->new_leg_2_price[i]); }
}

/* Spread Trade Amend Message: written and read back, then read and written back */
static void check_spread_trade_amend_message(void) {
  SpreadTradeAmendMessage sent;
  SpreadTradeAmendMessage got;
  uint8_t wire[94];
  uint8_t again[94];

  any_spread_trade_amend_message(&sent);
  assert(encode_spread_trade_amend_message(&sent, wire, 0) == 94);
  lies_spread_trade_amend_message(&sent, wire, 0);
  assert(decode_spread_trade_amend_message(&got, wire, 0) == 94);
  equal_spread_trade_amend_message(&got, &sent);

  for (size_t i = 0; i < 94; i++) { wire[i] = arbitrary(); }
  assert(decode_spread_trade_amend_message(&got, wire, 0) == 94);
  assert(encode_spread_trade_amend_message(&got, again, 0) == 94);
  for (size_t i = 0; i < 94; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Bust Message: 46 bytes -------------------------------------------- */

/* TradeBustMessage */
typedef struct {
  InstrHeader instr_header;  /* bytes 0 to 21 */
  uint8_t match_id[8];       /* bytes 22 to 29 */
  uint8_t buy_order_id[8];   /* bytes 30 to 37 */
  uint8_t sell_order_id[8];  /* bytes 38 to 45 */
} TradeBustMessage;

/* any Trade Bust Message at all: every byte one the checker chooses */
static void any_trade_bust_message(TradeBustMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->buy_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sell_order_id[i] = arbitrary(); }
}

/* Trade Bust Message to the wire: 46 bytes from at, returning where the next byte goes */
static size_t encode_trade_bust_message(const TradeBustMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->buy_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sell_order_id[i]; }

  return at;
}

/* Trade Bust Message off the wire: 46 bytes from at, returning where the next byte lies */
static size_t decode_trade_bust_message(TradeBustMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->buy_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sell_order_id[i] = wire[at++]; }

  return at;
}

/* every field of Trade Bust Message lies on the wire at its own offset */
static void lies_trade_bust_message(const TradeBustMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->buy_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->sell_order_id[i]); }
}

/* what was read of Trade Bust Message is what was written, byte for byte */
static void equal_trade_bust_message(const TradeBustMessage *read, const TradeBustMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 8; i++) { assert(read->match_id[i] == written->match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->buy_order_id[i] == written->buy_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sell_order_id[i] == written->sell_order_id[i]); }
}

/* Trade Bust Message: written and read back, then read and written back */
static void check_trade_bust_message(void) {
  TradeBustMessage sent;
  TradeBustMessage got;
  uint8_t wire[46];
  uint8_t again[46];

  any_trade_bust_message(&sent);
  assert(encode_trade_bust_message(&sent, wire, 0) == 46);
  lies_trade_bust_message(&sent, wire, 0);
  assert(decode_trade_bust_message(&got, wire, 0) == 46);
  equal_trade_bust_message(&got, &sent);

  for (size_t i = 0; i < 46; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_bust_message(&got, wire, 0) == 46);
  assert(encode_trade_bust_message(&got, again, 0) == 46);
  for (size_t i = 0; i < 46; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Stat Message: 31 bytes ------------------------------------------- */

/* MarketStatMessage */
typedef struct {
  InstrHeader instr_header;  /* bytes 0 to 21 */
  uint8_t price[8];          /* bytes 22 to 29 */
  uint8_t stat_type;         /* byte 30 */
} MarketStatMessage;

/* any Market Stat Message at all: every byte one the checker chooses */
static void any_market_stat_message(MarketStatMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->stat_type = arbitrary();
}

/* Market Stat Message to the wire: 31 bytes from at, returning where the next byte goes */
static size_t encode_market_stat_message(const MarketStatMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->stat_type;

  return at;
}

/* Market Stat Message off the wire: 31 bytes from at, returning where the next byte lies */
static size_t decode_market_stat_message(MarketStatMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->stat_type = wire[at++];

  return at;
}

/* every field of Market Stat Message lies on the wire at its own offset */
static void lies_market_stat_message(const MarketStatMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->price[i]); }
  assert(wire[at + 30] == record->stat_type);
}

/* what was read of Market Stat Message is what was written, byte for byte */
static void equal_market_stat_message(const MarketStatMessage *read, const MarketStatMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->stat_type == written->stat_type);
}

/* Market Stat Message: written and read back, then read and written back */
static void check_market_stat_message(void) {
  MarketStatMessage sent;
  MarketStatMessage got;
  uint8_t wire[31];
  uint8_t again[31];

  any_market_stat_message(&sent);
  assert(encode_market_stat_message(&sent, wire, 0) == 31);
  lies_market_stat_message(&sent, wire, 0);
  assert(decode_market_stat_message(&got, wire, 0) == 31);
  equal_market_stat_message(&got, &sent);

  for (size_t i = 0; i < 31; i++) { wire[i] = arbitrary(); }
  assert(decode_market_stat_message(&got, wire, 0) == 31);
  assert(encode_market_stat_message(&got, again, 0) == 31);
  for (size_t i = 0; i < 31; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Session Volume Message: 34 bytes ---------------------------------- */

/* TradeSessionVolumeMessage */
typedef struct {
  InstrHeader instr_header;  /* bytes 0 to 21 */
  uint8_t vwap_price[8];     /* bytes 22 to 29 */
  uint8_t trade_volume[4];   /* bytes 30 to 33 */
} TradeSessionVolumeMessage;

/* any Trade Session Volume Message at all: every byte one the checker chooses */
static void any_trade_session_volume_message(TradeSessionVolumeMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 8; i++) { record->vwap_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = arbitrary(); }
}

/* Trade Session Volume Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_trade_session_volume_message(const TradeSessionVolumeMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->vwap_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_volume[i]; }

  return at;
}

/* Trade Session Volume Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_trade_session_volume_message(TradeSessionVolumeMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { record->vwap_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = wire[at++]; }

  return at;
}

/* every field of Trade Session Volume Message lies on the wire at its own offset */
static void lies_trade_session_volume_message(const TradeSessionVolumeMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->vwap_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->trade_volume[i]); }
}

/* what was read of Trade Session Volume Message is what was written, byte for byte */
static void equal_trade_session_volume_message(const TradeSessionVolumeMessage *read, const TradeSessionVolumeMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 8; i++) { assert(read->vwap_price[i] == written->vwap_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_volume[i] == written->trade_volume[i]); }
}

/* Trade Session Volume Message: written and read back, then read and written back */
static void check_trade_session_volume_message(void) {
  TradeSessionVolumeMessage sent;
  TradeSessionVolumeMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_trade_session_volume_message(&sent);
  assert(encode_trade_session_volume_message(&sent, wire, 0) == 34);
  lies_trade_session_volume_message(&sent, wire, 0);
  assert(decode_trade_session_volume_message(&got, wire, 0) == 34);
  equal_trade_session_volume_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_session_volume_message(&got, wire, 0) == 34);
  assert(encode_trade_session_volume_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Open Interest Message: 26 bytes ----------------------------------------- */

/* OpenInterestMessage */
typedef struct {
  InstrHeader instr_header;  /* bytes 0 to 21 */
  uint8_t quantity[4];       /* bytes 22 to 25 */
} OpenInterestMessage;

/* any Open Interest Message at all: every byte one the checker chooses */
static void any_open_interest_message(OpenInterestMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
}

/* Open Interest Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_open_interest_message(const OpenInterestMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }

  return at;
}

/* Open Interest Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_open_interest_message(OpenInterestMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }

  return at;
}

/* every field of Open Interest Message lies on the wire at its own offset */
static void lies_open_interest_message(const OpenInterestMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->quantity[i]); }
}

/* what was read of Open Interest Message is what was written, byte for byte */
static void equal_open_interest_message(const OpenInterestMessage *read, const OpenInterestMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
}

/* Open Interest Message: written and read back, then read and written back */
static void check_open_interest_message(void) {
  OpenInterestMessage sent;
  OpenInterestMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_open_interest_message(&sent);
  assert(encode_open_interest_message(&sent, wire, 0) == 26);
  lies_open_interest_message(&sent, wire, 0);
  assert(decode_open_interest_message(&got, wire, 0) == 26);
  equal_open_interest_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_open_interest_message(&got, wire, 0) == 26);
  assert(encode_open_interest_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- Funding Rate Message: 71 bytes ------------------------------------------ */

/* FundingRateMessage */
typedef struct {
  InstrHeader instr_header;                 /* bytes 0 to 21 */
  uint8_t funding_rate[8];                  /* bytes 22 to 29 */
  uint8_t futures_mark_price[8];            /* bytes 30 to 37 */
  uint8_t spot_mark_price[8];               /* bytes 38 to 45 */
  uint8_t fair_value[8];                    /* bytes 46 to 53 */
  uint8_t final_funding_rate_timestamp[8];  /* bytes 54 to 61 */
  uint8_t correlation_id[8];                /* bytes 62 to 69 */
  uint8_t flags;                            /* byte 70 */
} FundingRateMessage;

/* any Funding Rate Message at all: every byte one the checker chooses */
static void any_funding_rate_message(FundingRateMessage *record) {
  any_instr_header(&record->instr_header);
  for (size_t i = 0; i < 8; i++) { record->funding_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->futures_mark_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->spot_mark_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fair_value[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->final_funding_rate_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->correlation_id[i] = arbitrary(); }
  record->flags = arbitrary();
}

/* Funding Rate Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_funding_rate_message(const FundingRateMessage *record, uint8_t *wire, size_t at) {
  at = encode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->funding_rate[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->futures_mark_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->spot_mark_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fair_value[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->final_funding_rate_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->correlation_id[i]; }
  wire[at++] = record->flags;

  return at;
}

/* Funding Rate Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_funding_rate_message(FundingRateMessage *record, const uint8_t *wire, size_t at) {
  at = decode_instr_header(&record->instr_header, wire, at);
  for (size_t i = 0; i < 8; i++) { record->funding_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->futures_mark_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->spot_mark_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fair_value[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->final_funding_rate_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->correlation_id[i] = wire[at++]; }
  record->flags = wire[at++];

  return at;
}

/* every field of Funding Rate Message lies on the wire at its own offset */
static void lies_funding_rate_message(const FundingRateMessage *record, const uint8_t *wire, size_t at) {
  lies_instr_header(&record->instr_header, wire, at + 0);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->funding_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->futures_mark_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->spot_mark_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->fair_value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 54 + i] == record->final_funding_rate_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 62 + i] == record->correlation_id[i]); }
  assert(wire[at + 70] == record->flags);
}

/* what was read of Funding Rate Message is what was written, byte for byte */
static void equal_funding_rate_message(const FundingRateMessage *read, const FundingRateMessage *written) {
  equal_instr_header(&read->instr_header, &written->instr_header);
  for (size_t i = 0; i < 8; i++) { assert(read->funding_rate[i] == written->funding_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->futures_mark_price[i] == written->futures_mark_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->spot_mark_price[i] == written->spot_mark_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fair_value[i] == written->fair_value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->final_funding_rate_timestamp[i] == written->final_funding_rate_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->correlation_id[i] == written->correlation_id[i]); }
  assert(read->flags == written->flags);
}

/* Funding Rate Message: written and read back, then read and written back */
static void check_funding_rate_message(void) {
  FundingRateMessage sent;
  FundingRateMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_funding_rate_message(&sent);
  assert(encode_funding_rate_message(&sent, wire, 0) == 71);
  lies_funding_rate_message(&sent, wire, 0);
  assert(decode_funding_rate_message(&got, wire, 0) == 71);
  equal_funding_rate_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_funding_rate_message(&got, wire, 0) == 71);
  assert(encode_funding_rate_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Start Of Outright Instrument Snapshot Message: 139 bytes ---------------- */

/* StartOfOutrightInstrumentSnapshotMessage */
typedef struct {
  uint8_t snapshot_seq_num[2];            /* bytes 0 to 1 */
  uint8_t last_instr_seq_num[4];          /* bytes 2 to 5 */
  uint8_t symbol[24];                     /* bytes 6 to 29 */
  uint8_t product_code[8];                /* bytes 30 to 37 */
  uint8_t description[32];                /* bytes 38 to 69 */
  uint8_t tick_size[8];                   /* bytes 70 to 77 */
  uint8_t cfi_code[8];                    /* bytes 78 to 85 */
  uint8_t currency[8];                    /* bytes 86 to 93 */
  uint8_t product_id[4];                  /* bytes 94 to 97 */
  uint8_t old_contract_size[4];           /* bytes 98 to 101 */
  uint8_t order_count[4];                 /* bytes 102 to 105 */
  uint8_t first_trading_session_date[2];  /* bytes 106 to 107 */
  uint8_t last_trading_session_date[2];   /* bytes 108 to 109 */
  uint8_t trading_session_date[2];        /* bytes 110 to 111 */
  uint8_t product_group;                  /* byte 112 */
  uint8_t trading_status;                 /* byte 113 */
  uint8_t contract_size[8];               /* bytes 114 to 121 */
  LogicalExpiry logical_expiry;           /* bytes 122 to 129 */
  uint8_t funding_interval_minutes[4];    /* bytes 130 to 133 */
  uint8_t fair_value_limit[4];            /* bytes 134 to 137 */
  uint8_t halt_reason;                    /* byte 138 */
} StartOfOutrightInstrumentSnapshotMessage;

/* any Start Of Outright Instrument Snapshot Message at all: every byte one the checker chooses */
static void any_start_of_outright_instrument_snapshot_message(StartOfOutrightInstrumentSnapshotMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->snapshot_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_instr_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 24; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->product_code[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->description[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cfi_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->old_contract_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_count[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = arbitrary(); }
  record->product_group = arbitrary();
  record->trading_status = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->contract_size[i] = arbitrary(); }
  any_logical_expiry(&record->logical_expiry);
  for (size_t i = 0; i < 4; i++) { record->funding_interval_minutes[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->fair_value_limit[i] = arbitrary(); }
  record->halt_reason = arbitrary();
}

/* Start Of Outright Instrument Snapshot Message to the wire: 139 bytes from at, returning where the next byte goes */
static size_t encode_start_of_outright_instrument_snapshot_message(const StartOfOutrightInstrumentSnapshotMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->snapshot_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_instr_seq_num[i]; }
  for (size_t i = 0; i < 24; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->product_code[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->description[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->tick_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cfi_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->old_contract_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_count[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->first_trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->last_trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_session_date[i]; }
  wire[at++] = record->product_group;
  wire[at++] = record->trading_status;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->contract_size[i]; }
  at = encode_logical_expiry(&record->logical_expiry, wire, at);
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->funding_interval_minutes[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fair_value_limit[i]; }
  wire[at++] = record->halt_reason;

  return at;
}

/* Start Of Outright Instrument Snapshot Message off the wire: 139 bytes from at, returning where the next byte lies */
static size_t decode_start_of_outright_instrument_snapshot_message(StartOfOutrightInstrumentSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->snapshot_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_instr_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 24; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->product_code[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->description[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cfi_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->old_contract_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_count[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = wire[at++]; }
  record->product_group = wire[at++];
  record->trading_status = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->contract_size[i] = wire[at++]; }
  at = decode_logical_expiry(&record->logical_expiry, wire, at);
  for (size_t i = 0; i < 4; i++) { record->funding_interval_minutes[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->fair_value_limit[i] = wire[at++]; }
  record->halt_reason = wire[at++];

  return at;
}

/* every field of Start Of Outright Instrument Snapshot Message lies on the wire at its own offset */
static void lies_start_of_outright_instrument_snapshot_message(const StartOfOutrightInstrumentSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->snapshot_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->last_instr_seq_num[i]); }
  for (size_t i = 0; i < 24; i++) { assert(wire[at + 6 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->product_code[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 38 + i] == record->description[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 70 + i] == record->tick_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 78 + i] == record->cfi_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 86 + i] == record->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 94 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 98 + i] == record->old_contract_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 102 + i] == record->order_count[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 106 + i] == record->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 108 + i] == record->last_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 110 + i] == record->trading_session_date[i]); }
  assert(wire[at + 112] == record->product_group);
  assert(wire[at + 113] == record->trading_status);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 114 + i] == record->contract_size[i]); }
  lies_logical_expiry(&record->logical_expiry, wire, at + 122);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 130 + i] == record->funding_interval_minutes[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 134 + i] == record->fair_value_limit[i]); }
  assert(wire[at + 138] == record->halt_reason);
}

/* what was read of Start Of Outright Instrument Snapshot Message is what was written, byte for byte */
static void equal_start_of_outright_instrument_snapshot_message(const StartOfOutrightInstrumentSnapshotMessage *read, const StartOfOutrightInstrumentSnapshotMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->snapshot_seq_num[i] == written->snapshot_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_instr_seq_num[i] == written->last_instr_seq_num[i]); }
  for (size_t i = 0; i < 24; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->product_code[i] == written->product_code[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->description[i] == written->description[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->tick_size[i] == written->tick_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cfi_code[i] == written->cfi_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->old_contract_size[i] == written->old_contract_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_count[i] == written->order_count[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->first_trading_session_date[i] == written->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->last_trading_session_date[i] == written->last_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trading_session_date[i] == written->trading_session_date[i]); }
  assert(read->product_group == written->product_group);
  assert(read->trading_status == written->trading_status);
  for (size_t i = 0; i < 8; i++) { assert(read->contract_size[i] == written->contract_size[i]); }
  equal_logical_expiry(&read->logical_expiry, &written->logical_expiry);
  for (size_t i = 0; i < 4; i++) { assert(read->funding_interval_minutes[i] == written->funding_interval_minutes[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->fair_value_limit[i] == written->fair_value_limit[i]); }
  assert(read->halt_reason == written->halt_reason);
}

/* Start Of Outright Instrument Snapshot Message: written and read back, then read and written back */
static void check_start_of_outright_instrument_snapshot_message(void) {
  StartOfOutrightInstrumentSnapshotMessage sent;
  StartOfOutrightInstrumentSnapshotMessage got;
  uint8_t wire[139];
  uint8_t again[139];

  any_start_of_outright_instrument_snapshot_message(&sent);
  assert(encode_start_of_outright_instrument_snapshot_message(&sent, wire, 0) == 139);
  lies_start_of_outright_instrument_snapshot_message(&sent, wire, 0);
  assert(decode_start_of_outright_instrument_snapshot_message(&got, wire, 0) == 139);
  equal_start_of_outright_instrument_snapshot_message(&got, &sent);

  for (size_t i = 0; i < 139; i++) { wire[i] = arbitrary(); }
  assert(decode_start_of_outright_instrument_snapshot_message(&got, wire, 0) == 139);
  assert(encode_start_of_outright_instrument_snapshot_message(&got, again, 0) == 139);
  for (size_t i = 0; i < 139; i++) { assert(again[i] == wire[i]); }
}

/* ---- Start Of Spread Instrument Snapshot Message: 132 bytes ------------------ */

/* StartOfSpreadInstrumentSnapshotMessage */
typedef struct {
  uint8_t snapshot_seq_num[2];            /* bytes 0 to 1 */
  uint8_t last_instr_seq_num[4];          /* bytes 2 to 5 */
  uint8_t symbol[24];                     /* bytes 6 to 29 */
  uint8_t product_code[8];                /* bytes 30 to 37 */
  uint8_t description[32];                /* bytes 38 to 69 */
  uint8_t tick_size[8];                   /* bytes 70 to 77 */
  uint8_t cfi_code[8];                    /* bytes 78 to 85 */
  uint8_t currency[8];                    /* bytes 86 to 93 */
  uint8_t product_id[4];                  /* bytes 94 to 97 */
  uint8_t old_contract_size[4];           /* bytes 98 to 101 */
  uint8_t order_count[4];                 /* bytes 102 to 105 */
  uint8_t first_trading_session_date[2];  /* bytes 106 to 107 */
  uint8_t last_trading_session_date[2];   /* bytes 108 to 109 */
  uint8_t trading_session_date[2];        /* bytes 110 to 111 */
  uint8_t product_group;                  /* byte 112 */
  uint8_t trading_status;                 /* byte 113 */
  uint8_t leg_1_instrument_id[4];         /* bytes 114 to 117 */
  uint8_t leg_2_instrument_id[4];         /* bytes 118 to 121 */
  uint8_t spread_buy_convention;          /* byte 122 */
  LogicalExpiry logical_expiry;           /* bytes 123 to 130 */
  uint8_t halt_reason;                    /* byte 131 */
} StartOfSpreadInstrumentSnapshotMessage;

/* any Start Of Spread Instrument Snapshot Message at all: every byte one the checker chooses */
static void any_start_of_spread_instrument_snapshot_message(StartOfSpreadInstrumentSnapshotMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->snapshot_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_instr_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 24; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->product_code[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->description[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cfi_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->old_contract_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_count[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = arbitrary(); }
  record->product_group = arbitrary();
  record->trading_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->leg_1_instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leg_2_instrument_id[i] = arbitrary(); }
  record->spread_buy_convention = arbitrary();
  any_logical_expiry(&record->logical_expiry);
  record->halt_reason = arbitrary();
}

/* Start Of Spread Instrument Snapshot Message to the wire: 132 bytes from at, returning where the next byte goes */
static size_t encode_start_of_spread_instrument_snapshot_message(const StartOfSpreadInstrumentSnapshotMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->snapshot_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_instr_seq_num[i]; }
  for (size_t i = 0; i < 24; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->product_code[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->description[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->tick_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cfi_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->old_contract_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_count[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->first_trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->last_trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_session_date[i]; }
  wire[at++] = record->product_group;
  wire[at++] = record->trading_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leg_1_instrument_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leg_2_instrument_id[i]; }
  wire[at++] = record->spread_buy_convention;
  at = encode_logical_expiry(&record->logical_expiry, wire, at);
  wire[at++] = record->halt_reason;

  return at;
}

/* Start Of Spread Instrument Snapshot Message off the wire: 132 bytes from at, returning where the next byte lies */
static size_t decode_start_of_spread_instrument_snapshot_message(StartOfSpreadInstrumentSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->snapshot_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_instr_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 24; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->product_code[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->description[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cfi_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->old_contract_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_count[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = wire[at++]; }
  record->product_group = wire[at++];
  record->trading_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->leg_1_instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leg_2_instrument_id[i] = wire[at++]; }
  record->spread_buy_convention = wire[at++];
  at = decode_logical_expiry(&record->logical_expiry, wire, at);
  record->halt_reason = wire[at++];

  return at;
}

/* every field of Start Of Spread Instrument Snapshot Message lies on the wire at its own offset */
static void lies_start_of_spread_instrument_snapshot_message(const StartOfSpreadInstrumentSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->snapshot_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->last_instr_seq_num[i]); }
  for (size_t i = 0; i < 24; i++) { assert(wire[at + 6 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->product_code[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 38 + i] == record->description[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 70 + i] == record->tick_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 78 + i] == record->cfi_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 86 + i] == record->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 94 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 98 + i] == record->old_contract_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 102 + i] == record->order_count[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 106 + i] == record->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 108 + i] == record->last_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 110 + i] == record->trading_session_date[i]); }
  assert(wire[at + 112] == record->product_group);
  assert(wire[at + 113] == record->trading_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 114 + i] == record->leg_1_instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 118 + i] == record->leg_2_instrument_id[i]); }
  assert(wire[at + 122] == record->spread_buy_convention);
  lies_logical_expiry(&record->logical_expiry, wire, at + 123);
  assert(wire[at + 131] == record->halt_reason);
}

/* what was read of Start Of Spread Instrument Snapshot Message is what was written, byte for byte */
static void equal_start_of_spread_instrument_snapshot_message(const StartOfSpreadInstrumentSnapshotMessage *read, const StartOfSpreadInstrumentSnapshotMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->snapshot_seq_num[i] == written->snapshot_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_instr_seq_num[i] == written->last_instr_seq_num[i]); }
  for (size_t i = 0; i < 24; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->product_code[i] == written->product_code[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->description[i] == written->description[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->tick_size[i] == written->tick_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cfi_code[i] == written->cfi_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->old_contract_size[i] == written->old_contract_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_count[i] == written->order_count[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->first_trading_session_date[i] == written->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->last_trading_session_date[i] == written->last_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trading_session_date[i] == written->trading_session_date[i]); }
  assert(read->product_group == written->product_group);
  assert(read->trading_status == written->trading_status);
  for (size_t i = 0; i < 4; i++) { assert(read->leg_1_instrument_id[i] == written->leg_1_instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leg_2_instrument_id[i] == written->leg_2_instrument_id[i]); }
  assert(read->spread_buy_convention == written->spread_buy_convention);
  equal_logical_expiry(&read->logical_expiry, &written->logical_expiry);
  assert(read->halt_reason == written->halt_reason);
}

/* Start Of Spread Instrument Snapshot Message: written and read back, then read and written back */
static void check_start_of_spread_instrument_snapshot_message(void) {
  StartOfSpreadInstrumentSnapshotMessage sent;
  StartOfSpreadInstrumentSnapshotMessage got;
  uint8_t wire[132];
  uint8_t again[132];

  any_start_of_spread_instrument_snapshot_message(&sent);
  assert(encode_start_of_spread_instrument_snapshot_message(&sent, wire, 0) == 132);
  lies_start_of_spread_instrument_snapshot_message(&sent, wire, 0);
  assert(decode_start_of_spread_instrument_snapshot_message(&got, wire, 0) == 132);
  equal_start_of_spread_instrument_snapshot_message(&got, &sent);

  for (size_t i = 0; i < 132; i++) { wire[i] = arbitrary(); }
  assert(decode_start_of_spread_instrument_snapshot_message(&got, wire, 0) == 132);
  assert(encode_start_of_spread_instrument_snapshot_message(&got, again, 0) == 132);
  for (size_t i = 0; i < 132; i++) { assert(again[i] == wire[i]); }
}

/* ---- Start Of Option Instrument Snapshot Message: 142 bytes ------------------ */

/* StartOfOptionInstrumentSnapshotMessage */
typedef struct {
  uint8_t snapshot_seq_num[2];            /* bytes 0 to 1 */
  uint8_t last_instr_seq_num[4];          /* bytes 2 to 5 */
  uint8_t symbol[24];                     /* bytes 6 to 29 */
  uint8_t product_code[8];                /* bytes 30 to 37 */
  uint8_t description[32];                /* bytes 38 to 69 */
  uint8_t small_tick[8];                  /* bytes 70 to 77 */
  uint8_t cfi_code[8];                    /* bytes 78 to 85 */
  uint8_t large_tick[8];                  /* bytes 86 to 93 */
  uint8_t large_tick_threshold[8];        /* bytes 94 to 101 */
  uint8_t strike_price[8];                /* bytes 102 to 109 */
  uint8_t product_id[4];                  /* bytes 110 to 113 */
  uint8_t underlying_instrument_id[4];    /* bytes 114 to 117 */
  uint8_t order_count[4];                 /* bytes 118 to 121 */
  uint8_t first_trading_session_date[2];  /* bytes 122 to 123 */
  uint8_t last_trading_session_date[2];   /* bytes 124 to 125 */
  uint8_t trading_session_date[2];        /* bytes 126 to 127 */
  uint8_t product_group;                  /* byte 128 */
  uint8_t trading_status;                 /* byte 129 */
  uint8_t definition_flags[2];            /* bytes 130 to 131 */
  uint8_t option_expiry_type;             /* byte 132 */
  LogicalExpiry logical_expiry;           /* bytes 133 to 140 */
  uint8_t halt_reason;                    /* byte 141 */
} StartOfOptionInstrumentSnapshotMessage;

/* any Start Of Option Instrument Snapshot Message at all: every byte one the checker chooses */
static void any_start_of_option_instrument_snapshot_message(StartOfOptionInstrumentSnapshotMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->snapshot_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_instr_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 24; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->product_code[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->description[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->small_tick[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cfi_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->large_tick[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->large_tick_threshold[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->underlying_instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_count[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = arbitrary(); }
  record->product_group = arbitrary();
  record->trading_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->definition_flags[i] = arbitrary(); }
  record->option_expiry_type = arbitrary();
  any_logical_expiry(&record->logical_expiry);
  record->halt_reason = arbitrary();
}

/* Start Of Option Instrument Snapshot Message to the wire: 142 bytes from at, returning where the next byte goes */
static size_t encode_start_of_option_instrument_snapshot_message(const StartOfOptionInstrumentSnapshotMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->snapshot_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_instr_seq_num[i]; }
  for (size_t i = 0; i < 24; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->product_code[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->description[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->small_tick[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cfi_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->large_tick[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->large_tick_threshold[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->underlying_instrument_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_count[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->first_trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->last_trading_session_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_session_date[i]; }
  wire[at++] = record->product_group;
  wire[at++] = record->trading_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->definition_flags[i]; }
  wire[at++] = record->option_expiry_type;
  at = encode_logical_expiry(&record->logical_expiry, wire, at);
  wire[at++] = record->halt_reason;

  return at;
}

/* Start Of Option Instrument Snapshot Message off the wire: 142 bytes from at, returning where the next byte lies */
static size_t decode_start_of_option_instrument_snapshot_message(StartOfOptionInstrumentSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->snapshot_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_instr_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 24; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->product_code[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->description[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->small_tick[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cfi_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->large_tick[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->large_tick_threshold[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->underlying_instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_count[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->first_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->last_trading_session_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trading_session_date[i] = wire[at++]; }
  record->product_group = wire[at++];
  record->trading_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->definition_flags[i] = wire[at++]; }
  record->option_expiry_type = wire[at++];
  at = decode_logical_expiry(&record->logical_expiry, wire, at);
  record->halt_reason = wire[at++];

  return at;
}

/* every field of Start Of Option Instrument Snapshot Message lies on the wire at its own offset */
static void lies_start_of_option_instrument_snapshot_message(const StartOfOptionInstrumentSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->snapshot_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->last_instr_seq_num[i]); }
  for (size_t i = 0; i < 24; i++) { assert(wire[at + 6 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->product_code[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 38 + i] == record->description[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 70 + i] == record->small_tick[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 78 + i] == record->cfi_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 86 + i] == record->large_tick[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 94 + i] == record->large_tick_threshold[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 102 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 110 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 114 + i] == record->underlying_instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 118 + i] == record->order_count[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 122 + i] == record->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 124 + i] == record->last_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 126 + i] == record->trading_session_date[i]); }
  assert(wire[at + 128] == record->product_group);
  assert(wire[at + 129] == record->trading_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 130 + i] == record->definition_flags[i]); }
  assert(wire[at + 132] == record->option_expiry_type);
  lies_logical_expiry(&record->logical_expiry, wire, at + 133);
  assert(wire[at + 141] == record->halt_reason);
}

/* what was read of Start Of Option Instrument Snapshot Message is what was written, byte for byte */
static void equal_start_of_option_instrument_snapshot_message(const StartOfOptionInstrumentSnapshotMessage *read, const StartOfOptionInstrumentSnapshotMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->snapshot_seq_num[i] == written->snapshot_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_instr_seq_num[i] == written->last_instr_seq_num[i]); }
  for (size_t i = 0; i < 24; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->product_code[i] == written->product_code[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->description[i] == written->description[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->small_tick[i] == written->small_tick[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cfi_code[i] == written->cfi_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->large_tick[i] == written->large_tick[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->large_tick_threshold[i] == written->large_tick_threshold[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->underlying_instrument_id[i] == written->underlying_instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_count[i] == written->order_count[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->first_trading_session_date[i] == written->first_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->last_trading_session_date[i] == written->last_trading_session_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trading_session_date[i] == written->trading_session_date[i]); }
  assert(read->product_group == written->product_group);
  assert(read->trading_status == written->trading_status);
  for (size_t i = 0; i < 2; i++) { assert(read->definition_flags[i] == written->definition_flags[i]); }
  assert(read->option_expiry_type == written->option_expiry_type);
  equal_logical_expiry(&read->logical_expiry, &written->logical_expiry);
  assert(read->halt_reason == written->halt_reason);
}

/* Start Of Option Instrument Snapshot Message: written and read back, then read and written back */
static void check_start_of_option_instrument_snapshot_message(void) {
  StartOfOptionInstrumentSnapshotMessage sent;
  StartOfOptionInstrumentSnapshotMessage got;
  uint8_t wire[142];
  uint8_t again[142];

  any_start_of_option_instrument_snapshot_message(&sent);
  assert(encode_start_of_option_instrument_snapshot_message(&sent, wire, 0) == 142);
  lies_start_of_option_instrument_snapshot_message(&sent, wire, 0);
  assert(decode_start_of_option_instrument_snapshot_message(&got, wire, 0) == 142);
  equal_start_of_option_instrument_snapshot_message(&got, &sent);

  for (size_t i = 0; i < 142; i++) { wire[i] = arbitrary(); }
  assert(decode_start_of_option_instrument_snapshot_message(&got, wire, 0) == 142);
  assert(encode_start_of_option_instrument_snapshot_message(&got, again, 0) == 142);
  for (size_t i = 0; i < 142; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Snapshot Message: 30 bytes ---------------------------------------- */

/* OrderSnapshotMessage */
typedef struct {
  uint8_t snapshot_seq_num[2];  /* bytes 0 to 1 */
  uint8_t quantity[4];          /* bytes 2 to 5 */
  uint8_t transact_time[8];     /* bytes 6 to 13 */
  uint8_t order_id[8];          /* bytes 14 to 21 */
  uint8_t price[8];             /* bytes 22 to 29 */
} OrderSnapshotMessage;

/* any Order Snapshot Message at all: every byte one the checker chooses */
static void any_order_snapshot_message(OrderSnapshotMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->snapshot_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
}

/* Order Snapshot Message to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_order_snapshot_message(const OrderSnapshotMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->snapshot_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }

  return at;
}

/* Order Snapshot Message off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_order_snapshot_message(OrderSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->snapshot_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }

  return at;
}

/* every field of Order Snapshot Message lies on the wire at its own offset */
static void lies_order_snapshot_message(const OrderSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->snapshot_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 6 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->price[i]); }
}

/* what was read of Order Snapshot Message is what was written, byte for byte */
static void equal_order_snapshot_message(const OrderSnapshotMessage *read, const OrderSnapshotMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->snapshot_seq_num[i] == written->snapshot_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
}

/* Order Snapshot Message: written and read back, then read and written back */
static void check_order_snapshot_message(void) {
  OrderSnapshotMessage sent;
  OrderSnapshotMessage got;
  uint8_t wire[30];
  uint8_t again[30];

  any_order_snapshot_message(&sent);
  assert(encode_order_snapshot_message(&sent, wire, 0) == 30);
  lies_order_snapshot_message(&sent, wire, 0);
  assert(decode_order_snapshot_message(&got, wire, 0) == 30);
  equal_order_snapshot_message(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_order_snapshot_message(&got, wire, 0) == 30);
  assert(encode_order_snapshot_message(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- End Of Snapshot Message: 216 bytes -------------------------------------- */

/* EndOfSnapshotMessage */
typedef struct {
  uint8_t snapshot_seq_num[2];                 /* bytes 0 to 1 */
  uint8_t trade_volume[4];                     /* bytes 2 to 5 */
  uint8_t indicative_open_price[8];            /* bytes 6 to 13 */
  uint8_t day_open_price[8];                   /* bytes 14 to 21 */
  uint8_t close_price[8];                      /* bytes 22 to 29 */
  uint8_t low_price[8];                        /* bytes 30 to 37 */
  uint8_t high_price[8];                       /* bytes 38 to 45 */
  uint8_t vwap_price_optional[8];              /* bytes 46 to 53 */
  uint8_t settlement_price[8];                 /* bytes 54 to 61 */
  uint8_t last_trade_price[8];                 /* bytes 62 to 69 */
  uint8_t last_trade_time[8];                  /* bytes 70 to 77 */
  uint8_t best_bid_implied_price[8];           /* bytes 78 to 85 */
  uint8_t best_ask_implied_price[8];           /* bytes 86 to 93 */
  uint8_t next_bid_implied_price[8];           /* bytes 94 to 101 */
  uint8_t next_ask_implied_price[8];           /* bytes 102 to 109 */
  uint8_t limit_down_price[8];                 /* bytes 110 to 117 */
  uint8_t limit_up_price[8];                   /* bytes 118 to 125 */
  uint8_t last_trade_qty[4];                   /* bytes 126 to 129 */
  uint8_t open_interest[4];                    /* bytes 130 to 133 */
  uint8_t best_bid_implied_qty[4];             /* bytes 134 to 137 */
  uint8_t best_ask_implied_qty[4];             /* bytes 138 to 141 */
  uint8_t next_bid_implied_qty[4];             /* bytes 142 to 145 */
  uint8_t next_ask_implied_qty[4];             /* bytes 146 to 149 */
  uint8_t prior_settlement_price_optional[8];  /* bytes 150 to 157 */
  uint8_t definition_flags[2];                 /* bytes 158 to 159 */
  uint8_t final_funding_rate[8];               /* bytes 160 to 167 */
  uint8_t final_futures_mark_price[8];         /* bytes 168 to 175 */
  uint8_t final_funding_rate_timestamp[8];     /* bytes 176 to 183 */
  uint8_t futures_mark_price_optional[8];      /* bytes 184 to 191 */
  uint8_t predicted_funding_rate[8];           /* bytes 192 to 199 */
  uint8_t spot_mark_price_optional[8];         /* bytes 200 to 207 */
  uint8_t fair_value_optional[8];              /* bytes 208 to 215 */
} EndOfSnapshotMessage;

/* any End Of Snapshot Message at all: every byte one the checker chooses */
static void any_end_of_snapshot_message(EndOfSnapshotMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->snapshot_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->indicative_open_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->day_open_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->close_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->vwap_price_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_trade_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_bid_implied_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_ask_implied_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->next_bid_implied_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->next_ask_implied_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_down_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_up_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_trade_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->open_interest[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_bid_implied_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_ask_implied_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->next_bid_implied_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->next_ask_implied_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->prior_settlement_price_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->definition_flags[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->final_funding_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->final_futures_mark_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->final_funding_rate_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->futures_mark_price_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->predicted_funding_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->spot_mark_price_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fair_value_optional[i] = arbitrary(); }
}

/* End Of Snapshot Message to the wire: 216 bytes from at, returning where the next byte goes */
static size_t encode_end_of_snapshot_message(const EndOfSnapshotMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->snapshot_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_volume[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->indicative_open_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->day_open_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->close_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->vwap_price_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_trade_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_trade_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_bid_implied_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_ask_implied_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->next_bid_implied_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->next_ask_implied_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_down_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_up_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_trade_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->open_interest[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_bid_implied_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_ask_implied_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->next_bid_implied_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->next_ask_implied_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->prior_settlement_price_optional[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->definition_flags[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->final_funding_rate[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->final_futures_mark_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->final_funding_rate_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->futures_mark_price_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->predicted_funding_rate[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->spot_mark_price_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fair_value_optional[i]; }

  return at;
}

/* End Of Snapshot Message off the wire: 216 bytes from at, returning where the next byte lies */
static size_t decode_end_of_snapshot_message(EndOfSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->snapshot_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->indicative_open_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->day_open_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->close_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->vwap_price_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_trade_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_bid_implied_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_ask_implied_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->next_bid_implied_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->next_ask_implied_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_down_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_up_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_trade_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->open_interest[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_bid_implied_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_ask_implied_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->next_bid_implied_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->next_ask_implied_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->prior_settlement_price_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->definition_flags[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->final_funding_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->final_futures_mark_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->final_funding_rate_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->futures_mark_price_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->predicted_funding_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->spot_mark_price_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fair_value_optional[i] = wire[at++]; }

  return at;
}

/* every field of End Of Snapshot Message lies on the wire at its own offset */
static void lies_end_of_snapshot_message(const EndOfSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->snapshot_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->trade_volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 6 + i] == record->indicative_open_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->day_open_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->close_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->low_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->high_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->vwap_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 54 + i] == record->settlement_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 62 + i] == record->last_trade_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 70 + i] == record->last_trade_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 78 + i] == record->best_bid_implied_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 86 + i] == record->best_ask_implied_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 94 + i] == record->next_bid_implied_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 102 + i] == record->next_ask_implied_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 110 + i] == record->limit_down_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 118 + i] == record->limit_up_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 126 + i] == record->last_trade_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 130 + i] == record->open_interest[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 134 + i] == record->best_bid_implied_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 138 + i] == record->best_ask_implied_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 142 + i] == record->next_bid_implied_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 146 + i] == record->next_ask_implied_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 150 + i] == record->prior_settlement_price_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 158 + i] == record->definition_flags[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 160 + i] == record->final_funding_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 168 + i] == record->final_futures_mark_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 176 + i] == record->final_funding_rate_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 184 + i] == record->futures_mark_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 192 + i] == record->predicted_funding_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 200 + i] == record->spot_mark_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 208 + i] == record->fair_value_optional[i]); }
}

/* what was read of End Of Snapshot Message is what was written, byte for byte */
static void equal_end_of_snapshot_message(const EndOfSnapshotMessage *read, const EndOfSnapshotMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->snapshot_seq_num[i] == written->snapshot_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_volume[i] == written->trade_volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->indicative_open_price[i] == written->indicative_open_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->day_open_price[i] == written->day_open_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->close_price[i] == written->close_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->low_price[i] == written->low_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->high_price[i] == written->high_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->vwap_price_optional[i] == written->vwap_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_price[i] == written->settlement_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_trade_price[i] == written->last_trade_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_trade_time[i] == written->last_trade_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_bid_implied_price[i] == written->best_bid_implied_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_ask_implied_price[i] == written->best_ask_implied_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->next_bid_implied_price[i] == written->next_bid_implied_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->next_ask_implied_price[i] == written->next_ask_implied_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_down_price[i] == written->limit_down_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_up_price[i] == written->limit_up_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_trade_qty[i] == written->last_trade_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->open_interest[i] == written->open_interest[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_bid_implied_qty[i] == written->best_bid_implied_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_ask_implied_qty[i] == written->best_ask_implied_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->next_bid_implied_qty[i] == written->next_bid_implied_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->next_ask_implied_qty[i] == written->next_ask_implied_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->prior_settlement_price_optional[i] == written->prior_settlement_price_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->definition_flags[i] == written->definition_flags[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->final_funding_rate[i] == written->final_funding_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->final_futures_mark_price[i] == written->final_futures_mark_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->final_funding_rate_timestamp[i] == written->final_funding_rate_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->futures_mark_price_optional[i] == written->futures_mark_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->predicted_funding_rate[i] == written->predicted_funding_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->spot_mark_price_optional[i] == written->spot_mark_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fair_value_optional[i] == written->fair_value_optional[i]); }
}

/* End Of Snapshot Message: written and read back, then read and written back */
static void check_end_of_snapshot_message(void) {
  EndOfSnapshotMessage sent;
  EndOfSnapshotMessage got;
  uint8_t wire[216];
  uint8_t again[216];

  any_end_of_snapshot_message(&sent);
  assert(encode_end_of_snapshot_message(&sent, wire, 0) == 216);
  lies_end_of_snapshot_message(&sent, wire, 0);
  assert(decode_end_of_snapshot_message(&got, wire, 0) == 216);
  equal_end_of_snapshot_message(&got, &sent);

  for (size_t i = 0; i < 216; i++) { wire[i] = arbitrary(); }
  assert(decode_end_of_snapshot_message(&got, wire, 0) == 216);
  assert(encode_end_of_snapshot_message(&got, again, 0) == 216);
  for (size_t i = 0; i < 216; i++) { assert(again[i] == wire[i]); }
}

/* ---- End Of Cycle Message: 4 bytes ------------------------------------------- */

/* EndOfCycleMessage */
typedef struct {
  uint8_t active_instrument_count[4];  /* bytes 0 to 3 */
} EndOfCycleMessage;

/* any End Of Cycle Message at all: every byte one the checker chooses */
static void any_end_of_cycle_message(EndOfCycleMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->active_instrument_count[i] = arbitrary(); }
}

/* End Of Cycle Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_end_of_cycle_message(const EndOfCycleMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->active_instrument_count[i]; }

  return at;
}

/* End Of Cycle Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_end_of_cycle_message(EndOfCycleMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->active_instrument_count[i] = wire[at++]; }

  return at;
}

/* every field of End Of Cycle Message lies on the wire at its own offset */
static void lies_end_of_cycle_message(const EndOfCycleMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->active_instrument_count[i]); }
}

/* what was read of End Of Cycle Message is what was written, byte for byte */
static void equal_end_of_cycle_message(const EndOfCycleMessage *read, const EndOfCycleMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->active_instrument_count[i] == written->active_instrument_count[i]); }
}

/* End Of Cycle Message: written and read back, then read and written back */
static void check_end_of_cycle_message(void) {
  EndOfCycleMessage sent;
  EndOfCycleMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_end_of_cycle_message(&sent);
  assert(encode_end_of_cycle_message(&sent, wire, 0) == 4);
  lies_end_of_cycle_message(&sent, wire, 0);
  assert(decode_end_of_cycle_message(&got, wire, 0) == 4);
  equal_end_of_cycle_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_end_of_cycle_message(&got, wire, 0) == 4);
  assert(encode_end_of_cycle_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Retransmit Request Message: 9 bytes ------------------------------------- */

/* RetransmitRequestMessage */
typedef struct {
  uint8_t begin_seq_num[8];  /* bytes 0 to 7 */
  uint8_t message_count;     /* byte 8 */
} RetransmitRequestMessage;

/* any Retransmit Request Message at all: every byte one the checker chooses */
static void any_retransmit_request_message(RetransmitRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->begin_seq_num[i] = arbitrary(); }
  record->message_count = arbitrary();
}

/* Retransmit Request Message to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_retransmit_request_message(const RetransmitRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->begin_seq_num[i]; }
  wire[at++] = record->message_count;

  return at;
}

/* Retransmit Request Message off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_retransmit_request_message(RetransmitRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->begin_seq_num[i] = wire[at++]; }
  record->message_count = wire[at++];

  return at;
}

/* every field of Retransmit Request Message lies on the wire at its own offset */
static void lies_retransmit_request_message(const RetransmitRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->begin_seq_num[i]); }
  assert(wire[at + 8] == record->message_count);
}

/* what was read of Retransmit Request Message is what was written, byte for byte */
static void equal_retransmit_request_message(const RetransmitRequestMessage *read, const RetransmitRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->begin_seq_num[i] == written->begin_seq_num[i]); }
  assert(read->message_count == written->message_count);
}

/* Retransmit Request Message: written and read back, then read and written back */
static void check_retransmit_request_message(void) {
  RetransmitRequestMessage sent;
  RetransmitRequestMessage got;
  uint8_t wire[9];
  uint8_t again[9];

  any_retransmit_request_message(&sent);
  assert(encode_retransmit_request_message(&sent, wire, 0) == 9);
  lies_retransmit_request_message(&sent, wire, 0);
  assert(decode_retransmit_request_message(&got, wire, 0) == 9);
  equal_retransmit_request_message(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_retransmit_request_message(&got, wire, 0) == 9);
  assert(encode_retransmit_request_message(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Retransmit Reject Message: 49 bytes ------------------------------------- */

/* RetransmitRejectMessage */
typedef struct {
  uint8_t retry_delay_nanos[8];  /* bytes 0 to 7 */
  uint8_t details[40];           /* bytes 8 to 47 */
  uint8_t reason;                /* byte 48 */
} RetransmitRejectMessage;

/* any Retransmit Reject Message at all: every byte one the checker chooses */
static void any_retransmit_reject_message(RetransmitRejectMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->retry_delay_nanos[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->details[i] = arbitrary(); }
  record->reason = arbitrary();
}

/* Retransmit Reject Message to the wire: 49 bytes from at, returning where the next byte goes */
static size_t encode_retransmit_reject_message(const RetransmitRejectMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->retry_delay_nanos[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->details[i]; }
  wire[at++] = record->reason;

  return at;
}

/* Retransmit Reject Message off the wire: 49 bytes from at, returning where the next byte lies */
static size_t decode_retransmit_reject_message(RetransmitRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->retry_delay_nanos[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->details[i] = wire[at++]; }
  record->reason = wire[at++];

  return at;
}

/* every field of Retransmit Reject Message lies on the wire at its own offset */
static void lies_retransmit_reject_message(const RetransmitRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->retry_delay_nanos[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 8 + i] == record->details[i]); }
  assert(wire[at + 48] == record->reason);
}

/* what was read of Retransmit Reject Message is what was written, byte for byte */
static void equal_retransmit_reject_message(const RetransmitRejectMessage *read, const RetransmitRejectMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->retry_delay_nanos[i] == written->retry_delay_nanos[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->details[i] == written->details[i]); }
  assert(read->reason == written->reason);
}

/* Retransmit Reject Message: written and read back, then read and written back */
static void check_retransmit_reject_message(void) {
  RetransmitRejectMessage sent;
  RetransmitRejectMessage got;
  uint8_t wire[49];
  uint8_t again[49];

  any_retransmit_reject_message(&sent);
  assert(encode_retransmit_reject_message(&sent, wire, 0) == 49);
  lies_retransmit_reject_message(&sent, wire, 0);
  assert(decode_retransmit_reject_message(&got, wire, 0) == 49);
  equal_retransmit_reject_message(&got, &sent);

  for (size_t i = 0; i < 49; i++) { wire[i] = arbitrary(); }
  assert(decode_retransmit_reject_message(&got, wire, 0) == 49);
  assert(encode_retransmit_reject_message(&got, again, 0) == 49);
  for (size_t i = 0; i < 49; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_instr_header();
  check_logical_expiry();
  check_outright_instrument_definition_message();
  check_spread_instrument_definition_message();
  check_option_instrument_definition_message();
  check_trading_status_update_message();
  check_order_put_message();
  check_order_delete_message();
  check_implied_order_update_message();
  check_trade_summary_message();
  check_trade_message();
  check_trade_amend_message();
  check_spread_trade_amend_message();
  check_trade_bust_message();
  check_market_stat_message();
  check_trade_session_volume_message();
  check_open_interest_message();
  check_funding_rate_message();
  check_start_of_outright_instrument_snapshot_message();
  check_start_of_spread_instrument_snapshot_message();
  check_start_of_option_instrument_snapshot_message();
  check_order_snapshot_message();
  check_end_of_snapshot_message();
  check_end_of_cycle_message();
  check_retransmit_request_message();
  check_retransmit_reject_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
