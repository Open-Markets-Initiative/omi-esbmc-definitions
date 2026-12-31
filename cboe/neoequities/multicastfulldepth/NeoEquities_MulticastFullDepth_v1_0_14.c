// cboe/neoequities/multicastfulldepth/NeoEquities_MulticastFullDepth_v1_0_14.c
/*
 * Chicago Board Options Exchange Multicast Full Depth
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
 *   - a run filling what frames it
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

/* ---- Packet Header: 8 bytes -------------------------------------------------- */

typedef struct {
  uint8_t length[2];      /* bytes 0 to 1 */
  uint8_t message_count;  /* byte 2 */
  uint8_t unit;           /* byte 3 */
  uint8_t sequence[4];    /* bytes 4 to 7 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->length[i] = arbitrary(); }
  record->message_count = arbitrary();
  record->unit = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence[i] = arbitrary(); }
}

/* Packet Header to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->length[i]; }
  wire[at++] = record->message_count;
  wire[at++] = record->unit;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence[i]; }

  return at;
}

/* Packet Header off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->length[i] = wire[at++]; }
  record->message_count = wire[at++];
  record->unit = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence[i] = wire[at++]; }

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->length[i]); }
  assert(wire[at + 2] == record->message_count);
  assert(wire[at + 3] == record->unit);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->sequence[i]); }
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->length[i] == written->length[i]); }
  assert(read->message_count == written->message_count);
  assert(read->unit == written->unit);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence[i] == written->sequence[i]); }
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[8];
  uint8_t again[8];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 8);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 8);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 8);
  assert(encode_packet_header(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 2 bytes ------------------------------------------------- */

typedef struct {
  uint8_t message_length;  /* byte 0 */
  uint8_t message_type;    /* byte 1 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  record->message_length = arbitrary();
  record->message_type = arbitrary();
}

/* Message Header to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_length;
  wire[at++] = record->message_type;

  return at;
}

/* Message Header off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  record->message_length = wire[at++];
  record->message_type = wire[at++];

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_length);
  assert(wire[at + 1] == record->message_type);
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  assert(read->message_length == written->message_length);
  assert(read->message_type == written->message_type);
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[2];
  uint8_t again[2];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 2);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 2);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 2);
  assert(encode_message_header(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Unit Clear Message: 4 bytes --------------------------------------------- */

/* Instructs feed recipients to clear all orders for the Cboe Canada order book in the unit specified in the Sequenced Unit Header. Distributed in rare recovery events such as a data center fail-over. */
typedef struct {
  uint8_t reserved_4[4];  /* bytes 0 to 3 */
} UnitClearMessage;

/* any Unit Clear Message at all: every byte one the checker chooses */
static void any_unit_clear_message(UnitClearMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
}

/* Unit Clear Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_unit_clear_message(const UnitClearMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }

  return at;
}

/* Unit Clear Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_unit_clear_message(UnitClearMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }

  return at;
}

/* every field of Unit Clear Message lies on the wire at its own offset */
static void lies_unit_clear_message(const UnitClearMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->reserved_4[i]); }
}

/* what was read of Unit Clear Message is what was written, byte for byte */
static void equal_unit_clear_message(const UnitClearMessage *read, const UnitClearMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
}

/* Unit Clear Message: written and read back, then read and written back */
static void check_unit_clear_message(void) {
  UnitClearMessage sent;
  UnitClearMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_unit_clear_message(&sent);
  assert(encode_unit_clear_message(&sent, wire, 0) == 4);
  lies_unit_clear_message(&sent, wire, 0);
  assert(decode_unit_clear_message(&got, wire, 0) == 4);
  equal_unit_clear_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_unit_clear_message(&got, wire, 0) == 4);
  assert(encode_unit_clear_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instrument Directory Message: 168 bytes --------------------------------- */

/* Disseminates information for each symbol. A separate Trading Status message indicates the status of each symbol. If no Trading Status message is received for a symbol, it is assumed to be Suspended. */
typedef struct {
  uint8_t timestamp[8];            /* bytes 0 to 7 */
  uint8_t allowed_book_types;      /* byte 8 */
  uint8_t symbol[14];              /* bytes 9 to 22 */
  uint8_t segment[6];              /* bytes 23 to 28 */
  uint8_t currency[3];             /* bytes 29 to 31 */
  uint8_t lot_size[4];             /* bytes 32 to 35 */
  uint8_t full_name[120];          /* bytes 36 to 155 */
  uint8_t active_market_maker[2];  /* bytes 156 to 157 */
  uint8_t security_type;           /* byte 158 */
  uint8_t instrument_flags;        /* byte 159 */
  uint8_t previous_close[8];       /* bytes 160 to 167 */
} InstrumentDirectoryMessage;

/* any Instrument Directory Message at all: every byte one the checker chooses */
static void any_instrument_directory_message(InstrumentDirectoryMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->allowed_book_types = arbitrary();
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->lot_size[i] = arbitrary(); }
  for (size_t i = 0; i < 120; i++) { record->full_name[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->active_market_maker[i] = arbitrary(); }
  record->security_type = arbitrary();
  record->instrument_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->previous_close[i] = arbitrary(); }
}

