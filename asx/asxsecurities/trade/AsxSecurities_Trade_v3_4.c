// asx/asxsecurities/trade/AsxSecurities_Trade_v3_4.c
/*
 * Australian Securities Exchange Asx Trade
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

/* This message is sent every second for which at least one ASX ITCH message is being generated. The message contains the number of seconds since the start of 1970-01-01 00:00:00 UTC, also called Unix Time. */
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

/* ---- Order Book Directory Message: 112 bytes --------------------------------- */

/* At the start of each trading day, Order Book Directory messages are disseminated for all active instruments. */
typedef struct {
  uint8_t nanoseconds[4];                          /* bytes 0 to 3 */
  uint8_t order_book_id[4];                        /* bytes 4 to 7 */
  uint8_t symbol[32];                              /* bytes 8 to 39 */
  uint8_t long_name[32];                           /* bytes 40 to 71 */
  uint8_t isin[12];                                /* bytes 72 to 83 */
  uint8_t financial_product;                       /* byte 84 */
  uint8_t trading_currency[3];                     /* bytes 85 to 87 */
  uint8_t number_of_decimals_in_price[2];          /* bytes 88 to 89 */
  uint8_t number_of_decimals_in_nominal_value[2];  /* bytes 90 to 91 */
  uint8_t odd_lot_size[4];                         /* bytes 92 to 95 */
  uint8_t round_lot_size[4];                       /* bytes 96 to 99 */
  uint8_t block_lot_size[4];                       /* bytes 100 to 103 */
  uint8_t nominal_value[8];                        /* bytes 104 to 111 */
} OrderBookDirectoryMessage;

/* any Order Book Directory Message at all: every byte one the checker chooses */
static void any_order_book_directory_message(OrderBookDirectoryMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->long_name[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  record->financial_product = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->trading_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->number_of_decimals_in_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->number_of_decimals_in_nominal_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->odd_lot_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->round_lot_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->block_lot_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->nominal_value[i] = arbitrary(); }
}

/* Order Book Directory Message to the wire: 112 bytes from at, returning where the next byte goes */
static size_t encode_order_book_directory_message(const OrderBookDirectoryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->long_name[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  wire[at++] = record->financial_product;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->trading_currency[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->number_of_decimals_in_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->number_of_decimals_in_nominal_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->odd_lot_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->round_lot_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->block_lot_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->nominal_value[i]; }

  return at;
}

/* Order Book Directory Message off the wire: 112 bytes from at, returning where the next byte lies */
static size_t decode_order_book_directory_message(OrderBookDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->long_name[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  record->financial_product = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->trading_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->number_of_decimals_in_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->number_of_decimals_in_nominal_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->odd_lot_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->round_lot_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->block_lot_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->nominal_value[i] = wire[at++]; }

  return at;
}

/* every field of Order Book Directory Message lies on the wire at its own offset */
static void lies_order_book_directory_message(const OrderBookDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->order_book_id[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 40 + i] == record->long_name[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 72 + i] == record->isin[i]); }
  assert(wire[at + 84] == record->financial_product);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 85 + i] == record->trading_currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 88 + i] == record->number_of_decimals_in_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 90 + i] == record->number_of_decimals_in_nominal_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 92 + i] == record->odd_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 96 + i] == record->round_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 100 + i] == record->block_lot_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 104 + i] == record->nominal_value[i]); }
}

/* what was read of Order Book Directory Message is what was written, byte for byte */
static void equal_order_book_directory_message(const OrderBookDirectoryMessage *read, const OrderBookDirectoryMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->long_name[i] == written->long_name[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  assert(read->financial_product == written->financial_product);
  for (size_t i = 0; i < 3; i++) { assert(read->trading_currency[i] == written->trading_currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->number_of_decimals_in_price[i] == written->number_of_decimals_in_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->number_of_decimals_in_nominal_value[i] == written->number_of_decimals_in_nominal_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->odd_lot_size[i] == written->odd_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->round_lot_size[i] == written->round_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->block_lot_size[i] == written->block_lot_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->nominal_value[i] == written->nominal_value[i]); }
}

/* Order Book Directory Message: written and read back, then read and written back */
static void check_order_book_directory_message(void) {
  OrderBookDirectoryMessage sent;
  OrderBookDirectoryMessage got;
  uint8_t wire[112];
  uint8_t again[112];

  any_order_book_directory_message(&sent);
  assert(encode_order_book_directory_message(&sent, wire, 0) == 112);
  lies_order_book_directory_message(&sent, wire, 0);
  assert(decode_order_book_directory_message(&got, wire, 0) == 112);
  equal_order_book_directory_message(&got, &sent);

  for (size_t i = 0; i < 112; i++) { wire[i] = arbitrary(); }
  assert(decode_order_book_directory_message(&got, wire, 0) == 112);
  assert(encode_order_book_directory_message(&got, again, 0) == 112);
  for (size_t i = 0; i < 112; i++) { assert(again[i] == wire[i]); }
}

/* ---- Leg 1: 37 bytes --------------------------------------------------------- */

/* Leg 1 */
typedef struct {
  uint8_t leg_symbol[32];  /* bytes 0 to 31 */
  uint8_t leg_side;        /* byte 32 */
  uint8_t leg_ratio[4];    /* bytes 33 to 36 */
} Leg1;

/* any Leg 1 at all: every byte one the checker chooses */
static void any_leg1(Leg1 *record) {
  for (size_t i = 0; i < 32; i++) { record->leg_symbol[i] = arbitrary(); }
  record->leg_side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->leg_ratio[i] = arbitrary(); }
}

