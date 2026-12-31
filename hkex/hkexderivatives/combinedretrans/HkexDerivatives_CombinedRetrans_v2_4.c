// hkex/hkexderivatives/combinedretrans/HkexDerivatives_CombinedRetrans_v2_4.c
/*
 * Hong Kong Exchanges and Clearing Orion Market Data Derivatives Combined Retransmission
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
 *   - a Reassemble rule
 *   - a field filling what is left of what holds it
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

/* ---- Packet Header: 16 bytes ------------------------------------------------- */

/* Omd packet header (byte-identical to the Udp form; SeqNum and SendTime set to 0 on Tcp per §3.5) */
typedef struct {
  uint8_t pkt_size[2];       /* bytes 0 to 1 */
  uint8_t msg_count;         /* byte 2 */
  uint8_t compression_mode;  /* byte 3 */
  uint8_t seq_num[4];        /* bytes 4 to 7 */
  uint8_t send_time[8];      /* bytes 8 to 15 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->pkt_size[i] = arbitrary(); }
  record->msg_count = arbitrary();
  record->compression_mode = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->send_time[i] = arbitrary(); }
}

/* Packet Header to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->pkt_size[i]; }
  wire[at++] = record->msg_count;
  wire[at++] = record->compression_mode;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->send_time[i]; }

  return at;
}

/* Packet Header off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->pkt_size[i] = wire[at++]; }
  record->msg_count = wire[at++];
  record->compression_mode = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->send_time[i] = wire[at++]; }

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->pkt_size[i]); }
  assert(wire[at + 2] == record->msg_count);
  assert(wire[at + 3] == record->compression_mode);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->send_time[i]); }
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->pkt_size[i] == written->pkt_size[i]); }
  assert(read->msg_count == written->msg_count);
  assert(read->compression_mode == written->compression_mode);
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->send_time[i] == written->send_time[i]); }
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[16];
  uint8_t again[16];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 16);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 16);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 16);
  assert(encode_packet_header(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Msg Header: 4 bytes ----------------------------------------------------- */

/* Omd message header */
typedef struct {
  uint8_t msg_size[2];  /* bytes 0 to 1 */
  uint8_t msg_type[2];  /* bytes 2 to 3 */
} MsgHeader;

/* any Msg Header at all: every byte one the checker chooses */
static void any_msg_header(MsgHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->msg_size[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->msg_type[i] = arbitrary(); }
}

/* Msg Header to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_msg_header(const MsgHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->msg_size[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->msg_type[i]; }

  return at;
}

/* Msg Header off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_msg_header(MsgHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->msg_size[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->msg_type[i] = wire[at++]; }

  return at;
}

/* every field of Msg Header lies on the wire at its own offset */
static void lies_msg_header(const MsgHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->msg_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->msg_type[i]); }
}

/* what was read of Msg Header is what was written, byte for byte */
static void equal_msg_header(const MsgHeader *read, const MsgHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->msg_size[i] == written->msg_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->msg_type[i] == written->msg_type[i]); }
}

/* Msg Header: written and read back, then read and written back */
static void check_msg_header(void) {
  MsgHeader sent;
  MsgHeader got;
  uint8_t wire[4];
  uint8_t again[4];

  any_msg_header(&sent);
  assert(encode_msg_header(&sent, wire, 0) == 4);
  lies_msg_header(&sent, wire, 0);
  assert(decode_msg_header(&got, wire, 0) == 4);
  equal_msg_header(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_msg_header(&got, wire, 0) == 4);
  assert(encode_msg_header(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Order: 40 bytes ----------------------------------------------------- */

/* Generated when a new normal order is inserted into the order book. */
typedef struct {
  uint8_t orderbook_id[4];         /* bytes 0 to 3 */
  uint8_t order_id[8];             /* bytes 4 to 11 */
  uint8_t price[8];                /* bytes 12 to 19 */
  uint8_t quantity[4];             /* bytes 20 to 23 */
  uint8_t side;                    /* byte 24 */
  uint8_t lot_type;                /* byte 25 */
  uint8_t order_type;              /* byte 26 */
  uint8_t order_book_position[4];  /* bytes 27 to 30 */
  uint8_t business_time[8];        /* bytes 31 to 38 */
  uint8_t filler_1;                /* byte 39 */
} AddOrder;

/* any Add Order at all: every byte one the checker chooses */
static void any_add_order(AddOrder *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  record->side = arbitrary();
  record->lot_type = arbitrary();
  record->order_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_book_position[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->business_time[i] = arbitrary(); }
  record->filler_1 = arbitrary();
}

/* Add Order to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_add_order(const AddOrder *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  wire[at++] = record->side;
  wire[at++] = record->lot_type;
  wire[at++] = record->order_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_position[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->business_time[i]; }
  wire[at++] = record->filler_1;

  return at;
}

/* Add Order off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_add_order(AddOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  record->side = wire[at++];
  record->lot_type = wire[at++];
  record->order_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_book_position[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->business_time[i] = wire[at++]; }
  record->filler_1 = wire[at++];

  return at;
}

/* every field of Add Order lies on the wire at its own offset */
static void lies_add_order(const AddOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->quantity[i]); }
  assert(wire[at + 24] == record->side);
  assert(wire[at + 25] == record->lot_type);
  assert(wire[at + 26] == record->order_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 27 + i] == record->order_book_position[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 31 + i] == record->business_time[i]); }
  assert(wire[at + 39] == record->filler_1);
}

/* what was read of Add Order is what was written, byte for byte */
static void equal_add_order(const AddOrder *read, const AddOrder *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  assert(read->side == written->side);
  assert(read->lot_type == written->lot_type);
  assert(read->order_type == written->order_type);
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_position[i] == written->order_book_position[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->business_time[i] == written->business_time[i]); }
  assert(read->filler_1 == written->filler_1);
}

/* Add Order: written and read back, then read and written back */
static void check_add_order(void) {
  AddOrder sent;
  AddOrder got;
  uint8_t wire[40];
  uint8_t again[40];

  any_add_order(&sent);
  assert(encode_add_order(&sent, wire, 0) == 40);
  lies_add_order(&sent, wire, 0);
  assert(decode_add_order(&got, wire, 0) == 40);
  equal_add_order(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order(&got, wire, 0) == 40);
  assert(encode_add_order(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Aggregate Implied Quantity: 22 bytes ------------------------------------ */

/* Generated whenever there is an update on implied order at the given implied price. */
typedef struct {
  uint8_t orderbook_id[4];      /* bytes 0 to 3 */
  uint8_t implied_price[8];     /* bytes 4 to 11 */
  uint8_t implied_quantity[8];  /* bytes 12 to 19 */
  uint8_t side;                 /* byte 20 */
  uint8_t filler_1;             /* byte 21 */
} AggregateImpliedQuantity;

/* any Aggregate Implied Quantity at all: every byte one the checker chooses */
static void any_aggregate_implied_quantity(AggregateImpliedQuantity *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->implied_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->implied_quantity[i] = arbitrary(); }
  record->side = arbitrary();
  record->filler_1 = arbitrary();
}

/* Aggregate Implied Quantity to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_aggregate_implied_quantity(const AggregateImpliedQuantity *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->implied_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->implied_quantity[i]; }
  wire[at++] = record->side;
  wire[at++] = record->filler_1;

  return at;
}

/* Aggregate Implied Quantity off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_aggregate_implied_quantity(AggregateImpliedQuantity *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->implied_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->implied_quantity[i] = wire[at++]; }
  record->side = wire[at++];
  record->filler_1 = wire[at++];

  return at;
}

/* every field of Aggregate Implied Quantity lies on the wire at its own offset */
static void lies_aggregate_implied_quantity(const AggregateImpliedQuantity *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->implied_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->implied_quantity[i]); }
  assert(wire[at + 20] == record->side);
  assert(wire[at + 21] == record->filler_1);
}

/* what was read of Aggregate Implied Quantity is what was written, byte for byte */
static void equal_aggregate_implied_quantity(const AggregateImpliedQuantity *read, const AggregateImpliedQuantity *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->implied_price[i] == written->implied_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->implied_quantity[i] == written->implied_quantity[i]); }
  assert(read->side == written->side);
  assert(read->filler_1 == written->filler_1);
}

/* Aggregate Implied Quantity: written and read back, then read and written back */
static void check_aggregate_implied_quantity(void) {
  AggregateImpliedQuantity sent;
  AggregateImpliedQuantity got;
  uint8_t wire[22];
  uint8_t again[22];

  any_aggregate_implied_quantity(&sent);
  assert(encode_aggregate_implied_quantity(&sent, wire, 0) == 22);
  lies_aggregate_implied_quantity(&sent, wire, 0);
  assert(decode_aggregate_implied_quantity(&got, wire, 0) == 22);
  equal_aggregate_implied_quantity(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_aggregate_implied_quantity(&got, wire, 0) == 22);
  assert(encode_aggregate_implied_quantity(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- Calculated Opening Price Message: 24 bytes ------------------------------ */

/* The Calculated Opening Price (COP) message indicates an instrument's theoretical opening price during the pre-opening phases of the market prior to an auction */
typedef struct {
  uint8_t orderbook_id[4];                 /* bytes 0 to 3 */
  uint8_t calculated_opening_price[8];     /* bytes 4 to 11 */
  uint8_t filler_4[4];                     /* bytes 12 to 15 */
  uint8_t calculated_opening_quantity[8];  /* bytes 16 to 23 */
} CalculatedOpeningPriceMessage;

/* any Calculated Opening Price Message at all: every byte one the checker chooses */
static void any_calculated_opening_price_message(CalculatedOpeningPriceMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->calculated_opening_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->calculated_opening_quantity[i] = arbitrary(); }
}

/* Calculated Opening Price Message to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_calculated_opening_price_message(const CalculatedOpeningPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->calculated_opening_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->calculated_opening_quantity[i]; }

  return at;
}

/* Calculated Opening Price Message off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_calculated_opening_price_message(CalculatedOpeningPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->calculated_opening_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->calculated_opening_quantity[i] = wire[at++]; }

  return at;
}

/* every field of Calculated Opening Price Message lies on the wire at its own offset */
static void lies_calculated_opening_price_message(const CalculatedOpeningPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->calculated_opening_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->filler_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->calculated_opening_quantity[i]); }
}

/* what was read of Calculated Opening Price Message is what was written, byte for byte */
static void equal_calculated_opening_price_message(const CalculatedOpeningPriceMessage *read, const CalculatedOpeningPriceMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->calculated_opening_price[i] == written->calculated_opening_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->calculated_opening_quantity[i] == written->calculated_opening_quantity[i]); }
}