/* Instrument Directory Message to the wire: 168 bytes from at, returning where the next byte goes */
static size_t encode_instrument_directory_message(const InstrumentDirectoryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->allowed_book_types;
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->segment[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->lot_size[i]; }
  for (size_t i = 0; i < 120; i++) { wire[at++] = record->full_name[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->active_market_maker[i]; }
  wire[at++] = record->security_type;
  wire[at++] = record->instrument_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->previous_close[i]; }

  return at;
}

/* Instrument Directory Message off the wire: 168 bytes from at, returning where the next byte lies */
static size_t decode_instrument_directory_message(InstrumentDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->allowed_book_types = wire[at++];
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->lot_size[i] = wire[at++]; }
  for (size_t i = 0; i < 120; i++) { record->full_name[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->active_market_maker[i] = wire[at++]; }
  record->security_type = wire[at++];
  record->instrument_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->previous_close[i] = wire[at++]; }

  return at;
}

/* every field of Instrument Directory Message lies on the wire at its own offset */
static void lies_instrument_directory_message(const InstrumentDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->allowed_book_types);
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 9 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 23 + i] == record->segment[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 29 + i] == record->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->lot_size[i]); }
  for (size_t i = 0; i < 120; i++) { assert(wire[at + 36 + i] == record->full_name[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 156 + i] == record->active_market_maker[i]); }
  assert(wire[at + 158] == record->security_type);
  assert(wire[at + 159] == record->instrument_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 160 + i] == record->previous_close[i]); }
}

/* what was read of Instrument Directory Message is what was written, byte for byte */
static void equal_instrument_directory_message(const InstrumentDirectoryMessage *read, const InstrumentDirectoryMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->allowed_book_types == written->allowed_book_types);
  for (size_t i = 0; i < 14; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->segment[i] == written->segment[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->lot_size[i] == written->lot_size[i]); }
  for (size_t i = 0; i < 120; i++) { assert(read->full_name[i] == written->full_name[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->active_market_maker[i] == written->active_market_maker[i]); }
  assert(read->security_type == written->security_type);
  assert(read->instrument_flags == written->instrument_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->previous_close[i] == written->previous_close[i]); }
}

/* Instrument Directory Message: written and read back, then read and written back */
static void check_instrument_directory_message(void) {
  InstrumentDirectoryMessage sent;
  InstrumentDirectoryMessage got;
  uint8_t wire[168];
  uint8_t again[168];

  any_instrument_directory_message(&sent);
  assert(encode_instrument_directory_message(&sent, wire, 0) == 168);
  lies_instrument_directory_message(&sent, wire, 0);
  assert(decode_instrument_directory_message(&got, wire, 0) == 168);
  equal_instrument_directory_message(&got, &sent);

  for (size_t i = 0; i < 168; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_directory_message(&got, wire, 0) == 168);
  assert(encode_instrument_directory_message(&got, again, 0) == 168);
  for (size_t i = 0; i < 168; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trading Status Message: 26 bytes ---------------------------------------- */

/* Indicates the current trading status of a security on the Cboe Canada NEO system. Sequenced Trading Status messages are sent upon system startup for all active securities with Trading Status = S (suspended). */
typedef struct {
  uint8_t timestamp[8];        /* bytes 0 to 7 */
  uint8_t order_book_type;     /* byte 8 */
  uint8_t symbol[14];          /* bytes 9 to 22 */
  uint8_t trading_status;      /* byte 23 */
  uint8_t trading_sub_status;  /* byte 24 */
  uint8_t halt_reason;         /* byte 25 */
} TradingStatusMessage;

/* any Trading Status Message at all: every byte one the checker chooses */
static void any_trading_status_message(TradingStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = arbitrary(); }
  record->trading_status = arbitrary();
  record->trading_sub_status = arbitrary();
  record->halt_reason = arbitrary();
}

/* Trading Status Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_trading_status_message(const TradingStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->trading_status;
  wire[at++] = record->trading_sub_status;
  wire[at++] = record->halt_reason;

  return at;
}

/* Trading Status Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_trading_status_message(TradingStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = wire[at++]; }
  record->trading_status = wire[at++];
  record->trading_sub_status = wire[at++];
  record->halt_reason = wire[at++];

  return at;
}

/* every field of Trading Status Message lies on the wire at its own offset */
static void lies_trading_status_message(const TradingStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->order_book_type);
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 9 + i] == record->symbol[i]); }
  assert(wire[at + 23] == record->trading_status);
  assert(wire[at + 24] == record->trading_sub_status);
  assert(wire[at + 25] == record->halt_reason);
}

/* what was read of Trading Status Message is what was written, byte for byte */
static void equal_trading_status_message(const TradingStatusMessage *read, const TradingStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 14; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->trading_status == written->trading_status);
  assert(read->trading_sub_status == written->trading_sub_status);
  assert(read->halt_reason == written->halt_reason);
}