/* Leg 1 to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_leg1(const Leg1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->leg_symbol[i]; }
  wire[at++] = record->leg_side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leg_ratio[i]; }

  return at;
}

/* Leg 1 off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_leg1(Leg1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { record->leg_symbol[i] = wire[at++]; }
  record->leg_side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->leg_ratio[i] = wire[at++]; }

  return at;
}

/* every field of Leg 1 lies on the wire at its own offset */
static void lies_leg1(const Leg1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 0 + i] == record->leg_symbol[i]); }
  assert(wire[at + 32] == record->leg_side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->leg_ratio[i]); }
}

/* what was read of Leg 1 is what was written, byte for byte */
static void equal_leg1(const Leg1 *read, const Leg1 *written) {
  for (size_t i = 0; i < 32; i++) { assert(read->leg_symbol[i] == written->leg_symbol[i]); }
  assert(read->leg_side == written->leg_side);
  for (size_t i = 0; i < 4; i++) { assert(read->leg_ratio[i] == written->leg_ratio[i]); }
}

/* Leg 1: written and read back, then read and written back */
static void check_leg1(void) {
  Leg1 sent;
  Leg1 got;
  uint8_t wire[37];
  uint8_t again[37];

  any_leg1(&sent);
  assert(encode_leg1(&sent, wire, 0) == 37);
  lies_leg1(&sent, wire, 0);
  assert(decode_leg1(&got, wire, 0) == 37);
  equal_leg1(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_leg1(&got, wire, 0) == 37);
  assert(encode_leg1(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
}

/* ---- Leg 2: 37 bytes --------------------------------------------------------- */

/* Leg 2 */
typedef struct {
  uint8_t leg_symbol[32];  /* bytes 0 to 31 */
  uint8_t leg_side;        /* byte 32 */
  uint8_t leg_ratio[4];    /* bytes 33 to 36 */
} Leg2;

/* any Leg 2 at all: every byte one the checker chooses */
static void any_leg2(Leg2 *record) {
  for (size_t i = 0; i < 32; i++) { record->leg_symbol[i] = arbitrary(); }
  record->leg_side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->leg_ratio[i] = arbitrary(); }
}

/* Leg 2 to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_leg2(const Leg2 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->leg_symbol[i]; }
  wire[at++] = record->leg_side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leg_ratio[i]; }

  return at;
}

/* Leg 2 off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_leg2(Leg2 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { record->leg_symbol[i] = wire[at++]; }
  record->leg_side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->leg_ratio[i] = wire[at++]; }

  return at;
}

/* every field of Leg 2 lies on the wire at its own offset */
static void lies_leg2(const Leg2 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 0 + i] == record->leg_symbol[i]); }
  assert(wire[at + 32] == record->leg_side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->leg_ratio[i]); }
}

/* what was read of Leg 2 is what was written, byte for byte */
static void equal_leg2(const Leg2 *read, const Leg2 *written) {
  for (size_t i = 0; i < 32; i++) { assert(read->leg_symbol[i] == written->leg_symbol[i]); }
  assert(read->leg_side == written->leg_side);
  for (size_t i = 0; i < 4; i++) { assert(read->leg_ratio[i] == written->leg_ratio[i]); }
}

/* Leg 2: written and read back, then read and written back */
static void check_leg2(void) {
  Leg2 sent;
  Leg2 got;
  uint8_t wire[37];
  uint8_t again[37];

  any_leg2(&sent);
  assert(encode_leg2(&sent, wire, 0) == 37);
  lies_leg2(&sent, wire, 0);
  assert(decode_leg2(&got, wire, 0) == 37);
  equal_leg2(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_leg2(&got, wire, 0) == 37);
  assert(encode_leg2(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
}

/* ---- Leg 3: 37 bytes --------------------------------------------------------- */

/* Leg 3 */
typedef struct {
  uint8_t leg_symbol[32];  /* bytes 0 to 31 */
  uint8_t leg_side;        /* byte 32 */
  uint8_t leg_ratio[4];    /* bytes 33 to 36 */
} Leg3;

/* any Leg 3 at all: every byte one the checker chooses */
static void any_leg3(Leg3 *record) {
  for (size_t i = 0; i < 32; i++) { record->leg_symbol[i] = arbitrary(); }
  record->leg_side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->leg_ratio[i] = arbitrary(); }
}

/* Leg 3 to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_leg3(const Leg3 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->leg_symbol[i]; }
  wire[at++] = record->leg_side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leg_ratio[i]; }

  return at;
}

/* Leg 3 off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_leg3(Leg3 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { record->leg_symbol[i] = wire[at++]; }
  record->leg_side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->leg_ratio[i] = wire[at++]; }

  return at;
}

/* every field of Leg 3 lies on the wire at its own offset */
static void lies_leg3(const Leg3 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 0 + i] == record->leg_symbol[i]); }
  assert(wire[at + 32] == record->leg_side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->leg_ratio[i]); }
}

