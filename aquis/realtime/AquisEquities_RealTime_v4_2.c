// aquis/realtime/AquisEquities_RealTime_v4_2.c
/*
 * Aquis Exchange Real Time Market Data Feed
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

/* ---- Order Add Message: 36 bytes --------------------------------------------- */

/* The Order Add message is published when order quantity is posted to the order book for a particular security. */
typedef struct {
  uint8_t security_id[2];    /* bytes 0 to 1 */
  uint8_t side;              /* byte 2 */
  uint8_t quantity[4];       /* bytes 3 to 6 */
  uint8_t price[8];          /* bytes 7 to 14 */
  uint8_t order_ref[4];      /* bytes 15 to 18 */
  uint8_t timestamp[8];      /* bytes 19 to 26 */
  uint8_t md_flags;          /* byte 27 */
  uint8_t pub_timestamp[8];  /* bytes 28 to 35 */
} OrderAddMessage;

/* any Order Add Message at all: every byte one the checker chooses */
static void any_order_add_message(OrderAddMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->md_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = arbitrary(); }
}

/* Order Add Message to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_order_add_message(const OrderAddMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->md_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->pub_timestamp[i]; }

  return at;
}

/* Order Add Message off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_order_add_message(OrderAddMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->md_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Order Add Message lies on the wire at its own offset */
static void lies_order_add_message(const OrderAddMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 2] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 3 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 7 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 15 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 19 + i] == record->timestamp[i]); }
  assert(wire[at + 27] == record->md_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->pub_timestamp[i]); }
}

/* what was read of Order Add Message is what was written, byte for byte */
static void equal_order_add_message(const OrderAddMessage *read, const OrderAddMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->md_flags == written->md_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->pub_timestamp[i] == written->pub_timestamp[i]); }
}

/* Order Add Message: written and read back, then read and written back */
static void check_order_add_message(void) {
  OrderAddMessage sent;
  OrderAddMessage got;
  uint8_t wire[36];
  uint8_t again[36];

  any_order_add_message(&sent);
  assert(encode_order_add_message(&sent, wire, 0) == 36);
  lies_order_add_message(&sent, wire, 0);
  assert(decode_order_add_message(&got, wire, 0) == 36);
  equal_order_add_message(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_order_add_message(&got, wire, 0) == 36);
  assert(encode_order_add_message(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Message: 23 bytes ------------------------------------------ */

/* The Order Cancel message is published when a visible order is removed from the book. */
typedef struct {
  uint8_t security_id[2];    /* bytes 0 to 1 */
  uint8_t order_ref[4];      /* bytes 2 to 5 */
  uint8_t timestamp[8];      /* bytes 6 to 13 */
  uint8_t md_flags;          /* byte 14 */
  uint8_t pub_timestamp[8];  /* bytes 15 to 22 */
} OrderCancelMessage;

/* any Order Cancel Message at all: every byte one the checker chooses */
static void any_order_cancel_message(OrderCancelMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->md_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = arbitrary(); }
}

/* Order Cancel Message to the wire: 23 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_message(const OrderCancelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->md_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->pub_timestamp[i]; }

  return at;
}

/* Order Cancel Message off the wire: 23 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_message(OrderCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->md_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Message lies on the wire at its own offset */
static void lies_order_cancel_message(const OrderCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 6 + i] == record->timestamp[i]); }
  assert(wire[at + 14] == record->md_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 15 + i] == record->pub_timestamp[i]); }
}

/* what was read of Order Cancel Message is what was written, byte for byte */
static void equal_order_cancel_message(const OrderCancelMessage *read, const OrderCancelMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->md_flags == written->md_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->pub_timestamp[i] == written->pub_timestamp[i]); }
}

