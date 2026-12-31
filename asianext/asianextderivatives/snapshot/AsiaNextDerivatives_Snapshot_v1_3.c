// asianext/asianextderivatives/snapshot/AsiaNextDerivatives_Snapshot_v1_3.c
/*
 * AsiaNext Market Data Snapshot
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

/* ---- Packet Header: 1 byte --------------------------------------------------- */

/* Aquis udp packet header */
typedef struct {
  uint8_t message_count;  /* byte 0 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  record->message_count = arbitrary();
}

/* Packet Header to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_count;

  return at;
}

/* Packet Header off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  record->message_count = wire[at++];

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_count);
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  assert(read->message_count == written->message_count);
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[1];
  uint8_t again[1];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 1);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 1);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 1);
  assert(encode_packet_header(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 6 bytes ------------------------------------------------- */

/* Aquis market data message header */
typedef struct {
  uint8_t msg_type;    /* byte 0 */
  uint8_t msg_length;  /* byte 1 */
  uint8_t seq_no[4];   /* bytes 2 to 5 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  record->msg_type = arbitrary();
  record->msg_length = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->seq_no[i] = arbitrary(); }
}

/* Message Header to the wire: 6 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  wire[at++] = record->msg_type;
  wire[at++] = record->msg_length;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_no[i]; }

  return at;
}

/* Message Header off the wire: 6 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  record->msg_type = wire[at++];
  record->msg_length = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->msg_type);
  assert(wire[at + 1] == record->msg_length);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->seq_no[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  assert(read->msg_type == written->msg_type);
  assert(read->msg_length == written->msg_length);
  for (size_t i = 0; i < 4; i++) { assert(read->seq_no[i] == written->seq_no[i]); }
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[6];
  uint8_t again[6];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 6);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 6);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 6; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 6);
  assert(encode_message_header(&got, again, 0) == 6);
  for (size_t i = 0; i < 6; i++) { assert(again[i] == wire[i]); }
}

/* ---- Snapshot Start Message: 16 bytes ---------------------------------------- */

/* A Snapshot Start message is published as the first message in a snapshot to identify the sequence number in the continuous stream that this snapshot relates to. */
typedef struct {
  uint8_t stream_seq_no[4];   /* bytes 0 to 3 */
  uint8_t security_count[4];  /* bytes 4 to 7 */
  uint8_t timestamp[8];       /* bytes 8 to 15 */
} SnapshotStartMessage;

/* any Snapshot Start Message at all: every byte one the checker chooses */
static void any_snapshot_start_message(SnapshotStartMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->stream_seq_no[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_count[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
}

/* Snapshot Start Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_snapshot_start_message(const SnapshotStartMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->stream_seq_no[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_count[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }

  return at;
}

/* Snapshot Start Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_snapshot_start_message(SnapshotStartMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->stream_seq_no[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_count[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Snapshot Start Message lies on the wire at its own offset */
static void lies_snapshot_start_message(const SnapshotStartMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->stream_seq_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->security_count[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->timestamp[i]); }
}

/* what was read of Snapshot Start Message is what was written, byte for byte */
static void equal_snapshot_start_message(const SnapshotStartMessage *read, const SnapshotStartMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->stream_seq_no[i] == written->stream_seq_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_count[i] == written->security_count[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
}

/* Snapshot Start Message: written and read back, then read and written back */
static void check_snapshot_start_message(void) {
  SnapshotStartMessage sent;
  SnapshotStartMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_snapshot_start_message(&sent);
  assert(encode_snapshot_start_message(&sent, wire, 0) == 16);
  lies_snapshot_start_message(&sent, wire, 0);
  assert(decode_snapshot_start_message(&got, wire, 0) == 16);
  equal_snapshot_start_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_snapshot_start_message(&got, wire, 0) == 16);
  assert(encode_snapshot_start_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Book Status Message: 32 bytes ------------------------------------------- */

/* A Book Status message is published to report the trading and market status of each security and the number of open orders on the order book for the security at the time of the snapshot. */
typedef struct {
  uint8_t security_id[4];       /* bytes 0 to 3 */
  uint8_t trading_status;       /* byte 4 */
  uint8_t market_flags;         /* byte 5 */
  uint8_t entries[2];           /* bytes 6 to 7 */
  uint8_t closing_buy_qty[8];   /* bytes 8 to 15 */
  uint8_t closing_sell_qty[8];  /* bytes 16 to 23 */
  uint8_t indicative_price[8];  /* bytes 24 to 31 */
} BookStatusMessage;

/* any Book Status Message at all: every byte one the checker chooses */
static void any_book_status_message(BookStatusMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->trading_status = arbitrary();
  record->market_flags = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->entries[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->closing_buy_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->closing_sell_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->indicative_price[i] = arbitrary(); }
}

/* Book Status Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_book_status_message(const BookStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->trading_status;
  wire[at++] = record->market_flags;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->entries[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->closing_buy_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->closing_sell_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->indicative_price[i]; }

  return at;
}

/* Book Status Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_book_status_message(BookStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->trading_status = wire[at++];
  record->market_flags = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->entries[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->closing_buy_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->closing_sell_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->indicative_price[i] = wire[at++]; }

  return at;
}

/* every field of Book Status Message lies on the wire at its own offset */
static void lies_book_status_message(const BookStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 4] == record->trading_status);
  assert(wire[at + 5] == record->market_flags);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->entries[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->closing_buy_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->closing_sell_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->indicative_price[i]); }
}

/* what was read of Book Status Message is what was written, byte for byte */
static void equal_book_status_message(const BookStatusMessage *read, const BookStatusMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->trading_status == written->trading_status);
  assert(read->market_flags == written->market_flags);
  for (size_t i = 0; i < 2; i++) { assert(read->entries[i] == written->entries[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->closing_buy_qty[i] == written->closing_buy_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->closing_sell_qty[i] == written->closing_sell_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->indicative_price[i] == written->indicative_price[i]); }
}

/* Book Status Message: written and read back, then read and written back */
static void check_book_status_message(void) {
  BookStatusMessage sent;
  BookStatusMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_book_status_message(&sent);
  assert(encode_book_status_message(&sent, wire, 0) == 32);
  lies_book_status_message(&sent, wire, 0);
  assert(decode_book_status_message(&got, wire, 0) == 32);
  equal_book_status_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_book_status_message(&got, wire, 0) == 32);
  assert(encode_book_status_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Book Entry Message: 29 bytes -------------------------------------------- */

/* An appropriate number of Book Entry messages is published after each Book Status message to provide details of each order and allow the book to be built. */
typedef struct {
  uint8_t security_id[4];  /* bytes 0 to 3 */
  uint8_t side;            /* byte 4 */
  uint8_t quantity[8];     /* bytes 5 to 12 */
  uint8_t price[8];        /* bytes 13 to 20 */
  uint8_t order_ref[8];    /* bytes 21 to 28 */
} BookEntryMessage;

/* any Book Entry Message at all: every byte one the checker chooses */
static void any_book_entry_message(BookEntryMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_ref[i] = arbitrary(); }
}

/* Book Entry Message to the wire: 29 bytes from at, returning where the next byte goes */
static size_t encode_book_entry_message(const BookEntryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_ref[i]; }

  return at;
}

/* Book Entry Message off the wire: 29 bytes from at, returning where the next byte lies */
static size_t decode_book_entry_message(BookEntryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_ref[i] = wire[at++]; }

  return at;
}