/* what was read of Leg 3 is what was written, byte for byte */
static void equal_leg3(const Leg3 *read, const Leg3 *written) {
  for (size_t i = 0; i < 32; i++) { assert(read->leg_symbol[i] == written->leg_symbol[i]); }
  assert(read->leg_side == written->leg_side);
  for (size_t i = 0; i < 4; i++) { assert(read->leg_ratio[i] == written->leg_ratio[i]); }
}

/* Leg 3: written and read back, then read and written back */
static void check_leg3(void) {
  Leg3 sent;
  Leg3 got;
  uint8_t wire[37];
  uint8_t again[37];

  any_leg3(&sent);
  assert(encode_leg3(&sent, wire, 0) == 37);
  lies_leg3(&sent, wire, 0);
  assert(decode_leg3(&got, wire, 0) == 37);
  equal_leg3(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_leg3(&got, wire, 0) == 37);
  assert(encode_leg3(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
}

/* ---- Leg 4: 37 bytes --------------------------------------------------------- */

/* Leg 4 */
typedef struct {
  uint8_t leg_symbol[32];  /* bytes 0 to 31 */
  uint8_t leg_side;        /* byte 32 */
  uint8_t leg_ratio[4];    /* bytes 33 to 36 */
} Leg4;

/* any Leg 4 at all: every byte one the checker chooses */
static void any_leg4(Leg4 *record) {
  for (size_t i = 0; i < 32; i++) { record->leg_symbol[i] = arbitrary(); }
  record->leg_side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->leg_ratio[i] = arbitrary(); }
}

/* Leg 4 to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_leg4(const Leg4 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->leg_symbol[i]; }
  wire[at++] = record->leg_side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leg_ratio[i]; }

  return at;
}

/* Leg 4 off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_leg4(Leg4 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { record->leg_symbol[i] = wire[at++]; }
  record->leg_side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->leg_ratio[i] = wire[at++]; }

  return at;
}

/* every field of Leg 4 lies on the wire at its own offset */
static void lies_leg4(const Leg4 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 0 + i] == record->leg_symbol[i]); }
  assert(wire[at + 32] == record->leg_side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->leg_ratio[i]); }
}

/* what was read of Leg 4 is what was written, byte for byte */
static void equal_leg4(const Leg4 *read, const Leg4 *written) {
  for (size_t i = 0; i < 32; i++) { assert(read->leg_symbol[i] == written->leg_symbol[i]); }
  assert(read->leg_side == written->leg_side);
  for (size_t i = 0; i < 4; i++) { assert(read->leg_ratio[i] == written->leg_ratio[i]); }
}

/* Leg 4: written and read back, then read and written back */
static void check_leg4(void) {
  Leg4 sent;
  Leg4 got;
  uint8_t wire[37];
  uint8_t again[37];

  any_leg4(&sent);
  assert(encode_leg4(&sent, wire, 0) == 37);
  lies_leg4(&sent, wire, 0);
  assert(decode_leg4(&got, wire, 0) == 37);
  equal_leg4(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_leg4(&got, wire, 0) == 37);
  assert(encode_leg4(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
}

/* ---- Combination Order Book Directory Message: 260 bytes --------------------- */

/* The Combination Order Book Directory is a specialised directory message used for combinations. It represents both standard combinations defined by ASX, and tailor-made combinations created by customers. */
typedef struct {
  uint8_t nanoseconds[4];                          /* bytes 0 to 3 */
  uint8_t order_book_id[4];                        /* bytes 4 to 7 */
  uint8_t symbol[32];                              /* bytes 8 to 39 */
  uint8_t long_name[32];                           /* bytes 40 to 71 */
  uint8_t isin[12];                                /* bytes 72 to 83 */
  uint8_t financial_product;                       /* byte 84 */
  uint8_t trading_currency[3];                     /* bytes 85 to 87 */
  uint8_t number_of_decimals_in_price[2];          /* bytes 88 to 89 */
  uint8_t number_of_decimals_in_nominal_value[2];  /* bytes 90 to 91 */
  uint8_t odd_lot_size[4];                         /* bytes 92 to 95 */
  uint8_t round_lot_size[4];                       /* bytes 96 to 99 */
  uint8_t block_lot_size[4];                       /* bytes 100 to 103 */
  uint8_t nominal_value[8];                        /* bytes 104 to 111 */
  Leg1 leg_1;                                      /* bytes 112 to 148 */
  Leg2 leg_2;                                      /* bytes 149 to 185 */
  Leg3 leg_3;                                      /* bytes 186 to 222 */
  Leg4 leg_4;                                      /* bytes 223 to 259 */
} CombinationOrderBookDirectoryMessage;

/* any Combination Order Book Directory Message at all: every byte one the checker chooses */
static void any_combination_order_book_directory_message(CombinationOrderBookDirectoryMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->long_name[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  record->financial_product = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->trading_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->number_of_decimals_in_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->number_of_decimals_in_nominal_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->odd_lot_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->round_lot_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->block_lot_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->nominal_value[i] = arbitrary(); }
  any_leg1(&record->leg_1);
  any_leg2(&record->leg_2);
  any_leg3(&record->leg_3);
  any_leg4(&record->leg_4);
}

/* Combination Order Book Directory Message to the wire: 260 bytes from at, returning where the next byte goes */
static size_t encode_combination_order_book_directory_message(const CombinationOrderBookDirectoryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->long_name[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  wire[at++] = record->financial_product;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->trading_currency[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->number_of_decimals_in_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->number_of_decimals_in_nominal_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->odd_lot_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->round_lot_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->block_lot_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->nominal_value[i]; }
  at = encode_leg1(&record->leg_1, wire, at);
  at = encode_leg2(&record->leg_2, wire, at);
  at = encode_leg3(&record->leg_3, wire, at);
  at = encode_leg4(&record->leg_4, wire, at);

  return at;
}

/* Combination Order Book Directory Message off the wire: 260 bytes from at, returning where the next byte lies */
static size_t decode_combination_order_book_directory_message(CombinationOrderBookDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->long_name[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  record->financial_product = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->trading_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->number_of_decimals_in_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->number_of_decimals_in_nominal_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->odd_lot_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->round_lot_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->block_lot_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->nominal_value[i] = wire[at++]; }
  at = decode_leg1(&record->leg_1, wire, at);
  at = decode_leg2(&record->leg_2, wire, at);
  at = decode_leg3(&record->leg_3, wire, at);
  at = decode_leg4(&record->leg_4, wire, at);

  return at;
}

/* every field of Combination Order Book Directory Message lies on the wire at its own offset */
static void lies_combination_order_book_directory_message(const CombinationOrderBookDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->order_book_id[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 40 + i] == record->long_name[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 72 + i] == record->isin[i]); }
  assert(wire[at + 84] == record->financial_product);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 85 + i] == record->trading_currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 88 + i] == record->number_of_decimals_in_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 90 + i] == record->number_of_decimals_in_nominal_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 92 + i] == record->odd_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 96 + i] == record->round_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 100 + i] == record->block_lot_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 104 + i] == record->nominal_value[i]); }
  lies_leg1(&record->leg_1, wire, at + 112);
  lies_leg2(&record->leg_2, wire, at + 149);
  lies_leg3(&record->leg_3, wire, at + 186);
  lies_leg4(&record->leg_4, wire, at + 223);
}