/* Order Cancel Message: written and read back, then read and written back */
static void check_order_cancel_message(void) {
  OrderCancelMessage sent;
  OrderCancelMessage got;
  uint8_t wire[23];
  uint8_t again[23];

  any_order_cancel_message(&sent);
  assert(encode_order_cancel_message(&sent, wire, 0) == 23);
  lies_order_cancel_message(&sent, wire, 0);
  assert(decode_order_cancel_message(&got, wire, 0) == 23);
  equal_order_cancel_message(&got, &sent);

  for (size_t i = 0; i < 23; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_message(&got, wire, 0) == 23);
  assert(encode_order_cancel_message(&got, again, 0) == 23);
  for (size_t i = 0; i < 23; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Modify Message: 35 bytes ------------------------------------------ */

/* The Order Modify message is published when a visible order is modified by the client (change of price and/or quantity). */
typedef struct {
  uint8_t security_id[2];         /* bytes 0 to 1 */
  uint8_t remaining_quantity[4];  /* bytes 2 to 5 */
  uint8_t price[8];               /* bytes 6 to 13 */
  uint8_t order_ref[4];           /* bytes 14 to 17 */
  uint8_t timestamp[8];           /* bytes 18 to 25 */
  uint8_t md_flags;               /* byte 26 */
  uint8_t pub_timestamp[8];       /* bytes 27 to 34 */
} OrderModifyMessage;

/* any Order Modify Message at all: every byte one the checker chooses */
static void any_order_modify_message(OrderModifyMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->remaining_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->md_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = arbitrary(); }
}

/* Order Modify Message to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_order_modify_message(const OrderModifyMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->remaining_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->md_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->pub_timestamp[i]; }

  return at;
}

/* Order Modify Message off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_order_modify_message(OrderModifyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->remaining_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->md_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Order Modify Message lies on the wire at its own offset */
static void lies_order_modify_message(const OrderModifyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->remaining_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 6 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->timestamp[i]); }
  assert(wire[at + 26] == record->md_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 27 + i] == record->pub_timestamp[i]); }
}

/* what was read of Order Modify Message is what was written, byte for byte */
static void equal_order_modify_message(const OrderModifyMessage *read, const OrderModifyMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->remaining_quantity[i] == written->remaining_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->md_flags == written->md_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->pub_timestamp[i] == written->pub_timestamp[i]); }
}

/* Order Modify Message: written and read back, then read and written back */
static void check_order_modify_message(void) {
  OrderModifyMessage sent;
  OrderModifyMessage got;
  uint8_t wire[35];
  uint8_t again[35];

  any_order_modify_message(&sent);
  assert(encode_order_modify_message(&sent, wire, 0) == 35);
  lies_order_modify_message(&sent, wire, 0);
  assert(decode_order_modify_message(&got, wire, 0) == 35);
  equal_order_modify_message(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_order_modify_message(&got, wire, 0) == 35);
  assert(encode_order_modify_message(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 48 bytes ------------------------------------------------- */

/* Whenever an order trades, partially or fully, a Trade message is published. */
typedef struct {
  uint8_t security_id[2];      /* bytes 0 to 1 */
  uint8_t trade_type;          /* byte 2 */
  uint8_t traded_quantity[4];  /* bytes 3 to 6 */
  uint8_t execution_price[8];  /* bytes 7 to 14 */
  uint8_t order_ref[4];        /* bytes 15 to 18 */
  uint8_t trade_ref[4];        /* bytes 19 to 22 */
  uint8_t timestamp[8];        /* bytes 23 to 30 */
  uint8_t segment_mic[4];      /* bytes 31 to 34 */
  uint8_t binary_mmt[4];       /* bytes 35 to 38 */
  uint8_t md_flags;            /* byte 39 */
  uint8_t pub_timestamp[8];    /* bytes 40 to 47 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  record->trade_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->traded_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->execution_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->segment_mic[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = arbitrary(); }
  record->md_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = arbitrary(); }
}

/* Trade Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->trade_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->traded_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->segment_mic[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->binary_mmt[i]; }
  wire[at++] = record->md_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->pub_timestamp[i]; }

  return at;
}

/* Trade Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  record->trade_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->traded_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->segment_mic[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = wire[at++]; }
  record->md_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 2] == record->trade_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 3 + i] == record->traded_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 7 + i] == record->execution_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 15 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 19 + i] == record->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 23 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->segment_mic[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 35 + i] == record->binary_mmt[i]); }
  assert(wire[at + 39] == record->md_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->pub_timestamp[i]); }
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->trade_type == written->trade_type);
  for (size_t i = 0; i < 4; i++) { assert(read->traded_quantity[i] == written->traded_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->execution_price[i] == written->execution_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_ref[i] == written->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->segment_mic[i] == written->segment_mic[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->binary_mmt[i] == written->binary_mmt[i]); }
  assert(read->md_flags == written->md_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->pub_timestamp[i] == written->pub_timestamp[i]); }
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 48);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 48);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 48);
  assert(encode_trade_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Bust Message: 38 bytes -------------------------------------------- */

/* If a trade has been declared erroneous by Aquis then a Trade Bust message is published. */
typedef struct {
  uint8_t security_id[2];      /* bytes 0 to 1 */
  uint8_t traded_quantity[4];  /* bytes 2 to 5 */
  uint8_t execution_price[8];  /* bytes 6 to 13 */
  uint8_t trade_ref[4];        /* bytes 14 to 17 */
  uint8_t timestamp[8];        /* bytes 18 to 25 */
  uint8_t binary_mmt[4];       /* bytes 26 to 29 */
  uint8_t pub_timestamp[8];    /* bytes 30 to 37 */
} TradeBustMessage;

/* any Trade Bust Message at all: every byte one the checker chooses */
static void any_trade_bust_message(TradeBustMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->traded_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->execution_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = arbitrary(); }
}

/* Trade Bust Message to the wire: 38 bytes from at, returning where the next byte goes */
static size_t encode_trade_bust_message(const TradeBustMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->traded_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->binary_mmt[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->pub_timestamp[i]; }

  return at;
}

/* Trade Bust Message off the wire: 38 bytes from at, returning where the next byte lies */
static size_t decode_trade_bust_message(TradeBustMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->traded_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Trade Bust Message lies on the wire at its own offset */
static void lies_trade_bust_message(const TradeBustMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->traded_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 6 + i] == record->execution_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->binary_mmt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->pub_timestamp[i]); }
}

/* what was read of Trade Bust Message is what was written, byte for byte */
static void equal_trade_bust_message(const TradeBustMessage *read, const TradeBustMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->traded_quantity[i] == written->traded_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->execution_price[i] == written->execution_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_ref[i] == written->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->binary_mmt[i] == written->binary_mmt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->pub_timestamp[i] == written->pub_timestamp[i]); }
}