/* every field of Book Entry Message lies on the wire at its own offset */
static void lies_book_entry_message(const BookEntryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 4] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 5 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 13 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->order_ref[i]); }
}

/* what was read of Book Entry Message is what was written, byte for byte */
static void equal_book_entry_message(const BookEntryMessage *read, const BookEntryMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
}

/* Book Entry Message: written and read back, then read and written back */
static void check_book_entry_message(void) {
  BookEntryMessage sent;
  BookEntryMessage got;
  uint8_t wire[29];
  uint8_t again[29];

  any_book_entry_message(&sent);
  assert(encode_book_entry_message(&sent, wire, 0) == 29);
  lies_book_entry_message(&sent, wire, 0);
  assert(decode_book_entry_message(&got, wire, 0) == 29);
  equal_book_entry_message(&got, &sent);

  for (size_t i = 0; i < 29; i++) { wire[i] = arbitrary(); }
  assert(decode_book_entry_message(&got, wire, 0) == 29);
  assert(encode_book_entry_message(&got, again, 0) == 29);
  for (size_t i = 0; i < 29; i++) { assert(again[i] == wire[i]); }
}

/* ---- Tick Table Data Message: 27 bytes --------------------------------------- */

/* A series of Tick Table Data messages are published to specify the dynamic tick tables and static ticks that apply to the securities traded on AsiaNext. */
typedef struct {
  uint8_t tick_table_id;  /* byte 0 */
  uint8_t name[10];       /* bytes 1 to 10 */
  uint8_t threshold[8];   /* bytes 11 to 18 */
  uint8_t tick_size[8];   /* bytes 19 to 26 */
} TickTableDataMessage;

