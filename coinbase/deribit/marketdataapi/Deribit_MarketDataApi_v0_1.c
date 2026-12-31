// coinbase/deribit/marketdataapi/Deribit_MarketDataApi_v0_1.c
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

/* ---- Packet Header: 24 bytes ------------------------------------------------- */

/* Coinbase Deribit Market Data packet header — 24 bytes, common to all multicast channels */
typedef struct {
  uint8_t sending_time[8];   /* bytes 0 to 7 */
  uint8_t seq_num[8];        /* bytes 8 to 15 */
  uint8_t channel_id[4];     /* bytes 16 to 19 */
  uint8_t packet_type[2];    /* bytes 20 to 21 */
  uint8_t message_count[2];  /* bytes 22 to 23 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->channel_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->packet_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_count[i] = arbitrary(); }
}

/* Packet Header to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->packet_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_count[i]; }

  return at;
}

/* Packet Header off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->channel_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->packet_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_count[i] = wire[at++]; }

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->channel_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->packet_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 22 + i] == record->message_count[i]); }
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->channel_id[i] == written->channel_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->packet_type[i] == written->packet_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_count[i] == written->message_count[i]); }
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

/* ---- Md Message Header: 16 bytes --------------------------------------------- */

/* Coinbase Deribit Market Data per-message header */
typedef struct {
  uint8_t message_length[2];  /* bytes 0 to 1 */
  uint8_t template_id[2];     /* bytes 2 to 3 */
  uint8_t schema_version[2];  /* bytes 4 to 5 */
  uint8_t message_flags[2];   /* bytes 6 to 7 */
  uint8_t transact_time[8];   /* bytes 8 to 15 */
} MdMessageHeader;

/* any Md Message Header at all: every byte one the checker chooses */
static void any_md_message_header(MdMessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->schema_version[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_flags[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
}

/* Md Message Header to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_md_message_header(const MdMessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->template_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->schema_version[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_flags[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }

  return at;
}

/* Md Message Header off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_md_message_header(MdMessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->schema_version[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_flags[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }

  return at;
}

/* every field of Md Message Header lies on the wire at its own offset */
static void lies_md_message_header(const MdMessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->schema_version[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->message_flags[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->transact_time[i]); }
}

/* what was read of Md Message Header is what was written, byte for byte */
static void equal_md_message_header(const MdMessageHeader *read, const MdMessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->template_id[i] == written->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->schema_version[i] == written->schema_version[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_flags[i] == written->message_flags[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
}

/* Md Message Header: written and read back, then read and written back */
static void check_md_message_header(void) {
  MdMessageHeader sent;
  MdMessageHeader got;
  uint8_t wire[16];
  uint8_t again[16];

  any_md_message_header(&sent);
  assert(encode_md_message_header(&sent, wire, 0) == 16);
  lies_md_message_header(&sent, wire, 0);
  assert(decode_md_message_header(&got, wire, 0) == 16);
  equal_md_message_header(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_md_message_header(&got, wire, 0) == 16);
  assert(encode_md_message_header(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logical Expiry: 8 bytes ------------------------------------------------- */

/* InstrumentMessage */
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

/* ---- Instrument Message: 303 bytes ------------------------------------------- */

/* InstrumentMessage */
typedef struct {
  uint8_t instrument_id[8];           /* bytes 0 to 7 */
  uint8_t symbol[64];                 /* bytes 8 to 71 */
  uint8_t name[128];                  /* bytes 72 to 199 */
  uint8_t base_currency[8];           /* bytes 200 to 207 */
  uint8_t quote_currency[8];          /* bytes 208 to 215 */
  uint8_t base_increment[8];          /* bytes 216 to 223 */
  uint8_t tick_size[8];               /* bytes 224 to 231 */
  uint8_t strike_price[8];            /* bytes 232 to 239 */
  uint8_t large_tick_size_0[8];       /* bytes 240 to 247 */
  uint8_t large_tick_threshold_0[8];  /* bytes 248 to 255 */
  uint8_t large_tick_size_1[8];       /* bytes 256 to 263 */
  uint8_t large_tick_threshold_1[8];  /* bytes 264 to 271 */
  uint8_t creation_time[8];           /* bytes 272 to 279 */
  uint8_t expiry_time[8];             /* bytes 280 to 287 */
  LogicalExpiry logical_expiry;       /* bytes 288 to 295 */
  uint8_t flags[4];                   /* bytes 296 to 299 */
  uint8_t type;                       /* byte 300 */
  uint8_t status;                     /* byte 301 */
  uint8_t quantity_exponent;          /* byte 302 */
} InstrumentMessage;

/* any Instrument Message at all: every byte one the checker chooses */
static void any_instrument_message(InstrumentMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 64; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 128; i++) { record->name[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->base_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quote_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->base_increment[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->large_tick_size_0[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->large_tick_threshold_0[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->large_tick_size_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->large_tick_threshold_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->creation_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->expiry_time[i] = arbitrary(); }
  any_logical_expiry(&record->logical_expiry);
  for (size_t i = 0; i < 4; i++) { record->flags[i] = arbitrary(); }
  record->type = arbitrary();
  record->status = arbitrary();
  record->quantity_exponent = arbitrary();
}

/* Instrument Message to the wire: 303 bytes from at, returning where the next byte goes */
static size_t encode_instrument_message(const InstrumentMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 64; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 128; i++) { wire[at++] = record->name[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->base_currency[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quote_currency[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->base_increment[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->tick_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->large_tick_size_0[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->large_tick_threshold_0[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->large_tick_size_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->large_tick_threshold_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->creation_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expiry_time[i]; }
  at = encode_logical_expiry(&record->logical_expiry, wire, at);
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->flags[i]; }
  wire[at++] = record->type;
  wire[at++] = record->status;
  wire[at++] = record->quantity_exponent;

  return at;
}

/* Instrument Message off the wire: 303 bytes from at, returning where the next byte lies */
static size_t decode_instrument_message(InstrumentMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 64; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 128; i++) { record->name[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->base_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quote_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->base_increment[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->large_tick_size_0[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->large_tick_threshold_0[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->large_tick_size_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->large_tick_threshold_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->creation_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->expiry_time[i] = wire[at++]; }
  at = decode_logical_expiry(&record->logical_expiry, wire, at);
  for (size_t i = 0; i < 4; i++) { record->flags[i] = wire[at++]; }
  record->type = wire[at++];
  record->status = wire[at++];
  record->quantity_exponent = wire[at++];

  return at;
}

/* every field of Instrument Message lies on the wire at its own offset */
static void lies_instrument_message(const InstrumentMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 64; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 128; i++) { assert(wire[at + 72 + i] == record->name[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 200 + i] == record->base_currency[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 208 + i] == record->quote_currency[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 216 + i] == record->base_increment[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 224 + i] == record->tick_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 232 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 240 + i] == record->large_tick_size_0[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 248 + i] == record->large_tick_threshold_0[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 256 + i] == record->large_tick_size_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 264 + i] == record->large_tick_threshold_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 272 + i] == record->creation_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 280 + i] == record->expiry_time[i]); }
  lies_logical_expiry(&record->logical_expiry, wire, at + 288);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 296 + i] == record->flags[i]); }
  assert(wire[at + 300] == record->type);
  assert(wire[at + 301] == record->status);
  assert(wire[at + 302] == record->quantity_exponent);
}

/* what was read of Instrument Message is what was written, byte for byte */
static void equal_instrument_message(const InstrumentMessage *read, const InstrumentMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 64; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 128; i++) { assert(read->name[i] == written->name[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->base_currency[i] == written->base_currency[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quote_currency[i] == written->quote_currency[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->base_increment[i] == written->base_increment[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->tick_size[i] == written->tick_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->large_tick_size_0[i] == written->large_tick_size_0[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->large_tick_threshold_0[i] == written->large_tick_threshold_0[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->large_tick_size_1[i] == written->large_tick_size_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->large_tick_threshold_1[i] == written->large_tick_threshold_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->creation_time[i] == written->creation_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->expiry_time[i] == written->expiry_time[i]); }
  equal_logical_expiry(&read->logical_expiry, &written->logical_expiry);
  for (size_t i = 0; i < 4; i++) { assert(read->flags[i] == written->flags[i]); }
  assert(read->type == written->type);
  assert(read->status == written->status);
  assert(read->quantity_exponent == written->quantity_exponent);
}

/* Instrument Message: written and read back, then read and written back */
static void check_instrument_message(void) {
  InstrumentMessage sent;
  InstrumentMessage got;
  uint8_t wire[303];
  uint8_t again[303];

  any_instrument_message(&sent);
  assert(encode_instrument_message(&sent, wire, 0) == 303);
  lies_instrument_message(&sent, wire, 0);
  assert(decode_instrument_message(&got, wire, 0) == 303);
  equal_instrument_message(&got, &sent);

  for (size_t i = 0; i < 303; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_message(&got, wire, 0) == 303);
  assert(encode_instrument_message(&got, again, 0) == 303);
  for (size_t i = 0; i < 303; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trading Status Update Message: 9 bytes ---------------------------------- */

/* TradingStatusUpdateMessage */
typedef struct {
  uint8_t instrument_id[8];  /* bytes 0 to 7 */
  uint8_t trading_status;    /* byte 8 */
} TradingStatusUpdateMessage;

/* any Trading Status Update Message at all: every byte one the checker chooses */
static void any_trading_status_update_message(TradingStatusUpdateMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
  record->trading_status = arbitrary();
}

/* Trading Status Update Message to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_trading_status_update_message(const TradingStatusUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->trading_status;

  return at;
}

/* Trading Status Update Message off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_trading_status_update_message(TradingStatusUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }
  record->trading_status = wire[at++];

  return at;
}

/* every field of Trading Status Update Message lies on the wire at its own offset */
static void lies_trading_status_update_message(const TradingStatusUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  assert(wire[at + 8] == record->trading_status);
}

/* what was read of Trading Status Update Message is what was written, byte for byte */
static void equal_trading_status_update_message(const TradingStatusUpdateMessage *read, const TradingStatusUpdateMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->trading_status == written->trading_status);
}

/* Trading Status Update Message: written and read back, then read and written back */
static void check_trading_status_update_message(void) {
  TradingStatusUpdateMessage sent;
  TradingStatusUpdateMessage got;
  uint8_t wire[9];
  uint8_t again[9];

  any_trading_status_update_message(&sent);
  assert(encode_trading_status_update_message(&sent, wire, 0) == 9);
  lies_trading_status_update_message(&sent, wire, 0);
  assert(decode_trading_status_update_message(&got, wire, 0) == 9);
  equal_trading_status_update_message(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_trading_status_update_message(&got, wire, 0) == 9);
  assert(encode_trading_status_update_message(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instrument Info Message: 40 bytes --------------------------------------- */

/* InstrumentInfoMessage */
typedef struct {
  uint8_t instrument_id[8];   /* bytes 0 to 7 */
  uint8_t min_sell_price[8];  /* bytes 8 to 15 */
  uint8_t max_buy_price[8];   /* bytes 16 to 23 */
  uint8_t index_price[8];     /* bytes 24 to 31 */
  uint8_t mark_price[8];      /* bytes 32 to 39 */
} InstrumentInfoMessage;

/* any Instrument Info Message at all: every byte one the checker chooses */
static void any_instrument_info_message(InstrumentInfoMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->min_sell_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->max_buy_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->index_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->mark_price[i] = arbitrary(); }
}

/* Instrument Info Message to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_instrument_info_message(const InstrumentInfoMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->min_sell_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->max_buy_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->index_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mark_price[i]; }

  return at;
}

/* Instrument Info Message off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_instrument_info_message(InstrumentInfoMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->min_sell_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->max_buy_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->index_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->mark_price[i] = wire[at++]; }

  return at;
}

/* every field of Instrument Info Message lies on the wire at its own offset */
static void lies_instrument_info_message(const InstrumentInfoMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->min_sell_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->max_buy_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->index_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->mark_price[i]); }
}

/* what was read of Instrument Info Message is what was written, byte for byte */
static void equal_instrument_info_message(const InstrumentInfoMessage *read, const InstrumentInfoMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->min_sell_price[i] == written->min_sell_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->max_buy_price[i] == written->max_buy_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->index_price[i] == written->index_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->mark_price[i] == written->mark_price[i]); }
}

/* Instrument Info Message: written and read back, then read and written back */
static void check_instrument_info_message(void) {
  InstrumentInfoMessage sent;
  InstrumentInfoMessage got;
  uint8_t wire[40];
  uint8_t again[40];

  any_instrument_info_message(&sent);
  assert(encode_instrument_info_message(&sent, wire, 0) == 40);
  lies_instrument_info_message(&sent, wire, 0);
  assert(decode_instrument_info_message(&got, wire, 0) == 40);
  equal_instrument_info_message(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_info_message(&got, wire, 0) == 40);
  assert(encode_instrument_info_message(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instrument Ref Message: 48 bytes ---------------------------------------- */

/* InstrumentRefMessage */
typedef struct {
  uint8_t instrument_id[8];             /* bytes 0 to 7 */
  uint8_t current_funding[8];           /* bytes 8 to 15 */
  uint8_t funding_8h[8];                /* bytes 16 to 23 */
  uint8_t estimated_delivery_price[8];  /* bytes 24 to 31 */
  uint8_t delivery_price[8];            /* bytes 32 to 39 */
  uint8_t settlement_price[8];          /* bytes 40 to 47 */
} InstrumentRefMessage;

/* any Instrument Ref Message at all: every byte one the checker chooses */
static void any_instrument_ref_message(InstrumentRefMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->current_funding[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->funding_8h[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->estimated_delivery_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->delivery_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = arbitrary(); }
}

/* Instrument Ref Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_instrument_ref_message(const InstrumentRefMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->current_funding[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->funding_8h[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->estimated_delivery_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->delivery_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_price[i]; }

  return at;
}

/* Instrument Ref Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_instrument_ref_message(InstrumentRefMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->current_funding[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->funding_8h[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->estimated_delivery_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->delivery_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = wire[at++]; }

  return at;
}

/* every field of Instrument Ref Message lies on the wire at its own offset */
static void lies_instrument_ref_message(const InstrumentRefMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->current_funding[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->funding_8h[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->estimated_delivery_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->delivery_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->settlement_price[i]); }
}

/* what was read of Instrument Ref Message is what was written, byte for byte */
static void equal_instrument_ref_message(const InstrumentRefMessage *read, const InstrumentRefMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->current_funding[i] == written->current_funding[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->funding_8h[i] == written->funding_8h[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->estimated_delivery_price[i] == written->estimated_delivery_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->delivery_price[i] == written->delivery_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_price[i] == written->settlement_price[i]); }
}

/* Instrument Ref Message: written and read back, then read and written back */
static void check_instrument_ref_message(void) {
  InstrumentRefMessage sent;
  InstrumentRefMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_instrument_ref_message(&sent);
  assert(encode_instrument_ref_message(&sent, wire, 0) == 48);
  lies_instrument_ref_message(&sent, wire, 0);
  assert(decode_instrument_ref_message(&got, wire, 0) == 48);
  equal_instrument_ref_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_ref_message(&got, wire, 0) == 48);
  assert(encode_instrument_ref_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bid Put Message: 32 bytes ----------------------------------------------- */

/* BidPutMessage */
typedef struct {
  uint8_t order_id[8];           /* bytes 0 to 7 */
  uint8_t instrument_id[8];      /* bytes 8 to 15 */
  uint8_t quantity_mantissa[8];  /* bytes 16 to 23 */
  uint8_t price[8];              /* bytes 24 to 31 */
} BidPutMessage;

/* any Bid Put Message at all: every byte one the checker chooses */
static void any_bid_put_message(BidPutMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity_mantissa[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
}

/* Bid Put Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_bid_put_message(const BidPutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity_mantissa[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }

  return at;
}

/* Bid Put Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_bid_put_message(BidPutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity_mantissa[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }

  return at;
}

/* every field of Bid Put Message lies on the wire at its own offset */
static void lies_bid_put_message(const BidPutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->quantity_mantissa[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->price[i]); }
}

/* what was read of Bid Put Message is what was written, byte for byte */
static void equal_bid_put_message(const BidPutMessage *read, const BidPutMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity_mantissa[i] == written->quantity_mantissa[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
}

/* Bid Put Message: written and read back, then read and written back */
static void check_bid_put_message(void) {
  BidPutMessage sent;
  BidPutMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_bid_put_message(&sent);
  assert(encode_bid_put_message(&sent, wire, 0) == 32);
  lies_bid_put_message(&sent, wire, 0);
  assert(decode_bid_put_message(&got, wire, 0) == 32);
  equal_bid_put_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_bid_put_message(&got, wire, 0) == 32);
  assert(encode_bid_put_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ask Put Message: 32 bytes ----------------------------------------------- */

/* AskPutMessage */
typedef struct {
  uint8_t order_id[8];           /* bytes 0 to 7 */
  uint8_t instrument_id[8];      /* bytes 8 to 15 */
  uint8_t quantity_mantissa[8];  /* bytes 16 to 23 */
  uint8_t price[8];              /* bytes 24 to 31 */
} AskPutMessage;

/* any Ask Put Message at all: every byte one the checker chooses */
static void any_ask_put_message(AskPutMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity_mantissa[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
}

/* Ask Put Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_ask_put_message(const AskPutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity_mantissa[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }

  return at;
}

/* Ask Put Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_ask_put_message(AskPutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity_mantissa[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }

  return at;
}

/* every field of Ask Put Message lies on the wire at its own offset */
static void lies_ask_put_message(const AskPutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->quantity_mantissa[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->price[i]); }
}

/* what was read of Ask Put Message is what was written, byte for byte */
static void equal_ask_put_message(const AskPutMessage *read, const AskPutMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity_mantissa[i] == written->quantity_mantissa[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
}

/* Ask Put Message: written and read back, then read and written back */
static void check_ask_put_message(void) {
  AskPutMessage sent;
  AskPutMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_ask_put_message(&sent);
  assert(encode_ask_put_message(&sent, wire, 0) == 32);
  lies_ask_put_message(&sent, wire, 0);
  assert(decode_ask_put_message(&got, wire, 0) == 32);
  equal_ask_put_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_ask_put_message(&got, wire, 0) == 32);
  assert(encode_ask_put_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bid Qty Reduced Message: 24 bytes --------------------------------------- */

/* BidQtyReducedMessage */
typedef struct {
  uint8_t order_id[8];           /* bytes 0 to 7 */
  uint8_t instrument_id[8];      /* bytes 8 to 15 */
  uint8_t quantity_mantissa[8];  /* bytes 16 to 23 */
} BidQtyReducedMessage;

/* any Bid Qty Reduced Message at all: every byte one the checker chooses */
static void any_bid_qty_reduced_message(BidQtyReducedMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity_mantissa[i] = arbitrary(); }
}

/* Bid Qty Reduced Message to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_bid_qty_reduced_message(const BidQtyReducedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity_mantissa[i]; }

  return at;
}

/* Bid Qty Reduced Message off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_bid_qty_reduced_message(BidQtyReducedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity_mantissa[i] = wire[at++]; }

  return at;
}

/* every field of Bid Qty Reduced Message lies on the wire at its own offset */
static void lies_bid_qty_reduced_message(const BidQtyReducedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->quantity_mantissa[i]); }
}

/* what was read of Bid Qty Reduced Message is what was written, byte for byte */
static void equal_bid_qty_reduced_message(const BidQtyReducedMessage *read, const BidQtyReducedMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity_mantissa[i] == written->quantity_mantissa[i]); }
}

/* Bid Qty Reduced Message: written and read back, then read and written back */
static void check_bid_qty_reduced_message(void) {
  BidQtyReducedMessage sent;
  BidQtyReducedMessage got;
  uint8_t wire[24];
  uint8_t again[24];

  any_bid_qty_reduced_message(&sent);
  assert(encode_bid_qty_reduced_message(&sent, wire, 0) == 24);
  lies_bid_qty_reduced_message(&sent, wire, 0);
  assert(decode_bid_qty_reduced_message(&got, wire, 0) == 24);
  equal_bid_qty_reduced_message(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_bid_qty_reduced_message(&got, wire, 0) == 24);
  assert(encode_bid_qty_reduced_message(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ask Qty Reduced Message: 24 bytes --------------------------------------- */

/* AskQtyReducedMessage */
typedef struct {
  uint8_t order_id[8];           /* bytes 0 to 7 */
  uint8_t instrument_id[8];      /* bytes 8 to 15 */
  uint8_t quantity_mantissa[8];  /* bytes 16 to 23 */
} AskQtyReducedMessage;

/* any Ask Qty Reduced Message at all: every byte one the checker chooses */
static void any_ask_qty_reduced_message(AskQtyReducedMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity_mantissa[i] = arbitrary(); }
}

/* Ask Qty Reduced Message to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_ask_qty_reduced_message(const AskQtyReducedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity_mantissa[i]; }

  return at;
}

/* Ask Qty Reduced Message off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_ask_qty_reduced_message(AskQtyReducedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity_mantissa[i] = wire[at++]; }

  return at;
}

/* every field of Ask Qty Reduced Message lies on the wire at its own offset */
static void lies_ask_qty_reduced_message(const AskQtyReducedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->quantity_mantissa[i]); }
}

/* what was read of Ask Qty Reduced Message is what was written, byte for byte */
static void equal_ask_qty_reduced_message(const AskQtyReducedMessage *read, const AskQtyReducedMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity_mantissa[i] == written->quantity_mantissa[i]); }
}

/* Ask Qty Reduced Message: written and read back, then read and written back */
static void check_ask_qty_reduced_message(void) {
  AskQtyReducedMessage sent;
  AskQtyReducedMessage got;
  uint8_t wire[24];
  uint8_t again[24];

  any_ask_qty_reduced_message(&sent);
  assert(encode_ask_qty_reduced_message(&sent, wire, 0) == 24);
  lies_ask_qty_reduced_message(&sent, wire, 0);
  assert(decode_ask_qty_reduced_message(&got, wire, 0) == 24);
  equal_ask_qty_reduced_message(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_ask_qty_reduced_message(&got, wire, 0) == 24);
  assert(encode_ask_qty_reduced_message(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bid Delete Message: 16 bytes -------------------------------------------- */

/* BidDeleteMessage */
typedef struct {
  uint8_t order_id[8];       /* bytes 0 to 7 */
  uint8_t instrument_id[8];  /* bytes 8 to 15 */
} BidDeleteMessage;

/* any Bid Delete Message at all: every byte one the checker chooses */
static void any_bid_delete_message(BidDeleteMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
}

/* Bid Delete Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_bid_delete_message(const BidDeleteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }

  return at;
}

/* Bid Delete Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_bid_delete_message(BidDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }

  return at;
}

/* every field of Bid Delete Message lies on the wire at its own offset */
static void lies_bid_delete_message(const BidDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument_id[i]); }
}

/* what was read of Bid Delete Message is what was written, byte for byte */
static void equal_bid_delete_message(const BidDeleteMessage *read, const BidDeleteMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
}

/* Bid Delete Message: written and read back, then read and written back */
static void check_bid_delete_message(void) {
  BidDeleteMessage sent;
  BidDeleteMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_bid_delete_message(&sent);
  assert(encode_bid_delete_message(&sent, wire, 0) == 16);
  lies_bid_delete_message(&sent, wire, 0);
  assert(decode_bid_delete_message(&got, wire, 0) == 16);
  equal_bid_delete_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_bid_delete_message(&got, wire, 0) == 16);
  assert(encode_bid_delete_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ask Delete Message: 16 bytes -------------------------------------------- */

/* AskDeleteMessage */
typedef struct {
  uint8_t order_id[8];       /* bytes 0 to 7 */
  uint8_t instrument_id[8];  /* bytes 8 to 15 */
} AskDeleteMessage;

/* any Ask Delete Message at all: every byte one the checker chooses */
static void any_ask_delete_message(AskDeleteMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
}

/* Ask Delete Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_ask_delete_message(const AskDeleteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }

  return at;
}

/* Ask Delete Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_ask_delete_message(AskDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }

  return at;
}

/* every field of Ask Delete Message lies on the wire at its own offset */
static void lies_ask_delete_message(const AskDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument_id[i]); }
}

/* what was read of Ask Delete Message is what was written, byte for byte */
static void equal_ask_delete_message(const AskDeleteMessage *read, const AskDeleteMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
}

/* Ask Delete Message: written and read back, then read and written back */
static void check_ask_delete_message(void) {
  AskDeleteMessage sent;
  AskDeleteMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_ask_delete_message(&sent);
  assert(encode_ask_delete_message(&sent, wire, 0) == 16);
  lies_ask_delete_message(&sent, wire, 0);
  assert(decode_ask_delete_message(&got, wire, 0) == 16);
  equal_ask_delete_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_ask_delete_message(&got, wire, 0) == 16);
  assert(encode_ask_delete_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Summary Message: 60 bytes ----------------------------------------- */

/* TradeSummaryMessage */
typedef struct {
  uint8_t instrument_id[8];          /* bytes 0 to 7 */
  uint8_t taker_order_id[8];         /* bytes 8 to 15 */
  uint8_t total_filled_mantissa[8];  /* bytes 16 to 23 */
  uint8_t deepest_price[8];          /* bytes 24 to 31 */
  uint8_t mark_price[8];             /* bytes 32 to 39 */
  uint8_t index_price[8];            /* bytes 40 to 47 */
  uint8_t implied_volatility[8];     /* bytes 48 to 55 */
  uint8_t taker_flags[4];            /* bytes 56 to 59 */
} TradeSummaryMessage;

/* any Trade Summary Message at all: every byte one the checker chooses */
static void any_trade_summary_message(TradeSummaryMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->taker_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->total_filled_mantissa[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->deepest_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->mark_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->index_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->implied_volatility[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->taker_flags[i] = arbitrary(); }
}

/* Trade Summary Message to the wire: 60 bytes from at, returning where the next byte goes */
static size_t encode_trade_summary_message(const TradeSummaryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->taker_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->total_filled_mantissa[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->deepest_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mark_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->index_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->implied_volatility[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->taker_flags[i]; }

  return at;
}

/* Trade Summary Message off the wire: 60 bytes from at, returning where the next byte lies */
static size_t decode_trade_summary_message(TradeSummaryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->taker_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->total_filled_mantissa[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->deepest_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->mark_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->index_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->implied_volatility[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->taker_flags[i] = wire[at++]; }

  return at;
}

/* every field of Trade Summary Message lies on the wire at its own offset */
static void lies_trade_summary_message(const TradeSummaryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->taker_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->total_filled_mantissa[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->deepest_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->mark_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->index_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->implied_volatility[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 56 + i] == record->taker_flags[i]); }
}

/* what was read of Trade Summary Message is what was written, byte for byte */
static void equal_trade_summary_message(const TradeSummaryMessage *read, const TradeSummaryMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->taker_order_id[i] == written->taker_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->total_filled_mantissa[i] == written->total_filled_mantissa[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->deepest_price[i] == written->deepest_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->mark_price[i] == written->mark_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->index_price[i] == written->index_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->implied_volatility[i] == written->implied_volatility[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->taker_flags[i] == written->taker_flags[i]); }
}

/* Trade Summary Message: written and read back, then read and written back */
static void check_trade_summary_message(void) {
  TradeSummaryMessage sent;
  TradeSummaryMessage got;
  uint8_t wire[60];
  uint8_t again[60];

  any_trade_summary_message(&sent);
  assert(encode_trade_summary_message(&sent, wire, 0) == 60);
  lies_trade_summary_message(&sent, wire, 0);
  assert(decode_trade_summary_message(&got, wire, 0) == 60);
  equal_trade_summary_message(&got, &sent);

  for (size_t i = 0; i < 60; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_summary_message(&got, wire, 0) == 60);
  assert(encode_trade_summary_message(&got, again, 0) == 60);
  for (size_t i = 0; i < 60; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 44 bytes ------------------------------------------------- */

/* TradeMessage */
typedef struct {
  uint8_t match_id[8];           /* bytes 0 to 7 */
  uint8_t instrument_id[8];      /* bytes 8 to 15 */
  uint8_t maker_order_id[8];     /* bytes 16 to 23 */
  uint8_t fill_qty_mantissa[8];  /* bytes 24 to 31 */
  uint8_t fill_price[8];         /* bytes 32 to 39 */
  uint8_t maker_flags[4];        /* bytes 40 to 43 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maker_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fill_qty_mantissa[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fill_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->maker_flags[i] = arbitrary(); }
}

/* Trade Message to the wire: 44 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maker_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fill_qty_mantissa[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fill_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->maker_flags[i]; }

  return at;
}

/* Trade Message off the wire: 44 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maker_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fill_qty_mantissa[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fill_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->maker_flags[i] = wire[at++]; }

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->maker_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->fill_qty_mantissa[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->fill_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->maker_flags[i]); }
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->match_id[i] == written->match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maker_order_id[i] == written->maker_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fill_qty_mantissa[i] == written->fill_qty_mantissa[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fill_price[i] == written->fill_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->maker_flags[i] == written->maker_flags[i]); }
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[44];
  uint8_t again[44];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 44);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 44);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 44; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 44);
  assert(encode_trade_message(&got, again, 0) == 44);
  for (size_t i = 0; i < 44; i++) { assert(again[i] == wire[i]); }
}

/* ---- Block Trade Message: 78 bytes ------------------------------------------- */

/* BlockTradeMessage */
typedef struct {
  uint8_t match_id[8];            /* bytes 0 to 7 */
  uint8_t instrument_id[8];       /* bytes 8 to 15 */
  uint8_t block_trade_id[8];      /* bytes 16 to 23 */
  uint8_t block_rfq_id[8];        /* bytes 24 to 31 */
  uint8_t fill_qty_mantissa[8];   /* bytes 32 to 39 */
  uint8_t fill_price[8];          /* bytes 40 to 47 */
  uint8_t mark_price[8];          /* bytes 48 to 55 */
  uint8_t index_price[8];         /* bytes 56 to 63 */
  uint8_t implied_volatility[8];  /* bytes 64 to 71 */
  uint8_t taker_flags[4];         /* bytes 72 to 75 */
  uint8_t number_of_legs[2];      /* bytes 76 to 77 */
} BlockTradeMessage;

/* any Block Trade Message at all: every byte one the checker chooses */
static void any_block_trade_message(BlockTradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->block_trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->block_rfq_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fill_qty_mantissa[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fill_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->mark_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->index_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->implied_volatility[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->taker_flags[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->number_of_legs[i] = arbitrary(); }
}

/* Block Trade Message to the wire: 78 bytes from at, returning where the next byte goes */
static size_t encode_block_trade_message(const BlockTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->block_trade_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->block_rfq_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fill_qty_mantissa[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fill_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mark_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->index_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->implied_volatility[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->taker_flags[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->number_of_legs[i]; }

  return at;
}

/* Block Trade Message off the wire: 78 bytes from at, returning where the next byte lies */
static size_t decode_block_trade_message(BlockTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->block_trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->block_rfq_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fill_qty_mantissa[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fill_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->mark_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->index_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->implied_volatility[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->taker_flags[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->number_of_legs[i] = wire[at++]; }

  return at;
}

/* every field of Block Trade Message lies on the wire at its own offset */
static void lies_block_trade_message(const BlockTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->block_trade_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->block_rfq_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->fill_qty_mantissa[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->fill_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->mark_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->index_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 64 + i] == record->implied_volatility[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 72 + i] == record->taker_flags[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 76 + i] == record->number_of_legs[i]); }
}

/* what was read of Block Trade Message is what was written, byte for byte */
static void equal_block_trade_message(const BlockTradeMessage *read, const BlockTradeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->match_id[i] == written->match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->block_trade_id[i] == written->block_trade_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->block_rfq_id[i] == written->block_rfq_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fill_qty_mantissa[i] == written->fill_qty_mantissa[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fill_price[i] == written->fill_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->mark_price[i] == written->mark_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->index_price[i] == written->index_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->implied_volatility[i] == written->implied_volatility[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->taker_flags[i] == written->taker_flags[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->number_of_legs[i] == written->number_of_legs[i]); }
}

/* Block Trade Message: written and read back, then read and written back */
static void check_block_trade_message(void) {
  BlockTradeMessage sent;
  BlockTradeMessage got;
  uint8_t wire[78];
  uint8_t again[78];

  any_block_trade_message(&sent);
  assert(encode_block_trade_message(&sent, wire, 0) == 78);
  lies_block_trade_message(&sent, wire, 0);
  assert(decode_block_trade_message(&got, wire, 0) == 78);
  equal_block_trade_message(&got, &sent);

  for (size_t i = 0; i < 78; i++) { wire[i] = arbitrary(); }
  assert(decode_block_trade_message(&got, wire, 0) == 78);
  assert(encode_block_trade_message(&got, again, 0) == 78);
  for (size_t i = 0; i < 78; i++) { assert(again[i] == wire[i]); }
}

/* ---- Snapshot Header Message: 24 bytes --------------------------------------- */

/* SnapshotHeaderMessage */
typedef struct {
  uint8_t instrument_id[8];          /* bytes 0 to 7 */
  uint8_t incremental_timestamp[8];  /* bytes 8 to 15 */
  uint8_t incremental_seq_num[8];    /* bytes 16 to 23 */
} SnapshotHeaderMessage;

/* any Snapshot Header Message at all: every byte one the checker chooses */
static void any_snapshot_header_message(SnapshotHeaderMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->incremental_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->incremental_seq_num[i] = arbitrary(); }
}

/* Snapshot Header Message to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_snapshot_header_message(const SnapshotHeaderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->incremental_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->incremental_seq_num[i]; }

  return at;
}

/* Snapshot Header Message off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_snapshot_header_message(SnapshotHeaderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->incremental_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->incremental_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of Snapshot Header Message lies on the wire at its own offset */
static void lies_snapshot_header_message(const SnapshotHeaderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->incremental_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->incremental_seq_num[i]); }
}

/* what was read of Snapshot Header Message is what was written, byte for byte */
static void equal_snapshot_header_message(const SnapshotHeaderMessage *read, const SnapshotHeaderMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->incremental_timestamp[i] == written->incremental_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->incremental_seq_num[i] == written->incremental_seq_num[i]); }
}

/* Snapshot Header Message: written and read back, then read and written back */
static void check_snapshot_header_message(void) {
  SnapshotHeaderMessage sent;
  SnapshotHeaderMessage got;
  uint8_t wire[24];
  uint8_t again[24];

  any_snapshot_header_message(&sent);
  assert(encode_snapshot_header_message(&sent, wire, 0) == 24);
  lies_snapshot_header_message(&sent, wire, 0);
  assert(decode_snapshot_header_message(&got, wire, 0) == 24);
  equal_snapshot_header_message(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_snapshot_header_message(&got, wire, 0) == 24);
  assert(encode_snapshot_header_message(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Snapshot Trailer Message: 24 bytes -------------------------------------- */

/* SnapshotTrailerMessage */
typedef struct {
  uint8_t instrument_id[8];      /* bytes 0 to 7 */
  uint8_t timestamp[8];          /* bytes 8 to 15 */
  uint8_t increment_seq_num[8];  /* bytes 16 to 23 */
} SnapshotTrailerMessage;

/* any Snapshot Trailer Message at all: every byte one the checker chooses */
static void any_snapshot_trailer_message(SnapshotTrailerMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->increment_seq_num[i] = arbitrary(); }
}

/* Snapshot Trailer Message to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_snapshot_trailer_message(const SnapshotTrailerMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->increment_seq_num[i]; }

  return at;
}

/* Snapshot Trailer Message off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_snapshot_trailer_message(SnapshotTrailerMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->increment_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of Snapshot Trailer Message lies on the wire at its own offset */
static void lies_snapshot_trailer_message(const SnapshotTrailerMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->increment_seq_num[i]); }
}

/* what was read of Snapshot Trailer Message is what was written, byte for byte */
static void equal_snapshot_trailer_message(const SnapshotTrailerMessage *read, const SnapshotTrailerMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->increment_seq_num[i] == written->increment_seq_num[i]); }
}

/* Snapshot Trailer Message: written and read back, then read and written back */
static void check_snapshot_trailer_message(void) {
  SnapshotTrailerMessage sent;
  SnapshotTrailerMessage got;
  uint8_t wire[24];
  uint8_t again[24];

  any_snapshot_trailer_message(&sent);
  assert(encode_snapshot_trailer_message(&sent, wire, 0) == 24);
  lies_snapshot_trailer_message(&sent, wire, 0);
  assert(decode_snapshot_trailer_message(&got, wire, 0) == 24);
  equal_snapshot_trailer_message(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_snapshot_trailer_message(&got, wire, 0) == 24);
  assert(encode_snapshot_trailer_message(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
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
  uint8_t begin_seq_num[8];     /* bytes 0 to 7 */
  uint8_t message_count_short;  /* byte 8 */
} RetransmitRequestMessage;

/* any Retransmit Request Message at all: every byte one the checker chooses */
static void any_retransmit_request_message(RetransmitRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->begin_seq_num[i] = arbitrary(); }
  record->message_count_short = arbitrary();
}

/* Retransmit Request Message to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_retransmit_request_message(const RetransmitRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->begin_seq_num[i]; }
  wire[at++] = record->message_count_short;

  return at;
}

/* Retransmit Request Message off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_retransmit_request_message(RetransmitRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->begin_seq_num[i] = wire[at++]; }
  record->message_count_short = wire[at++];

  return at;
}

/* every field of Retransmit Request Message lies on the wire at its own offset */
static void lies_retransmit_request_message(const RetransmitRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->begin_seq_num[i]); }
  assert(wire[at + 8] == record->message_count_short);
}

/* what was read of Retransmit Request Message is what was written, byte for byte */
static void equal_retransmit_request_message(const RetransmitRequestMessage *read, const RetransmitRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->begin_seq_num[i] == written->begin_seq_num[i]); }
  assert(read->message_count_short == written->message_count_short);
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
  check_md_message_header();
  check_logical_expiry();
  check_instrument_message();
  check_trading_status_update_message();
  check_instrument_info_message();
  check_instrument_ref_message();
  check_bid_put_message();
  check_ask_put_message();
  check_bid_qty_reduced_message();
  check_ask_qty_reduced_message();
  check_bid_delete_message();
  check_ask_delete_message();
  check_trade_summary_message();
  check_trade_message();
  check_block_trade_message();
  check_snapshot_header_message();
  check_snapshot_trailer_message();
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
