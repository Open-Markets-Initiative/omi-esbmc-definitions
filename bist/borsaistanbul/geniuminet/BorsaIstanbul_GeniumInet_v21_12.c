// bist/borsaistanbul/geniuminet/BorsaIstanbul_GeniumInet_v21_12.c
/*
 * Borsa İstanbul A.Ş. Genium Inet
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

/* ---- Seconds Message: 4 bytes ------------------------------------------------ */

/* Sent every second for which at least one ITCH message is being generated. Contains the number of seconds since the start of 1970-01-01 00:00:00 UTC, also called Unix Time. */
typedef struct {
  uint8_t second[4];  /* bytes 0 to 3 */
} SecondsMessage;

/* any Seconds Message at all: every byte one the checker chooses */
static void any_seconds_message(SecondsMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->second[i] = arbitrary(); }
}

/* Seconds Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_seconds_message(const SecondsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->second[i]; }

  return at;
}

/* Seconds Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_seconds_message(SecondsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->second[i] = wire[at++]; }

  return at;
}

/* every field of Seconds Message lies on the wire at its own offset */
static void lies_seconds_message(const SecondsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->second[i]); }
}

/* what was read of Seconds Message is what was written, byte for byte */
static void equal_seconds_message(const SecondsMessage *read, const SecondsMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->second[i] == written->second[i]); }
}

/* Seconds Message: written and read back, then read and written back */
static void check_seconds_message(void) {
  SecondsMessage sent;
  SecondsMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_seconds_message(&sent);
  assert(encode_seconds_message(&sent, wire, 0) == 4);
  lies_seconds_message(&sent, wire, 0);
  assert(decode_seconds_message(&got, wire, 0) == 4);
  equal_seconds_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_seconds_message(&got, wire, 0) == 4);
  assert(encode_seconds_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Book Directory: 129 bytes ----------------------------------------- */

/* At the start of each trading day, Order book directory messages are disseminated for all active securities, including halted securities. Intra-day transmissions may occur when new order books are added or updates to existing order books occur. */
typedef struct {
  uint8_t nanoseconds[4];                /* bytes 0 to 3 */
  uint8_t order_book_id[4];              /* bytes 4 to 7 */
  uint8_t symbol[32];                    /* bytes 8 to 39 */
  uint8_t long_name[32];                 /* bytes 40 to 71 */
  uint8_t isin[12];                      /* bytes 72 to 83 */
  uint8_t financial_product;             /* byte 84 */
  uint8_t trading_currency[3];           /* bytes 85 to 87 */
  uint8_t decimals_in_price[2];          /* bytes 88 to 89 */
  uint8_t decimals_in_nominal_value[2];  /* bytes 90 to 91 */
  uint8_t odd_lot_size[4];               /* bytes 92 to 95 */
  uint8_t round_lot_size[4];             /* bytes 96 to 99 */
  uint8_t block_lot_size[4];             /* bytes 100 to 103 */
  uint8_t nominal_value[8];              /* bytes 104 to 111 */
  uint8_t number_of_legs;                /* byte 112 */
  uint8_t underlying_order_book_id[4];   /* bytes 113 to 116 */
  uint8_t strike_price[4];               /* bytes 117 to 120 */
  uint8_t expiration_date[4];            /* bytes 121 to 124 */
  uint8_t decimals_in_strike_price[2];   /* bytes 125 to 126 */
  uint8_t put_or_call;                   /* byte 127 */
  uint8_t ranking_type;                  /* byte 128 */
} OrderBookDirectory;

/* any Order Book Directory at all: every byte one the checker chooses */
static void any_order_book_directory(OrderBookDirectory *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->long_name[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  record->financial_product = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->trading_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->decimals_in_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->decimals_in_nominal_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->odd_lot_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->round_lot_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->block_lot_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->nominal_value[i] = arbitrary(); }
  record->number_of_legs = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->underlying_order_book_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->expiration_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->decimals_in_strike_price[i] = arbitrary(); }
  record->put_or_call = arbitrary();
  record->ranking_type = arbitrary();
}

/* Order Book Directory to the wire: 129 bytes from at, returning where the next byte goes */
static size_t encode_order_book_directory(const OrderBookDirectory *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->long_name[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  wire[at++] = record->financial_product;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->trading_currency[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->decimals_in_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->decimals_in_nominal_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->odd_lot_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->round_lot_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->block_lot_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->nominal_value[i]; }
  wire[at++] = record->number_of_legs;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->underlying_order_book_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expiration_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->decimals_in_strike_price[i]; }
  wire[at++] = record->put_or_call;
  wire[at++] = record->ranking_type;

  return at;
}

/* Order Book Directory off the wire: 129 bytes from at, returning where the next byte lies */
static size_t decode_order_book_directory(OrderBookDirectory *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->long_name[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  record->financial_product = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->trading_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->decimals_in_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->decimals_in_nominal_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->odd_lot_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->round_lot_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->block_lot_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->nominal_value[i] = wire[at++]; }
  record->number_of_legs = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->underlying_order_book_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->expiration_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->decimals_in_strike_price[i] = wire[at++]; }
  record->put_or_call = wire[at++];
  record->ranking_type = wire[at++];

  return at;
}

/* every field of Order Book Directory lies on the wire at its own offset */
static void lies_order_book_directory(const OrderBookDirectory *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->order_book_id[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 40 + i] == record->long_name[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 72 + i] == record->isin[i]); }
  assert(wire[at + 84] == record->financial_product);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 85 + i] == record->trading_currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 88 + i] == record->decimals_in_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 90 + i] == record->decimals_in_nominal_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 92 + i] == record->odd_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 96 + i] == record->round_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 100 + i] == record->block_lot_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 104 + i] == record->nominal_value[i]); }
  assert(wire[at + 112] == record->number_of_legs);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 113 + i] == record->underlying_order_book_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 117 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 121 + i] == record->expiration_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 125 + i] == record->decimals_in_strike_price[i]); }
  assert(wire[at + 127] == record->put_or_call);
  assert(wire[at + 128] == record->ranking_type);
}