/* Trading Status Message: written and read back, then read and written back */
static void check_trading_status_message(void) {
  TradingStatusMessage sent;
  TradingStatusMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_trading_status_message(&sent);
  assert(encode_trading_status_message(&sent, wire, 0) == 26);
  lies_trading_status_message(&sent, wire, 0);
  assert(decode_trading_status_message(&got, wire, 0) == 26);
  equal_trading_status_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_trading_status_message(&got, wire, 0) == 26);
  assert(encode_trading_status_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Order Message: 52 bytes --------------------------------------------- */

/* Represents a newly accepted order on Cboe Canada NEO. It includes a unique Order Id assigned by Cboe Canada NEO to the order. */
typedef struct {
  uint8_t timestamp[8];        /* bytes 0 to 7 */
  uint8_t order_book_type;     /* byte 8 */
  uint8_t order_id[8];         /* bytes 9 to 16 */
  uint8_t side_indicator;      /* byte 17 */
  uint8_t quantity[4];         /* bytes 18 to 21 */
  uint8_t symbol[14];          /* bytes 22 to 35 */
  uint8_t price[8];            /* bytes 36 to 43 */
  uint8_t broker_id[2];        /* bytes 44 to 45 */
  uint8_t settlement_type;     /* byte 46 */
  uint8_t settlement_date[4];  /* bytes 47 to 50 */
  uint8_t reserved_1;          /* byte 51 */
} AddOrderMessage;

/* any Add Order Message at all: every byte one the checker chooses */
static void any_add_order_message(AddOrderMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  record->side_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broker_id[i] = arbitrary(); }
  record->settlement_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->settlement_date[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
}

/* Add Order Message to the wire: 52 bytes from at, returning where the next byte goes */
static size_t encode_add_order_message(const AddOrderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  wire[at++] = record->side_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broker_id[i]; }
  wire[at++] = record->settlement_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->settlement_date[i]; }
  wire[at++] = record->reserved_1;

  return at;
}

/* Add Order Message off the wire: 52 bytes from at, returning where the next byte lies */
static size_t decode_add_order_message(AddOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  record->side_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broker_id[i] = wire[at++]; }
  record->settlement_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->settlement_date[i] = wire[at++]; }
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Add Order Message lies on the wire at its own offset */
static void lies_add_order_message(const AddOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->order_book_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->order_id[i]); }
  assert(wire[at + 17] == record->side_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 22 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 44 + i] == record->broker_id[i]); }
  assert(wire[at + 46] == record->settlement_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 47 + i] == record->settlement_date[i]); }
  assert(wire[at + 51] == record->reserved_1);
}

/* what was read of Add Order Message is what was written, byte for byte */
static void equal_add_order_message(const AddOrderMessage *read, const AddOrderMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  assert(read->side_indicator == written->side_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broker_id[i] == written->broker_id[i]); }
  assert(read->settlement_type == written->settlement_type);
  for (size_t i = 0; i < 4; i++) { assert(read->settlement_date[i] == written->settlement_date[i]); }
  assert(read->reserved_1 == written->reserved_1);
}

/* Add Order Message: written and read back, then read and written back */
static void check_add_order_message(void) {
  AddOrderMessage sent;
  AddOrderMessage got;
  uint8_t wire[52];
  uint8_t again[52];

  any_add_order_message(&sent);
  assert(encode_add_order_message(&sent, wire, 0) == 52);
  lies_add_order_message(&sent, wire, 0);
  assert(decode_add_order_message(&got, wire, 0) == 52);
  equal_add_order_message(&got, &sent);

  for (size_t i = 0; i < 52; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order_message(&got, wire, 0) == 52);
  assert(encode_add_order_message(&got, again, 0) == 52);
  for (size_t i = 0; i < 52; i++) { assert(again[i] == wire[i]); }
}

/* ---- Reduce Size Message: 21 bytes ------------------------------------------- */

/* Sent when a visible order on Cboe Canada NEO is partially reduced. Orders that are reduced in size do not lose priority. */
typedef struct {
  uint8_t timestamp[8];           /* bytes 0 to 7 */
  uint8_t order_book_type;        /* byte 8 */
  uint8_t order_id[8];            /* bytes 9 to 16 */
  uint8_t cancelled_quantity[4];  /* bytes 17 to 20 */
} ReduceSizeMessage;

/* any Reduce Size Message at all: every byte one the checker chooses */
static void any_reduce_size_message(ReduceSizeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cancelled_quantity[i] = arbitrary(); }
}

/* Reduce Size Message to the wire: 21 bytes from at, returning where the next byte goes */
static size_t encode_reduce_size_message(const ReduceSizeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cancelled_quantity[i]; }

  return at;
}

/* Reduce Size Message off the wire: 21 bytes from at, returning where the next byte lies */
static size_t decode_reduce_size_message(ReduceSizeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cancelled_quantity[i] = wire[at++]; }

  return at;
}

/* every field of Reduce Size Message lies on the wire at its own offset */
static void lies_reduce_size_message(const ReduceSizeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->order_book_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->cancelled_quantity[i]); }
}

/* what was read of Reduce Size Message is what was written, byte for byte */
static void equal_reduce_size_message(const ReduceSizeMessage *read, const ReduceSizeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cancelled_quantity[i] == written->cancelled_quantity[i]); }
}