/* any Tick Table Data Message at all: every byte one the checker chooses */
static void any_tick_table_data_message(TickTableDataMessage *record) {
  record->tick_table_id = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->name[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->threshold[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = arbitrary(); }
}

/* Tick Table Data Message to the wire: 27 bytes from at, returning where the next byte goes */
static size_t encode_tick_table_data_message(const TickTableDataMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->tick_table_id;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->name[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->threshold[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->tick_size[i]; }

  return at;
}

/* Tick Table Data Message off the wire: 27 bytes from at, returning where the next byte lies */
static size_t decode_tick_table_data_message(TickTableDataMessage *record, const uint8_t *wire, size_t at) {
  record->tick_table_id = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->name[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->threshold[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = wire[at++]; }

  return at;
}

/* every field of Tick Table Data Message lies on the wire at its own offset */
static void lies_tick_table_data_message(const TickTableDataMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->tick_table_id);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 1 + i] == record->name[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 11 + i] == record->threshold[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 19 + i] == record->tick_size[i]); }
}

/* what was read of Tick Table Data Message is what was written, byte for byte */
static void equal_tick_table_data_message(const TickTableDataMessage *read, const TickTableDataMessage *written) {
  assert(read->tick_table_id == written->tick_table_id);
  for (size_t i = 0; i < 10; i++) { assert(read->name[i] == written->name[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->threshold[i] == written->threshold[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->tick_size[i] == written->tick_size[i]); }
}

/* Tick Table Data Message: written and read back, then read and written back */
static void check_tick_table_data_message(void) {
  TickTableDataMessage sent;
  TickTableDataMessage got;
  uint8_t wire[27];
  uint8_t again[27];

  any_tick_table_data_message(&sent);
  assert(encode_tick_table_data_message(&sent, wire, 0) == 27);
  lies_tick_table_data_message(&sent, wire, 0);
  assert(decode_tick_table_data_message(&got, wire, 0) == 27);
  equal_tick_table_data_message(&got, &sent);

  for (size_t i = 0; i < 27; i++) { wire[i] = arbitrary(); }
  assert(decode_tick_table_data_message(&got, wire, 0) == 27);
  assert(encode_tick_table_data_message(&got, again, 0) == 27);
  for (size_t i = 0; i < 27; i++) { assert(again[i] == wire[i]); }
}

/* ---- Lot Size Composite: 9 bytes --------------------------------------------- */

/* Lot size scaled at runtime by lotSizeDecimal */
typedef struct {
  uint8_t lot_size[8];       /* bytes 0 to 7 */
  uint8_t lot_size_decimal;  /* byte 8 */
} LotSizeComposite;

/* any Lot Size Composite at all: every byte one the checker chooses */
static void any_lot_size_composite(LotSizeComposite *record) {
  for (size_t i = 0; i < 8; i++) { record->lot_size[i] = arbitrary(); }
  record->lot_size_decimal = arbitrary();
}

/* Lot Size Composite to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_lot_size_composite(const LotSizeComposite *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->lot_size[i]; }
  wire[at++] = record->lot_size_decimal;

  return at;
}

/* Lot Size Composite off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_lot_size_composite(LotSizeComposite *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->lot_size[i] = wire[at++]; }
  record->lot_size_decimal = wire[at++];

  return at;
}

/* every field of Lot Size Composite lies on the wire at its own offset */
static void lies_lot_size_composite(const LotSizeComposite *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->lot_size[i]); }
  assert(wire[at + 8] == record->lot_size_decimal);
}

/* what was read of Lot Size Composite is what was written, byte for byte */
static void equal_lot_size_composite(const LotSizeComposite *read, const LotSizeComposite *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->lot_size[i] == written->lot_size[i]); }
  assert(read->lot_size_decimal == written->lot_size_decimal);
}