/* what was read of Order Book Directory is what was written, byte for byte */
static void equal_order_book_directory(const OrderBookDirectory *read, const OrderBookDirectory *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->long_name[i] == written->long_name[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  assert(read->financial_product == written->financial_product);
  for (size_t i = 0; i < 3; i++) { assert(read->trading_currency[i] == written->trading_currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->decimals_in_price[i] == written->decimals_in_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->decimals_in_nominal_value[i] == written->decimals_in_nominal_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->odd_lot_size[i] == written->odd_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->round_lot_size[i] == written->round_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->block_lot_size[i] == written->block_lot_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->nominal_value[i] == written->nominal_value[i]); }
  assert(read->number_of_legs == written->number_of_legs);
  for (size_t i = 0; i < 4; i++) { assert(read->underlying_order_book_id[i] == written->underlying_order_book_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->expiration_date[i] == written->expiration_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->decimals_in_strike_price[i] == written->decimals_in_strike_price[i]); }
  assert(read->put_or_call == written->put_or_call);
  assert(read->ranking_type == written->ranking_type);
}

/* Order Book Directory: written and read back, then read and written back */
static void check_order_book_directory(void) {
  OrderBookDirectory sent;
  OrderBookDirectory got;
  uint8_t wire[129];
  uint8_t again[129];

  any_order_book_directory(&sent);
  assert(encode_order_book_directory(&sent, wire, 0) == 129);
  lies_order_book_directory(&sent, wire, 0);
  assert(decode_order_book_directory(&got, wire, 0) == 129);
  equal_order_book_directory(&got, &sent);

  for (size_t i = 0; i < 129; i++) { wire[i] = arbitrary(); }
  assert(decode_order_book_directory(&got, wire, 0) == 129);
  assert(encode_order_book_directory(&got, again, 0) == 129);
  for (size_t i = 0; i < 129; i++) { assert(again[i] == wire[i]); }
}

/* ---- Combination Order Book Leg: 17 bytes ------------------------------------ */

/* Provides a mapping between a combination order book and one of the combination leg order books. One message is generated per leg that the combination consists of. */
typedef struct {
  uint8_t nanoseconds[4];                /* bytes 0 to 3 */
  uint8_t combination_order_book_id[4];  /* bytes 4 to 7 */
  uint8_t leg_order_book_id[4];          /* bytes 8 to 11 */
  uint8_t leg_side;                      /* byte 12 */
  uint8_t leg_ratio[4];                  /* bytes 13 to 16 */
} CombinationOrderBookLeg;

/* any Combination Order Book Leg at all: every byte one the checker chooses */
static void any_combination_order_book_leg(CombinationOrderBookLeg *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->combination_order_book_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leg_order_book_id[i] = arbitrary(); }
  record->leg_side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->leg_ratio[i] = arbitrary(); }
}

/* Combination Order Book Leg to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_combination_order_book_leg(const CombinationOrderBookLeg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->combination_order_book_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leg_order_book_id[i]; }
  wire[at++] = record->leg_side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leg_ratio[i]; }

  return at;
}

/* Combination Order Book Leg off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_combination_order_book_leg(CombinationOrderBookLeg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->combination_order_book_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leg_order_book_id[i] = wire[at++]; }
  record->leg_side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->leg_ratio[i] = wire[at++]; }

  return at;
}

/* every field of Combination Order Book Leg lies on the wire at its own offset */
static void lies_combination_order_book_leg(const CombinationOrderBookLeg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->combination_order_book_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->leg_order_book_id[i]); }
  assert(wire[at + 12] == record->leg_side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 13 + i] == record->leg_ratio[i]); }
}

/* what was read of Combination Order Book Leg is what was written, byte for byte */
static void equal_combination_order_book_leg(const CombinationOrderBookLeg *read, const CombinationOrderBookLeg *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->combination_order_book_id[i] == written->combination_order_book_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leg_order_book_id[i] == written->leg_order_book_id[i]); }
  assert(read->leg_side == written->leg_side);
  for (size_t i = 0; i < 4; i++) { assert(read->leg_ratio[i] == written->leg_ratio[i]); }
}