/* Calculated Opening Price Message: written and read back, then read and written back */
static void check_calculated_opening_price_message(void) {
  CalculatedOpeningPriceMessage sent;
  CalculatedOpeningPriceMessage got;
  uint8_t wire[24];
  uint8_t again[24];

  any_calculated_opening_price_message(&sent);
  assert(encode_calculated_opening_price_message(&sent, wire, 0) == 24);
  lies_calculated_opening_price_message(&sent, wire, 0);
  assert(decode_calculated_opening_price_message(&got, wire, 0) == 24);
  equal_calculated_opening_price_message(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_calculated_opening_price_message(&got, wire, 0) == 24);
  assert(encode_calculated_opening_price_message(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sequence Reset: 4 bytes ------------------------------------------------- */

/* The Sequence Reset message is sent on each multicast channel at start of day */
typedef struct {
  uint8_t new_seq_no[4];  /* bytes 0 to 3 */
} SequenceReset;

/* any Sequence Reset at all: every byte one the checker chooses */
static void any_sequence_reset(SequenceReset *record) {
  for (size_t i = 0; i < 4; i++) { record->new_seq_no[i] = arbitrary(); }
}

/* Sequence Reset to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_sequence_reset(const SequenceReset *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->new_seq_no[i]; }

  return at;
}

/* Sequence Reset off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_sequence_reset(SequenceReset *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->new_seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Sequence Reset lies on the wire at its own offset */
static void lies_sequence_reset(const SequenceReset *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->new_seq_no[i]); }
}

/* what was read of Sequence Reset is what was written, byte for byte */
static void equal_sequence_reset(const SequenceReset *read, const SequenceReset *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->new_seq_no[i] == written->new_seq_no[i]); }
}

/* Sequence Reset: written and read back, then read and written back */
static void check_sequence_reset(void) {
  SequenceReset sent;
  SequenceReset got;
  uint8_t wire[4];
  uint8_t again[4];

  any_sequence_reset(&sent);
  assert(encode_sequence_reset(&sent, wire, 0) == 4);
  lies_sequence_reset(&sent, wire, 0);
  assert(decode_sequence_reset(&got, wire, 0) == 4);
  equal_sequence_reset(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_sequence_reset(&got, wire, 0) == 4);
  assert(encode_sequence_reset(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Disaster Recovery Signal Message: 4 bytes ------------------------------- */

/* The Disaster Recovery Signal message is sent on a dedicated multicast channel whenever a site failover scenario is triggered */
typedef struct {
  uint8_t dr_status[4];  /* bytes 0 to 3 */
} DisasterRecoverySignalMessage;

/* any Disaster Recovery Signal Message at all: every byte one the checker chooses */
static void any_disaster_recovery_signal_message(DisasterRecoverySignalMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->dr_status[i] = arbitrary(); }
}

/* Disaster Recovery Signal Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_disaster_recovery_signal_message(const DisasterRecoverySignalMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->dr_status[i]; }

  return at;
}

/* Disaster Recovery Signal Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_disaster_recovery_signal_message(DisasterRecoverySignalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->dr_status[i] = wire[at++]; }

  return at;
}

/* every field of Disaster Recovery Signal Message lies on the wire at its own offset */
static void lies_disaster_recovery_signal_message(const DisasterRecoverySignalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->dr_status[i]); }
}

/* what was read of Disaster Recovery Signal Message is what was written, byte for byte */
static void equal_disaster_recovery_signal_message(const DisasterRecoverySignalMessage *read, const DisasterRecoverySignalMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->dr_status[i] == written->dr_status[i]); }
}

/* Disaster Recovery Signal Message: written and read back, then read and written back */
static void check_disaster_recovery_signal_message(void) {
  DisasterRecoverySignalMessage sent;
  DisasterRecoverySignalMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_disaster_recovery_signal_message(&sent);
  assert(encode_disaster_recovery_signal_message(&sent, wire, 0) == 4);
  lies_disaster_recovery_signal_message(&sent, wire, 0);
  assert(decode_disaster_recovery_signal_message(&got, wire, 0) == 4);
  equal_disaster_recovery_signal_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_disaster_recovery_signal_message(&got, wire, 0) == 4);
  assert(encode_disaster_recovery_signal_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Delete Order: 22 bytes -------------------------------------------------- */

/* Generated when an existing normal order identified by OrderBookID, OrderID and Side is deleted. */
typedef struct {
  uint8_t orderbook_id[4];   /* bytes 0 to 3 */
  uint8_t order_id[8];       /* bytes 4 to 11 */
  uint8_t side;              /* byte 12 */
  uint8_t business_time[8];  /* bytes 13 to 20 */
  uint8_t filler_1;          /* byte 21 */
} DeleteOrder;

/* any Delete Order at all: every byte one the checker chooses */
static void any_delete_order(DeleteOrder *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->business_time[i] = arbitrary(); }
  record->filler_1 = arbitrary();
}

/* Delete Order to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_delete_order(const DeleteOrder *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->business_time[i]; }
  wire[at++] = record->filler_1;

  return at;
}

/* Delete Order off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_delete_order(DeleteOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->business_time[i] = wire[at++]; }
  record->filler_1 = wire[at++];

  return at;
}

/* every field of Delete Order lies on the wire at its own offset */
static void lies_delete_order(const DeleteOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  assert(wire[at + 12] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 13 + i] == record->business_time[i]); }
  assert(wire[at + 21] == record->filler_1);
}

/* what was read of Delete Order is what was written, byte for byte */
static void equal_delete_order(const DeleteOrder *read, const DeleteOrder *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->business_time[i] == written->business_time[i]); }
  assert(read->filler_1 == written->filler_1);
}

/* Delete Order: written and read back, then read and written back */
static void check_delete_order(void) {
  DeleteOrder sent;
  DeleteOrder got;
  uint8_t wire[22];
  uint8_t again[22];

  any_delete_order(&sent);
  assert(encode_delete_order(&sent, wire, 0) == 22);
  lies_delete_order(&sent, wire, 0);
  assert(decode_delete_order(&got, wire, 0) == 22);
  equal_delete_order(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_delete_order(&got, wire, 0) == 22);
  assert(encode_delete_order(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- Implied Volatility Message: 8 bytes ------------------------------------- */

/* Contains implied volitility */
typedef struct {
  uint8_t orderbook_id[4];        /* bytes 0 to 3 */
  uint8_t implied_volatility[4];  /* bytes 4 to 7 */
} ImpliedVolatilityMessage;

/* any Implied Volatility Message at all: every byte one the checker chooses */
static void any_implied_volatility_message(ImpliedVolatilityMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->implied_volatility[i] = arbitrary(); }
}

/* Implied Volatility Message to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_implied_volatility_message(const ImpliedVolatilityMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->implied_volatility[i]; }

  return at;
}

/* Implied Volatility Message off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_implied_volatility_message(ImpliedVolatilityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->implied_volatility[i] = wire[at++]; }

  return at;
}

/* every field of Implied Volatility Message lies on the wire at its own offset */
static void lies_implied_volatility_message(const ImpliedVolatilityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->implied_volatility[i]); }
}

/* what was read of Implied Volatility Message is what was written, byte for byte */
static void equal_implied_volatility_message(const ImpliedVolatilityMessage *read, const ImpliedVolatilityMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->implied_volatility[i] == written->implied_volatility[i]); }
}

/* Implied Volatility Message: written and read back, then read and written back */
static void check_implied_volatility_message(void) {
  ImpliedVolatilityMessage sent;
  ImpliedVolatilityMessage got;
  uint8_t wire[8];
  uint8_t again[8];

  any_implied_volatility_message(&sent);
  assert(encode_implied_volatility_message(&sent, wire, 0) == 8);
  lies_implied_volatility_message(&sent, wire, 0);
  assert(decode_implied_volatility_message(&got, wire, 0) == 8);
  equal_implied_volatility_message(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_implied_volatility_message(&got, wire, 0) == 8);
  assert(encode_implied_volatility_message(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Modify Order: 40 bytes -------------------------------------------------- */

/* Generated when an existing normal order identified by the OrderID is modified. */
typedef struct {
  uint8_t orderbook_id[4];         /* bytes 0 to 3 */
  uint8_t order_id[8];             /* bytes 4 to 11 */
  uint8_t price[8];                /* bytes 12 to 19 */
  uint8_t quantity[4];             /* bytes 20 to 23 */
  uint8_t side;                    /* byte 24 */
  uint8_t filler_2[2];             /* bytes 25 to 26 */
  uint8_t order_type;              /* byte 27 */
  uint8_t order_book_position[4];  /* bytes 28 to 31 */
  uint8_t business_time[8];        /* bytes 32 to 39 */
} ModifyOrder;

/* any Modify Order at all: every byte one the checker chooses */
static void any_modify_order(ModifyOrder *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
  record->order_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_book_position[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->business_time[i] = arbitrary(); }
}

/* Modify Order to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_modify_order(const ModifyOrder *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }
  wire[at++] = record->order_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_position[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->business_time[i]; }

  return at;
}

/* Modify Order off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_modify_order(ModifyOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }
  record->order_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_book_position[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->business_time[i] = wire[at++]; }

  return at;
}

/* every field of Modify Order lies on the wire at its own offset */
static void lies_modify_order(const ModifyOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->quantity[i]); }
  assert(wire[at + 24] == record->side);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 25 + i] == record->filler_2[i]); }
  assert(wire[at + 27] == record->order_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->order_book_position[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->business_time[i]); }
}

/* what was read of Modify Order is what was written, byte for byte */
static void equal_modify_order(const ModifyOrder *read, const ModifyOrder *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
  assert(read->order_type == written->order_type);
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_position[i] == written->order_book_position[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->business_time[i] == written->business_time[i]); }
}