/* Lot Size Composite: written and read back, then read and written back */
static void check_lot_size_composite(void) {
  LotSizeComposite sent;
  LotSizeComposite got;
  uint8_t wire[9];
  uint8_t again[9];

  any_lot_size_composite(&sent);
  assert(encode_lot_size_composite(&sent, wire, 0) == 9);
  lies_lot_size_composite(&sent, wire, 0);
  assert(decode_lot_size_composite(&got, wire, 0) == 9);
  equal_lot_size_composite(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_lot_size_composite(&got, wire, 0) == 9);
  assert(encode_lot_size_composite(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Definition Message: 61 bytes ----------------------------------- */

/* Security Definition messages are published to identify the securities traded on AsiaNext. */
typedef struct {
  uint8_t security_id[4];               /* bytes 0 to 3 */
  uint8_t umtf[6];                      /* bytes 4 to 9 */
  uint8_t isin[12];                     /* bytes 10 to 21 */
  uint8_t currency[3];                  /* bytes 22 to 24 */
  uint8_t mic[4];                       /* bytes 25 to 28 */
  uint8_t tick_table_id;                /* byte 29 */
  uint8_t flags[2];                     /* bytes 30 to 31 */
  uint8_t exchange_symbol[20];          /* bytes 32 to 51 */
  LotSizeComposite lot_size_composite;  /* bytes 52 to 60 */
} SecurityDefinitionMessage;

/* any Security Definition Message at all: every byte one the checker chooses */
static void any_security_definition_message(SecurityDefinitionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->umtf[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mic[i] = arbitrary(); }
  record->tick_table_id = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->flags[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->exchange_symbol[i] = arbitrary(); }
  any_lot_size_composite(&record->lot_size_composite);
}

/* Security Definition Message to the wire: 61 bytes from at, returning where the next byte goes */
static size_t encode_security_definition_message(const SecurityDefinitionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->umtf[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mic[i]; }
  wire[at++] = record->tick_table_id;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->flags[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->exchange_symbol[i]; }
  at = encode_lot_size_composite(&record->lot_size_composite, wire, at);

  return at;
}

/* Security Definition Message off the wire: 61 bytes from at, returning where the next byte lies */
static size_t decode_security_definition_message(SecurityDefinitionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->umtf[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mic[i] = wire[at++]; }
  record->tick_table_id = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->flags[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->exchange_symbol[i] = wire[at++]; }
  at = decode_lot_size_composite(&record->lot_size_composite, wire, at);

  return at;
}

/* every field of Security Definition Message lies on the wire at its own offset */
static void lies_security_definition_message(const SecurityDefinitionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->umtf[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 10 + i] == record->isin[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 22 + i] == record->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->mic[i]); }
  assert(wire[at + 29] == record->tick_table_id);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->flags[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 32 + i] == record->exchange_symbol[i]); }
  lies_lot_size_composite(&record->lot_size_composite, wire, at + 52);
}

/* what was read of Security Definition Message is what was written, byte for byte */
static void equal_security_definition_message(const SecurityDefinitionMessage *read, const SecurityDefinitionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->umtf[i] == written->umtf[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mic[i] == written->mic[i]); }
  assert(read->tick_table_id == written->tick_table_id);
  for (size_t i = 0; i < 2; i++) { assert(read->flags[i] == written->flags[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->exchange_symbol[i] == written->exchange_symbol[i]); }
  equal_lot_size_composite(&read->lot_size_composite, &written->lot_size_composite);
}

/* Security Definition Message: written and read back, then read and written back */
static void check_security_definition_message(void) {
  SecurityDefinitionMessage sent;
  SecurityDefinitionMessage got;
  uint8_t wire[61];
  uint8_t again[61];

  any_security_definition_message(&sent);
  assert(encode_security_definition_message(&sent, wire, 0) == 61);
  lies_security_definition_message(&sent, wire, 0);
  assert(decode_security_definition_message(&got, wire, 0) == 61);
  equal_security_definition_message(&got, &sent);

  for (size_t i = 0; i < 61; i++) { wire[i] = arbitrary(); }
  assert(decode_security_definition_message(&got, wire, 0) == 61);
  assert(encode_security_definition_message(&got, again, 0) == 61);
  for (size_t i = 0; i < 61; i++) { assert(again[i] == wire[i]); }
}

/* ---- Contract Size Composite: 9 bytes ---------------------------------------- */

/* Contract size scaled at runtime by contractSizeDecimals */
typedef struct {
  uint8_t contract_size[8];        /* bytes 0 to 7 */
  uint8_t contract_size_decimals;  /* byte 8 */
} ContractSizeComposite;

/* any Contract Size Composite at all: every byte one the checker chooses */
static void any_contract_size_composite(ContractSizeComposite *record) {
  for (size_t i = 0; i < 8; i++) { record->contract_size[i] = arbitrary(); }
  record->contract_size_decimals = arbitrary();
}