/* Combination Order Book Leg: written and read back, then read and written back */
static void check_combination_order_book_leg(void) {
  CombinationOrderBookLeg sent;
  CombinationOrderBookLeg got;
  uint8_t wire[17];
  uint8_t again[17];

  any_combination_order_book_leg(&sent);
  assert(encode_combination_order_book_leg(&sent, wire, 0) == 17);
  lies_combination_order_book_leg(&sent, wire, 0);
  assert(decode_combination_order_book_leg(&got, wire, 0) == 17);
  equal_combination_order_book_leg(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_combination_order_book_leg(&got, wire, 0) == 17);
  assert(encode_combination_order_book_leg(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- Tick Size Table Entry: 24 bytes ----------------------------------------- */

/* Contains information on a tick size for a price range. Together, all Tick Size messages with the same order book ID form a complete Tick Size Table. */
typedef struct {
  uint8_t nanoseconds[4];    /* bytes 0 to 3 */
  uint8_t order_book_id[4];  /* bytes 4 to 7 */
  uint8_t tick_size[8];      /* bytes 8 to 15 */
  uint8_t price_from[4];     /* bytes 16 to 19 */
  uint8_t price_to[4];       /* bytes 20 to 23 */
} TickSizeTableEntry;

/* any Tick Size Table Entry at all: every byte one the checker chooses */
static void any_tick_size_table_entry(TickSizeTableEntry *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_from[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_to[i] = arbitrary(); }
}

/* Tick Size Table Entry to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_tick_size_table_entry(const TickSizeTableEntry *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->tick_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_from[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_to[i]; }

  return at;
}

/* Tick Size Table Entry off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_tick_size_table_entry(TickSizeTableEntry *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_from[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_to[i] = wire[at++]; }

  return at;
}

/* every field of Tick Size Table Entry lies on the wire at its own offset */
static void lies_tick_size_table_entry(const TickSizeTableEntry *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->order_book_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->tick_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->price_from[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->price_to[i]); }
}

/* what was read of Tick Size Table Entry is what was written, byte for byte */
static void equal_tick_size_table_entry(const TickSizeTableEntry *read, const TickSizeTableEntry *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->tick_size[i] == written->tick_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_from[i] == written->price_from[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_to[i] == written->price_to[i]); }
}

/* Tick Size Table Entry: written and read back, then read and written back */
static void check_tick_size_table_entry(void) {
  TickSizeTableEntry sent;
  TickSizeTableEntry got;
  uint8_t wire[24];
  uint8_t again[24];

  any_tick_size_table_entry(&sent);
  assert(encode_tick_size_table_entry(&sent, wire, 0) == 24);
  lies_tick_size_table_entry(&sent, wire, 0);
  assert(decode_tick_size_table_entry(&got, wire, 0) == 24);
  equal_tick_size_table_entry(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_tick_size_table_entry(&got, wire, 0) == 24);
  assert(encode_tick_size_table_entry(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Short Sell Status: 9 bytes ---------------------------------------------- */

/* Indicates the short sell rules of an order book. Sent for order books which might have short sell allowing prior to the start of system. If an order book is absent from this message, clients should assume that the order book has no short selling rules at the start-of-day reference data messages. If short sell rules change during the day for an order book, this message will be re-sent for that order book. */
typedef struct {
  uint8_t nanoseconds[4];          /* bytes 0 to 3 */
  uint8_t order_book_id[4];        /* bytes 4 to 7 */
  uint8_t short_sale_restriction;  /* byte 8 */
} ShortSellStatus;

/* any Short Sell Status at all: every byte one the checker chooses */
static void any_short_sell_status(ShortSellStatus *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  record->short_sale_restriction = arbitrary();
}

/* Short Sell Status to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_short_sell_status(const ShortSellStatus *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  wire[at++] = record->short_sale_restriction;

  return at;
}

/* Short Sell Status off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_short_sell_status(ShortSellStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  record->short_sale_restriction = wire[at++];

  return at;
}

/* every field of Short Sell Status lies on the wire at its own offset */
static void lies_short_sell_status(const ShortSellStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->order_book_id[i]); }
  assert(wire[at + 8] == record->short_sale_restriction);
}

/* what was read of Short Sell Status is what was written, byte for byte */
static void equal_short_sell_status(const ShortSellStatus *read, const ShortSellStatus *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  assert(read->short_sale_restriction == written->short_sale_restriction);
}

/* Short Sell Status: written and read back, then read and written back */
static void check_short_sell_status(void) {
  ShortSellStatus sent;
  ShortSellStatus got;
  uint8_t wire[9];
  uint8_t again[9];

  any_short_sell_status(&sent);
  assert(encode_short_sell_status(&sent, wire, 0) == 9);
  lies_short_sell_status(&sent, wire, 0);
  assert(decode_short_sell_status(&got, wire, 0) == 9);
  equal_short_sell_status(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_short_sell_status(&got, wire, 0) == 9);
  assert(encode_short_sell_status(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Event Message: 5 bytes ------------------------------------------- */

/* Used to signal a market or data feed handler event. */
typedef struct {
  uint8_t nanoseconds[4];  /* bytes 0 to 3 */
  uint8_t event_code;      /* byte 4 */
} SystemEventMessage;

/* any System Event Message at all: every byte one the checker chooses */
static void any_system_event_message(SystemEventMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  record->event_code = arbitrary();
}

/* System Event Message to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_system_event_message(const SystemEventMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  wire[at++] = record->event_code;

  return at;
}

/* System Event Message off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_system_event_message(SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  record->event_code = wire[at++];

  return at;
}

/* every field of System Event Message lies on the wire at its own offset */
static void lies_system_event_message(const SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  assert(wire[at + 4] == record->event_code);
}

/* what was read of System Event Message is what was written, byte for byte */
static void equal_system_event_message(const SystemEventMessage *read, const SystemEventMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  assert(read->event_code == written->event_code);
}

/* System Event Message: written and read back, then read and written back */
static void check_system_event_message(void) {
  SystemEventMessage sent;
  SystemEventMessage got;
  uint8_t wire[5];
  uint8_t again[5];

  any_system_event_message(&sent);
  assert(encode_system_event_message(&sent, wire, 0) == 5);
  lies_system_event_message(&sent, wire, 0);
  assert(decode_system_event_message(&got, wire, 0) == 5);
  equal_system_event_message(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_system_event_message(&got, wire, 0) == 5);
  assert(encode_system_event_message(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Book State Message: 28 bytes -------------------------------------- */

/* Relays information on order book state changes. */
typedef struct {
  uint8_t nanoseconds[4];    /* bytes 0 to 3 */
  uint8_t order_book_id[4];  /* bytes 4 to 7 */
  uint8_t state_name[20];    /* bytes 8 to 27 */
} OrderBookStateMessage;

/* any Order Book State Message at all: every byte one the checker chooses */
static void any_order_book_state_message(OrderBookStateMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->state_name[i] = arbitrary(); }
}

/* Order Book State Message to the wire: 28 bytes from at, returning where the next byte goes */
static size_t encode_order_book_state_message(const OrderBookStateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->state_name[i]; }

  return at;
}

/* Order Book State Message off the wire: 28 bytes from at, returning where the next byte lies */
static size_t decode_order_book_state_message(OrderBookStateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->state_name[i] = wire[at++]; }

  return at;
}

/* every field of Order Book State Message lies on the wire at its own offset */
static void lies_order_book_state_message(const OrderBookStateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->order_book_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 8 + i] == record->state_name[i]); }
}

/* what was read of Order Book State Message is what was written, byte for byte */
static void equal_order_book_state_message(const OrderBookStateMessage *read, const OrderBookStateMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->state_name[i] == written->state_name[i]); }
}