/* Modify Order: written and read back, then read and written back */
static void check_modify_order(void) {
  ModifyOrder sent;
  ModifyOrder got;
  uint8_t wire[40];
  uint8_t again[40];

  any_modify_order(&sent);
  assert(encode_modify_order(&sent, wire, 0) == 40);
  lies_modify_order(&sent, wire, 0);
  assert(decode_modify_order(&got, wire, 0) == 40);
  equal_modify_order(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_modify_order(&got, wire, 0) == 40);
  assert(encode_modify_order(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Open Interest Message: 28 bytes ----------------------------------------- */

/* Issued to show the Previous Day settlement price and open interest */
typedef struct {
  uint8_t day_indicator[2];     /* bytes 0 to 1 */
  uint8_t filler_6[6];          /* bytes 2 to 7 */
  uint8_t orderbook_id[4];      /* bytes 8 to 11 */
  uint8_t settlement_price[8];  /* bytes 12 to 19 */
  uint8_t gross_oi[4];          /* bytes 20 to 23 */
  uint8_t net_oi[4];            /* bytes 24 to 27 */
} OpenInterestMessage;

/* any Open Interest Message at all: every byte one the checker chooses */
static void any_open_interest_message(OpenInterestMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->day_indicator[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->filler_6[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->gross_oi[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->net_oi[i] = arbitrary(); }
}

/* Open Interest Message to the wire: 28 bytes from at, returning where the next byte goes */
static size_t encode_open_interest_message(const OpenInterestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->day_indicator[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->filler_6[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->gross_oi[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->net_oi[i]; }

  return at;
}

/* Open Interest Message off the wire: 28 bytes from at, returning where the next byte lies */
static size_t decode_open_interest_message(OpenInterestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->day_indicator[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->filler_6[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->settlement_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->gross_oi[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->net_oi[i] = wire[at++]; }

  return at;
}

/* every field of Open Interest Message lies on the wire at its own offset */
static void lies_open_interest_message(const OpenInterestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->day_indicator[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->filler_6[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->settlement_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->gross_oi[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->net_oi[i]); }
}

/* what was read of Open Interest Message is what was written, byte for byte */
static void equal_open_interest_message(const OpenInterestMessage *read, const OpenInterestMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->day_indicator[i] == written->day_indicator[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->filler_6[i] == written->filler_6[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_price[i] == written->settlement_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->gross_oi[i] == written->gross_oi[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->net_oi[i] == written->net_oi[i]); }
}

/* Open Interest Message: written and read back, then read and written back */
static void check_open_interest_message(void) {
  OpenInterestMessage sent;
  OpenInterestMessage got;
  uint8_t wire[28];
  uint8_t again[28];

  any_open_interest_message(&sent);
  assert(encode_open_interest_message(&sent, wire, 0) == 28);
  lies_open_interest_message(&sent, wire, 0);
  assert(decode_open_interest_message(&got, wire, 0) == 28);
  equal_open_interest_message(&got, &sent);

  for (size_t i = 0; i < 28; i++) { wire[i] = arbitrary(); }
  assert(decode_open_interest_message(&got, wire, 0) == 28);
  assert(encode_open_interest_message(&got, again, 0) == 28);
  for (size_t i = 0; i < 28; i++) { assert(again[i] == wire[i]); }
}

/* ---- Orderbook Clear Message: 4 bytes ---------------------------------------- */

/* The Orderbook Clear message is used to inform clients that all existing orders should be removed from both the bid and ask sides of the specified orderbook */
typedef struct {
  uint8_t orderbook_id[4];  /* bytes 0 to 3 */
} OrderbookClearMessage;

/* any Orderbook Clear Message at all: every byte one the checker chooses */
static void any_orderbook_clear_message(OrderbookClearMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
}

/* Orderbook Clear Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_orderbook_clear_message(const OrderbookClearMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }

  return at;
}

/* Orderbook Clear Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_orderbook_clear_message(OrderbookClearMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }

  return at;
}

/* every field of Orderbook Clear Message lies on the wire at its own offset */
static void lies_orderbook_clear_message(const OrderbookClearMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
}

/* what was read of Orderbook Clear Message is what was written, byte for byte */
static void equal_orderbook_clear_message(const OrderbookClearMessage *read, const OrderbookClearMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
}

/* Orderbook Clear Message: written and read back, then read and written back */
static void check_orderbook_clear_message(void) {
  OrderbookClearMessage sent;
  OrderbookClearMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_orderbook_clear_message(&sent);
  assert(encode_orderbook_clear_message(&sent, wire, 0) == 4);
  lies_orderbook_clear_message(&sent, wire, 0);
  assert(decode_orderbook_clear_message(&got, wire, 0) == 4);
  equal_orderbook_clear_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_orderbook_clear_message(&got, wire, 0) == 4);
  assert(encode_orderbook_clear_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Request: 12 bytes ------------------------------------------------- */

/* The Quote Request message is generated whenever market participants request a new quotation */
typedef struct {
  uint8_t orderbook_id[4];    /* bytes 0 to 3 */
  uint8_t quote_quantity[4];  /* bytes 4 to 7 */
  uint8_t bid_ask_flag;       /* byte 8 */
  uint8_t filler_3[3];        /* bytes 9 to 11 */
} QuoteRequest;

/* any Quote Request at all: every byte one the checker chooses */
static void any_quote_request(QuoteRequest *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quote_quantity[i] = arbitrary(); }
  record->bid_ask_flag = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = arbitrary(); }
}

/* Quote Request to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_quote_request(const QuoteRequest *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quote_quantity[i]; }
  wire[at++] = record->bid_ask_flag;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->filler_3[i]; }

  return at;
}

/* Quote Request off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_quote_request(QuoteRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quote_quantity[i] = wire[at++]; }
  record->bid_ask_flag = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = wire[at++]; }

  return at;
}

/* every field of Quote Request lies on the wire at its own offset */
static void lies_quote_request(const QuoteRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->quote_quantity[i]); }
  assert(wire[at + 8] == record->bid_ask_flag);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 9 + i] == record->filler_3[i]); }
}

/* what was read of Quote Request is what was written, byte for byte */
static void equal_quote_request(const QuoteRequest *read, const QuoteRequest *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quote_quantity[i] == written->quote_quantity[i]); }
  assert(read->bid_ask_flag == written->bid_ask_flag);
  for (size_t i = 0; i < 3; i++) { assert(read->filler_3[i] == written->filler_3[i]); }
}

/* Quote Request: written and read back, then read and written back */
static void check_quote_request(void) {
  QuoteRequest sent;
  QuoteRequest got;
  uint8_t wire[12];
  uint8_t again[12];

  any_quote_request(&sent);
  assert(encode_quote_request(&sent, wire, 0) == 12);
  lies_quote_request(&sent, wire, 0);
  assert(decode_quote_request(&got, wire, 0) == 12);
  equal_quote_request(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_request(&got, wire, 0) == 12);
  assert(encode_quote_request(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Commodity Definition: 89 bytes ------------------------------------------ */

/* Describes individual commodities available from the OMD-D system */
typedef struct {
  uint8_t commodity_code[4];            /* bytes 0 to 3 */
  uint8_t commodity_name[40];           /* bytes 4 to 43 */
  uint8_t commodity_id[6];              /* bytes 44 to 49 */
  uint8_t underlying_code[20];          /* bytes 50 to 69 */
  uint8_t underlying_type;              /* byte 70 */
  uint8_t decimal_in_underlying_price;  /* byte 71 */
  uint8_t base_currency[3];             /* bytes 72 to 74 */
  uint8_t underlying_source[6];         /* bytes 75 to 80 */
  uint8_t ca_created;                   /* byte 81 */
  uint8_t effective_tomorrow;           /* byte 82 */
  uint8_t filler_6[6];                  /* bytes 83 to 88 */
} CommodityDefinition;

/* any Commodity Definition at all: every byte one the checker chooses */
static void any_commodity_definition(CommodityDefinition *record) {
  for (size_t i = 0; i < 4; i++) { record->commodity_code[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->commodity_name[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->commodity_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->underlying_code[i] = arbitrary(); }
  record->underlying_type = arbitrary();
  record->decimal_in_underlying_price = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->base_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->underlying_source[i] = arbitrary(); }
  record->ca_created = arbitrary();
  record->effective_tomorrow = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->filler_6[i] = arbitrary(); }
}

/* Commodity Definition to the wire: 89 bytes from at, returning where the next byte goes */
static size_t encode_commodity_definition(const CommodityDefinition *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->commodity_code[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->commodity_name[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->commodity_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->underlying_code[i]; }
  wire[at++] = record->underlying_type;
  wire[at++] = record->decimal_in_underlying_price;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->base_currency[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->underlying_source[i]; }
  wire[at++] = record->ca_created;
  wire[at++] = record->effective_tomorrow;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->filler_6[i]; }

  return at;
}

/* Commodity Definition off the wire: 89 bytes from at, returning where the next byte lies */
static size_t decode_commodity_definition(CommodityDefinition *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->commodity_code[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->commodity_name[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->commodity_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->underlying_code[i] = wire[at++]; }
  record->underlying_type = wire[at++];
  record->decimal_in_underlying_price = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->base_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->underlying_source[i] = wire[at++]; }
  record->ca_created = wire[at++];
  record->effective_tomorrow = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->filler_6[i] = wire[at++]; }

  return at;
}

/* every field of Commodity Definition lies on the wire at its own offset */
static void lies_commodity_definition(const CommodityDefinition *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->commodity_code[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 4 + i] == record->commodity_name[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 44 + i] == record->commodity_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 50 + i] == record->underlying_code[i]); }
  assert(wire[at + 70] == record->underlying_type);
  assert(wire[at + 71] == record->decimal_in_underlying_price);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 72 + i] == record->base_currency[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 75 + i] == record->underlying_source[i]); }
  assert(wire[at + 81] == record->ca_created);
  assert(wire[at + 82] == record->effective_tomorrow);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 83 + i] == record->filler_6[i]); }
}