/* what was read of Combination Order Book Directory Message is what was written, byte for byte */
static void equal_combination_order_book_directory_message(const CombinationOrderBookDirectoryMessage *read, const CombinationOrderBookDirectoryMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->long_name[i] == written->long_name[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  assert(read->financial_product == written->financial_product);
  for (size_t i = 0; i < 3; i++) { assert(read->trading_currency[i] == written->trading_currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->number_of_decimals_in_price[i] == written->number_of_decimals_in_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->number_of_decimals_in_nominal_value[i] == written->number_of_decimals_in_nominal_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->odd_lot_size[i] == written->odd_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->round_lot_size[i] == written->round_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->block_lot_size[i] == written->block_lot_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->nominal_value[i] == written->nominal_value[i]); }
  equal_leg1(&read->leg_1, &written->leg_1);
  equal_leg2(&read->leg_2, &written->leg_2);
  equal_leg3(&read->leg_3, &written->leg_3);
  equal_leg4(&read->leg_4, &written->leg_4);
}

/* Combination Order Book Directory Message: written and read back, then read and written back */
static void check_combination_order_book_directory_message(void) {
  CombinationOrderBookDirectoryMessage sent;
  CombinationOrderBookDirectoryMessage got;
  uint8_t wire[260];
  uint8_t again[260];

  any_combination_order_book_directory_message(&sent);
  assert(encode_combination_order_book_directory_message(&sent, wire, 0) == 260);
  lies_combination_order_book_directory_message(&sent, wire, 0);
  assert(decode_combination_order_book_directory_message(&got, wire, 0) == 260);
  equal_combination_order_book_directory_message(&got, &sent);

  for (size_t i = 0; i < 260; i++) { wire[i] = arbitrary(); }
  assert(decode_combination_order_book_directory_message(&got, wire, 0) == 260);
  assert(encode_combination_order_book_directory_message(&got, again, 0) == 260);
  for (size_t i = 0; i < 260; i++) { assert(again[i] == wire[i]); }
}

/* ---- Tick Size Table Entry Message: 24 bytes --------------------------------- */

/* This message contains information on a tick size for a price range. Together, all Tick Size messages with the same Order Book ID form a complete Tick Size Table. Each order book has a set of Tick Size Table Entries to define its tick size table. */
typedef struct {
  uint8_t nanoseconds[4];    /* bytes 0 to 3 */
  uint8_t order_book_id[4];  /* bytes 4 to 7 */
  uint8_t tick_size[8];      /* bytes 8 to 15 */
  uint8_t price_from[4];     /* bytes 16 to 19 */
  uint8_t price_to[4];       /* bytes 20 to 23 */
} TickSizeTableEntryMessage;

/* any Tick Size Table Entry Message at all: every byte one the checker chooses */
static void any_tick_size_table_entry_message(TickSizeTableEntryMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_from[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_to[i] = arbitrary(); }
}

/* Tick Size Table Entry Message to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_tick_size_table_entry_message(const TickSizeTableEntryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->tick_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_from[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_to[i]; }

  return at;
}

/* Tick Size Table Entry Message off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_tick_size_table_entry_message(TickSizeTableEntryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_from[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_to[i] = wire[at++]; }

  return at;
}

/* every field of Tick Size Table Entry Message lies on the wire at its own offset */
static void lies_tick_size_table_entry_message(const TickSizeTableEntryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->order_book_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->tick_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->price_from[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->price_to[i]); }
}