/* Order Book State Message: written and read back, then read and written back */
static void check_order_book_state_message(void) {
  OrderBookStateMessage sent;
  OrderBookStateMessage got;
  uint8_t wire[28];
  uint8_t again[28];

  any_order_book_state_message(&sent);
  assert(encode_order_book_state_message(&sent, wire, 0) == 28);
  lies_order_book_state_message(&sent, wire, 0);
  assert(decode_order_book_state_message(&got, wire, 0) == 28);
  equal_order_book_state_message(&got, &sent);

  for (size_t i = 0; i < 28; i++) { wire[i] = arbitrary(); }
  assert(decode_order_book_state_message(&got, wire, 0) == 28);
  assert(encode_order_book_state_message(&got, again, 0) == 28);
  for (size_t i = 0; i < 28; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Order No Mpid Attribution: 44 bytes --------------------------------- */

/* Indicates that a new order has been accepted by the Genium INET Trading system and was added to the displayable book. Generated for unattributed orders. The message includes an Order ID that is unique per order book and side. */
typedef struct {
  uint8_t nanoseconds[4];              /* bytes 0 to 3 */
  uint8_t order_id[8];                 /* bytes 4 to 11 */
  uint8_t order_book_id[4];            /* bytes 12 to 15 */
  uint8_t side;                        /* byte 16 */
  uint8_t ranking_sequence_number[4];  /* bytes 17 to 20 */
  uint8_t quantity[8];                 /* bytes 21 to 28 */
  uint8_t price[4];                    /* bytes 29 to 32 */
  uint8_t order_attributes[2];         /* bytes 33 to 34 */
  uint8_t lot_type;                    /* byte 35 */
  uint8_t ranking_time[8];             /* bytes 36 to 43 */
} AddOrderNoMpidAttribution;

/* any Add Order No Mpid Attribution at all: every byte one the checker chooses */
static void any_add_order_no_mpid_attribution(AddOrderNoMpidAttribution *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->ranking_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->order_attributes[i] = arbitrary(); }
  record->lot_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->ranking_time[i] = arbitrary(); }
}

/* Add Order No Mpid Attribution to the wire: 44 bytes from at, returning where the next byte goes */
static size_t encode_add_order_no_mpid_attribution(const AddOrderNoMpidAttribution *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ranking_sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_attributes[i]; }
  wire[at++] = record->lot_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ranking_time[i]; }

  return at;
}

/* Add Order No Mpid Attribution off the wire: 44 bytes from at, returning where the next byte lies */
static size_t decode_add_order_no_mpid_attribution(AddOrderNoMpidAttribution *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->ranking_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->order_attributes[i] = wire[at++]; }
  record->lot_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->ranking_time[i] = wire[at++]; }

  return at;
}

/* every field of Add Order No Mpid Attribution lies on the wire at its own offset */
static void lies_add_order_no_mpid_attribution(const AddOrderNoMpidAttribution *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->order_book_id[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->ranking_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 33 + i] == record->order_attributes[i]); }
  assert(wire[at + 35] == record->lot_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->ranking_time[i]); }
}

/* what was read of Add Order No Mpid Attribution is what was written, byte for byte */
static void equal_add_order_no_mpid_attribution(const AddOrderNoMpidAttribution *read, const AddOrderNoMpidAttribution *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->ranking_sequence_number[i] == written->ranking_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->order_attributes[i] == written->order_attributes[i]); }
  assert(read->lot_type == written->lot_type);
  for (size_t i = 0; i < 8; i++) { assert(read->ranking_time[i] == written->ranking_time[i]); }
}