/* what was read of Commodity Definition is what was written, byte for byte */
static void equal_commodity_definition(const CommodityDefinition *read, const CommodityDefinition *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->commodity_code[i] == written->commodity_code[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->commodity_name[i] == written->commodity_name[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->commodity_id[i] == written->commodity_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->underlying_code[i] == written->underlying_code[i]); }
  assert(read->underlying_type == written->underlying_type);
  assert(read->decimal_in_underlying_price == written->decimal_in_underlying_price);
  for (size_t i = 0; i < 3; i++) { assert(read->base_currency[i] == written->base_currency[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->underlying_source[i] == written->underlying_source[i]); }
  assert(read->ca_created == written->ca_created);
  assert(read->effective_tomorrow == written->effective_tomorrow);
  for (size_t i = 0; i < 6; i++) { assert(read->filler_6[i] == written->filler_6[i]); }
}

/* Commodity Definition: written and read back, then read and written back */
static void check_commodity_definition(void) {
  CommodityDefinition sent;
  CommodityDefinition got;
  uint8_t wire[89];
  uint8_t again[89];

  any_commodity_definition(&sent);
  assert(encode_commodity_definition(&sent, wire, 0) == 89);
  lies_commodity_definition(&sent, wire, 0);
  assert(decode_commodity_definition(&got, wire, 0) == 89);
  equal_commodity_definition(&got, &sent);

  for (size_t i = 0; i < 89; i++) { wire[i] = arbitrary(); }
  assert(decode_commodity_definition(&got, wire, 0) == 89);
  assert(encode_commodity_definition(&got, again, 0) == 89);
  for (size_t i = 0; i < 89; i++) { assert(again[i] == wire[i]); }
}

/* ---- Class Definition: 106 bytes --------------------------------------------- */

/* Describes individual instrument classes available from the OMD-D system. */
typedef struct {
  uint8_t instrument_class_id[14];    /* bytes 0 to 13 */
  uint8_t instrument_class_key[4];    /* bytes 14 to 17 */
  uint8_t instrument_class_name[40];  /* bytes 18 to 57 */
  uint8_t exchange[2];                /* bytes 58 to 59 */
  uint8_t market[2];                  /* bytes 60 to 61 */
  uint8_t instrument_group[2];        /* bytes 62 to 63 */
  uint8_t modifier;                   /* byte 64 */
  uint8_t commodity_code[4];          /* bytes 65 to 68 */
  uint8_t filler_3[3];                /* bytes 69 to 71 */
  uint8_t price_quotation_factor[4];  /* bytes 72 to 75 */
  uint8_t contract_size[4];           /* bytes 76 to 79 */
  uint8_t decimal_in_contract_size;   /* byte 80 */
  uint8_t decimal_in_strike_price;    /* byte 81 */
  uint8_t decimal_in_price;           /* byte 82 */
  uint8_t tick_size[8];               /* bytes 83 to 90 */
  uint8_t tradable;                   /* byte 91 */
  uint8_t base_currency[3];           /* bytes 92 to 94 */
  uint8_t settlement_currency_id[3];  /* bytes 95 to 97 */
  uint8_t effective_tomorrow;         /* byte 98 */
  uint8_t filler_7[7];                /* bytes 99 to 105 */
} ClassDefinition;

/* any Class Definition at all: every byte one the checker chooses */
static void any_class_definition(ClassDefinition *record) {
  for (size_t i = 0; i < 14; i++) { record->instrument_class_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_class_key[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->instrument_class_name[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->exchange[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->market[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->instrument_group[i] = arbitrary(); }
  record->modifier = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->commodity_code[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_quotation_factor[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->contract_size[i] = arbitrary(); }
  record->decimal_in_contract_size = arbitrary();
  record->decimal_in_strike_price = arbitrary();
  record->decimal_in_price = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = arbitrary(); }
  record->tradable = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->base_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->settlement_currency_id[i] = arbitrary(); }
  record->effective_tomorrow = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->filler_7[i] = arbitrary(); }
}

/* Class Definition to the wire: 106 bytes from at, returning where the next byte goes */
static size_t encode_class_definition(const ClassDefinition *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->instrument_class_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_class_key[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->instrument_class_name[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->exchange[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->instrument_group[i]; }
  wire[at++] = record->modifier;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->commodity_code[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->filler_3[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_quotation_factor[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->contract_size[i]; }
  wire[at++] = record->decimal_in_contract_size;
  wire[at++] = record->decimal_in_strike_price;
  wire[at++] = record->decimal_in_price;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->tick_size[i]; }
  wire[at++] = record->tradable;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->base_currency[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->settlement_currency_id[i]; }
  wire[at++] = record->effective_tomorrow;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->filler_7[i]; }

  return at;
}

/* Class Definition off the wire: 106 bytes from at, returning where the next byte lies */
static size_t decode_class_definition(ClassDefinition *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 14; i++) { record->instrument_class_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_class_key[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->instrument_class_name[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->exchange[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->market[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->instrument_group[i] = wire[at++]; }
  record->modifier = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->commodity_code[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_quotation_factor[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->contract_size[i] = wire[at++]; }
  record->decimal_in_contract_size = wire[at++];
  record->decimal_in_strike_price = wire[at++];
  record->decimal_in_price = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->tick_size[i] = wire[at++]; }
  record->tradable = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->base_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->settlement_currency_id[i] = wire[at++]; }
  record->effective_tomorrow = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->filler_7[i] = wire[at++]; }

  return at;
}

/* every field of Class Definition lies on the wire at its own offset */
static void lies_class_definition(const ClassDefinition *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 0 + i] == record->instrument_class_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->instrument_class_key[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 18 + i] == record->instrument_class_name[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 58 + i] == record->exchange[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 60 + i] == record->market[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 62 + i] == record->instrument_group[i]); }
  assert(wire[at + 64] == record->modifier);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 65 + i] == record->commodity_code[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 69 + i] == record->filler_3[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 72 + i] == record->price_quotation_factor[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 76 + i] == record->contract_size[i]); }
  assert(wire[at + 80] == record->decimal_in_contract_size);
  assert(wire[at + 81] == record->decimal_in_strike_price);
  assert(wire[at + 82] == record->decimal_in_price);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 83 + i] == record->tick_size[i]); }
  assert(wire[at + 91] == record->tradable);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 92 + i] == record->base_currency[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 95 + i] == record->settlement_currency_id[i]); }
  assert(wire[at + 98] == record->effective_tomorrow);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 99 + i] == record->filler_7[i]); }
}

/* what was read of Class Definition is what was written, byte for byte */
static void equal_class_definition(const ClassDefinition *read, const ClassDefinition *written) {
  for (size_t i = 0; i < 14; i++) { assert(read->instrument_class_id[i] == written->instrument_class_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_class_key[i] == written->instrument_class_key[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->instrument_class_name[i] == written->instrument_class_name[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->exchange[i] == written->exchange[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->market[i] == written->market[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->instrument_group[i] == written->instrument_group[i]); }
  assert(read->modifier == written->modifier);
  for (size_t i = 0; i < 4; i++) { assert(read->commodity_code[i] == written->commodity_code[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->filler_3[i] == written->filler_3[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_quotation_factor[i] == written->price_quotation_factor[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->contract_size[i] == written->contract_size[i]); }
  assert(read->decimal_in_contract_size == written->decimal_in_contract_size);
  assert(read->decimal_in_strike_price == written->decimal_in_strike_price);
  assert(read->decimal_in_price == written->decimal_in_price);
  for (size_t i = 0; i < 8; i++) { assert(read->tick_size[i] == written->tick_size[i]); }
  assert(read->tradable == written->tradable);
  for (size_t i = 0; i < 3; i++) { assert(read->base_currency[i] == written->base_currency[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->settlement_currency_id[i] == written->settlement_currency_id[i]); }
  assert(read->effective_tomorrow == written->effective_tomorrow);
  for (size_t i = 0; i < 7; i++) { assert(read->filler_7[i] == written->filler_7[i]); }
}

/* Class Definition: written and read back, then read and written back */
static void check_class_definition(void) {
  ClassDefinition sent;
  ClassDefinition got;
  uint8_t wire[106];
  uint8_t again[106];

  any_class_definition(&sent);
  assert(encode_class_definition(&sent, wire, 0) == 106);
  lies_class_definition(&sent, wire, 0);
  assert(decode_class_definition(&got, wire, 0) == 106);
  equal_class_definition(&got, &sent);

  for (size_t i = 0; i < 106; i++) { wire[i] = arbitrary(); }
  assert(decode_class_definition(&got, wire, 0) == 106);
  assert(encode_class_definition(&got, again, 0) == 106);
  for (size_t i = 0; i < 106; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instrument Definition: 118 bytes ---------------------------------------- */

/* Describes instrument static data. */
typedef struct {
  uint8_t orderbook_id[4];                       /* bytes 0 to 3 */
  uint8_t symbol[32];                            /* bytes 4 to 35 */
  uint8_t instrument_class_key[4];               /* bytes 36 to 39 */
  uint8_t exchange[2];                           /* bytes 40 to 41 */
  uint8_t market[2];                             /* bytes 42 to 43 */
  uint8_t instrument_group[2];                   /* bytes 44 to 45 */
  uint8_t modifier;                              /* byte 46 */
  uint8_t commodity_code[4];                     /* bytes 47 to 50 */
  uint8_t last_trading_date[4];                  /* bytes 51 to 54 */
  uint8_t strike_price[8];                       /* bytes 55 to 62 */
  uint8_t filler_3[3];                           /* bytes 63 to 65 */
  uint8_t date_time_last_trading[8];             /* bytes 66 to 73 */
  uint8_t effective_last_trading_date[4];        /* bytes 74 to 77 */
  uint8_t date_time_first_trading[8];            /* bytes 78 to 85 */
  uint8_t instrument_definition_status_code;     /* byte 86 */
  uint8_t decimal_in_strike_price;               /* byte 87 */
  uint8_t decimal_in_price;                      /* byte 88 */
  uint8_t financial_product;                     /* byte 89 */
  uint8_t put_or_call;                           /* byte 90 */
  uint8_t instrument_contract_size[4];           /* bytes 91 to 94 */
  uint8_t instrument_price_quotation_factor[4];  /* bytes 95 to 98 */
  uint8_t number_of_legs;                        /* byte 99 */
  uint8_t vcm_flag;                              /* byte 100 */
  uint8_t isin_code[12];                         /* bytes 101 to 112 */
  uint8_t effective_tomorrow;                    /* byte 113 */
  uint8_t filler_4[4];                           /* bytes 114 to 117 */
} InstrumentDefinition;

/* any Instrument Definition at all: every byte one the checker chooses */
static void any_instrument_definition(InstrumentDefinition *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_class_key[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->exchange[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->market[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->instrument_group[i] = arbitrary(); }
  record->modifier = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->commodity_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->date_time_last_trading[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->effective_last_trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->date_time_first_trading[i] = arbitrary(); }
  record->instrument_definition_status_code = arbitrary();
  record->decimal_in_strike_price = arbitrary();
  record->decimal_in_price = arbitrary();
  record->financial_product = arbitrary();
  record->put_or_call = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->instrument_contract_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_price_quotation_factor[i] = arbitrary(); }
  record->number_of_legs = arbitrary();
  record->vcm_flag = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = arbitrary(); }
  record->effective_tomorrow = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
}

/* Instrument Definition to the wire: 118 bytes from at, returning where the next byte goes */
static size_t encode_instrument_definition(const InstrumentDefinition *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_class_key[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->exchange[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->instrument_group[i]; }
  wire[at++] = record->modifier;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->commodity_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_trading_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->filler_3[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->date_time_last_trading[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->effective_last_trading_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->date_time_first_trading[i]; }
  wire[at++] = record->instrument_definition_status_code;
  wire[at++] = record->decimal_in_strike_price;
  wire[at++] = record->decimal_in_price;
  wire[at++] = record->financial_product;
  wire[at++] = record->put_or_call;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_contract_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_price_quotation_factor[i]; }
  wire[at++] = record->number_of_legs;
  wire[at++] = record->vcm_flag;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin_code[i]; }
  wire[at++] = record->effective_tomorrow;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }

  return at;
}

/* Instrument Definition off the wire: 118 bytes from at, returning where the next byte lies */
static size_t decode_instrument_definition(InstrumentDefinition *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_class_key[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->exchange[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->market[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->instrument_group[i] = wire[at++]; }
  record->modifier = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->commodity_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->date_time_last_trading[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->effective_last_trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->date_time_first_trading[i] = wire[at++]; }
  record->instrument_definition_status_code = wire[at++];
  record->decimal_in_strike_price = wire[at++];
  record->decimal_in_price = wire[at++];
  record->financial_product = wire[at++];
  record->put_or_call = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->instrument_contract_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_price_quotation_factor[i] = wire[at++]; }
  record->number_of_legs = wire[at++];
  record->vcm_flag = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = wire[at++]; }
  record->effective_tomorrow = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }

  return at;
}

/* every field of Instrument Definition lies on the wire at its own offset */
static void lies_instrument_definition(const InstrumentDefinition *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->instrument_class_key[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 40 + i] == record->exchange[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 42 + i] == record->market[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 44 + i] == record->instrument_group[i]); }
  assert(wire[at + 46] == record->modifier);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 47 + i] == record->commodity_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 51 + i] == record->last_trading_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 55 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 63 + i] == record->filler_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 66 + i] == record->date_time_last_trading[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 74 + i] == record->effective_last_trading_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 78 + i] == record->date_time_first_trading[i]); }
  assert(wire[at + 86] == record->instrument_definition_status_code);
  assert(wire[at + 87] == record->decimal_in_strike_price);
  assert(wire[at + 88] == record->decimal_in_price);
  assert(wire[at + 89] == record->financial_product);
  assert(wire[at + 90] == record->put_or_call);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 91 + i] == record->instrument_contract_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 95 + i] == record->instrument_price_quotation_factor[i]); }
  assert(wire[at + 99] == record->number_of_legs);
  assert(wire[at + 100] == record->vcm_flag);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 101 + i] == record->isin_code[i]); }
  assert(wire[at + 113] == record->effective_tomorrow);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 114 + i] == record->filler_4[i]); }
}