/* Reduce Size Message: written and read back, then read and written back */
static void check_reduce_size_message(void) {
  ReduceSizeMessage sent;
  ReduceSizeMessage got;
  uint8_t wire[21];
  uint8_t again[21];

  any_reduce_size_message(&sent);
  assert(encode_reduce_size_message(&sent, wire, 0) == 21);
  lies_reduce_size_message(&sent, wire, 0);
  assert(decode_reduce_size_message(&got, wire, 0) == 21);
  equal_reduce_size_message(&got, &sent);

  for (size_t i = 0; i < 21; i++) { wire[i] = arbitrary(); }
  assert(decode_reduce_size_message(&got, wire, 0) == 21);
  assert(encode_reduce_size_message(&got, again, 0) == 21);
  for (size_t i = 0; i < 21; i++) { assert(again[i] == wire[i]); }
}

/* ---- Delete Order Message: 17 bytes ------------------------------------------ */

/* Sent whenever a booked order is cancelled or leaves the order book. The Order Id refers to the Order Id of the original Add Order message. An order that is deleted from the book may return to the book later. Therefore, a Delete Order message does not indicate that a given Order Id will not be sent again on a subsequent Add Order message. Members should be prepared to handle this scenario. */
typedef struct {
  uint8_t timestamp[8];     /* bytes 0 to 7 */
  uint8_t order_book_type;  /* byte 8 */
  uint8_t order_id[8];      /* bytes 9 to 16 */
} DeleteOrderMessage;

/* any Delete Order Message at all: every byte one the checker chooses */
static void any_delete_order_message(DeleteOrderMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
}

/* Delete Order Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_delete_order_message(const DeleteOrderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }

  return at;
}

/* Delete Order Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_delete_order_message(DeleteOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }

  return at;
}

/* every field of Delete Order Message lies on the wire at its own offset */
static void lies_delete_order_message(const DeleteOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->order_book_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->order_id[i]); }
}

/* what was read of Delete Order Message is what was written, byte for byte */
static void equal_delete_order_message(const DeleteOrderMessage *read, const DeleteOrderMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
}

/* Delete Order Message: written and read back, then read and written back */
static void check_delete_order_message(void) {
  DeleteOrderMessage sent;
  DeleteOrderMessage got;
  uint8_t wire[17];
  uint8_t again[17];

  any_delete_order_message(&sent);
  assert(encode_delete_order_message(&sent, wire, 0) == 17);
  lies_delete_order_message(&sent, wire, 0);
  assert(decode_delete_order_message(&got, wire, 0) == 17);
  equal_delete_order_message(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_delete_order_message(&got, wire, 0) == 17);
  assert(encode_delete_order_message(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- Modify Order Message: 30 bytes ------------------------------------------ */

/* Sent whenever an open order is visibly modified. The Order Id refers to the Order Id of the original Add Order message. Modify Order messages appearing to be no ops will still lose priority. */
typedef struct {
  uint8_t timestamp[8];     /* bytes 0 to 7 */
  uint8_t order_book_type;  /* byte 8 */
  uint8_t order_id[8];      /* bytes 9 to 16 */
  uint8_t quantity[4];      /* bytes 17 to 20 */
  uint8_t price[8];         /* bytes 21 to 28 */
  uint8_t reserved_1;       /* byte 29 */
} ModifyOrderMessage;

/* any Modify Order Message at all: every byte one the checker chooses */
static void any_modify_order_message(ModifyOrderMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
}

/* Modify Order Message to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_modify_order_message(const ModifyOrderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->reserved_1;

  return at;
}

/* Modify Order Message off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_modify_order_message(ModifyOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Modify Order Message lies on the wire at its own offset */
static void lies_modify_order_message(const ModifyOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->order_book_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->price[i]); }
  assert(wire[at + 29] == record->reserved_1);
}

/* what was read of Modify Order Message is what was written, byte for byte */
static void equal_modify_order_message(const ModifyOrderMessage *read, const ModifyOrderMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->reserved_1 == written->reserved_1);
}