/* Add Order No Mpid Attribution: written and read back, then read and written back */
static void check_add_order_no_mpid_attribution(void) {
  AddOrderNoMpidAttribution sent;
  AddOrderNoMpidAttribution got;
  uint8_t wire[44];
  uint8_t again[44];

  any_add_order_no_mpid_attribution(&sent);
  assert(encode_add_order_no_mpid_attribution(&sent, wire, 0) == 44);
  lies_add_order_no_mpid_attribution(&sent, wire, 0);
  assert(decode_add_order_no_mpid_attribution(&got, wire, 0) == 44);
  equal_add_order_no_mpid_attribution(&got, &sent);

  for (size_t i = 0; i < 44; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order_no_mpid_attribution(&got, wire, 0) == 44);
  assert(encode_add_order_no_mpid_attribution(&got, again, 0) == 44);
  for (size_t i = 0; i < 44; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Order With Mpid Attribution: 43 bytes ------------------------------- */

/* Note: This message is not used, it remains in the ITCH specification for future reference and is not applicable for BIST markets. Would be generated for attributed orders and quotations entered into the Genium INET Trading system. */
typedef struct {
  uint8_t nanoseconds[4];       /* bytes 0 to 3 */
  uint8_t order_id[8];          /* bytes 4 to 11 */
  uint8_t order_book_id[4];     /* bytes 12 to 15 */
  uint8_t side;                 /* byte 16 */
  uint8_t reserved_4[4];        /* bytes 17 to 20 */
  uint8_t quantity[8];          /* bytes 21 to 28 */
  uint8_t price[4];             /* bytes 29 to 32 */
  uint8_t order_attributes[2];  /* bytes 33 to 34 */
  uint8_t lot_type;             /* byte 35 */
  uint8_t participant_id[7];    /* bytes 36 to 42 */
} AddOrderWithMpidAttribution;

/* any Add Order With Mpid Attribution at all: every byte one the checker chooses */
static void any_add_order_with_mpid_attribution(AddOrderWithMpidAttribution *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->order_attributes[i] = arbitrary(); }
  record->lot_type = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->participant_id[i] = arbitrary(); }
}

/* Add Order With Mpid Attribution to the wire: 43 bytes from at, returning where the next byte goes */
static size_t encode_add_order_with_mpid_attribution(const AddOrderWithMpidAttribution *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_attributes[i]; }
  wire[at++] = record->lot_type;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->participant_id[i]; }

  return at;
}

/* Add Order With Mpid Attribution off the wire: 43 bytes from at, returning where the next byte lies */
static size_t decode_add_order_with_mpid_attribution(AddOrderWithMpidAttribution *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->order_attributes[i] = wire[at++]; }
  record->lot_type = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->participant_id[i] = wire[at++]; }

  return at;
}

/* every field of Add Order With Mpid Attribution lies on the wire at its own offset */
static void lies_add_order_with_mpid_attribution(const AddOrderWithMpidAttribution *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->order_book_id[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 33 + i] == record->order_attributes[i]); }
  assert(wire[at + 35] == record->lot_type);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 36 + i] == record->participant_id[i]); }
}

/* what was read of Add Order With Mpid Attribution is what was written, byte for byte */
static void equal_add_order_with_mpid_attribution(const AddOrderWithMpidAttribution *read, const AddOrderWithMpidAttribution *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->order_attributes[i] == written->order_attributes[i]); }
  assert(read->lot_type == written->lot_type);
  for (size_t i = 0; i < 7; i++) { assert(read->participant_id[i] == written->participant_id[i]); }
}

/* Add Order With Mpid Attribution: written and read back, then read and written back */
static void check_add_order_with_mpid_attribution(void) {
  AddOrderWithMpidAttribution sent;
  AddOrderWithMpidAttribution got;
  uint8_t wire[43];
  uint8_t again[43];

  any_add_order_with_mpid_attribution(&sent);
  assert(encode_add_order_with_mpid_attribution(&sent, wire, 0) == 43);
  lies_add_order_with_mpid_attribution(&sent, wire, 0);
  assert(decode_add_order_with_mpid_attribution(&got, wire, 0) == 43);
  equal_add_order_with_mpid_attribution(&got, &sent);

  for (size_t i = 0; i < 43; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order_with_mpid_attribution(&got, wire, 0) == 43);
  assert(encode_add_order_with_mpid_attribution(&got, again, 0) == 43);
  for (size_t i = 0; i < 43; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Executed Message: 51 bytes ---------------------------------------- */

/* Sent whenever an order on the book is executed in whole or in part. Modify Order messages always include the Order ID, Order book ID and Side of the Add Order to which the update applies. */
typedef struct {
  uint8_t nanoseconds[4];        /* bytes 0 to 3 */
  uint8_t order_id[8];           /* bytes 4 to 11 */
  uint8_t order_book_id[4];      /* bytes 12 to 15 */
  uint8_t side;                  /* byte 16 */
  uint8_t executed_quantity[8];  /* bytes 17 to 24 */
  uint8_t match_id[8];           /* bytes 25 to 32 */
  uint8_t combo_group_id[4];     /* bytes 33 to 36 */
  uint8_t reserved_14[14];       /* bytes 37 to 50 */
} OrderExecutedMessage;

/* any Order Executed Message at all: every byte one the checker chooses */
static void any_order_executed_message(OrderExecutedMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->combo_group_id[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = arbitrary(); }
}

/* Order Executed Message to the wire: 51 bytes from at, returning where the next byte goes */
static size_t encode_order_executed_message(const OrderExecutedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->combo_group_id[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->reserved_14[i]; }

  return at;
}

/* Order Executed Message off the wire: 51 bytes from at, returning where the next byte lies */
static size_t decode_order_executed_message(OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->combo_group_id[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = wire[at++]; }

  return at;
}

/* every field of Order Executed Message lies on the wire at its own offset */
static void lies_order_executed_message(const OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->order_book_id[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 17 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 25 + i] == record->match_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->combo_group_id[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 37 + i] == record->reserved_14[i]); }
}

/* what was read of Order Executed Message is what was written, byte for byte */
static void equal_order_executed_message(const OrderExecutedMessage *read, const OrderExecutedMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_id[i] == written->match_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->combo_group_id[i] == written->combo_group_id[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->reserved_14[i] == written->reserved_14[i]); }
}