/* what was read of Tick Size Table Entry Message is what was written, byte for byte */
static void equal_tick_size_table_entry_message(const TickSizeTableEntryMessage *read, const TickSizeTableEntryMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->tick_size[i] == written->tick_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_from[i] == written->price_from[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_to[i] == written->price_to[i]); }
}

/* Tick Size Table Entry Message: written and read back, then read and written back */
static void check_tick_size_table_entry_message(void) {
  TickSizeTableEntryMessage sent;
  TickSizeTableEntryMessage got;
  uint8_t wire[24];
  uint8_t again[24];

  any_tick_size_table_entry_message(&sent);
  assert(encode_tick_size_table_entry_message(&sent, wire, 0) == 24);
  lies_tick_size_table_entry_message(&sent, wire, 0);
  assert(decode_tick_size_table_entry_message(&got, wire, 0) == 24);
  equal_tick_size_table_entry_message(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_tick_size_table_entry_message(&got, wire, 0) == 24);
  assert(encode_tick_size_table_entry_message(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Event Message: 5 bytes ------------------------------------------- */

/* The system event message type is used to signal a market or data feed handler event. */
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

/* The Order Book State message relays information on session state changes. */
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

/* ---- Add Order No Participant Id Message: 36 bytes --------------------------- */

/* This message will be generated for anonymous instruments in ASX Trade */
typedef struct {
  uint8_t nanoseconds[4];          /* bytes 0 to 3 */
  uint8_t order_id[8];             /* bytes 4 to 11 */
  uint8_t order_book_id[4];        /* bytes 12 to 15 */
  uint8_t side;                    /* byte 16 */
  uint8_t order_book_position[4];  /* bytes 17 to 20 */
  uint8_t quantity[8];             /* bytes 21 to 28 */
  uint8_t price[4];                /* bytes 29 to 32 */
  uint8_t exchange_order_type[2];  /* bytes 33 to 34 */
  uint8_t lot_type;                /* byte 35 */
} AddOrderNoParticipantIdMessage;

/* any Add Order No Participant Id Message at all: every byte one the checker chooses */
static void any_add_order_no_participant_id_message(AddOrderNoParticipantIdMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_book_position[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->exchange_order_type[i] = arbitrary(); }
  record->lot_type = arbitrary();
}

/* Add Order No Participant Id Message to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_add_order_no_participant_id_message(const AddOrderNoParticipantIdMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_position[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->exchange_order_type[i]; }
  wire[at++] = record->lot_type;

  return at;
}

/* Add Order No Participant Id Message off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_add_order_no_participant_id_message(AddOrderNoParticipantIdMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_book_position[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->exchange_order_type[i] = wire[at++]; }
  record->lot_type = wire[at++];

  return at;
}

/* every field of Add Order No Participant Id Message lies on the wire at its own offset */
static void lies_add_order_no_participant_id_message(const AddOrderNoParticipantIdMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->order_book_id[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->order_book_position[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 33 + i] == record->exchange_order_type[i]); }
  assert(wire[at + 35] == record->lot_type);
}

/* what was read of Add Order No Participant Id Message is what was written, byte for byte */
static void equal_add_order_no_participant_id_message(const AddOrderNoParticipantIdMessage *read, const AddOrderNoParticipantIdMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_position[i] == written->order_book_position[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->exchange_order_type[i] == written->exchange_order_type[i]); }
  assert(read->lot_type == written->lot_type);
}

/* Add Order No Participant Id Message: written and read back, then read and written back */
static void check_add_order_no_participant_id_message(void) {
  AddOrderNoParticipantIdMessage sent;
  AddOrderNoParticipantIdMessage got;
  uint8_t wire[36];
  uint8_t again[36];

  any_add_order_no_participant_id_message(&sent);
  assert(encode_add_order_no_participant_id_message(&sent, wire, 0) == 36);
  lies_add_order_no_participant_id_message(&sent, wire, 0);
  assert(decode_add_order_no_participant_id_message(&got, wire, 0) == 36);
  equal_add_order_no_participant_id_message(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order_no_participant_id_message(&got, wire, 0) == 36);
  assert(encode_add_order_no_participant_id_message(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Order Participant Id Message: 43 bytes ------------------------------ */

/* This message will be generated for non-anonymous instruments in ASX Trade */
typedef struct {
  uint8_t nanoseconds[4];          /* bytes 0 to 3 */
  uint8_t order_id[8];             /* bytes 4 to 11 */
  uint8_t order_book_id[4];        /* bytes 12 to 15 */
  uint8_t side;                    /* byte 16 */
  uint8_t order_book_position[4];  /* bytes 17 to 20 */
  uint8_t quantity[8];             /* bytes 21 to 28 */
  uint8_t price[4];                /* bytes 29 to 32 */
  uint8_t exchange_order_type[2];  /* bytes 33 to 34 */
  uint8_t lot_type;                /* byte 35 */
  uint8_t participant_id[7];       /* bytes 36 to 42 */
} AddOrderParticipantIdMessage;

/* any Add Order Participant Id Message at all: every byte one the checker chooses */
static void any_add_order_participant_id_message(AddOrderParticipantIdMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_book_position[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->exchange_order_type[i] = arbitrary(); }
  record->lot_type = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->participant_id[i] = arbitrary(); }
}

/* Add Order Participant Id Message to the wire: 43 bytes from at, returning where the next byte goes */
static size_t encode_add_order_participant_id_message(const AddOrderParticipantIdMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_position[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->exchange_order_type[i]; }
  wire[at++] = record->lot_type;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->participant_id[i]; }

  return at;
}

/* Add Order Participant Id Message off the wire: 43 bytes from at, returning where the next byte lies */
static size_t decode_add_order_participant_id_message(AddOrderParticipantIdMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_book_position[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->exchange_order_type[i] = wire[at++]; }
  record->lot_type = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->participant_id[i] = wire[at++]; }

  return at;
}

/* every field of Add Order Participant Id Message lies on the wire at its own offset */
static void lies_add_order_participant_id_message(const AddOrderParticipantIdMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->order_book_id[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->order_book_position[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 33 + i] == record->exchange_order_type[i]); }
  assert(wire[at + 35] == record->lot_type);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 36 + i] == record->participant_id[i]); }
}