/* Modify Order Message: written and read back, then read and written back */
static void check_modify_order_message(void) {
  ModifyOrderMessage sent;
  ModifyOrderMessage got;
  uint8_t wire[30];
  uint8_t again[30];

  any_modify_order_message(&sent);
  assert(encode_modify_order_message(&sent, wire, 0) == 30);
  lies_modify_order_message(&sent, wire, 0);
  assert(decode_modify_order_message(&got, wire, 0) == 30);
  equal_modify_order_message(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_modify_order_message(&got, wire, 0) == 30);
  assert(encode_modify_order_message(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Executed Message: 34 bytes ---------------------------------------- */

/* Sent when a visible order on Cboe Canada NEO is executed in whole or in part. The execution price equals the order price found in the original Add Order message or the order price in the latest Modify Order message referencing the Order Id. */
typedef struct {
  uint8_t timestamp[8];          /* bytes 0 to 7 */
  uint8_t order_book_type;       /* byte 8 */
  uint8_t order_id[8];           /* bytes 9 to 16 */
  uint8_t executed_quantity[4];  /* bytes 17 to 20 */
  uint8_t execution_id[8];       /* bytes 21 to 28 */
  uint8_t buy_broker_id[2];      /* bytes 29 to 30 */
  uint8_t sell_broker_id[2];     /* bytes 31 to 32 */
  uint8_t execution_flags;       /* byte 33 */
} OrderExecutedMessage;

/* any Order Executed Message at all: every byte one the checker chooses */
static void any_order_executed_message(OrderExecutedMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->buy_broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->sell_broker_id[i] = arbitrary(); }
  record->execution_flags = arbitrary();
}

/* Order Executed Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_order_executed_message(const OrderExecutedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->buy_broker_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->sell_broker_id[i]; }
  wire[at++] = record->execution_flags;

  return at;
}

/* Order Executed Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_order_executed_message(OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->buy_broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->sell_broker_id[i] = wire[at++]; }
  record->execution_flags = wire[at++];

  return at;
}

/* every field of Order Executed Message lies on the wire at its own offset */
static void lies_order_executed_message(const OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->order_book_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->execution_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 29 + i] == record->buy_broker_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 31 + i] == record->sell_broker_id[i]); }
  assert(wire[at + 33] == record->execution_flags);
}

/* what was read of Order Executed Message is what was written, byte for byte */
static void equal_order_executed_message(const OrderExecutedMessage *read, const OrderExecutedMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->execution_id[i] == written->execution_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->buy_broker_id[i] == written->buy_broker_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->sell_broker_id[i] == written->sell_broker_id[i]); }
  assert(read->execution_flags == written->execution_flags);
}

/* Order Executed Message: written and read back, then read and written back */
static void check_order_executed_message(void) {
  OrderExecutedMessage sent;
  OrderExecutedMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_order_executed_message(&sent);
  assert(encode_order_executed_message(&sent, wire, 0) == 34);
  lies_order_executed_message(&sent, wire, 0);
  assert(decode_order_executed_message(&got, wire, 0) == 34);
  equal_order_executed_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_order_executed_message(&got, wire, 0) == 34);
  assert(encode_order_executed_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 55 bytes ------------------------------------------------- */

/* Provides information about executions of orders not displayed on any Cboe Canada trading book. Trade messages may also provide information about displayed orders that are traded at a price other than their displayed price. Trade messages do not alter the book and can be ignored if messages are being used solely to build a book. */
typedef struct {
  uint8_t timestamp[8];        /* bytes 0 to 7 */
  uint8_t order_book_type;     /* byte 8 */
  uint8_t symbol[14];          /* bytes 9 to 22 */
  uint8_t quantity[4];         /* bytes 23 to 26 */
  uint8_t price[8];            /* bytes 27 to 34 */
  uint8_t execution_id[8];     /* bytes 35 to 42 */
  uint8_t buy_broker_id[2];    /* bytes 43 to 44 */
  uint8_t sell_broker_id[2];   /* bytes 45 to 46 */
  uint8_t cross_type;          /* byte 47 */
  uint8_t trade_flags;         /* byte 48 */
  uint8_t settlement_type;     /* byte 49 */
  uint8_t settlement_date[4];  /* bytes 50 to 53 */
  uint8_t reserved_1;          /* byte 54 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->buy_broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->sell_broker_id[i] = arbitrary(); }
  record->cross_type = arbitrary();
  record->trade_flags = arbitrary();
  record->settlement_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->settlement_date[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
}

/* Trade Message to the wire: 55 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->buy_broker_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->sell_broker_id[i]; }
  wire[at++] = record->cross_type;
  wire[at++] = record->trade_flags;
  wire[at++] = record->settlement_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->settlement_date[i]; }
  wire[at++] = record->reserved_1;

  return at;
}

/* Trade Message off the wire: 55 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->buy_broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->sell_broker_id[i] = wire[at++]; }
  record->cross_type = wire[at++];
  record->trade_flags = wire[at++];
  record->settlement_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->settlement_date[i] = wire[at++]; }
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->order_book_type);
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 9 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 27 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 35 + i] == record->execution_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 43 + i] == record->buy_broker_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 45 + i] == record->sell_broker_id[i]); }
  assert(wire[at + 47] == record->cross_type);
  assert(wire[at + 48] == record->trade_flags);
  assert(wire[at + 49] == record->settlement_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 50 + i] == record->settlement_date[i]); }
  assert(wire[at + 54] == record->reserved_1);
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 14; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->execution_id[i] == written->execution_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->buy_broker_id[i] == written->buy_broker_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->sell_broker_id[i] == written->sell_broker_id[i]); }
  assert(read->cross_type == written->cross_type);
  assert(read->trade_flags == written->trade_flags);
  assert(read->settlement_type == written->settlement_type);
  for (size_t i = 0; i < 4; i++) { assert(read->settlement_date[i] == written->settlement_date[i]); }
  assert(read->reserved_1 == written->reserved_1);
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[55];
  uint8_t again[55];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 55);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 55);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 55; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 55);
  assert(encode_trade_message(&got, again, 0) == 55);
  for (size_t i = 0; i < 55; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Break Message: 43 bytes ------------------------------------------- */

/* Sent whenever an execution on Cboe Canada NEO is cancelled. Applications that simply build a Cboe Canada NEO book can ignore Trade Break messages. */
typedef struct {
  uint8_t timestamp[8];          /* bytes 0 to 7 */
  uint8_t order_book_type;       /* byte 8 */
  uint8_t symbol[14];            /* bytes 9 to 22 */
  uint8_t original_quantity[4];  /* bytes 23 to 26 */
  uint8_t original_price[8];     /* bytes 27 to 34 */
  uint8_t execution_id[8];       /* bytes 35 to 42 */
} TradeBreakMessage;

/* any Trade Break Message at all: every byte one the checker chooses */
static void any_trade_break_message(TradeBreakMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->original_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->original_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = arbitrary(); }
}

/* Trade Break Message to the wire: 43 bytes from at, returning where the next byte goes */
static size_t encode_trade_break_message(const TradeBreakMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->original_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->original_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_id[i]; }

  return at;
}

