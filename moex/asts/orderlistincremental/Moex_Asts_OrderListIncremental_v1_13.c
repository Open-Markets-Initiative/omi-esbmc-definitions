// moex/asts/orderlistincremental/Moex_Asts_OrderListIncremental_v1_13.c
/*
 * Moscow Exchange SIMBA ASTS Order List Refresh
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

/* ---- Market Data Packet Header: 16 bytes ------------------------------------- */

/* Packet sending time, packet serial number, packet size and flags */
typedef struct {
  uint8_t msg_seq_num[4];   /* bytes 0 to 3 */
  uint8_t msg_size[2];      /* bytes 4 to 5 */
  uint8_t msg_flags[2];     /* bytes 6 to 7 */
  uint8_t sending_time[8];  /* bytes 8 to 15 */
} MarketDataPacketHeader;

/* any Market Data Packet Header at all: every byte one the checker chooses */
static void any_market_data_packet_header(MarketDataPacketHeader *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->msg_size[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->msg_flags[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
}

/* Market Data Packet Header to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_market_data_packet_header(const MarketDataPacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->msg_size[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->msg_flags[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }

  return at;
}

/* Market Data Packet Header off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_market_data_packet_header(MarketDataPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->msg_size[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->msg_flags[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }

  return at;
}

/* every field of Market Data Packet Header lies on the wire at its own offset */
static void lies_market_data_packet_header(const MarketDataPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->msg_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->msg_flags[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->sending_time[i]); }
}

/* what was read of Market Data Packet Header is what was written, byte for byte */
static void equal_market_data_packet_header(const MarketDataPacketHeader *read, const MarketDataPacketHeader *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->msg_size[i] == written->msg_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->msg_flags[i] == written->msg_flags[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
}

/* Market Data Packet Header: written and read back, then read and written back */
static void check_market_data_packet_header(void) {
  MarketDataPacketHeader sent;
  MarketDataPacketHeader got;
  uint8_t wire[16];
  uint8_t again[16];

  any_market_data_packet_header(&sent);
  assert(encode_market_data_packet_header(&sent, wire, 0) == 16);
  lies_market_data_packet_header(&sent, wire, 0);
  assert(decode_market_data_packet_header(&got, wire, 0) == 16);
  equal_market_data_packet_header(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_market_data_packet_header(&got, wire, 0) == 16);
  assert(encode_market_data_packet_header(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Incremental Packet Header: 12 bytes ------------------------------------- */

/* Start time of transaction processing in matching and the trading session identifier */
typedef struct {
  uint8_t transact_time[8];                /* bytes 0 to 7 */
  uint8_t exchange_trading_session_id[4];  /* bytes 8 to 11 */
} IncrementalPacketHeader;

/* any Incremental Packet Header at all: every byte one the checker chooses */
static void any_incremental_packet_header(IncrementalPacketHeader *record) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->exchange_trading_session_id[i] = arbitrary(); }
}

/* Incremental Packet Header to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_incremental_packet_header(const IncrementalPacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->exchange_trading_session_id[i]; }

  return at;
}

/* Incremental Packet Header off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_incremental_packet_header(IncrementalPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->exchange_trading_session_id[i] = wire[at++]; }

  return at;
}

/* every field of Incremental Packet Header lies on the wire at its own offset */
static void lies_incremental_packet_header(const IncrementalPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->exchange_trading_session_id[i]); }
}

/* what was read of Incremental Packet Header is what was written, byte for byte */
static void equal_incremental_packet_header(const IncrementalPacketHeader *read, const IncrementalPacketHeader *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->exchange_trading_session_id[i] == written->exchange_trading_session_id[i]); }
}