/* what was read of Add Order Participant Id Message is what was written, byte for byte */
static void equal_add_order_participant_id_message(const AddOrderParticipantIdMessage *read, const AddOrderParticipantIdMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_position[i] == written->order_book_position[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->exchange_order_type[i] == written->exchange_order_type[i]); }
  assert(read->lot_type == written->lot_type);
  for (size_t i = 0; i < 7; i++) { assert(read->participant_id[i] == written->participant_id[i]); }
}

/* Add Order Participant Id Message: written and read back, then read and written back */
static void check_add_order_participant_id_message(void) {
  AddOrderParticipantIdMessage sent;
  AddOrderParticipantIdMessage got;
  uint8_t wire[43];
  uint8_t again[43];

  any_add_order_participant_id_message(&sent);
  assert(encode_add_order_participant_id_message(&sent, wire, 0) == 43);
  lies_add_order_participant_id_message(&sent, wire, 0);
  assert(decode_add_order_participant_id_message(&got, wire, 0) == 43);
  equal_add_order_participant_id_message(&got, &sent);

  for (size_t i = 0; i < 43; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order_participant_id_message(&got, wire, 0) == 43);
  assert(encode_add_order_participant_id_message(&got, again, 0) == 43);
  for (size_t i = 0; i < 43; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Executed Message: 51 bytes ---------------------------------------- */

/* This message is sent whenever an order in the book is executed in whole or in part. */
typedef struct {
  uint8_t nanoseconds[4];                  /* bytes 0 to 3 */
  uint8_t order_id[8];                     /* bytes 4 to 11 */
  uint8_t order_book_id[4];                /* bytes 12 to 15 */
  uint8_t side;                            /* byte 16 */
  uint8_t executed_quantity[8];            /* bytes 17 to 24 */
  uint8_t match_id[12];                    /* bytes 25 to 36 */
  uint8_t participant_id_owner[7];         /* bytes 37 to 43 */
  uint8_t participant_id_counterparty[7];  /* bytes 44 to 50 */
} OrderExecutedMessage;

/* any Order Executed Message at all: every byte one the checker chooses */
static void any_order_executed_message(OrderExecutedMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->match_id[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->participant_id_owner[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->participant_id_counterparty[i] = arbitrary(); }
}

/* Order Executed Message to the wire: 51 bytes from at, returning where the next byte goes */
static size_t encode_order_executed_message(const OrderExecutedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->match_id[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->participant_id_owner[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->participant_id_counterparty[i]; }

  return at;
}

/* Order Executed Message off the wire: 51 bytes from at, returning where the next byte lies */
static size_t decode_order_executed_message(OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->match_id[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->participant_id_owner[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->participant_id_counterparty[i] = wire[at++]; }

  return at;
}

/* every field of Order Executed Message lies on the wire at its own offset */
static void lies_order_executed_message(const OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->order_book_id[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 17 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 25 + i] == record->match_id[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 37 + i] == record->participant_id_owner[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 44 + i] == record->participant_id_counterparty[i]); }
}

/* what was read of Order Executed Message is what was written, byte for byte */
static void equal_order_executed_message(const OrderExecutedMessage *read, const OrderExecutedMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->match_id[i] == written->match_id[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->participant_id_owner[i] == written->participant_id_owner[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->participant_id_counterparty[i] == written->participant_id_counterparty[i]); }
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

/* This message is sent when an order in the book is executed in whole or in part with a price different than the initial display price. */
typedef struct {
  uint8_t nanoseconds[4];                  /* bytes 0 to 3 */
  uint8_t order_id[8];                     /* bytes 4 to 11 */
  uint8_t order_book_id[4];                /* bytes 12 to 15 */
  uint8_t side;                            /* byte 16 */
  uint8_t executed_quantity[8];            /* bytes 17 to 24 */
  uint8_t match_id[12];                    /* bytes 25 to 36 */
  uint8_t participant_id_owner[7];         /* bytes 37 to 43 */
  uint8_t participant_id_counterparty[7];  /* bytes 44 to 50 */
  uint8_t trade_price[4];                  /* bytes 51 to 54 */
  uint8_t occurred_at_cross;               /* byte 55 */
  uint8_t printable;                       /* byte 56 */
} OrderExecutedWithPriceMessage;

/* any Order Executed With Price Message at all: every byte one the checker chooses */
static void any_order_executed_with_price_message(OrderExecutedWithPriceMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->match_id[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->participant_id_owner[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->participant_id_counterparty[i] = arbitrary(); }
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
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->match_id[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->participant_id_owner[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->participant_id_counterparty[i]; }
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
  for (size_t i = 0; i < 12; i++) { record->match_id[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->participant_id_owner[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->participant_id_counterparty[i] = wire[at++]; }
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
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 25 + i] == record->match_id[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 37 + i] == record->participant_id_owner[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 44 + i] == record->participant_id_counterparty[i]); }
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
  for (size_t i = 0; i < 12; i++) { assert(read->match_id[i] == written->match_id[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->participant_id_owner[i] == written->participant_id_owner[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->participant_id_counterparty[i] == written->participant_id_counterparty[i]); }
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

/* This message is sent whenever an order in the book has been replaced. The remaining quantity from the original order is no longer accessible and must be removed. */
typedef struct {
  uint8_t nanoseconds[4];              /* bytes 0 to 3 */
  uint8_t order_id[8];                 /* bytes 4 to 11 */
  uint8_t order_book_id[4];            /* bytes 12 to 15 */
  uint8_t side;                        /* byte 16 */
  uint8_t new_order_book_position[4];  /* bytes 17 to 20 */
  uint8_t quantity[8];                 /* bytes 21 to 28 */
  uint8_t price[4];                    /* bytes 29 to 32 */
  uint8_t exchange_order_type[2];      /* bytes 33 to 34 */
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
  for (size_t i = 0; i < 2; i++) { record->exchange_order_type[i] = arbitrary(); }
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
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->exchange_order_type[i]; }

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
  for (size_t i = 0; i < 2; i++) { record->exchange_order_type[i] = wire[at++]; }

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
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 33 + i] == record->exchange_order_type[i]); }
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
  for (size_t i = 0; i < 2; i++) { assert(read->exchange_order_type[i] == written->exchange_order_type[i]); }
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

/* This message is sent whenever an order in the book is deleted. There will be no remaining quantity, so the order should be removed from the book. */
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

/* ---- Trade Message: 49 bytes ------------------------------------------------- */

/* The Trade Message is designed to provide details for executions in dark order books and reporting the individual legs of traded combinations. */
typedef struct {
  uint8_t nanoseconds[4];                  /* bytes 0 to 3 */
  uint8_t match_id[12];                    /* bytes 4 to 15 */
  uint8_t side;                            /* byte 16 */
  uint8_t quantity[8];                     /* bytes 17 to 24 */
  uint8_t order_book_id[4];                /* bytes 25 to 28 */
  uint8_t trade_price[4];                  /* bytes 29 to 32 */
  uint8_t participant_id_owner[7];         /* bytes 33 to 39 */
  uint8_t participant_id_counterparty[7];  /* bytes 40 to 46 */
  uint8_t printable;                       /* byte 47 */
  uint8_t occurred_at_cross;               /* byte 48 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->match_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->participant_id_owner[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->participant_id_counterparty[i] = arbitrary(); }
  record->printable = arbitrary();
  record->occurred_at_cross = arbitrary();
}

/* Trade Message to the wire: 49 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->match_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_price[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->participant_id_owner[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->participant_id_counterparty[i]; }
  wire[at++] = record->printable;
  wire[at++] = record->occurred_at_cross;

  return at;
}

/* Trade Message off the wire: 49 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->match_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->participant_id_owner[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->participant_id_counterparty[i] = wire[at++]; }
  record->printable = wire[at++];
  record->occurred_at_cross = wire[at++];

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 4 + i] == record->match_id[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 17 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->order_book_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->trade_price[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 33 + i] == record->participant_id_owner[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 40 + i] == record->participant_id_counterparty[i]); }
  assert(wire[at + 47] == record->printable);
  assert(wire[at + 48] == record->occurred_at_cross);
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->match_id[i] == written->match_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->participant_id_owner[i] == written->participant_id_owner[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->participant_id_counterparty[i] == written->participant_id_counterparty[i]); }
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

/* ---- Equilibrium Price Update Message: 52 bytes ------------------------------ */

/* This message is used when auctions occur. The message provides the changes in equilibrium (auction) price. Note that subtracting the Ask Quantity from the Bid Quantity will yield the Surplus Volume. */
typedef struct {
  uint8_t nanoseconds[4];        /* bytes 0 to 3 */
  uint8_t order_book_id[4];      /* bytes 4 to 7 */
  uint8_t bid_quantity[8];       /* bytes 8 to 15 */
  uint8_t ask_quantity[8];       /* bytes 16 to 23 */
  uint8_t equilibrium_price[4];  /* bytes 24 to 27 */
  uint8_t best_bid_price[4];     /* bytes 28 to 31 */
  uint8_t best_ask_price[4];     /* bytes 32 to 35 */
  uint8_t best_bid_quantity[8];  /* bytes 36 to 43 */
  uint8_t best_ask_quantity[8];  /* bytes 44 to 51 */
} EquilibriumPriceUpdateMessage;

/* any Equilibrium Price Update Message at all: every byte one the checker chooses */
static void any_equilibrium_price_update_message(EquilibriumPriceUpdateMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->equilibrium_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_bid_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_ask_quantity[i] = arbitrary(); }
}

/* Equilibrium Price Update Message to the wire: 52 bytes from at, returning where the next byte goes */
static size_t encode_equilibrium_price_update_message(const EquilibriumPriceUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->equilibrium_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_ask_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_bid_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_ask_quantity[i]; }

  return at;
}

/* Equilibrium Price Update Message off the wire: 52 bytes from at, returning where the next byte lies */
static size_t decode_equilibrium_price_update_message(EquilibriumPriceUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->equilibrium_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_bid_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_ask_quantity[i] = wire[at++]; }

  return at;
}

/* every field of Equilibrium Price Update Message lies on the wire at its own offset */
static void lies_equilibrium_price_update_message(const EquilibriumPriceUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->order_book_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->bid_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->ask_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->equilibrium_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->best_bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->best_ask_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->best_bid_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->best_ask_quantity[i]); }
}

/* what was read of Equilibrium Price Update Message is what was written, byte for byte */
static void equal_equilibrium_price_update_message(const EquilibriumPriceUpdateMessage *read, const EquilibriumPriceUpdateMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_id[i] == written->order_book_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_quantity[i] == written->bid_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_quantity[i] == written->ask_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->equilibrium_price[i] == written->equilibrium_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_bid_price[i] == written->best_bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_ask_price[i] == written->best_ask_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_bid_quantity[i] == written->best_bid_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_ask_quantity[i] == written->best_ask_quantity[i]); }
}