/* Trade Break Message off the wire: 43 bytes from at, returning where the next byte lies */
static size_t decode_trade_break_message(TradeBreakMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->original_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->original_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = wire[at++]; }

  return at;
}

/* every field of Trade Break Message lies on the wire at its own offset */
static void lies_trade_break_message(const TradeBreakMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->order_book_type);
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 9 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->original_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 27 + i] == record->original_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 35 + i] == record->execution_id[i]); }
}

/* what was read of Trade Break Message is what was written, byte for byte */
static void equal_trade_break_message(const TradeBreakMessage *read, const TradeBreakMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 14; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->original_quantity[i] == written->original_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->original_price[i] == written->original_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->execution_id[i] == written->execution_id[i]); }
}

/* Trade Break Message: written and read back, then read and written back */
static void check_trade_break_message(void) {
  TradeBreakMessage sent;
  TradeBreakMessage got;
  uint8_t wire[43];
  uint8_t again[43];

  any_trade_break_message(&sent);
  assert(encode_trade_break_message(&sent, wire, 0) == 43);
  lies_trade_break_message(&sent, wire, 0);
  assert(decode_trade_break_message(&got, wire, 0) == 43);
  equal_trade_break_message(&got, &sent);

  for (size_t i = 0; i < 43; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_break_message(&got, wire, 0) == 43);
  assert(encode_trade_break_message(&got, again, 0) == 43);
  for (size_t i = 0; i < 43; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Correction Message: 65 bytes -------------------------------------- */

/* Sent whenever an execution on Cboe Canada NEO is corrected. Applications that simply build a Cboe Canada NEO book can ignore Trade Correction messages. */
typedef struct {
  uint8_t timestamp[8];                  /* bytes 0 to 7 */
  uint8_t order_book_type;               /* byte 8 */
  uint8_t symbol[14];                    /* bytes 9 to 22 */
  uint8_t original_quantity[4];          /* bytes 23 to 26 */
  uint8_t original_price[8];             /* bytes 27 to 34 */
  uint8_t original_settlement_type;      /* byte 35 */
  uint8_t original_settlement_date[4];   /* bytes 36 to 39 */
  uint8_t corrected_quantity[4];         /* bytes 40 to 43 */
  uint8_t corrected_price[8];            /* bytes 44 to 51 */
  uint8_t corrected_settlement_type;     /* byte 52 */
  uint8_t corrected_settlement_date[4];  /* bytes 53 to 56 */
  uint8_t execution_id[8];               /* bytes 57 to 64 */
} TradeCorrectionMessage;

/* any Trade Correction Message at all: every byte one the checker chooses */
static void any_trade_correction_message(TradeCorrectionMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->original_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->original_price[i] = arbitrary(); }
  record->original_settlement_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->original_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->corrected_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->corrected_price[i] = arbitrary(); }
  record->corrected_settlement_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->corrected_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = arbitrary(); }
}

/* Trade Correction Message to the wire: 65 bytes from at, returning where the next byte goes */
static size_t encode_trade_correction_message(const TradeCorrectionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->original_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->original_price[i]; }
  wire[at++] = record->original_settlement_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->original_settlement_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->corrected_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->corrected_price[i]; }
  wire[at++] = record->corrected_settlement_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->corrected_settlement_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_id[i]; }

  return at;
}

/* Trade Correction Message off the wire: 65 bytes from at, returning where the next byte lies */
static size_t decode_trade_correction_message(TradeCorrectionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->original_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->original_price[i] = wire[at++]; }
  record->original_settlement_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->original_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->corrected_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->corrected_price[i] = wire[at++]; }
  record->corrected_settlement_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->corrected_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = wire[at++]; }

  return at;
}

/* every field of Trade Correction Message lies on the wire at its own offset */
static void lies_trade_correction_message(const TradeCorrectionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->order_book_type);
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 9 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->original_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 27 + i] == record->original_price[i]); }
  assert(wire[at + 35] == record->original_settlement_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->original_settlement_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->corrected_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->corrected_price[i]); }
  assert(wire[at + 52] == record->corrected_settlement_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 53 + i] == record->corrected_settlement_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 57 + i] == record->execution_id[i]); }
}