/* what was read of Instrument Definition is what was written, byte for byte */
static void equal_instrument_definition(const InstrumentDefinition *read, const InstrumentDefinition *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_class_key[i] == written->instrument_class_key[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->exchange[i] == written->exchange[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->market[i] == written->market[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->instrument_group[i] == written->instrument_group[i]); }
  assert(read->modifier == written->modifier);
  for (size_t i = 0; i < 4; i++) { assert(read->commodity_code[i] == written->commodity_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_trading_date[i] == written->last_trading_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->filler_3[i] == written->filler_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->date_time_last_trading[i] == written->date_time_last_trading[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->effective_last_trading_date[i] == written->effective_last_trading_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->date_time_first_trading[i] == written->date_time_first_trading[i]); }
  assert(read->instrument_definition_status_code == written->instrument_definition_status_code);
  assert(read->decimal_in_strike_price == written->decimal_in_strike_price);
  assert(read->decimal_in_price == written->decimal_in_price);
  assert(read->financial_product == written->financial_product);
  assert(read->put_or_call == written->put_or_call);
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_contract_size[i] == written->instrument_contract_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_price_quotation_factor[i] == written->instrument_price_quotation_factor[i]); }
  assert(read->number_of_legs == written->number_of_legs);
  assert(read->vcm_flag == written->vcm_flag);
  for (size_t i = 0; i < 12; i++) { assert(read->isin_code[i] == written->isin_code[i]); }
  assert(read->effective_tomorrow == written->effective_tomorrow);
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
}

/* Instrument Definition: written and read back, then read and written back */
static void check_instrument_definition(void) {
  InstrumentDefinition sent;
  InstrumentDefinition got;
  uint8_t wire[118];
  uint8_t again[118];

  any_instrument_definition(&sent);
  assert(encode_instrument_definition(&sent, wire, 0) == 118);
  lies_instrument_definition(&sent, wire, 0);
  assert(decode_instrument_definition(&got, wire, 0) == 118);
  equal_instrument_definition(&got, &sent);

  for (size_t i = 0; i < 118; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_definition(&got, wire, 0) == 118);
  assert(encode_instrument_definition(&got, again, 0) == 118);
  for (size_t i = 0; i < 118; i++) { assert(again[i] == wire[i]); }
}

/* ---- Combination Definition: 16 bytes ---------------------------------------- */

/* Describes the composition of a combination instrument. */
typedef struct {
  uint8_t combo_orderbook_id[4];  /* bytes 0 to 3 */
  uint8_t leg_orderbook_id[4];    /* bytes 4 to 7 */
  uint8_t filler_3[3];            /* bytes 8 to 10 */
  uint8_t leg_side;               /* byte 11 */
  uint8_t leg_ratio[4];           /* bytes 12 to 15 */
} CombinationDefinition;

/* any Combination Definition at all: every byte one the checker chooses */
static void any_combination_definition(CombinationDefinition *record) {
  for (size_t i = 0; i < 4; i++) { record->combo_orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leg_orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = arbitrary(); }
  record->leg_side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->leg_ratio[i] = arbitrary(); }
}

/* Combination Definition to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_combination_definition(const CombinationDefinition *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->combo_orderbook_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leg_orderbook_id[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->filler_3[i]; }
  wire[at++] = record->leg_side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leg_ratio[i]; }

  return at;
}

/* Combination Definition off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_combination_definition(CombinationDefinition *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->combo_orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leg_orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = wire[at++]; }
  record->leg_side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->leg_ratio[i] = wire[at++]; }

  return at;
}

/* every field of Combination Definition lies on the wire at its own offset */
static void lies_combination_definition(const CombinationDefinition *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->combo_orderbook_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->leg_orderbook_id[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 8 + i] == record->filler_3[i]); }
  assert(wire[at + 11] == record->leg_side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->leg_ratio[i]); }
}

/* what was read of Combination Definition is what was written, byte for byte */
static void equal_combination_definition(const CombinationDefinition *read, const CombinationDefinition *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->combo_orderbook_id[i] == written->combo_orderbook_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leg_orderbook_id[i] == written->leg_orderbook_id[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->filler_3[i] == written->filler_3[i]); }
  assert(read->leg_side == written->leg_side);
  for (size_t i = 0; i < 4; i++) { assert(read->leg_ratio[i] == written->leg_ratio[i]); }
}

/* Combination Definition: written and read back, then read and written back */
static void check_combination_definition(void) {
  CombinationDefinition sent;
  CombinationDefinition got;
  uint8_t wire[16];
  uint8_t again[16];

  any_combination_definition(&sent);
  assert(encode_combination_definition(&sent, wire, 0) == 16);
  lies_combination_definition(&sent, wire, 0);
  assert(decode_combination_definition(&got, wire, 0) == 16);
  equal_combination_definition(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_combination_definition(&got, wire, 0) == 16);
  assert(encode_combination_definition(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Refresh Complete: 4 bytes ----------------------------------------------- */

/* RefreshComplete */
typedef struct {
  uint8_t last_seq_num[4];  /* bytes 0 to 3 */
} RefreshComplete;

/* any Refresh Complete at all: every byte one the checker chooses */
static void any_refresh_complete(RefreshComplete *record) {
  for (size_t i = 0; i < 4; i++) { record->last_seq_num[i] = arbitrary(); }
}

/* Refresh Complete to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_refresh_complete(const RefreshComplete *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_seq_num[i]; }

  return at;
}

/* Refresh Complete off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_refresh_complete(RefreshComplete *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->last_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of Refresh Complete lies on the wire at its own offset */
static void lies_refresh_complete(const RefreshComplete *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->last_seq_num[i]); }
}

/* what was read of Refresh Complete is what was written, byte for byte */
static void equal_refresh_complete(const RefreshComplete *read, const RefreshComplete *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->last_seq_num[i] == written->last_seq_num[i]); }
}

/* Refresh Complete: written and read back, then read and written back */
static void check_refresh_complete(void) {
  RefreshComplete sent;
  RefreshComplete got;
  uint8_t wire[4];
  uint8_t again[4];

  any_refresh_complete(&sent);
  assert(encode_refresh_complete(&sent, wire, 0) == 4);
  lies_refresh_complete(&sent, wire, 0);
  assert(decode_refresh_complete(&got, wire, 0) == 4);
  equal_refresh_complete(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_refresh_complete(&got, wire, 0) == 4);
  assert(encode_refresh_complete(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logon: 12 bytes --------------------------------------------------------- */

/* Logon */
typedef struct {
  uint8_t username[12];  /* bytes 0 to 11 */
} Logon;

/* any Logon at all: every byte one the checker chooses */
static void any_logon(Logon *record) {
  for (size_t i = 0; i < 12; i++) { record->username[i] = arbitrary(); }
}

/* Logon to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_logon(const Logon *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->username[i]; }

  return at;
}

/* Logon off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_logon(Logon *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->username[i] = wire[at++]; }

  return at;
}

/* every field of Logon lies on the wire at its own offset */
static void lies_logon(const Logon *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->username[i]); }
}

/* what was read of Logon is what was written, byte for byte */
static void equal_logon(const Logon *read, const Logon *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->username[i] == written->username[i]); }
}