/* Equilibrium Price Update Message: written and read back, then read and written back */
static void check_equilibrium_price_update_message(void) {
  EquilibriumPriceUpdateMessage sent;
  EquilibriumPriceUpdateMessage got;
  uint8_t wire[52];
  uint8_t again[52];

  any_equilibrium_price_update_message(&sent);
  assert(encode_equilibrium_price_update_message(&sent, wire, 0) == 52);
  lies_equilibrium_price_update_message(&sent, wire, 0);
  assert(decode_equilibrium_price_update_message(&got, wire, 0) == 52);
  equal_equilibrium_price_update_message(&got, &sent);

  for (size_t i = 0; i < 52; i++) { wire[i] = arbitrary(); }
  assert(decode_equilibrium_price_update_message(&got, wire, 0) == 52);
  assert(encode_equilibrium_price_update_message(&got, again, 0) == 52);
  for (size_t i = 0; i < 52; i++) { assert(again[i] == wire[i]); }
}

/* ---- End Of Snapshot Message: 20 bytes --------------------------------------- */

/* The end of snapshot message is sent at the end of a Glimpse snapshot and returns the current ASX ITCH sequence number to be used when connecting to the ASX ITCH feed. */
typedef struct {
  uint8_t snapshot_sequence_number[20];  /* bytes 0 to 19 */
} EndOfSnapshotMessage;