/* what was read of Trade Correction Message is what was written, byte for byte */
static void equal_trade_correction_message(const TradeCorrectionMessage *read, const TradeCorrectionMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 14; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->original_quantity[i] == written->original_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->original_price[i] == written->original_price[i]); }
  assert(read->original_settlement_type == written->original_settlement_type);
  for (size_t i = 0; i < 4; i++) { assert(read->original_settlement_date[i] == written->original_settlement_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->corrected_quantity[i] == written->corrected_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->corrected_price[i] == written->corrected_price[i]); }
  assert(read->corrected_settlement_type == written->corrected_settlement_type);
  for (size_t i = 0; i < 4; i++) { assert(read->corrected_settlement_date[i] == written->corrected_settlement_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->execution_id[i] == written->execution_id[i]); }
}

/* Trade Correction Message: written and read back, then read and written back */
static void check_trade_correction_message(void) {
  TradeCorrectionMessage sent;
  TradeCorrectionMessage got;
  uint8_t wire[65];
  uint8_t again[65];

  any_trade_correction_message(&sent);
  assert(encode_trade_correction_message(&sent, wire, 0) == 65);
  lies_trade_correction_message(&sent, wire, 0);
  assert(decode_trade_correction_message(&got, wire, 0) == 65);
  equal_trade_correction_message(&got, &sent);

  for (size_t i = 0; i < 65; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_correction_message(&got, wire, 0) == 65);
  assert(encode_trade_correction_message(&got, again, 0) == 65);
  for (size_t i = 0; i < 65; i++) { assert(again[i] == wire[i]); }
}

/* ---- Auction Update Message: 58 bytes ---------------------------------------- */

/* Disseminates price and size information and Composite Market bid and offer prices during Opening Call, Closing Call, and reopening call (halt). Auction Update messages are sent during an auction period, unless in a delayed closing. */
typedef struct {
  uint8_t timestamp[8];              /* bytes 0 to 7 */
  uint8_t order_book_type;           /* byte 8 */
  uint8_t symbol[14];                /* bytes 9 to 22 */
  uint8_t auction_type;              /* byte 23 */
  uint8_t reference_price[8];        /* bytes 24 to 31 */
  uint8_t imbalance_quantity[4];     /* bytes 32 to 35 */
  uint8_t imbalance_side_indicator;  /* byte 36 */
  uint8_t matched_shares[4];         /* bytes 37 to 40 */
  uint8_t indicative_price[8];       /* bytes 41 to 48 */
  uint8_t auction_only_price[8];     /* bytes 49 to 56 */
  uint8_t reserved_1;                /* byte 57 */
} AuctionUpdateMessage;

/* any Auction Update Message at all: every byte one the checker chooses */
static void any_auction_update_message(AuctionUpdateMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = arbitrary(); }
  record->auction_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->reference_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->imbalance_quantity[i] = arbitrary(); }
  record->imbalance_side_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->matched_shares[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->indicative_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->auction_only_price[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
}

/* Auction Update Message to the wire: 58 bytes from at, returning where the next byte goes */
static size_t encode_auction_update_message(const AuctionUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->auction_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reference_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->imbalance_quantity[i]; }
  wire[at++] = record->imbalance_side_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->matched_shares[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->indicative_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->auction_only_price[i]; }
  wire[at++] = record->reserved_1;

  return at;
}

/* Auction Update Message off the wire: 58 bytes from at, returning where the next byte lies */
static size_t decode_auction_update_message(AuctionUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = wire[at++]; }
  record->auction_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->reference_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->imbalance_quantity[i] = wire[at++]; }
  record->imbalance_side_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->matched_shares[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->indicative_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->auction_only_price[i] = wire[at++]; }
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Auction Update Message lies on the wire at its own offset */
static void lies_auction_update_message(const AuctionUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->order_book_type);
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 9 + i] == record->symbol[i]); }
  assert(wire[at + 23] == record->auction_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->reference_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->imbalance_quantity[i]); }
  assert(wire[at + 36] == record->imbalance_side_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->matched_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 41 + i] == record->indicative_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 49 + i] == record->auction_only_price[i]); }
  assert(wire[at + 57] == record->reserved_1);
}

/* what was read of Auction Update Message is what was written, byte for byte */
static void equal_auction_update_message(const AuctionUpdateMessage *read, const AuctionUpdateMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 14; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->auction_type == written->auction_type);
  for (size_t i = 0; i < 8; i++) { assert(read->reference_price[i] == written->reference_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->imbalance_quantity[i] == written->imbalance_quantity[i]); }
  assert(read->imbalance_side_indicator == written->imbalance_side_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->matched_shares[i] == written->matched_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->indicative_price[i] == written->indicative_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->auction_only_price[i] == written->auction_only_price[i]); }
  assert(read->reserved_1 == written->reserved_1);
}