/* Trade Bust Message: written and read back, then read and written back */
static void check_trade_bust_message(void) {
  TradeBustMessage sent;
  TradeBustMessage got;
  uint8_t wire[38];
  uint8_t again[38];

  any_trade_bust_message(&sent);
  assert(encode_trade_bust_message(&sent, wire, 0) == 38);
  lies_trade_bust_message(&sent, wire, 0);
  assert(decode_trade_bust_message(&got, wire, 0) == 38);
  equal_trade_bust_message(&got, &sent);

  for (size_t i = 0; i < 38; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_bust_message(&got, wire, 0) == 38);
  assert(encode_trade_bust_message(&got, again, 0) == 38);
  for (size_t i = 0; i < 38; i++) { assert(again[i] == wire[i]); }
}

/* ---- Tick Table Data Message: 27 bytes --------------------------------------- */

/* A series of Tick Table Data messages are published pre-market to specify the dynamic tick tables and static ticks that apply to the securities traded on Aquis. */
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

/* ---- Security Definition Message: 69 bytes ----------------------------------- */

/* A series of Security Definition messages are published pre-market to identify the securities traded on Aquis (those relevant to the particular feed e.g. Euronext securities). */
typedef struct {
  uint8_t security_id[2];               /* bytes 0 to 1 */
  uint8_t umtf[6];                      /* bytes 2 to 7 */
  uint8_t isin[12];                     /* bytes 8 to 19 */
  uint8_t currency[3];                  /* bytes 20 to 22 */
  uint8_t mic[4];                       /* bytes 23 to 26 */
  uint8_t tick_table_id;                /* byte 27 */
  uint8_t flags[2];                     /* bytes 28 to 29 */
  uint8_t exchange_symbol[20];          /* bytes 30 to 49 */
  LotSizeComposite lot_size_composite;  /* bytes 50 to 58 */
  uint8_t timestamp[8];                 /* bytes 59 to 66 */
  uint8_t market_id[2];                 /* bytes 67 to 68 */
} SecurityDefinitionMessage;

/* any Security Definition Message at all: every byte one the checker chooses */
static void any_security_definition_message(SecurityDefinitionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->umtf[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mic[i] = arbitrary(); }
  record->tick_table_id = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->flags[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->exchange_symbol[i] = arbitrary(); }
  any_lot_size_composite(&record->lot_size_composite);
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->market_id[i] = arbitrary(); }
}

/* Security Definition Message to the wire: 69 bytes from at, returning where the next byte goes */
static size_t encode_security_definition_message(const SecurityDefinitionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->umtf[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mic[i]; }
  wire[at++] = record->tick_table_id;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->flags[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->exchange_symbol[i]; }
  at = encode_lot_size_composite(&record->lot_size_composite, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_id[i]; }

  return at;
}

/* Security Definition Message off the wire: 69 bytes from at, returning where the next byte lies */
static size_t decode_security_definition_message(SecurityDefinitionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->umtf[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mic[i] = wire[at++]; }
  record->tick_table_id = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->flags[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->exchange_symbol[i] = wire[at++]; }
  at = decode_lot_size_composite(&record->lot_size_composite, wire, at);
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->market_id[i] = wire[at++]; }

  return at;
}