/* any End Of Snapshot Message at all: every byte one the checker chooses */
static void any_end_of_snapshot_message(EndOfSnapshotMessage *record) {
  for (size_t i = 0; i < 20; i++) { record->snapshot_sequence_number[i] = arbitrary(); }
}

/* End Of Snapshot Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_end_of_snapshot_message(const EndOfSnapshotMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->snapshot_sequence_number[i]; }

  return at;
}

/* End Of Snapshot Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_end_of_snapshot_message(EndOfSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->snapshot_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of End Of Snapshot Message lies on the wire at its own offset */
static void lies_end_of_snapshot_message(const EndOfSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->snapshot_sequence_number[i]); }
}

/* what was read of End Of Snapshot Message is what was written, byte for byte */
static void equal_end_of_snapshot_message(const EndOfSnapshotMessage *read, const EndOfSnapshotMessage *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->snapshot_sequence_number[i] == written->snapshot_sequence_number[i]); }
}

/* End Of Snapshot Message: written and read back, then read and written back */
static void check_end_of_snapshot_message(void) {
  EndOfSnapshotMessage sent;
  EndOfSnapshotMessage got;
  uint8_t wire[20];
  uint8_t again[20];

  any_end_of_snapshot_message(&sent);
  assert(encode_end_of_snapshot_message(&sent, wire, 0) == 20);
  lies_end_of_snapshot_message(&sent, wire, 0);
  assert(decode_end_of_snapshot_message(&got, wire, 0) == 20);
  equal_end_of_snapshot_message(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_end_of_snapshot_message(&got, wire, 0) == 20);
  assert(encode_end_of_snapshot_message(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_seconds_message();
  check_order_book_directory_message();
  check_leg1();
  check_leg2();
  check_leg3();
  check_leg4();
  check_combination_order_book_directory_message();
  check_tick_size_table_entry_message();
  check_system_event_message();
  check_order_book_state_message();
  check_add_order_no_participant_id_message();
  check_add_order_participant_id_message();
  check_order_executed_message();
  check_order_executed_with_price_message();
  check_order_replace_message();
  check_order_delete_message();
  check_trade_message();
  check_equilibrium_price_update_message();
  check_end_of_snapshot_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