/* Auction Update Message: written and read back, then read and written back */
static void check_auction_update_message(void) {
  AuctionUpdateMessage sent;
  AuctionUpdateMessage got;
  uint8_t wire[58];
  uint8_t again[58];

  any_auction_update_message(&sent);
  assert(encode_auction_update_message(&sent, wire, 0) == 58);
  lies_auction_update_message(&sent, wire, 0);
  assert(decode_auction_update_message(&got, wire, 0) == 58);
  equal_auction_update_message(&got, &sent);

  for (size_t i = 0; i < 58; i++) { wire[i] = arbitrary(); }
  assert(decode_auction_update_message(&got, wire, 0) == 58);
  assert(encode_auction_update_message(&got, again, 0) == 58);
  for (size_t i = 0; i < 58; i++) { assert(again[i] == wire[i]); }
}

/* ---- Auction Summary Message: 37 bytes --------------------------------------- */

/* Disseminates the results of an Opening Call, Closing Call, or reopening call (Halt) on Cboe Canada NEO. An Auction Summary message for each Cboe Canada Listed Security is sent at the conclusion of its Opening Call and represents the Cboe official Opening Price (or Closing Price). */
typedef struct {
  uint8_t timestamp[8];     /* bytes 0 to 7 */
  uint8_t order_book_type;  /* byte 8 */
  uint8_t symbol[14];       /* bytes 9 to 22 */
  uint8_t auction_type;     /* byte 23 */
  uint8_t price[8];         /* bytes 24 to 31 */
  uint8_t shares[4];        /* bytes 32 to 35 */
  uint8_t reserved_1;       /* byte 36 */
} AuctionSummaryMessage;

/* any Auction Summary Message at all: every byte one the checker chooses */
static void any_auction_summary_message(AuctionSummaryMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = arbitrary(); }
  record->auction_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->shares[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
}

/* Auction Summary Message to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_auction_summary_message(const AuctionSummaryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->auction_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->shares[i]; }
  wire[at++] = record->reserved_1;

  return at;
}

/* Auction Summary Message off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_auction_summary_message(AuctionSummaryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 14; i++) { record->symbol[i] = wire[at++]; }
  record->auction_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->shares[i] = wire[at++]; }
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Auction Summary Message lies on the wire at its own offset */
static void lies_auction_summary_message(const AuctionSummaryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->order_book_type);
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 9 + i] == record->symbol[i]); }
  assert(wire[at + 23] == record->auction_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->shares[i]); }
  assert(wire[at + 36] == record->reserved_1);
}

/* what was read of Auction Summary Message is what was written, byte for byte */
static void equal_auction_summary_message(const AuctionSummaryMessage *read, const AuctionSummaryMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 14; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->auction_type == written->auction_type);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->shares[i] == written->shares[i]); }
  assert(read->reserved_1 == written->reserved_1);
}

/* Auction Summary Message: written and read back, then read and written back */
static void check_auction_summary_message(void) {
  AuctionSummaryMessage sent;
  AuctionSummaryMessage got;
  uint8_t wire[37];
  uint8_t again[37];

  any_auction_summary_message(&sent);
  assert(encode_auction_summary_message(&sent, wire, 0) == 37);
  lies_auction_summary_message(&sent, wire, 0);
  assert(decode_auction_summary_message(&got, wire, 0) == 37);
  equal_auction_summary_message(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_auction_summary_message(&got, wire, 0) == 37);
  assert(encode_auction_summary_message(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
}

/* ---- End Of Session Message: 4 bytes ----------------------------------------- */

/* Sent for each unit when the unit shuts down. No additional sequenced messages will be delivered for this unit, but heartbeats from the unit may be received. */
typedef struct {
  uint8_t reserved_4[4];  /* bytes 0 to 3 */
} EndOfSessionMessage;

/* any End Of Session Message at all: every byte one the checker chooses */
static void any_end_of_session_message(EndOfSessionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
}

/* End Of Session Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_end_of_session_message(const EndOfSessionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }

  return at;
}

/* End Of Session Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_end_of_session_message(EndOfSessionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }

  return at;
}

/* every field of End Of Session Message lies on the wire at its own offset */
static void lies_end_of_session_message(const EndOfSessionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->reserved_4[i]); }
}

/* what was read of End Of Session Message is what was written, byte for byte */
static void equal_end_of_session_message(const EndOfSessionMessage *read, const EndOfSessionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
}

/* End Of Session Message: written and read back, then read and written back */
static void check_end_of_session_message(void) {
  EndOfSessionMessage sent;
  EndOfSessionMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_end_of_session_message(&sent);
  assert(encode_end_of_session_message(&sent, wire, 0) == 4);
  lies_end_of_session_message(&sent, wire, 0);
  assert(decode_end_of_session_message(&got, wire, 0) == 4);
  equal_end_of_session_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_end_of_session_message(&got, wire, 0) == 4);
  assert(encode_end_of_session_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_unit_clear_message();
  check_instrument_directory_message();
  check_trading_status_message();
  check_add_order_message();
  check_reduce_size_message();
  check_delete_order_message();
  check_modify_order_message();
  check_order_executed_message();
  check_trade_message();
  check_trade_break_message();
  check_trade_correction_message();
  check_auction_update_message();
  check_auction_summary_message();
  check_end_of_session_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