/* Contract Size Composite to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_contract_size_composite(const ContractSizeComposite *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->contract_size[i]; }
  wire[at++] = record->contract_size_decimals;

  return at;
}

/* Contract Size Composite off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_contract_size_composite(ContractSizeComposite *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->contract_size[i] = wire[at++]; }
  record->contract_size_decimals = wire[at++];

  return at;
}

/* every field of Contract Size Composite lies on the wire at its own offset */
static void lies_contract_size_composite(const ContractSizeComposite *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->contract_size[i]); }
  assert(wire[at + 8] == record->contract_size_decimals);
}

/* what was read of Contract Size Composite is what was written, byte for byte */
static void equal_contract_size_composite(const ContractSizeComposite *read, const ContractSizeComposite *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->contract_size[i] == written->contract_size[i]); }
  assert(read->contract_size_decimals == written->contract_size_decimals);
}

/* Contract Size Composite: written and read back, then read and written back */
static void check_contract_size_composite(void) {
  ContractSizeComposite sent;
  ContractSizeComposite got;
  uint8_t wire[9];
  uint8_t again[9];

  any_contract_size_composite(&sent);
  assert(encode_contract_size_composite(&sent, wire, 0) == 9);
  lies_contract_size_composite(&sent, wire, 0);
  assert(decode_contract_size_composite(&got, wire, 0) == 9);
  equal_contract_size_composite(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_contract_size_composite(&got, wire, 0) == 9);
  assert(encode_contract_size_composite(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Definition Futures Message: 99 bytes --------------------------- */

/* Security Definition messages are published to identify the Futures securities traded on AsiaNext. */
typedef struct {
  uint8_t security_id[4];                         /* bytes 0 to 3 */
  uint8_t umtf[6];                                /* bytes 4 to 9 */
  uint8_t isin[12];                               /* bytes 10 to 21 */
  uint8_t currency[3];                            /* bytes 22 to 24 */
  uint8_t mic[4];                                 /* bytes 25 to 28 */
  uint8_t tick_table_id;                          /* byte 29 */
  uint8_t futures_flags[2];                       /* bytes 30 to 31 */
  uint8_t exchange_symbol[20];                    /* bytes 32 to 51 */
  LotSizeComposite lot_size_composite;            /* bytes 52 to 60 */
  uint8_t maturity_date[8];                       /* bytes 61 to 68 */
  uint8_t settlement_type;                        /* byte 69 */
  ContractSizeComposite contract_size_composite;  /* bytes 70 to 78 */
  uint8_t underlying[20];                         /* bytes 79 to 98 */
} SecurityDefinitionFuturesMessage;

/* any Security Definition Futures Message at all: every byte one the checker chooses */
static void any_security_definition_futures_message(SecurityDefinitionFuturesMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->umtf[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mic[i] = arbitrary(); }
  record->tick_table_id = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->futures_flags[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->exchange_symbol[i] = arbitrary(); }
  any_lot_size_composite(&record->lot_size_composite);
  for (size_t i = 0; i < 8; i++) { record->maturity_date[i] = arbitrary(); }
  record->settlement_type = arbitrary();
  any_contract_size_composite(&record->contract_size_composite);
  for (size_t i = 0; i < 20; i++) { record->underlying[i] = arbitrary(); }
}

/* Security Definition Futures Message to the wire: 99 bytes from at, returning where the next byte goes */
static size_t encode_security_definition_futures_message(const SecurityDefinitionFuturesMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->umtf[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mic[i]; }
  wire[at++] = record->tick_table_id;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->futures_flags[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->exchange_symbol[i]; }
  at = encode_lot_size_composite(&record->lot_size_composite, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date[i]; }
  wire[at++] = record->settlement_type;
  at = encode_contract_size_composite(&record->contract_size_composite, wire, at);
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->underlying[i]; }

  return at;
}

/* Security Definition Futures Message off the wire: 99 bytes from at, returning where the next byte lies */
static size_t decode_security_definition_futures_message(SecurityDefinitionFuturesMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->umtf[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mic[i] = wire[at++]; }
  record->tick_table_id = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->futures_flags[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->exchange_symbol[i] = wire[at++]; }
  at = decode_lot_size_composite(&record->lot_size_composite, wire, at);
  for (size_t i = 0; i < 8; i++) { record->maturity_date[i] = wire[at++]; }
  record->settlement_type = wire[at++];
  at = decode_contract_size_composite(&record->contract_size_composite, wire, at);
  for (size_t i = 0; i < 20; i++) { record->underlying[i] = wire[at++]; }

  return at;
}

/* every field of Security Definition Futures Message lies on the wire at its own offset */
static void lies_security_definition_futures_message(const SecurityDefinitionFuturesMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->umtf[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 10 + i] == record->isin[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 22 + i] == record->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->mic[i]); }
  assert(wire[at + 29] == record->tick_table_id);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->futures_flags[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 32 + i] == record->exchange_symbol[i]); }
  lies_lot_size_composite(&record->lot_size_composite, wire, at + 52);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 61 + i] == record->maturity_date[i]); }
  assert(wire[at + 69] == record->settlement_type);
  lies_contract_size_composite(&record->contract_size_composite, wire, at + 70);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 79 + i] == record->underlying[i]); }
}