/* Logon: written and read back, then read and written back */
static void check_logon(void) {
  Logon sent;
  Logon got;
  uint8_t wire[12];
  uint8_t again[12];

  any_logon(&sent);
  assert(encode_logon(&sent, wire, 0) == 12);
  lies_logon(&sent, wire, 0);
  assert(decode_logon(&got, wire, 0) == 12);
  equal_logon(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_logon(&got, wire, 0) == 12);
  assert(encode_logon(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logon Response: 4 bytes ------------------------------------------------- */

/* LogonResponse */
typedef struct {
  uint8_t session_status;  /* byte 0 */
  uint8_t filler_3[3];     /* bytes 1 to 3 */
} LogonResponse;

/* any Logon Response at all: every byte one the checker chooses */
static void any_logon_response(LogonResponse *record) {
  record->session_status = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = arbitrary(); }
}

/* Logon Response to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_logon_response(const LogonResponse *record, uint8_t *wire, size_t at) {
  wire[at++] = record->session_status;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->filler_3[i]; }

  return at;
}

/* Logon Response off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_logon_response(LogonResponse *record, const uint8_t *wire, size_t at) {
  record->session_status = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = wire[at++]; }

  return at;
}

/* every field of Logon Response lies on the wire at its own offset */
static void lies_logon_response(const LogonResponse *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->session_status);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 1 + i] == record->filler_3[i]); }
}

/* what was read of Logon Response is what was written, byte for byte */
static void equal_logon_response(const LogonResponse *read, const LogonResponse *written) {
  assert(read->session_status == written->session_status);
  for (size_t i = 0; i < 3; i++) { assert(read->filler_3[i] == written->filler_3[i]); }
}

/* Logon Response: written and read back, then read and written back */
static void check_logon_response(void) {
  LogonResponse sent;
  LogonResponse got;
  uint8_t wire[4];
  uint8_t again[4];

  any_logon_response(&sent);
  assert(encode_logon_response(&sent, wire, 0) == 4);
  lies_logon_response(&sent, wire, 0);
  assert(decode_logon_response(&got, wire, 0) == 4);
  equal_logon_response(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_logon_response(&got, wire, 0) == 4);
  assert(encode_logon_response(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Retransmission Request: 12 bytes ---------------------------------------- */

/* RetransmissionRequest */
typedef struct {
  uint8_t channel_id[2];     /* bytes 0 to 1 */
  uint8_t filler_2[2];       /* bytes 2 to 3 */
  uint8_t begin_seq_num[4];  /* bytes 4 to 7 */
  uint8_t end_seq_num[4];    /* bytes 8 to 11 */
} RetransmissionRequest;

/* any Retransmission Request at all: every byte one the checker chooses */
static void any_retransmission_request(RetransmissionRequest *record) {
  for (size_t i = 0; i < 2; i++) { record->channel_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->begin_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->end_seq_num[i] = arbitrary(); }
}

/* Retransmission Request to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_retransmission_request(const RetransmissionRequest *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->channel_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->begin_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->end_seq_num[i]; }

  return at;
}

/* Retransmission Request off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_retransmission_request(RetransmissionRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->channel_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->begin_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->end_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of Retransmission Request lies on the wire at its own offset */
static void lies_retransmission_request(const RetransmissionRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->channel_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->filler_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->begin_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->end_seq_num[i]); }
}

/* what was read of Retransmission Request is what was written, byte for byte */
static void equal_retransmission_request(const RetransmissionRequest *read, const RetransmissionRequest *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->channel_id[i] == written->channel_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->begin_seq_num[i] == written->begin_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->end_seq_num[i] == written->end_seq_num[i]); }
}

/* Retransmission Request: written and read back, then read and written back */
static void check_retransmission_request(void) {
  RetransmissionRequest sent;
  RetransmissionRequest got;
  uint8_t wire[12];
  uint8_t again[12];

  any_retransmission_request(&sent);
  assert(encode_retransmission_request(&sent, wire, 0) == 12);
  lies_retransmission_request(&sent, wire, 0);
  assert(decode_retransmission_request(&got, wire, 0) == 12);
  equal_retransmission_request(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_retransmission_request(&got, wire, 0) == 12);
  assert(encode_retransmission_request(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Retransmission Response: 12 bytes --------------------------------------- */

/* RetransmissionResponse */
typedef struct {
  uint8_t channel_id[2];     /* bytes 0 to 1 */
  uint8_t retrans_status;    /* byte 2 */
  uint8_t filler_1;          /* byte 3 */
  uint8_t begin_seq_num[4];  /* bytes 4 to 7 */
  uint8_t end_seq_num[4];    /* bytes 8 to 11 */
} RetransmissionResponse;

/* any Retransmission Response at all: every byte one the checker chooses */
static void any_retransmission_response(RetransmissionResponse *record) {
  for (size_t i = 0; i < 2; i++) { record->channel_id[i] = arbitrary(); }
  record->retrans_status = arbitrary();
  record->filler_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->begin_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->end_seq_num[i] = arbitrary(); }
}

/* Retransmission Response to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_retransmission_response(const RetransmissionResponse *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->channel_id[i]; }
  wire[at++] = record->retrans_status;
  wire[at++] = record->filler_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->begin_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->end_seq_num[i]; }

  return at;
}

/* Retransmission Response off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_retransmission_response(RetransmissionResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->channel_id[i] = wire[at++]; }
  record->retrans_status = wire[at++];
  record->filler_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->begin_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->end_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of Retransmission Response lies on the wire at its own offset */
static void lies_retransmission_response(const RetransmissionResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->channel_id[i]); }
  assert(wire[at + 2] == record->retrans_status);
  assert(wire[at + 3] == record->filler_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->begin_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->end_seq_num[i]); }
}

/* what was read of Retransmission Response is what was written, byte for byte */
static void equal_retransmission_response(const RetransmissionResponse *read, const RetransmissionResponse *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->channel_id[i] == written->channel_id[i]); }
  assert(read->retrans_status == written->retrans_status);
  assert(read->filler_1 == written->filler_1);
  for (size_t i = 0; i < 4; i++) { assert(read->begin_seq_num[i] == written->begin_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->end_seq_num[i] == written->end_seq_num[i]); }
}

/* Retransmission Response: written and read back, then read and written back */
static void check_retransmission_response(void) {
  RetransmissionResponse sent;
  RetransmissionResponse got;
  uint8_t wire[12];
  uint8_t again[12];

  any_retransmission_response(&sent);
  assert(encode_retransmission_response(&sent, wire, 0) == 12);
  lies_retransmission_response(&sent, wire, 0);
  assert(decode_retransmission_response(&got, wire, 0) == 12);
  equal_retransmission_response(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_retransmission_response(&got, wire, 0) == 12);
  assert(encode_retransmission_response(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Status: 54 bytes ------------------------------------------------- */

/* Indicates the state of the Market, Instrument Type, or Class. */
typedef struct {
  uint8_t state_level;              /* byte 0 */
  uint8_t instrument_class_key[4];  /* bytes 1 to 4 */
  uint8_t market[2];                /* bytes 5 to 6 */
  uint8_t instrument_group[2];      /* bytes 7 to 8 */
  uint8_t commodity_code[4];        /* bytes 9 to 12 */
  uint8_t filler_8[8];              /* bytes 13 to 20 */
  uint8_t actual_start_date[8];     /* bytes 21 to 28 */
  uint8_t actual_start_time[6];     /* bytes 29 to 34 */
  uint8_t planned_start_date[8];    /* bytes 35 to 42 */
  uint8_t planned_start_time[6];    /* bytes 43 to 48 */
  uint8_t trading_session;          /* byte 49 */
  uint8_t state[2];                 /* bytes 50 to 51 */
  uint8_t filler_2[2];              /* bytes 52 to 53 */
} MarketStatus;

/* any Market Status at all: every byte one the checker chooses */
static void any_market_status(MarketStatus *record) {
  record->state_level = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->instrument_class_key[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->market[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->instrument_group[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->commodity_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->filler_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->actual_start_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->actual_start_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->planned_start_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->planned_start_time[i] = arbitrary(); }
  record->trading_session = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->state[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
}

/* Market Status to the wire: 54 bytes from at, returning where the next byte goes */
static size_t encode_market_status(const MarketStatus *record, uint8_t *wire, size_t at) {
  wire[at++] = record->state_level;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_class_key[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->instrument_group[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->commodity_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->filler_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->actual_start_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->actual_start_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->planned_start_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->planned_start_time[i]; }
  wire[at++] = record->trading_session;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->state[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }

  return at;
}

/* Market Status off the wire: 54 bytes from at, returning where the next byte lies */
static size_t decode_market_status(MarketStatus *record, const uint8_t *wire, size_t at) {
  record->state_level = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->instrument_class_key[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->market[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->instrument_group[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->commodity_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->filler_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->actual_start_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->actual_start_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->planned_start_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->planned_start_time[i] = wire[at++]; }
  record->trading_session = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->state[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }

  return at;
}

/* every field of Market Status lies on the wire at its own offset */
static void lies_market_status(const MarketStatus *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->state_level);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->instrument_class_key[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 5 + i] == record->market[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 7 + i] == record->instrument_group[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 9 + i] == record->commodity_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 13 + i] == record->filler_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->actual_start_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 29 + i] == record->actual_start_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 35 + i] == record->planned_start_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 43 + i] == record->planned_start_time[i]); }
  assert(wire[at + 49] == record->trading_session);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 50 + i] == record->state[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 52 + i] == record->filler_2[i]); }
}