/* every field of Security Definition Message lies on the wire at its own offset */
static void lies_security_definition_message(const SecurityDefinitionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->umtf[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 8 + i] == record->isin[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 20 + i] == record->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->mic[i]); }
  assert(wire[at + 27] == record->tick_table_id);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 28 + i] == record->flags[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 30 + i] == record->exchange_symbol[i]); }
  lies_lot_size_composite(&record->lot_size_composite, wire, at + 50);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 59 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 67 + i] == record->market_id[i]); }
}

/* what was read of Security Definition Message is what was written, byte for byte */
static void equal_security_definition_message(const SecurityDefinitionMessage *read, const SecurityDefinitionMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->umtf[i] == written->umtf[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mic[i] == written->mic[i]); }
  assert(read->tick_table_id == written->tick_table_id);
  for (size_t i = 0; i < 2; i++) { assert(read->flags[i] == written->flags[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->exchange_symbol[i] == written->exchange_symbol[i]); }
  equal_lot_size_composite(&read->lot_size_composite, &written->lot_size_composite);
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->market_id[i] == written->market_id[i]); }
}

/* Security Definition Message: written and read back, then read and written back */
static void check_security_definition_message(void) {
  SecurityDefinitionMessage sent;
  SecurityDefinitionMessage got;
  uint8_t wire[69];
  uint8_t again[69];

  any_security_definition_message(&sent);
  assert(encode_security_definition_message(&sent, wire, 0) == 69);
  lies_security_definition_message(&sent, wire, 0);
  assert(decode_security_definition_message(&got, wire, 0) == 69);
  equal_security_definition_message(&got, &sent);

  for (size_t i = 0; i < 69; i++) { wire[i] = arbitrary(); }
  assert(decode_security_definition_message(&got, wire, 0) == 69);
  assert(encode_security_definition_message(&got, again, 0) == 69);
  for (size_t i = 0; i < 69; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Status Message: 21 bytes --------------------------------------- */

/* The Security Status message is published when the trading status of a security changes or when there is a change to the status of the market on Aquis to which the security belongs. */
typedef struct {
  uint8_t security_id[2];    /* bytes 0 to 1 */
  uint8_t trading_status;    /* byte 2 */
  uint8_t market_flags;      /* byte 3 */
  uint8_t timestamp[8];      /* bytes 4 to 11 */
  uint8_t trading_phase;     /* byte 12 */
  uint8_t pub_timestamp[8];  /* bytes 13 to 20 */
} SecurityStatusMessage;

/* any Security Status Message at all: every byte one the checker chooses */
static void any_security_status_message(SecurityStatusMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  record->trading_status = arbitrary();
  record->market_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->trading_phase = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = arbitrary(); }
}

/* Security Status Message to the wire: 21 bytes from at, returning where the next byte goes */
static size_t encode_security_status_message(const SecurityStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->trading_status;
  wire[at++] = record->market_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->trading_phase;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->pub_timestamp[i]; }

  return at;
}

/* Security Status Message off the wire: 21 bytes from at, returning where the next byte lies */
static size_t decode_security_status_message(SecurityStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  record->trading_status = wire[at++];
  record->market_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->trading_phase = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Security Status Message lies on the wire at its own offset */
static void lies_security_status_message(const SecurityStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 2] == record->trading_status);
  assert(wire[at + 3] == record->market_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  assert(wire[at + 12] == record->trading_phase);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 13 + i] == record->pub_timestamp[i]); }
}

/* what was read of Security Status Message is what was written, byte for byte */
static void equal_security_status_message(const SecurityStatusMessage *read, const SecurityStatusMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->trading_status == written->trading_status);
  assert(read->market_flags == written->market_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->trading_phase == written->trading_phase);
  for (size_t i = 0; i < 8; i++) { assert(read->pub_timestamp[i] == written->pub_timestamp[i]); }
}

/* Security Status Message: written and read back, then read and written back */
static void check_security_status_message(void) {
  SecurityStatusMessage sent;
  SecurityStatusMessage got;
  uint8_t wire[21];
  uint8_t again[21];

  any_security_status_message(&sent);
  assert(encode_security_status_message(&sent, wire, 0) == 21);
  lies_security_status_message(&sent, wire, 0);
  assert(decode_security_status_message(&got, wire, 0) == 21);
  equal_security_status_message(&got, &sent);

  for (size_t i = 0; i < 21; i++) { wire[i] = arbitrary(); }
  assert(decode_security_status_message(&got, wire, 0) == 21);
  assert(encode_security_status_message(&got, again, 0) == 21);
  for (size_t i = 0; i < 21; i++) { assert(again[i] == wire[i]); }
}