/* what was read of Security Definition Futures Message is what was written, byte for byte */
static void equal_security_definition_futures_message(const SecurityDefinitionFuturesMessage *read, const SecurityDefinitionFuturesMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->umtf[i] == written->umtf[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mic[i] == written->mic[i]); }
  assert(read->tick_table_id == written->tick_table_id);
  for (size_t i = 0; i < 2; i++) { assert(read->futures_flags[i] == written->futures_flags[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->exchange_symbol[i] == written->exchange_symbol[i]); }
  equal_lot_size_composite(&read->lot_size_composite, &written->lot_size_composite);
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date[i] == written->maturity_date[i]); }
  assert(read->settlement_type == written->settlement_type);
  equal_contract_size_composite(&read->contract_size_composite, &written->contract_size_composite);
  for (size_t i = 0; i < 20; i++) { assert(read->underlying[i] == written->underlying[i]); }
}

/* Security Definition Futures Message: written and read back, then read and written back */
static void check_security_definition_futures_message(void) {
  SecurityDefinitionFuturesMessage sent;
  SecurityDefinitionFuturesMessage got;
  uint8_t wire[99];
  uint8_t again[99];

  any_security_definition_futures_message(&sent);
  assert(encode_security_definition_futures_message(&sent, wire, 0) == 99);
  lies_security_definition_futures_message(&sent, wire, 0);
  assert(decode_security_definition_futures_message(&got, wire, 0) == 99);
  equal_security_definition_futures_message(&got, &sent);

  for (size_t i = 0; i < 99; i++) { wire[i] = arbitrary(); }
  assert(decode_security_definition_futures_message(&got, wire, 0) == 99);
  assert(encode_security_definition_futures_message(&got, again, 0) == 99);
  for (size_t i = 0; i < 99; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Definition Options Message: 109 bytes -------------------------- */

/* Security Definition messages are published to identify the Option securities traded on AsiaNext. */
typedef struct {
  uint8_t security_id[4];                         /* bytes 0 to 3 */
  uint8_t umtf[6];                                /* bytes 4 to 9 */
  uint8_t isin[12];                               /* bytes 10 to 21 */
  uint8_t currency[3];                            /* bytes 22 to 24 */
  uint8_t mic[4];                                 /* bytes 25 to 28 */
  uint8_t tick_table_id;                          /* byte 29 */
  uint8_t options_flags[2];                       /* bytes 30 to 31 */
  uint8_t exchange_symbol[20];                    /* bytes 32 to 51 */
  LotSizeComposite lot_size_composite;            /* bytes 52 to 60 */
  uint8_t maturity_date[8];                       /* bytes 61 to 68 */
  uint8_t settlement_type;                        /* byte 69 */
  ContractSizeComposite contract_size_composite;  /* bytes 70 to 78 */
  uint8_t underlying[20];                         /* bytes 79 to 98 */
  uint8_t option_type;                            /* byte 99 */
  uint8_t exercise_style;                         /* byte 100 */
  uint8_t strike_price[8];                        /* bytes 101 to 108 */
} SecurityDefinitionOptionsMessage;

/* any Security Definition Options Message at all: every byte one the checker chooses */
static void any_security_definition_options_message(SecurityDefinitionOptionsMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->umtf[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mic[i] = arbitrary(); }
  record->tick_table_id = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->options_flags[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->exchange_symbol[i] = arbitrary(); }
  any_lot_size_composite(&record->lot_size_composite);
  for (size_t i = 0; i < 8; i++) { record->maturity_date[i] = arbitrary(); }
  record->settlement_type = arbitrary();
  any_contract_size_composite(&record->contract_size_composite);
  for (size_t i = 0; i < 20; i++) { record->underlying[i] = arbitrary(); }
  record->option_type = arbitrary();
  record->exercise_style = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
}

/* Security Definition Options Message to the wire: 109 bytes from at, returning where the next byte goes */
static size_t encode_security_definition_options_message(const SecurityDefinitionOptionsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->umtf[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mic[i]; }
  wire[at++] = record->tick_table_id;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->options_flags[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->exchange_symbol[i]; }
  at = encode_lot_size_composite(&record->lot_size_composite, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date[i]; }
  wire[at++] = record->settlement_type;
  at = encode_contract_size_composite(&record->contract_size_composite, wire, at);
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->underlying[i]; }
  wire[at++] = record->option_type;
  wire[at++] = record->exercise_style;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }

  return at;
}