/* what was read of Market Status is what was written, byte for byte */
static void equal_market_status(const MarketStatus *read, const MarketStatus *written) {
  assert(read->state_level == written->state_level);
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_class_key[i] == written->instrument_class_key[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->market[i] == written->market[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->instrument_group[i] == written->instrument_group[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->commodity_code[i] == written->commodity_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->filler_8[i] == written->filler_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->actual_start_date[i] == written->actual_start_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->actual_start_time[i] == written->actual_start_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->planned_start_date[i] == written->planned_start_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->planned_start_time[i] == written->planned_start_time[i]); }
  assert(read->trading_session == written->trading_session);
  for (size_t i = 0; i < 2; i++) { assert(read->state[i] == written->state[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
}

/* Market Status: written and read back, then read and written back */
static void check_market_status(void) {
  MarketStatus sent;
  MarketStatus got;
  uint8_t wire[54];
  uint8_t again[54];

  any_market_status(&sent);
  assert(encode_market_status(&sent, wire, 0) == 54);
  lies_market_status(&sent, wire, 0);
  assert(decode_market_status(&got, wire, 0) == 54);
  equal_market_status(&got, &sent);

  for (size_t i = 0; i < 54; i++) { wire[i] = arbitrary(); }
  assert(decode_market_status(&got, wire, 0) == 54);
  assert(encode_market_status(&got, again, 0) == 54);
  for (size_t i = 0; i < 54; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instrument Status: 8 bytes ---------------------------------------------- */

/* Generated whenever there is a change to suspension indicator or instrument status. */
typedef struct {
  uint8_t orderbook_id[4];         /* bytes 0 to 3 */
  uint8_t suspension_indicator;    /* byte 4 */
  uint8_t instrument_status_code;  /* byte 5 */
  uint8_t filler_2[2];             /* bytes 6 to 7 */
} InstrumentStatus;

/* any Instrument Status at all: every byte one the checker chooses */
static void any_instrument_status(InstrumentStatus *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  record->suspension_indicator = arbitrary();
  record->instrument_status_code = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
}

/* Instrument Status to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_instrument_status(const InstrumentStatus *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  wire[at++] = record->suspension_indicator;
  wire[at++] = record->instrument_status_code;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }

  return at;
}

/* Instrument Status off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_instrument_status(InstrumentStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  record->suspension_indicator = wire[at++];
  record->instrument_status_code = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }

  return at;
}

/* every field of Instrument Status lies on the wire at its own offset */
static void lies_instrument_status(const InstrumentStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
  assert(wire[at + 4] == record->suspension_indicator);
  assert(wire[at + 5] == record->instrument_status_code);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->filler_2[i]); }
}

/* what was read of Instrument Status is what was written, byte for byte */
static void equal_instrument_status(const InstrumentStatus *read, const InstrumentStatus *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  assert(read->suspension_indicator == written->suspension_indicator);
  assert(read->instrument_status_code == written->instrument_status_code);
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
}

/* Instrument Status: written and read back, then read and written back */
static void check_instrument_status(void) {
  InstrumentStatus sent;
  InstrumentStatus got;
  uint8_t wire[8];
  uint8_t again[8];

  any_instrument_status(&sent);
  assert(encode_instrument_status(&sent, wire, 0) == 8);
  lies_instrument_status(&sent, wire, 0);
  assert(decode_instrument_status(&got, wire, 0) == 8);
  equal_instrument_status(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_status(&got, wire, 0) == 8);
  assert(encode_instrument_status(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Commodity And Class Status: 10 bytes ------------------------------------ */

/* Generated whenever a commodity and / or instrument class status changes. */
typedef struct {
  uint8_t commodity_code[4];        /* bytes 0 to 3 */
  uint8_t instrument_class_key[4];  /* bytes 4 to 7 */
  uint8_t suspended;                /* byte 8 */
  uint8_t filler_1;                 /* byte 9 */
} CommodityAndClassStatus;

/* any Commodity And Class Status at all: every byte one the checker chooses */
static void any_commodity_and_class_status(CommodityAndClassStatus *record) {
  for (size_t i = 0; i < 4; i++) { record->commodity_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_class_key[i] = arbitrary(); }
  record->suspended = arbitrary();
  record->filler_1 = arbitrary();
}

/* Commodity And Class Status to the wire: 10 bytes from at, returning where the next byte goes */
static size_t encode_commodity_and_class_status(const CommodityAndClassStatus *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->commodity_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_class_key[i]; }
  wire[at++] = record->suspended;
  wire[at++] = record->filler_1;

  return at;
}

/* Commodity And Class Status off the wire: 10 bytes from at, returning where the next byte lies */
static size_t decode_commodity_and_class_status(CommodityAndClassStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->commodity_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_class_key[i] = wire[at++]; }
  record->suspended = wire[at++];
  record->filler_1 = wire[at++];

  return at;
}

/* every field of Commodity And Class Status lies on the wire at its own offset */
static void lies_commodity_and_class_status(const CommodityAndClassStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->commodity_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->instrument_class_key[i]); }
  assert(wire[at + 8] == record->suspended);
  assert(wire[at + 9] == record->filler_1);
}

/* what was read of Commodity And Class Status is what was written, byte for byte */
static void equal_commodity_and_class_status(const CommodityAndClassStatus *read, const CommodityAndClassStatus *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->commodity_code[i] == written->commodity_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_class_key[i] == written->instrument_class_key[i]); }
  assert(read->suspended == written->suspended);
  assert(read->filler_1 == written->filler_1);
}

/* Commodity And Class Status: written and read back, then read and written back */
static void check_commodity_and_class_status(void) {
  CommodityAndClassStatus sent;
  CommodityAndClassStatus got;
  uint8_t wire[10];
  uint8_t again[10];

  any_commodity_and_class_status(&sent);
  assert(encode_commodity_and_class_status(&sent, wire, 0) == 10);
  lies_commodity_and_class_status(&sent, wire, 0);
  assert(decode_commodity_and_class_status(&got, wire, 0) == 10);
  equal_commodity_and_class_status(&got, &sent);

  for (size_t i = 0; i < 10; i++) { wire[i] = arbitrary(); }
  assert(decode_commodity_and_class_status(&got, wire, 0) == 10);
  assert(encode_commodity_and_class_status(&got, again, 0) == 10);
  for (size_t i = 0; i < 10; i++) { assert(again[i] == wire[i]); }
}

/* ---- Vcm Trigger: 46 bytes --------------------------------------------------- */

/* Generated when VCM is triggered on a particular instrument. */
typedef struct {
  uint8_t orderbook_id[4];            /* bytes 0 to 3 */
  uint8_t cooling_off_start_time[8];  /* bytes 4 to 11 */
  uint8_t cooling_off_end_time[8];    /* bytes 12 to 19 */
  uint8_t vcm_reference_price[8];     /* bytes 20 to 27 */
  uint8_t vcm_lower_price[8];         /* bytes 28 to 35 */
  uint8_t vcm_upper_price[8];         /* bytes 36 to 43 */
  uint8_t filler_2[2];                /* bytes 44 to 45 */
} VcmTrigger;

/* any Vcm Trigger at all: every byte one the checker chooses */
static void any_vcm_trigger(VcmTrigger *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cooling_off_start_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cooling_off_end_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->vcm_reference_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->vcm_lower_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->vcm_upper_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
}

/* Vcm Trigger to the wire: 46 bytes from at, returning where the next byte goes */
static size_t encode_vcm_trigger(const VcmTrigger *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cooling_off_start_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cooling_off_end_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->vcm_reference_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->vcm_lower_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->vcm_upper_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }

  return at;
}

/* Vcm Trigger off the wire: 46 bytes from at, returning where the next byte lies */
static size_t decode_vcm_trigger(VcmTrigger *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cooling_off_start_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cooling_off_end_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->vcm_reference_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->vcm_lower_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->vcm_upper_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }

  return at;
}

/* every field of Vcm Trigger lies on the wire at its own offset */
static void lies_vcm_trigger(const VcmTrigger *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->cooling_off_start_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->cooling_off_end_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->vcm_reference_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->vcm_lower_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->vcm_upper_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 44 + i] == record->filler_2[i]); }
}

/* what was read of Vcm Trigger is what was written, byte for byte */
static void equal_vcm_trigger(const VcmTrigger *read, const VcmTrigger *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cooling_off_start_time[i] == written->cooling_off_start_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cooling_off_end_time[i] == written->cooling_off_end_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->vcm_reference_price[i] == written->vcm_reference_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->vcm_lower_price[i] == written->vcm_lower_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->vcm_upper_price[i] == written->vcm_upper_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
}

/* Vcm Trigger: written and read back, then read and written back */
static void check_vcm_trigger(void) {
  VcmTrigger sent;
  VcmTrigger got;
  uint8_t wire[46];
  uint8_t again[46];

  any_vcm_trigger(&sent);
  assert(encode_vcm_trigger(&sent, wire, 0) == 46);
  lies_vcm_trigger(&sent, wire, 0);
  assert(decode_vcm_trigger(&got, wire, 0) == 46);
  equal_vcm_trigger(&got, &sent);

  for (size_t i = 0; i < 46; i++) { wire[i] = arbitrary(); }
  assert(decode_vcm_trigger(&got, wire, 0) == 46);
  assert(encode_vcm_trigger(&got, again, 0) == 46);
  for (size_t i = 0; i < 46; i++) { assert(again[i] == wire[i]); }
}

/* ---- Thm Trigger: 16 bytes --------------------------------------------------- */

/* Generated when trading halt is triggered on a particular instrument class. */
typedef struct {
  uint8_t instrument_class_key[4];  /* bytes 0 to 3 */
  uint8_t market[2];                /* bytes 4 to 5 */
  uint8_t instrument_group[2];      /* bytes 6 to 7 */
  uint8_t modifier;                 /* byte 8 */
  uint8_t commodity_code[4];        /* bytes 9 to 12 */
  uint8_t thm_status;               /* byte 13 */
  uint8_t filler_2[2];              /* bytes 14 to 15 */
} ThmTrigger;

/* any Thm Trigger at all: every byte one the checker chooses */
static void any_thm_trigger(ThmTrigger *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_class_key[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->market[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->instrument_group[i] = arbitrary(); }
  record->modifier = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->commodity_code[i] = arbitrary(); }
  record->thm_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
}

/* Thm Trigger to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_thm_trigger(const ThmTrigger *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_class_key[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->instrument_group[i]; }
  wire[at++] = record->modifier;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->commodity_code[i]; }
  wire[at++] = record->thm_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }

  return at;
}

/* Thm Trigger off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_thm_trigger(ThmTrigger *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_class_key[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->market[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->instrument_group[i] = wire[at++]; }
  record->modifier = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->commodity_code[i] = wire[at++]; }
  record->thm_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }

  return at;
}

/* every field of Thm Trigger lies on the wire at its own offset */
static void lies_thm_trigger(const ThmTrigger *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_class_key[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->market[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->instrument_group[i]); }
  assert(wire[at + 8] == record->modifier);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 9 + i] == record->commodity_code[i]); }
  assert(wire[at + 13] == record->thm_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->filler_2[i]); }
}

/* what was read of Thm Trigger is what was written, byte for byte */
static void equal_thm_trigger(const ThmTrigger *read, const ThmTrigger *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_class_key[i] == written->instrument_class_key[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->market[i] == written->market[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->instrument_group[i] == written->instrument_group[i]); }
  assert(read->modifier == written->modifier);
  for (size_t i = 0; i < 4; i++) { assert(read->commodity_code[i] == written->commodity_code[i]); }
  assert(read->thm_status == written->thm_status);
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
}