/* ---- Aod Update Message: 30 bytes -------------------------------------------- */

/* During the AoD this message is used to publish the indicative price and indicative matched volume. */
typedef struct {
  uint8_t security_id[2];       /* bytes 0 to 1 */
  uint8_t indicative_price[8];  /* bytes 2 to 9 */
  uint8_t match_vol[4];         /* bytes 10 to 13 */
  uint8_t timestamp[8];         /* bytes 14 to 21 */
  uint8_t pub_timestamp[8];     /* bytes 22 to 29 */
} AodUpdateMessage;

/* any Aod Update Message at all: every byte one the checker chooses */
static void any_aod_update_message(AodUpdateMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->indicative_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->match_vol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = arbitrary(); }
}

/* Aod Update Message to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_aod_update_message(const AodUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->indicative_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->match_vol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->pub_timestamp[i]; }

  return at;
}

/* Aod Update Message off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_aod_update_message(AodUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->indicative_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->match_vol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->pub_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Aod Update Message lies on the wire at its own offset */
static void lies_aod_update_message(const AodUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->indicative_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->match_vol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->pub_timestamp[i]); }
}

/* what was read of Aod Update Message is what was written, byte for byte */
static void equal_aod_update_message(const AodUpdateMessage *read, const AodUpdateMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->indicative_price[i] == written->indicative_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->match_vol[i] == written->match_vol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->pub_timestamp[i] == written->pub_timestamp[i]); }
}

/* Aod Update Message: written and read back, then read and written back */
static void check_aod_update_message(void) {
  AodUpdateMessage sent;
  AodUpdateMessage got;
  uint8_t wire[30];
  uint8_t again[30];

  any_aod_update_message(&sent);
  assert(encode_aod_update_message(&sent, wire, 0) == 30);
  lies_aod_update_message(&sent, wire, 0);
  assert(decode_aod_update_message(&got, wire, 0) == 30);
  equal_aod_update_message(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_aod_update_message(&got, wire, 0) == 30);
  assert(encode_aod_update_message(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mac Update Message: 26 bytes -------------------------------------------- */

/* During the MaC this message is used to publish the indicative price from the buy and sell order totals. */
typedef struct {
  uint8_t security_id[2];       /* bytes 0 to 1 */
  uint8_t indicative_price[8];  /* bytes 2 to 9 */
  uint8_t closing_buy_qty[4];   /* bytes 10 to 13 */
  uint8_t closing_sell_qty[4];  /* bytes 14 to 17 */
  uint8_t timestamp[8];         /* bytes 18 to 25 */
} MacUpdateMessage;

/* any Mac Update Message at all: every byte one the checker chooses */
static void any_mac_update_message(MacUpdateMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->indicative_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->closing_buy_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->closing_sell_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
}

/* Mac Update Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_mac_update_message(const MacUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->indicative_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->closing_buy_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->closing_sell_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }

  return at;
}

/* Mac Update Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_mac_update_message(MacUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->indicative_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->closing_buy_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->closing_sell_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Mac Update Message lies on the wire at its own offset */
static void lies_mac_update_message(const MacUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->indicative_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->closing_buy_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->closing_sell_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->timestamp[i]); }
}

/* what was read of Mac Update Message is what was written, byte for byte */
static void equal_mac_update_message(const MacUpdateMessage *read, const MacUpdateMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->indicative_price[i] == written->indicative_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->closing_buy_qty[i] == written->closing_buy_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->closing_sell_qty[i] == written->closing_sell_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
}

/* Mac Update Message: written and read back, then read and written back */
static void check_mac_update_message(void) {
  MacUpdateMessage sent;
  MacUpdateMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_mac_update_message(&sent);
  assert(encode_mac_update_message(&sent, wire, 0) == 26);
  lies_mac_update_message(&sent, wire, 0);
  assert(decode_mac_update_message(&got, wire, 0) == 26);
  equal_mac_update_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_mac_update_message(&got, wire, 0) == 26);
  assert(encode_mac_update_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_order_add_message();
  check_order_cancel_message();
  check_order_modify_message();
  check_trade_message();
  check_trade_bust_message();
  check_tick_table_data_message();
  check_lot_size_composite();
  check_security_definition_message();
  check_security_status_message();
  check_aod_update_message();
  check_mac_update_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