/* Incremental Packet Header: written and read back, then read and written back */
static void check_incremental_packet_header(void) {
  IncrementalPacketHeader sent;
  IncrementalPacketHeader got;
  uint8_t wire[12];
  uint8_t again[12];

  any_incremental_packet_header(&sent);
  assert(encode_incremental_packet_header(&sent, wire, 0) == 12);
  lies_incremental_packet_header(&sent, wire, 0);
  assert(decode_incremental_packet_header(&got, wire, 0) == 12);
  equal_incremental_packet_header(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_incremental_packet_header(&got, wire, 0) == 12);
  assert(encode_incremental_packet_header(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sbe Header: 8 bytes ----------------------------------------------------- */

/* Root block length, message template id, message schema id and schema version */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t template_id[2];   /* bytes 2 to 3 */
  uint8_t schema_id[2];     /* bytes 4 to 5 */
  uint8_t version[2];       /* bytes 6 to 7 */
} SbeHeader;

/* any Sbe Header at all: every byte one the checker chooses */
static void any_sbe_header(SbeHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
}

/* Sbe Header to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_sbe_header(const SbeHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->template_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->schema_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }

  return at;
}

/* Sbe Header off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_sbe_header(SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }

  return at;
}

/* every field of Sbe Header lies on the wire at its own offset */
static void lies_sbe_header(const SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->version[i]); }
}

/* what was read of Sbe Header is what was written, byte for byte */
static void equal_sbe_header(const SbeHeader *read, const SbeHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->template_id[i] == written->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->schema_id[i] == written->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
}