/* Thm Trigger: written and read back, then read and written back */
static void check_thm_trigger(void) {
  ThmTrigger sent;
  ThmTrigger got;
  uint8_t wire[16];
  uint8_t again[16];

  any_thm_trigger(&sent);
  assert(encode_thm_trigger(&sent, wire, 0) == 16);
  lies_thm_trigger(&sent, wire, 0);
  assert(decode_thm_trigger(&got, wire, 0) == 16);
  equal_thm_trigger(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_thm_trigger(&got, wire, 0) == 16);
  assert(encode_thm_trigger(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade: 52 bytes --------------------------------------------------------- */

/* The trade message is generated each time a trade has been performed. */
typedef struct {
  uint8_t orderbook_id[4];    /* bytes 0 to 3 */
  uint8_t order_id[8];        /* bytes 4 to 11 */
  uint8_t price[8];           /* bytes 12 to 19 */
  uint8_t trade_id[8];        /* bytes 20 to 27 */
  uint8_t combo_trade;        /* byte 28 */
  uint8_t statistics_update;  /* byte 29 */
  uint8_t match_type;         /* byte 30 */
  uint8_t trade_type;         /* byte 31 */
  uint8_t trade_subtype;      /* byte 32 */
  uint8_t filler_7[7];        /* bytes 33 to 39 */
  uint8_t quantity[4];        /* bytes 40 to 43 */
  uint8_t trade_time[8];      /* bytes 44 to 51 */
} Trade;

/* any Trade at all: every byte one the checker chooses */
static void any_trade(Trade *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  record->combo_trade = arbitrary();
  record->statistics_update = arbitrary();
  record->match_type = arbitrary();
  record->trade_type = arbitrary();
  record->trade_subtype = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->filler_7[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_time[i] = arbitrary(); }
}

/* Trade to the wire: 52 bytes from at, returning where the next byte goes */
static size_t encode_trade(const Trade *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  wire[at++] = record->combo_trade;
  wire[at++] = record->statistics_update;
  wire[at++] = record->match_type;
  wire[at++] = record->trade_type;
  wire[at++] = record->trade_subtype;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->filler_7[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_time[i]; }

  return at;
}

/* Trade off the wire: 52 bytes from at, returning where the next byte lies */
static size_t decode_trade(Trade *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  record->combo_trade = wire[at++];
  record->statistics_update = wire[at++];
  record->match_type = wire[at++];
  record->trade_type = wire[at++];
  record->trade_subtype = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->filler_7[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_time[i] = wire[at++]; }

  return at;
}

/* every field of Trade lies on the wire at its own offset */
static void lies_trade(const Trade *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->trade_id[i]); }
  assert(wire[at + 28] == record->combo_trade);
  assert(wire[at + 29] == record->statistics_update);
  assert(wire[at + 30] == record->match_type);
  assert(wire[at + 31] == record->trade_type);
  assert(wire[at + 32] == record->trade_subtype);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 33 + i] == record->filler_7[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->trade_time[i]); }
}

/* what was read of Trade is what was written, byte for byte */
static void equal_trade(const Trade *read, const Trade *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  assert(read->combo_trade == written->combo_trade);
  assert(read->statistics_update == written->statistics_update);
  assert(read->match_type == written->match_type);
  assert(read->trade_type == written->trade_type);
  assert(read->trade_subtype == written->trade_subtype);
  for (size_t i = 0; i < 7; i++) { assert(read->filler_7[i] == written->filler_7[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_time[i] == written->trade_time[i]); }
}

/* Trade: written and read back, then read and written back */
static void check_trade(void) {
  Trade sent;
  Trade got;
  uint8_t wire[52];
  uint8_t again[52];

  any_trade(&sent);
  assert(encode_trade(&sent, wire, 0) == 52);
  lies_trade(&sent, wire, 0);
  assert(decode_trade(&got, wire, 0) == 52);
  equal_trade(&got, &sent);

  for (size_t i = 0; i < 52; i++) { wire[i] = arbitrary(); }
  assert(decode_trade(&got, wire, 0) == 52);
  assert(encode_trade(&got, again, 0) == 52);
  for (size_t i = 0; i < 52; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Amendment Message: 36 bytes --------------------------------------- */

/* Represents a trade amendment or cancellation. */
typedef struct {
  uint8_t orderbook_id[4];              /* bytes 0 to 3 */
  uint8_t trade_id[8];                  /* bytes 4 to 11 */
  uint8_t price[8];                     /* bytes 12 to 19 */
  uint8_t quantity[4];                  /* bytes 20 to 23 */
  uint8_t amendment_execution_time[8];  /* bytes 24 to 31 */
  uint8_t trade_state;                  /* byte 32 */
  uint8_t filler_3[3];                  /* bytes 33 to 35 */
} TradeAmendmentMessage;

/* any Trade Amendment Message at all: every byte one the checker chooses */
static void any_trade_amendment_message(TradeAmendmentMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->amendment_execution_time[i] = arbitrary(); }
  record->trade_state = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = arbitrary(); }
}

/* Trade Amendment Message to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_trade_amendment_message(const TradeAmendmentMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->amendment_execution_time[i]; }
  wire[at++] = record->trade_state;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->filler_3[i]; }

  return at;
}

/* Trade Amendment Message off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_trade_amendment_message(TradeAmendmentMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->amendment_execution_time[i] = wire[at++]; }
  record->trade_state = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = wire[at++]; }

  return at;
}

/* every field of Trade Amendment Message lies on the wire at its own offset */
static void lies_trade_amendment_message(const TradeAmendmentMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->amendment_execution_time[i]); }
  assert(wire[at + 32] == record->trade_state);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 33 + i] == record->filler_3[i]); }
}

/* what was read of Trade Amendment Message is what was written, byte for byte */
static void equal_trade_amendment_message(const TradeAmendmentMessage *read, const TradeAmendmentMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->amendment_execution_time[i] == written->amendment_execution_time[i]); }
  assert(read->trade_state == written->trade_state);
  for (size_t i = 0; i < 3; i++) { assert(read->filler_3[i] == written->filler_3[i]); }
}

/* Trade Amendment Message: written and read back, then read and written back */
static void check_trade_amendment_message(void) {
  TradeAmendmentMessage sent;
  TradeAmendmentMessage got;
  uint8_t wire[36];
  uint8_t again[36];

  any_trade_amendment_message(&sent);
  assert(encode_trade_amendment_message(&sent, wire, 0) == 36);
  lies_trade_amendment_message(&sent, wire, 0);
  assert(decode_trade_amendment_message(&got, wire, 0) == 36);
  equal_trade_amendment_message(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_amendment_message(&got, wire, 0) == 36);
  assert(encode_trade_amendment_message(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Statistics Message: 56 bytes -------------------------------------- */

/* Trade information for completed deals */
typedef struct {
  uint8_t orderbook_id[4];          /* bytes 0 to 3 */
  uint8_t last_price[8];            /* bytes 4 to 11 */
  uint8_t session;                  /* byte 12 */
  uint8_t open_price[8];            /* bytes 13 to 20 */
  uint8_t high_price[8];            /* bytes 21 to 28 */
  uint8_t low_price[8];             /* bytes 29 to 36 */
  uint8_t block_trade_turnover[8];  /* bytes 37 to 44 */
  uint8_t turnover[8];              /* bytes 45 to 52 */
  uint8_t filler_3[3];              /* bytes 53 to 55 */
} TradeStatisticsMessage;

/* any Trade Statistics Message at all: every byte one the checker chooses */
static void any_trade_statistics_message(TradeStatisticsMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_price[i] = arbitrary(); }
  record->session = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->open_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->block_trade_turnover[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->turnover[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = arbitrary(); }
}

/* Trade Statistics Message to the wire: 56 bytes from at, returning where the next byte goes */
static size_t encode_trade_statistics_message(const TradeStatisticsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orderbook_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_price[i]; }
  wire[at++] = record->session;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->open_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->block_trade_turnover[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->turnover[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->filler_3[i]; }

  return at;
}

/* Trade Statistics Message off the wire: 56 bytes from at, returning where the next byte lies */
static size_t decode_trade_statistics_message(TradeStatisticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->orderbook_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_price[i] = wire[at++]; }
  record->session = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->open_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->block_trade_turnover[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->turnover[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = wire[at++]; }

  return at;
}

/* every field of Trade Statistics Message lies on the wire at its own offset */
static void lies_trade_statistics_message(const TradeStatisticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->last_price[i]); }
  assert(wire[at + 12] == record->session);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 13 + i] == record->open_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->high_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->low_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 37 + i] == record->block_trade_turnover[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 45 + i] == record->turnover[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 53 + i] == record->filler_3[i]); }
}

/* what was read of Trade Statistics Message is what was written, byte for byte */
static void equal_trade_statistics_message(const TradeStatisticsMessage *read, const TradeStatisticsMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->orderbook_id[i] == written->orderbook_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_price[i] == written->last_price[i]); }
  assert(read->session == written->session);
  for (size_t i = 0; i < 8; i++) { assert(read->open_price[i] == written->open_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->high_price[i] == written->high_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->low_price[i] == written->low_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->block_trade_turnover[i] == written->block_trade_turnover[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->turnover[i] == written->turnover[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->filler_3[i] == written->filler_3[i]); }
}

/* Trade Statistics Message: written and read back, then read and written back */
static void check_trade_statistics_message(void) {
  TradeStatisticsMessage sent;
  TradeStatisticsMessage got;
  uint8_t wire[56];
  uint8_t again[56];

  any_trade_statistics_message(&sent);
  assert(encode_trade_statistics_message(&sent, wire, 0) == 56);
  lies_trade_statistics_message(&sent, wire, 0);
  assert(decode_trade_statistics_message(&got, wire, 0) == 56);
  equal_trade_statistics_message(&got, &sent);

  for (size_t i = 0; i < 56; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_statistics_message(&got, wire, 0) == 56);
  assert(encode_trade_statistics_message(&got, again, 0) == 56);
  for (size_t i = 0; i < 56; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_msg_header();
  check_add_order();
  check_aggregate_implied_quantity();
  check_calculated_opening_price_message();
  check_sequence_reset();
  check_disaster_recovery_signal_message();
  check_delete_order();
  check_implied_volatility_message();
  check_modify_order();
  check_open_interest_message();
  check_orderbook_clear_message();
  check_quote_request();
  check_commodity_definition();
  check_class_definition();
  check_instrument_definition();
  check_combination_definition();
  check_refresh_complete();
  check_logon();
  check_logon_response();
  check_retransmission_request();
  check_retransmission_response();
  check_market_status();
  check_instrument_status();
  check_commodity_and_class_status();
  check_vcm_trigger();
  check_thm_trigger();
  check_trade();
  check_trade_amendment_message();
  check_trade_statistics_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