/* Order Executed Message: written and read back, then read and written back */
static void check_order_executed_message(void) {
  OrderExecutedMessage sent;
  OrderExecutedMessage got;
  uint8_t wire[51];
  uint8_t again[51];

  any_order_executed_message(&sent);
  assert(encode_order_executed_message(&sent, wire, 0) == 51);
  lies_order_executed_message(&sent, wire, 0);
  assert(decode_order_executed_message(&got, wire, 0) == 51);
  equal_order_executed_message(&got, &sent);

  for (size_t i = 0; i < 51; i++) { wire[i] = arbitrary(); }
  assert(decode_order_executed_message(&got, wire, 0) == 51);
  assert(encode_order_executed_message(&got, again, 0) == 51);
  for (size_t i = 0; i < 51; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Executed With Price Message: 57 bytes ----------------------------- */

/* Sent in the relatively rare event that an order on the book is executed in whole or in part with a price different than the initial display price. Combination orders on the book that execute will always be represented by this message, with the Printable flag set to N; leg trades are published with the Trade message and are printable. */
typedef struct {
  uint8_t nanoseconds[4];        /* bytes 0 to 3 */
  uint8_t order_id[8];           /* bytes 4 to 11 */
  uint8_t order_book_id[4];      /* bytes 12 to 15 */
  uint8_t side;                  /* byte 16 */
  uint8_t executed_quantity[8];  /* bytes 17 to 24 */
  uint8_t match_id[8];           /* bytes 25 to 32 */
  uint8_t combo_group_id[4];     /* bytes 33 to 36 */
  uint8_t reserved_14[14];       /* bytes 37 to 50 */
  uint8_t trade_price[4];        /* bytes 51 to 54 */
  uint8_t occurred_at_cross;     /* byte 55 */
  uint8_t printable;             /* byte 56 */
} OrderExecutedWithPriceMessage;

/* any Order Executed With Price Message at all: every byte one the checker chooses */
static void any_order_executed_with_price_message(OrderExecutedWithPriceMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->combo_group_id[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = arbitrary(); }
  record->occurred_at_cross = arbitrary();
  record->printable = arbitrary();
}

/* Order Executed With Price Message to the wire: 57 bytes from at, returning where the next byte goes */
static size_t encode_order_executed_with_price_message(const OrderExecutedWithPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->combo_group_id[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->reserved_14[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_price[i]; }
  wire[at++] = record->occurred_at_cross;
  wire[at++] = record->printable;

  return at;
}

/* Order Executed With Price Message off the wire: 57 bytes from at, returning where the next byte lies */
static size_t decode_order_executed_with_price_message(OrderExecutedWithPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->combo_group_id[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = wire[at++]; }
  record->occurred_at_cross = wire[at++];
  record->printable = wire[at++];

  return at;
}

/* every field of Order Executed With Price Message lies on the wire at its own offset */
static void lies_order_executed_with_price_message(const OrderExecutedWithPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->order_book_id[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 17 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 25 + i] == record->match_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->combo_group_id[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 37 + i] == record->reserved_14[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 51 + i] == record->trade_price[i]); }
  assert(wire[at + 55] == record->occurred_at_cross);
  assert(wire[at + 56] == record->printable);
}

/* what was read of Order Executed With Price Message is what was written, byte for byte */
static void equal_order_executed_with_price_message(const OrderExecutedWithPriceMessage *read, const OrderExecutedWithPriceMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_id[i] == written->match_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->combo_group_id[i] == written->combo_group_id[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->reserved_14[i] == written->reserved_14[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  assert(read->occurred_at_cross == written->occurred_at_cross);
  assert(read->printable == written->printable);
}

/* Order Executed With Price Message: written and read back, then read and written back */
static void check_order_executed_with_price_message(void) {
  OrderExecutedWithPriceMessage sent;
  OrderExecutedWithPriceMessage got;
  uint8_t wire[57];
  uint8_t again[57];

  any_order_executed_with_price_message(&sent);
  assert(encode_order_executed_with_price_message(&sent, wire, 0) == 57);
  lies_order_executed_with_price_message(&sent, wire, 0);
  assert(decode_order_executed_with_price_message(&got, wire, 0) == 57);
  equal_order_executed_with_price_message(&got, &sent);

  for (size_t i = 0; i < 57; i++) { wire[i] = arbitrary(); }
  assert(decode_order_executed_with_price_message(&got, wire, 0) == 57);
  assert(encode_order_executed_with_price_message(&got, again, 0) == 57);
  for (size_t i = 0; i < 57; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Replace Message: 35 bytes ----------------------------------------- */

/* Note: This message is not used, it remains in the ITCH specification for future reference and is not applicable for BIST markets. A replace of an existing order would be represented by an Order Delete Message followed by an Order Add Message but the original order ID would remain. This message would be sent whenever an order on the book has been cancel-replaced. The Side and Order book ID remain the same as the original order. */
typedef struct {
  uint8_t nanoseconds[4];              /* bytes 0 to 3 */
  uint8_t order_id[8];                 /* bytes 4 to 11 */
  uint8_t order_book_id[4];            /* bytes 12 to 15 */
  uint8_t side;                        /* byte 16 */
  uint8_t new_order_book_position[4];  /* bytes 17 to 20 */
  uint8_t quantity[8];                 /* bytes 21 to 28 */
  uint8_t price[4];                    /* bytes 29 to 32 */
  uint8_t order_attributes[2];         /* bytes 33 to 34 */
} OrderReplaceMessage;

/* any Order Replace Message at all: every byte one the checker chooses */
static void any_order_replace_message(OrderReplaceMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->new_order_book_position[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->order_attributes[i] = arbitrary(); }
}

/* Order Replace Message to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_order_replace_message(const OrderReplaceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->new_order_book_position[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_attributes[i]; }

  return at;
}

/* Order Replace Message off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_order_replace_message(OrderReplaceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->new_order_book_position[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->order_attributes[i] = wire[at++]; }

  return at;
}

/* every field of Order Replace Message lies on the wire at its own offset */
static void lies_order_replace_message(const OrderReplaceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->order_book_id[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->new_order_book_position[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 33 + i] == record->order_attributes[i]); }
}

/* what was read of Order Replace Message is what was written, byte for byte */
static void equal_order_replace_message(const OrderReplaceMessage *read, const OrderReplaceMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->new_order_book_position[i] == written->new_order_book_position[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->order_attributes[i] == written->order_attributes[i]); }
}

/* Order Replace Message: written and read back, then read and written back */
static void check_order_replace_message(void) {
  OrderReplaceMessage sent;
  OrderReplaceMessage got;
  uint8_t wire[35];
  uint8_t again[35];

  any_order_replace_message(&sent);
  assert(encode_order_replace_message(&sent, wire, 0) == 35);
  lies_order_replace_message(&sent, wire, 0);
  assert(decode_order_replace_message(&got, wire, 0) == 35);
  equal_order_replace_message(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_order_replace_message(&got, wire, 0) == 35);
  assert(encode_order_replace_message(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Delete Message: 17 bytes ------------------------------------------ */

/* Sent whenever an order on the book is being deleted. There will be no remaining quantity, so the order should be removed from the book. Normally, no Order Delete message is sent when an order is completely filled. */
typedef struct {
  uint8_t nanoseconds[4];    /* bytes 0 to 3 */
  uint8_t order_id[8];       /* bytes 4 to 11 */
  uint8_t order_book_id[4];  /* bytes 12 to 15 */
  uint8_t side;              /* byte 16 */
} OrderDeleteMessage;

/* any Order Delete Message at all: every byte one the checker chooses */
static void any_order_delete_message(OrderDeleteMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  record->side = arbitrary();
}

/* Order Delete Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_order_delete_message(const OrderDeleteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  wire[at++] = record->side;

  return at;
}

/* Order Delete Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_order_delete_message(OrderDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  record->side = wire[at++];

  return at;
}

/* every field of Order Delete Message lies on the wire at its own offset */
static void lies_order_delete_message(const OrderDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->order_book_id[i]); }
  assert(wire[at + 16] == record->side);
}

/* what was read of Order Delete Message is what was written, byte for byte */
static void equal_order_delete_message(const OrderDeleteMessage *read, const OrderDeleteMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  assert(read->side == written->side);
}

/* Order Delete Message: written and read back, then read and written back */
static void check_order_delete_message(void) {
  OrderDeleteMessage sent;
  OrderDeleteMessage got;
  uint8_t wire[17];
  uint8_t again[17];

  any_order_delete_message(&sent);
  assert(encode_order_delete_message(&sent, wire, 0) == 17);
  lies_order_delete_message(&sent, wire, 0);
  assert(decode_order_delete_message(&got, wire, 0) == 17);
  equal_order_delete_message(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_order_delete_message(&got, wire, 0) == 17);
  assert(encode_order_delete_message(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Book Flush Message: 8 bytes --------------------------------------- */

/* Sent whenever an order book is flushed. All remaining orders are no longer accessible and should be removed from the book. Markets by order dissemination may be disabled during auctions by configuration; in such cases every existing order of the order book is removed by this message immediately prior to the auction. Owners of these orders must not interpret this as order cancellations, and should use the private order flow to determine the state of their orders. */
typedef struct {
  uint8_t nanoseconds[4];    /* bytes 0 to 3 */
  uint8_t order_book_id[4];  /* bytes 4 to 7 */
} OrderBookFlushMessage;

/* any Order Book Flush Message at all: every byte one the checker chooses */
static void any_order_book_flush_message(OrderBookFlushMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
}

/* Order Book Flush Message to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_order_book_flush_message(const OrderBookFlushMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }

  return at;
}

/* Order Book Flush Message off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_order_book_flush_message(OrderBookFlushMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Book Flush Message lies on the wire at its own offset */
static void lies_order_book_flush_message(const OrderBookFlushMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->order_book_id[i]); }
}

/* what was read of Order Book Flush Message is what was written, byte for byte */
static void equal_order_book_flush_message(const OrderBookFlushMessage *read, const OrderBookFlushMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
}

/* Order Book Flush Message: written and read back, then read and written back */
static void check_order_book_flush_message(void) {
  OrderBookFlushMessage sent;
  OrderBookFlushMessage got;
  uint8_t wire[8];
  uint8_t again[8];

  any_order_book_flush_message(&sent);
  assert(encode_order_book_flush_message(&sent, wire, 0) == 8);
  lies_order_book_flush_message(&sent, wire, 0);
  assert(decode_order_book_flush_message(&got, wire, 0) == 8);
  equal_order_book_flush_message(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_order_book_flush_message(&got, wire, 0) == 8);
  assert(encode_order_book_flush_message(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 49 bytes ------------------------------------------------- */

/* Designed to provide execution details for normal match events involving non-displayable order types. Also used to publish individual cross trades. Since no Add Order Message is generated when a non-displayed order is initially received, the Order Executed message cannot be used for all matches; the Trade Message reports a match for a non-displayable order in the book. Trade Messages should be included in trade tickers as well as volume and other market statistics. */
typedef struct {
  uint8_t nanoseconds[4];     /* bytes 0 to 3 */
  uint8_t match_id[8];        /* bytes 4 to 11 */
  uint8_t combo_group_id[4];  /* bytes 12 to 15 */
  uint8_t side;               /* byte 16 */
  uint8_t quantity[8];        /* bytes 17 to 24 */
  uint8_t order_book_id[4];   /* bytes 25 to 28 */
  uint8_t trade_price[4];     /* bytes 29 to 32 */
  uint8_t reserved_14[14];    /* bytes 33 to 46 */
  uint8_t printable;          /* byte 47 */
  uint8_t occurred_at_cross;  /* byte 48 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->combo_group_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = arbitrary(); }
  record->printable = arbitrary();
  record->occurred_at_cross = arbitrary();
}

/* Trade Message to the wire: 49 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->combo_group_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_price[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->reserved_14[i]; }
  wire[at++] = record->printable;
  wire[at++] = record->occurred_at_cross;

  return at;
}

/* Trade Message off the wire: 49 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->combo_group_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = wire[at++]; }
  record->printable = wire[at++];
  record->occurred_at_cross = wire[at++];

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->match_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->combo_group_id[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 17 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->order_book_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->trade_price[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 33 + i] == record->reserved_14[i]); }
  assert(wire[at + 47] == record->printable);
  assert(wire[at + 48] == record->occurred_at_cross);
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_id[i] == written->match_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->combo_group_id[i] == written->combo_group_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->reserved_14[i] == written->reserved_14[i]); }
  assert(read->printable == written->printable);
  assert(read->occurred_at_cross == written->occurred_at_cross);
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

/* ---- Equilibrium Price Update: 52 bytes -------------------------------------- */

/* Used when auctions occur. Provides the changes in equilibrium price. Markets by order dissemination may be disabled during auctions by configuration. */
typedef struct {
  uint8_t nanoseconds[4];                                  /* bytes 0 to 3 */
  uint8_t order_book_id[4];                                /* bytes 4 to 7 */
  uint8_t available_bid_quantity_at_equilibrium_price[8];  /* bytes 8 to 15 */
  uint8_t available_ask_quantity_at_equilibrium_price[8];  /* bytes 16 to 23 */
  uint8_t equilibrium_price[4];                            /* bytes 24 to 27 */
  uint8_t best_bid_price[4];                               /* bytes 28 to 31 */
  uint8_t best_ask_price[4];                               /* bytes 32 to 35 */
  uint8_t best_bid_quantity[8];                            /* bytes 36 to 43 */
  uint8_t best_ask_quantity[8];                            /* bytes 44 to 51 */
} EquilibriumPriceUpdate;

/* any Equilibrium Price Update at all: every byte one the checker chooses */
static void any_equilibrium_price_update(EquilibriumPriceUpdate *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->available_bid_quantity_at_equilibrium_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->available_ask_quantity_at_equilibrium_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->equilibrium_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_bid_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_ask_quantity[i] = arbitrary(); }
}

/* Equilibrium Price Update to the wire: 52 bytes from at, returning where the next byte goes */
static size_t encode_equilibrium_price_update(const EquilibriumPriceUpdate *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->available_bid_quantity_at_equilibrium_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->available_ask_quantity_at_equilibrium_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->equilibrium_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_ask_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_bid_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_ask_quantity[i]; }

  return at;
}

/* Equilibrium Price Update off the wire: 52 bytes from at, returning where the next byte lies */
static size_t decode_equilibrium_price_update(EquilibriumPriceUpdate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->available_bid_quantity_at_equilibrium_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->available_ask_quantity_at_equilibrium_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->equilibrium_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_bid_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_ask_quantity[i] = wire[at++]; }

  return at;
}

/* every field of Equilibrium Price Update lies on the wire at its own offset */
static void lies_equilibrium_price_update(const EquilibriumPriceUpdate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->order_book_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->available_bid_quantity_at_equilibrium_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->available_ask_quantity_at_equilibrium_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->equilibrium_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->best_bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->best_ask_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->best_bid_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->best_ask_quantity[i]); }
}

/* what was read of Equilibrium Price Update is what was written, byte for byte */
static void equal_equilibrium_price_update(const EquilibriumPriceUpdate *read, const EquilibriumPriceUpdate *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->available_bid_quantity_at_equilibrium_price[i] == written->available_bid_quantity_at_equilibrium_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->available_ask_quantity_at_equilibrium_price[i] == written->available_ask_quantity_at_equilibrium_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->equilibrium_price[i] == written->equilibrium_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_bid_price[i] == written->best_bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_ask_price[i] == written->best_ask_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_bid_quantity[i] == written->best_bid_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_ask_quantity[i] == written->best_ask_quantity[i]); }
}

/* Equilibrium Price Update: written and read back, then read and written back */
static void check_equilibrium_price_update(void) {
  EquilibriumPriceUpdate sent;
  EquilibriumPriceUpdate got;
  uint8_t wire[52];
  uint8_t again[52];

  any_equilibrium_price_update(&sent);
  assert(encode_equilibrium_price_update(&sent, wire, 0) == 52);
  lies_equilibrium_price_update(&sent, wire, 0);
  assert(decode_equilibrium_price_update(&got, wire, 0) == 52);
  equal_equilibrium_price_update(&got, &sent);

  for (size_t i = 0; i < 52; i++) { wire[i] = arbitrary(); }
  assert(decode_equilibrium_price_update(&got, wire, 0) == 52);
  assert(encode_equilibrium_price_update(&got, again, 0) == 52);
  for (size_t i = 0; i < 52; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_seconds_message();
  check_order_book_directory();
  check_combination_order_book_leg();
  check_tick_size_table_entry();
  check_short_sell_status();
  check_system_event_message();
  check_order_book_state_message();
  check_add_order_no_mpid_attribution();
  check_add_order_with_mpid_attribution();
  check_order_executed_message();
  check_order_executed_with_price_message();
  check_order_replace_message();
  check_order_delete_message();
  check_order_book_flush_message();
  check_trade_message();
  check_equilibrium_price_update();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