/* Sbe Header: written and read back, then read and written back */
static void check_sbe_header(void) {
  SbeHeader sent;
  SbeHeader got;
  uint8_t wire[8];
  uint8_t again[8];

  any_sbe_header(&sent);
  assert(encode_sbe_header(&sent, wire, 0) == 8);
  lies_sbe_header(&sent, wire, 0);
  assert(decode_sbe_header(&got, wire, 0) == 8);
  equal_sbe_header(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_sbe_header(&got, wire, 0) == 8);
  assert(encode_sbe_header(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Group Size: 3 bytes ----------------------------------------------------- */

/* groupSize */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t num_in_group;     /* byte 2 */
} GroupSize;

/* any Group Size at all: every byte one the checker chooses */
static void any_group_size(GroupSize *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  record->num_in_group = arbitrary();
}

/* Group Size to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_group_size(const GroupSize *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  wire[at++] = record->num_in_group;

  return at;
}

/* Group Size off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_group_size(GroupSize *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  record->num_in_group = wire[at++];

  return at;
}

/* every field of Group Size lies on the wire at its own offset */
static void lies_group_size(const GroupSize *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  assert(wire[at + 2] == record->num_in_group);
}

/* what was read of Group Size is what was written, byte for byte */
static void equal_group_size(const GroupSize *read, const GroupSize *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  assert(read->num_in_group == written->num_in_group);
}

/* Group Size: written and read back, then read and written back */
static void check_group_size(void) {
  GroupSize sent;
  GroupSize got;
  uint8_t wire[3];
  uint8_t again[3];

  any_group_size(&sent);
  assert(encode_group_size(&sent, wire, 0) == 3);
  lies_group_size(&sent, wire, 0);
  assert(decode_group_size(&got, wire, 0) == 3);
  equal_group_size(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_group_size(&got, wire, 0) == 3);
  assert(encode_group_size(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Update Message: 50 bytes ------------------------------------------ */

/* OrderUpdateMessage */
typedef struct {
  uint8_t md_entry_id[8];       /* bytes 0 to 7 */
  uint8_t md_entry_px[8];       /* bytes 8 to 15 */
  uint8_t md_entry_size[8];     /* bytes 16 to 23 */
  uint8_t md_flags[4];          /* bytes 24 to 27 */
  uint8_t rpt_seq_optional[4];  /* bytes 28 to 31 */
  uint8_t md_update_action;     /* byte 32 */
  uint8_t md_entry_type;        /* byte 33 */
  uint8_t board[4];             /* bytes 34 to 37 */
  uint8_t symbol[12];           /* bytes 38 to 49 */
} OrderUpdateMessage;

/* any Order Update Message at all: every byte one the checker chooses */
static void any_order_update_message(OrderUpdateMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->md_entry_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->md_flags[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq_optional[i] = arbitrary(); }
  record->md_update_action = arbitrary();
  record->md_entry_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->board[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
}

/* Order Update Message to the wire: 50 bytes from at, returning where the next byte goes */
static size_t encode_order_update_message(const OrderUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->md_flags[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq_optional[i]; }
  wire[at++] = record->md_update_action;
  wire[at++] = record->md_entry_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->board[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }

  return at;
}

/* Order Update Message off the wire: 50 bytes from at, returning where the next byte lies */
static size_t decode_order_update_message(OrderUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->md_entry_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->md_flags[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq_optional[i] = wire[at++]; }
  record->md_update_action = wire[at++];
  record->md_entry_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->board[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }

  return at;
}

/* every field of Order Update Message lies on the wire at its own offset */
static void lies_order_update_message(const OrderUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->md_entry_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->md_entry_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->md_entry_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->md_flags[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->rpt_seq_optional[i]); }
  assert(wire[at + 32] == record->md_update_action);
  assert(wire[at + 33] == record->md_entry_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 38 + i] == record->symbol[i]); }
}

/* what was read of Order Update Message is what was written, byte for byte */
static void equal_order_update_message(const OrderUpdateMessage *read, const OrderUpdateMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_id[i] == written->md_entry_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_px[i] == written->md_entry_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_size[i] == written->md_entry_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->md_flags[i] == written->md_flags[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq_optional[i] == written->rpt_seq_optional[i]); }
  assert(read->md_update_action == written->md_update_action);
  assert(read->md_entry_type == written->md_entry_type);
  for (size_t i = 0; i < 4; i++) { assert(read->board[i] == written->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
}

/* Order Update Message: written and read back, then read and written back */
static void check_order_update_message(void) {
  OrderUpdateMessage sent;
  OrderUpdateMessage got;
  uint8_t wire[50];
  uint8_t again[50];

  any_order_update_message(&sent);
  assert(encode_order_update_message(&sent, wire, 0) == 50);
  lies_order_update_message(&sent, wire, 0);
  assert(decode_order_update_message(&got, wire, 0) == 50);
  equal_order_update_message(&got, &sent);

  for (size_t i = 0; i < 50; i++) { wire[i] = arbitrary(); }
  assert(decode_order_update_message(&got, wire, 0) == 50);
  assert(encode_order_update_message(&got, again, 0) == 50);
  for (size_t i = 0; i < 50; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Execution Message: 74 bytes --------------------------------------- */

/* OrderExecutionMessage */
typedef struct {
  uint8_t md_entry_id[8];       /* bytes 0 to 7 */
  uint8_t md_entry_px[8];       /* bytes 8 to 15 */
  uint8_t md_entry_size[8];     /* bytes 16 to 23 */
  uint8_t last_px[8];           /* bytes 24 to 31 */
  uint8_t last_qty[8];          /* bytes 32 to 39 */
  uint8_t trade_id[8];          /* bytes 40 to 47 */
  uint8_t md_flags[4];          /* bytes 48 to 51 */
  uint8_t rpt_seq_optional[4];  /* bytes 52 to 55 */
  uint8_t md_update_action;     /* byte 56 */
  uint8_t md_entry_type;        /* byte 57 */
  uint8_t board[4];             /* bytes 58 to 61 */
  uint8_t symbol[12];           /* bytes 62 to 73 */
} OrderExecutionMessage;

/* any Order Execution Message at all: every byte one the checker chooses */
static void any_order_execution_message(OrderExecutionMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->md_entry_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->md_flags[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq_optional[i] = arbitrary(); }
  record->md_update_action = arbitrary();
  record->md_entry_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->board[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
}

/* Order Execution Message to the wire: 74 bytes from at, returning where the next byte goes */
static size_t encode_order_execution_message(const OrderExecutionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->md_flags[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq_optional[i]; }
  wire[at++] = record->md_update_action;
  wire[at++] = record->md_entry_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->board[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }

  return at;
}

/* Order Execution Message off the wire: 74 bytes from at, returning where the next byte lies */
static size_t decode_order_execution_message(OrderExecutionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->md_entry_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->md_flags[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq_optional[i] = wire[at++]; }
  record->md_update_action = wire[at++];
  record->md_entry_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->board[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }

  return at;
}

/* every field of Order Execution Message lies on the wire at its own offset */
static void lies_order_execution_message(const OrderExecutionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->md_entry_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->md_entry_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->md_entry_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->last_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->last_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 48 + i] == record->md_flags[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->rpt_seq_optional[i]); }
  assert(wire[at + 56] == record->md_update_action);
  assert(wire[at + 57] == record->md_entry_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 58 + i] == record->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 62 + i] == record->symbol[i]); }
}

/* what was read of Order Execution Message is what was written, byte for byte */
static void equal_order_execution_message(const OrderExecutionMessage *read, const OrderExecutionMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_id[i] == written->md_entry_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_px[i] == written->md_entry_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_size[i] == written->md_entry_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_px[i] == written->last_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_qty[i] == written->last_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->md_flags[i] == written->md_flags[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq_optional[i] == written->rpt_seq_optional[i]); }
  assert(read->md_update_action == written->md_update_action);
  assert(read->md_entry_type == written->md_entry_type);
  for (size_t i = 0; i < 4; i++) { assert(read->board[i] == written->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
}

/* Order Execution Message: written and read back, then read and written back */
static void check_order_execution_message(void) {
  OrderExecutionMessage sent;
  OrderExecutionMessage got;
  uint8_t wire[74];
  uint8_t again[74];

  any_order_execution_message(&sent);
  assert(encode_order_execution_message(&sent, wire, 0) == 74);
  lies_order_execution_message(&sent, wire, 0);
  assert(decode_order_execution_message(&got, wire, 0) == 74);
  equal_order_execution_message(&got, &sent);

  for (size_t i = 0; i < 74; i++) { wire[i] = arbitrary(); }
  assert(decode_order_execution_message(&got, wire, 0) == 74);
  assert(encode_order_execution_message(&got, again, 0) == 74);
  for (size_t i = 0; i < 74; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 49 bytes ------------------------------------------------- */

/* TradeMessage */
typedef struct {
  uint8_t last_px[8];           /* bytes 0 to 7 */
  uint8_t last_qty[8];          /* bytes 8 to 15 */
  uint8_t trade_id[8];          /* bytes 16 to 23 */
  uint8_t md_flags[4];          /* bytes 24 to 27 */
  uint8_t rpt_seq_optional[4];  /* bytes 28 to 31 */
  uint8_t md_update_action;     /* byte 32 */
  uint8_t board[4];             /* bytes 33 to 36 */
  uint8_t symbol[12];           /* bytes 37 to 48 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->md_flags[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq_optional[i] = arbitrary(); }
  record->md_update_action = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->board[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
}

/* Trade Message to the wire: 49 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->md_flags[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq_optional[i]; }
  wire[at++] = record->md_update_action;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->board[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }

  return at;
}

/* Trade Message off the wire: 49 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->md_flags[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq_optional[i] = wire[at++]; }
  record->md_update_action = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->board[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->last_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->last_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->md_flags[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->rpt_seq_optional[i]); }
  assert(wire[at + 32] == record->md_update_action);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 37 + i] == record->symbol[i]); }
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->last_px[i] == written->last_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_qty[i] == written->last_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->md_flags[i] == written->md_flags[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq_optional[i] == written->rpt_seq_optional[i]); }
  assert(read->md_update_action == written->md_update_action);
  for (size_t i = 0; i < 4; i++) { assert(read->board[i] == written->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[49];
  uint8_t again[49];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 49);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 49);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 49; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 49);
  assert(encode_trade_message(&got, again, 0) == 49);
  for (size_t i = 0; i < 49; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_market_data_packet_header();
  check_incremental_packet_header();
  check_sbe_header();
  check_group_size();
  check_order_update_message();
  check_order_execution_message();
  check_trade_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