/* Security Definition Options Message off the wire: 109 bytes from at, returning where the next byte lies */
static size_t decode_security_definition_options_message(SecurityDefinitionOptionsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->umtf[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mic[i] = wire[at++]; }
  record->tick_table_id = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->options_flags[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->exchange_symbol[i] = wire[at++]; }
  at = decode_lot_size_composite(&record->lot_size_composite, wire, at);
  for (size_t i = 0; i < 8; i++) { record->maturity_date[i] = wire[at++]; }
  record->settlement_type = wire[at++];
  at = decode_contract_size_composite(&record->contract_size_composite, wire, at);
  for (size_t i = 0; i < 20; i++) { record->underlying[i] = wire[at++]; }
  record->option_type = wire[at++];
  record->exercise_style = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }

  return at;
}

/* every field of Security Definition Options Message lies on the wire at its own offset */
static void lies_security_definition_options_message(const SecurityDefinitionOptionsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->umtf[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 10 + i] == record->isin[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 22 + i] == record->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->mic[i]); }
  assert(wire[at + 29] == record->tick_table_id);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->options_flags[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 32 + i] == record->exchange_symbol[i]); }
  lies_lot_size_composite(&record->lot_size_composite, wire, at + 52);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 61 + i] == record->maturity_date[i]); }
  assert(wire[at + 69] == record->settlement_type);
  lies_contract_size_composite(&record->contract_size_composite, wire, at + 70);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 79 + i] == record->underlying[i]); }
  assert(wire[at + 99] == record->option_type);
  assert(wire[at + 100] == record->exercise_style);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 101 + i] == record->strike_price[i]); }
}

/* what was read of Security Definition Options Message is what was written, byte for byte */
static void equal_security_definition_options_message(const SecurityDefinitionOptionsMessage *read, const SecurityDefinitionOptionsMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->umtf[i] == written->umtf[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mic[i] == written->mic[i]); }
  assert(read->tick_table_id == written->tick_table_id);
  for (size_t i = 0; i < 2; i++) { assert(read->options_flags[i] == written->options_flags[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->exchange_symbol[i] == written->exchange_symbol[i]); }
  equal_lot_size_composite(&read->lot_size_composite, &written->lot_size_composite);
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date[i] == written->maturity_date[i]); }
  assert(read->settlement_type == written->settlement_type);
  equal_contract_size_composite(&read->contract_size_composite, &written->contract_size_composite);
  for (size_t i = 0; i < 20; i++) { assert(read->underlying[i] == written->underlying[i]); }
  assert(read->option_type == written->option_type);
  assert(read->exercise_style == written->exercise_style);
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
}

/* Security Definition Options Message: written and read back, then read and written back */
static void check_security_definition_options_message(void) {
  SecurityDefinitionOptionsMessage sent;
  SecurityDefinitionOptionsMessage got;
  uint8_t wire[109];
  uint8_t again[109];

  any_security_definition_options_message(&sent);
  assert(encode_security_definition_options_message(&sent, wire, 0) == 109);
  lies_security_definition_options_message(&sent, wire, 0);
  assert(decode_security_definition_options_message(&got, wire, 0) == 109);
  equal_security_definition_options_message(&got, &sent);

  for (size_t i = 0; i < 109; i++) { wire[i] = arbitrary(); }
  assert(decode_security_definition_options_message(&got, wire, 0) == 109);
  assert(encode_security_definition_options_message(&got, again, 0) == 109);
  for (size_t i = 0; i < 109; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Status Message: 15 bytes --------------------------------------- */

/* The Security Status message is published when the trading status of a security changes or when there is a change to the status of the market on AsiaNext to which the security belongs. */
typedef struct {
  uint8_t security_id[4];  /* bytes 0 to 3 */
  uint8_t trading_status;  /* byte 4 */
  uint8_t market_flags;    /* byte 5 */
  uint8_t timestamp[8];    /* bytes 6 to 13 */
  uint8_t trading_phase;   /* byte 14 */
} SecurityStatusMessage;

/* any Security Status Message at all: every byte one the checker chooses */
static void any_security_status_message(SecurityStatusMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->trading_status = arbitrary();
  record->market_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->trading_phase = arbitrary();
}

/* Security Status Message to the wire: 15 bytes from at, returning where the next byte goes */
static size_t encode_security_status_message(const SecurityStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->trading_status;
  wire[at++] = record->market_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->trading_phase;

  return at;
}

/* Security Status Message off the wire: 15 bytes from at, returning where the next byte lies */
static size_t decode_security_status_message(SecurityStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->trading_status = wire[at++];
  record->market_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->trading_phase = wire[at++];

  return at;
}

/* every field of Security Status Message lies on the wire at its own offset */
static void lies_security_status_message(const SecurityStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 4] == record->trading_status);
  assert(wire[at + 5] == record->market_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 6 + i] == record->timestamp[i]); }
  assert(wire[at + 14] == record->trading_phase);
}

/* what was read of Security Status Message is what was written, byte for byte */
static void equal_security_status_message(const SecurityStatusMessage *read, const SecurityStatusMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->trading_status == written->trading_status);
  assert(read->market_flags == written->market_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->trading_phase == written->trading_phase);
}

/* Security Status Message: written and read back, then read and written back */
static void check_security_status_message(void) {
  SecurityStatusMessage sent;
  SecurityStatusMessage got;
  uint8_t wire[15];
  uint8_t again[15];

  any_security_status_message(&sent);
  assert(encode_security_status_message(&sent, wire, 0) == 15);
  lies_security_status_message(&sent, wire, 0);
  assert(decode_security_status_message(&got, wire, 0) == 15);
  equal_security_status_message(&got, &sent);

  for (size_t i = 0; i < 15; i++) { wire[i] = arbitrary(); }
  assert(decode_security_status_message(&got, wire, 0) == 15);
  assert(encode_security_status_message(&got, again, 0) == 15);
  for (size_t i = 0; i < 15; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sequence Number Reset Message: 4 bytes ---------------------------------- */

/* The Sequence Number Reset is published when AsiaNext initiates a seqNo reset. */
typedef struct {
  uint8_t next_seq_no[4];  /* bytes 0 to 3 */
} SequenceNumberResetMessage;

/* any Sequence Number Reset Message at all: every byte one the checker chooses */
static void any_sequence_number_reset_message(SequenceNumberResetMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->next_seq_no[i] = arbitrary(); }
}

/* Sequence Number Reset Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_sequence_number_reset_message(const SequenceNumberResetMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->next_seq_no[i]; }

  return at;
}

/* Sequence Number Reset Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_sequence_number_reset_message(SequenceNumberResetMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->next_seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Sequence Number Reset Message lies on the wire at its own offset */
static void lies_sequence_number_reset_message(const SequenceNumberResetMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->next_seq_no[i]); }
}

/* what was read of Sequence Number Reset Message is what was written, byte for byte */
static void equal_sequence_number_reset_message(const SequenceNumberResetMessage *read, const SequenceNumberResetMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->next_seq_no[i] == written->next_seq_no[i]); }
}

/* Sequence Number Reset Message: written and read back, then read and written back */
static void check_sequence_number_reset_message(void) {
  SequenceNumberResetMessage sent;
  SequenceNumberResetMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_sequence_number_reset_message(&sent);
  assert(encode_sequence_number_reset_message(&sent, wire, 0) == 4);
  lies_sequence_number_reset_message(&sent, wire, 0);
  assert(decode_sequence_number_reset_message(&got, wire, 0) == 4);
  equal_sequence_number_reset_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_sequence_number_reset_message(&got, wire, 0) == 4);
  assert(encode_sequence_number_reset_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_snapshot_start_message();
  check_book_status_message();
  check_book_entry_message();
  check_tick_table_data_message();
  check_lot_size_composite();
  check_security_definition_message();
  check_contract_size_composite();
  check_security_definition_futures_message();
  check_security_definition_options_message();
  check_security_status_message();
  check_sequence_number_reset_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
