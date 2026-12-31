// aquis/realtime/AquisStockExchange_RealTime_v1_2_3.c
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

/* ---- Order Add Message: 27 bytes --------------------------------------------- */

/* The Order Add message is published when order quantity is posted to the order book for a particular security. This message is only applicable to continuous trading. */
typedef struct {
  uint8_t security_id[2];  /* bytes 0 to 1 */
  uint8_t side;            /* byte 2 */
  uint8_t quantity[4];     /* bytes 3 to 6 */
  uint8_t price[8];        /* bytes 7 to 14 */
  uint8_t order_ref[4];    /* bytes 15 to 18 */
  uint8_t timestamp[8];    /* bytes 19 to 26 */
} OrderAddMessage;

/* any Order Add Message at all: every byte one the checker chooses */
static void any_order_add_message(OrderAddMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
}

/* Order Add Message to the wire: 27 bytes from at, returning where the next byte goes */
static size_t encode_order_add_message(const OrderAddMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }

  return at;
}

/* Order Add Message off the wire: 27 bytes from at, returning where the next byte lies */
static size_t decode_order_add_message(OrderAddMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }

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
}

/* what was read of Order Add Message is what was written, byte for byte */
static void equal_order_add_message(const OrderAddMessage *read, const OrderAddMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
}

/* Order Add Message: written and read back, then read and written back */
static void check_order_add_message(void) {
  OrderAddMessage sent;
  OrderAddMessage got;
  uint8_t wire[27];
  uint8_t again[27];

  any_order_add_message(&sent);
  assert(encode_order_add_message(&sent, wire, 0) == 27);
  lies_order_add_message(&sent, wire, 0);
  assert(decode_order_add_message(&got, wire, 0) == 27);
  equal_order_add_message(&got, &sent);

  for (size_t i = 0; i < 27; i++) { wire[i] = arbitrary(); }
  assert(decode_order_add_message(&got, wire, 0) == 27);
  assert(encode_order_add_message(&got, again, 0) == 27);
  for (size_t i = 0; i < 27; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Message: 14 bytes ------------------------------------------ */

/* The Order Cancel message is published when a visible order is removed from the book. This message is only applicable to continuous trading. */
typedef struct {
  uint8_t security_id[2];  /* bytes 0 to 1 */
  uint8_t order_ref[4];    /* bytes 2 to 5 */
  uint8_t timestamp[8];    /* bytes 6 to 13 */
} OrderCancelMessage;

/* any Order Cancel Message at all: every byte one the checker chooses */
static void any_order_cancel_message(OrderCancelMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
}

/* Order Cancel Message to the wire: 14 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_message(const OrderCancelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }

  return at;
}

/* Order Cancel Message off the wire: 14 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_message(OrderCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Message lies on the wire at its own offset */
static void lies_order_cancel_message(const OrderCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 6 + i] == record->timestamp[i]); }
}

/* what was read of Order Cancel Message is what was written, byte for byte */
static void equal_order_cancel_message(const OrderCancelMessage *read, const OrderCancelMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
}

/* Order Cancel Message: written and read back, then read and written back */
static void check_order_cancel_message(void) {
  OrderCancelMessage sent;
  OrderCancelMessage got;
  uint8_t wire[14];
  uint8_t again[14];

  any_order_cancel_message(&sent);
  assert(encode_order_cancel_message(&sent, wire, 0) == 14);
  lies_order_cancel_message(&sent, wire, 0);
  assert(decode_order_cancel_message(&got, wire, 0) == 14);
  equal_order_cancel_message(&got, &sent);

  for (size_t i = 0; i < 14; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_message(&got, wire, 0) == 14);
  assert(encode_order_cancel_message(&got, again, 0) == 14);
  for (size_t i = 0; i < 14; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Modify Message: 26 bytes ------------------------------------------ */

/* The Order Modify message is published when a visible order is modified by the client (change of price and/or quantity). The order reference number remains the same on order modification. This message is only applicable to continuous trading. */
typedef struct {
  uint8_t security_id[2];         /* bytes 0 to 1 */
  uint8_t remaining_quantity[4];  /* bytes 2 to 5 */
  uint8_t price[8];               /* bytes 6 to 13 */
  uint8_t order_ref[4];           /* bytes 14 to 17 */
  uint8_t timestamp[8];           /* bytes 18 to 25 */
} OrderModifyMessage;

/* any Order Modify Message at all: every byte one the checker chooses */
static void any_order_modify_message(OrderModifyMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->remaining_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
}

/* Order Modify Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_order_modify_message(const OrderModifyMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->remaining_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }

  return at;
}

/* Order Modify Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_order_modify_message(OrderModifyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->remaining_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Order Modify Message lies on the wire at its own offset */
static void lies_order_modify_message(const OrderModifyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->remaining_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 6 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->timestamp[i]); }
}

/* what was read of Order Modify Message is what was written, byte for byte */
static void equal_order_modify_message(const OrderModifyMessage *read, const OrderModifyMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->remaining_quantity[i] == written->remaining_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
}

/* Order Modify Message: written and read back, then read and written back */
static void check_order_modify_message(void) {
  OrderModifyMessage sent;
  OrderModifyMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_order_modify_message(&sent);
  assert(encode_order_modify_message(&sent, wire, 0) == 26);
  lies_order_modify_message(&sent, wire, 0);
  assert(decode_order_modify_message(&got, wire, 0) == 26);
  equal_order_modify_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_order_modify_message(&got, wire, 0) == 26);
  assert(encode_order_modify_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Add Replace Message: 36 bytes ------------------------------------- */

/* The Quote Add/Replace message is published when a quote is available for a particular security. */
typedef struct {
  uint8_t trader_id[2];       /* bytes 0 to 1 */
  uint8_t security_id[2];     /* bytes 2 to 3 */
  uint8_t bid_quantity[4];    /* bytes 4 to 7 */
  uint8_t bid_price[8];       /* bytes 8 to 15 */
  uint8_t offer_quantity[4];  /* bytes 16 to 19 */
  uint8_t offer_price[8];     /* bytes 20 to 27 */
  uint8_t timestamp[8];       /* bytes 28 to 35 */
} QuoteAddReplaceMessage;

/* any Quote Add Replace Message at all: every byte one the checker chooses */
static void any_quote_add_replace_message(QuoteAddReplaceMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->trader_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->offer_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->offer_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
}

/* Quote Add Replace Message to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_quote_add_replace_message(const QuoteAddReplaceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trader_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->offer_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->offer_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }

  return at;
}

/* Quote Add Replace Message off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_quote_add_replace_message(QuoteAddReplaceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->trader_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->offer_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->offer_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Quote Add Replace Message lies on the wire at its own offset */
static void lies_quote_add_replace_message(const QuoteAddReplaceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->trader_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->bid_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->offer_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->offer_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->timestamp[i]); }
}

/* what was read of Quote Add Replace Message is what was written, byte for byte */
static void equal_quote_add_replace_message(const QuoteAddReplaceMessage *read, const QuoteAddReplaceMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_quantity[i] == written->bid_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_price[i] == written->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->offer_quantity[i] == written->offer_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->offer_price[i] == written->offer_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
}

/* Quote Add Replace Message: written and read back, then read and written back */
static void check_quote_add_replace_message(void) {
  QuoteAddReplaceMessage sent;
  QuoteAddReplaceMessage got;
  uint8_t wire[36];
  uint8_t again[36];

  any_quote_add_replace_message(&sent);
  assert(encode_quote_add_replace_message(&sent, wire, 0) == 36);
  lies_quote_add_replace_message(&sent, wire, 0);
  assert(decode_quote_add_replace_message(&got, wire, 0) == 36);
  equal_quote_add_replace_message(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_add_replace_message(&got, wire, 0) == 36);
  assert(encode_quote_add_replace_message(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Cancel Message: 12 bytes ------------------------------------------ */

/* The Quote Cancel message is published when a quote is removed for a particular security. The quote may have been cancelled by the trading Member or by the Aquis support team or the market may have closed. */
typedef struct {
  uint8_t trader_id[2];    /* bytes 0 to 1 */
  uint8_t security_id[2];  /* bytes 2 to 3 */
  uint8_t timestamp[8];    /* bytes 4 to 11 */
} QuoteCancelMessage;

/* any Quote Cancel Message at all: every byte one the checker chooses */
static void any_quote_cancel_message(QuoteCancelMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->trader_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
}

/* Quote Cancel Message to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_quote_cancel_message(const QuoteCancelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trader_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }

  return at;
}

/* Quote Cancel Message off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_quote_cancel_message(QuoteCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->trader_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Quote Cancel Message lies on the wire at its own offset */
static void lies_quote_cancel_message(const QuoteCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->trader_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
}

/* what was read of Quote Cancel Message is what was written, byte for byte */
static void equal_quote_cancel_message(const QuoteCancelMessage *read, const QuoteCancelMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
}

/* Quote Cancel Message: written and read back, then read and written back */
static void check_quote_cancel_message(void) {
  QuoteCancelMessage sent;
  QuoteCancelMessage got;
  uint8_t wire[12];
  uint8_t again[12];

  any_quote_cancel_message(&sent);
  assert(encode_quote_cancel_message(&sent, wire, 0) == 12);
  lies_quote_cancel_message(&sent, wire, 0);
  assert(decode_quote_cancel_message(&got, wire, 0) == 12);
  equal_quote_cancel_message(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_cancel_message(&got, wire, 0) == 12);
  assert(encode_quote_cancel_message(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 35 bytes ------------------------------------------------- */

/* Whenever an order trades, partially or fully, a Trade message is published. */
typedef struct {
  uint8_t security_id[2];      /* bytes 0 to 1 */
  uint8_t trade_type;          /* byte 2 */
  uint8_t traded_quantity[4];  /* bytes 3 to 6 */
  uint8_t execution_price[8];  /* bytes 7 to 14 */
  uint8_t order_ref[4];        /* bytes 15 to 18 */
  uint8_t trade_ref[4];        /* bytes 19 to 22 */
  uint8_t timestamp[8];        /* bytes 23 to 30 */
  uint8_t binary_mmt[4];       /* bytes 31 to 34 */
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
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = arbitrary(); }
}

/* Trade Message to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->trade_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->traded_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->binary_mmt[i]; }

  return at;
}

/* Trade Message off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  record->trade_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->traded_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = wire[at++]; }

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
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->binary_mmt[i]); }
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
  for (size_t i = 0; i < 4; i++) { assert(read->binary_mmt[i] == written->binary_mmt[i]); }
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[35];
  uint8_t again[35];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 35);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 35);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 35);
  assert(encode_trade_message(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Report Message: 39 bytes ------------------------------------------ */

/* Whenever a new trade report is submitted to AQSE, a Trade Report message is published. */
typedef struct {
  uint8_t security_id[2];         /* bytes 0 to 1 */
  uint8_t trade_type;             /* byte 2 */
  uint8_t traded_quantity[4];     /* bytes 3 to 6 */
  uint8_t execution_price[8];     /* bytes 7 to 14 */
  uint8_t trade_ref[4];           /* bytes 15 to 18 */
  uint8_t received_timestamp[8];  /* bytes 19 to 26 */
  uint8_t binary_mmt[4];          /* bytes 27 to 30 */
  uint8_t transact_time[8];       /* bytes 31 to 38 */
} TradeReportMessage;

/* any Trade Report Message at all: every byte one the checker chooses */
static void any_trade_report_message(TradeReportMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  record->trade_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->traded_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->execution_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->received_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
}

/* Trade Report Message to the wire: 39 bytes from at, returning where the next byte goes */
static size_t encode_trade_report_message(const TradeReportMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->trade_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->traded_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->received_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->binary_mmt[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }

  return at;
}

/* Trade Report Message off the wire: 39 bytes from at, returning where the next byte lies */
static size_t decode_trade_report_message(TradeReportMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  record->trade_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->traded_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->received_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }

  return at;
}

/* every field of Trade Report Message lies on the wire at its own offset */
static void lies_trade_report_message(const TradeReportMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 2] == record->trade_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 3 + i] == record->traded_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 7 + i] == record->execution_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 15 + i] == record->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 19 + i] == record->received_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 27 + i] == record->binary_mmt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 31 + i] == record->transact_time[i]); }
}

/* what was read of Trade Report Message is what was written, byte for byte */
static void equal_trade_report_message(const TradeReportMessage *read, const TradeReportMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->trade_type == written->trade_type);
  for (size_t i = 0; i < 4; i++) { assert(read->traded_quantity[i] == written->traded_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->execution_price[i] == written->execution_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_ref[i] == written->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->received_timestamp[i] == written->received_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->binary_mmt[i] == written->binary_mmt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
}

/* Trade Report Message: written and read back, then read and written back */
static void check_trade_report_message(void) {
  TradeReportMessage sent;
  TradeReportMessage got;
  uint8_t wire[39];
  uint8_t again[39];

  any_trade_report_message(&sent);
  assert(encode_trade_report_message(&sent, wire, 0) == 39);
  lies_trade_report_message(&sent, wire, 0);
  assert(decode_trade_report_message(&got, wire, 0) == 39);
  equal_trade_report_message(&got, &sent);

  for (size_t i = 0; i < 39; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_report_message(&got, wire, 0) == 39);
  assert(encode_trade_report_message(&got, again, 0) == 39);
  for (size_t i = 0; i < 39; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Report Modify Message: 51 bytes ----------------------------------- */

/* Whenever a previously published trade report is modified, a Trade Report Modify message is published. Members can modify trades for up to five business days from the day on which the trade was reported. */
typedef struct {
  uint8_t security_id[2];         /* bytes 0 to 1 */
  uint8_t trade_type;             /* byte 2 */
  uint8_t traded_quantity[4];     /* bytes 3 to 6 */
  uint8_t execution_price[8];     /* bytes 7 to 14 */
  uint8_t trade_ref[4];           /* bytes 15 to 18 */
  uint8_t received_timestamp[8];  /* bytes 19 to 26 */
  uint8_t binary_mmt[4];          /* bytes 27 to 30 */
  uint8_t transact_time[8];       /* bytes 31 to 38 */
  uint8_t orig_trade_ref[4];      /* bytes 39 to 42 */
  uint8_t orig_timestamp[8];      /* bytes 43 to 50 */
} TradeReportModifyMessage;

/* any Trade Report Modify Message at all: every byte one the checker chooses */
static void any_trade_report_modify_message(TradeReportModifyMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  record->trade_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->traded_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->execution_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->received_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->orig_trade_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_timestamp[i] = arbitrary(); }
}

/* Trade Report Modify Message to the wire: 51 bytes from at, returning where the next byte goes */
static size_t encode_trade_report_modify_message(const TradeReportModifyMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->trade_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->traded_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->received_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->binary_mmt[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orig_trade_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_timestamp[i]; }

  return at;
}

/* Trade Report Modify Message off the wire: 51 bytes from at, returning where the next byte lies */
static size_t decode_trade_report_modify_message(TradeReportModifyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  record->trade_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->traded_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->received_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->orig_trade_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Trade Report Modify Message lies on the wire at its own offset */
static void lies_trade_report_modify_message(const TradeReportModifyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 2] == record->trade_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 3 + i] == record->traded_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 7 + i] == record->execution_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 15 + i] == record->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 19 + i] == record->received_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 27 + i] == record->binary_mmt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 31 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 39 + i] == record->orig_trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 43 + i] == record->orig_timestamp[i]); }
}

/* what was read of Trade Report Modify Message is what was written, byte for byte */
static void equal_trade_report_modify_message(const TradeReportModifyMessage *read, const TradeReportModifyMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->trade_type == written->trade_type);
  for (size_t i = 0; i < 4; i++) { assert(read->traded_quantity[i] == written->traded_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->execution_price[i] == written->execution_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_ref[i] == written->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->received_timestamp[i] == written->received_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->binary_mmt[i] == written->binary_mmt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->orig_trade_ref[i] == written->orig_trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_timestamp[i] == written->orig_timestamp[i]); }
}

/* Trade Report Modify Message: written and read back, then read and written back */
static void check_trade_report_modify_message(void) {
  TradeReportModifyMessage sent;
  TradeReportModifyMessage got;
  uint8_t wire[51];
  uint8_t again[51];

  any_trade_report_modify_message(&sent);
  assert(encode_trade_report_modify_message(&sent, wire, 0) == 51);
  lies_trade_report_modify_message(&sent, wire, 0);
  assert(decode_trade_report_modify_message(&got, wire, 0) == 51);
  equal_trade_report_modify_message(&got, &sent);

  for (size_t i = 0; i < 51; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_report_modify_message(&got, wire, 0) == 51);
  assert(encode_trade_report_modify_message(&got, again, 0) == 51);
  for (size_t i = 0; i < 51; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Report Cancel Message: 59 bytes ----------------------------------- */

/* Whenever a previously published trade report is cancelled, a Trade Report Cancel message is published. Members can cancel trades for up to five business days from the day on which the trade was reported. */
typedef struct {
  uint8_t orig_security_id[2];    /* bytes 0 to 1 */
  uint8_t orig_trade_type;        /* byte 2 */
  uint8_t orig_quantity[4];       /* bytes 3 to 6 */
  uint8_t orig_price[8];          /* bytes 7 to 14 */
  uint8_t trade_ref[4];           /* bytes 15 to 18 */
  uint8_t received_timestamp[8];  /* bytes 19 to 26 */
  uint8_t binary_mmt[4];          /* bytes 27 to 30 */
  uint8_t transact_time[8];       /* bytes 31 to 38 */
  uint8_t orig_trade_ref[4];      /* bytes 39 to 42 */
  uint8_t orig_timestamp[8];      /* bytes 43 to 50 */
  uint8_t orig_transact_time[8];  /* bytes 51 to 58 */
} TradeReportCancelMessage;

/* any Trade Report Cancel Message at all: every byte one the checker chooses */
static void any_trade_report_cancel_message(TradeReportCancelMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->orig_security_id[i] = arbitrary(); }
  record->orig_trade_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->orig_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->received_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->orig_trade_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_transact_time[i] = arbitrary(); }
}

/* Trade Report Cancel Message to the wire: 59 bytes from at, returning where the next byte goes */
static size_t encode_trade_report_cancel_message(const TradeReportCancelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->orig_security_id[i]; }
  wire[at++] = record->orig_trade_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orig_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->received_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->binary_mmt[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orig_trade_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_transact_time[i]; }

  return at;
}

/* Trade Report Cancel Message off the wire: 59 bytes from at, returning where the next byte lies */
static size_t decode_trade_report_cancel_message(TradeReportCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->orig_security_id[i] = wire[at++]; }
  record->orig_trade_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->orig_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->received_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->orig_trade_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_transact_time[i] = wire[at++]; }

  return at;
}

/* every field of Trade Report Cancel Message lies on the wire at its own offset */
static void lies_trade_report_cancel_message(const TradeReportCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->orig_security_id[i]); }
  assert(wire[at + 2] == record->orig_trade_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 3 + i] == record->orig_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 7 + i] == record->orig_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 15 + i] == record->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 19 + i] == record->received_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 27 + i] == record->binary_mmt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 31 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 39 + i] == record->orig_trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 43 + i] == record->orig_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 51 + i] == record->orig_transact_time[i]); }
}

/* what was read of Trade Report Cancel Message is what was written, byte for byte */
static void equal_trade_report_cancel_message(const TradeReportCancelMessage *read, const TradeReportCancelMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->orig_security_id[i] == written->orig_security_id[i]); }
  assert(read->orig_trade_type == written->orig_trade_type);
  for (size_t i = 0; i < 4; i++) { assert(read->orig_quantity[i] == written->orig_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_price[i] == written->orig_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_ref[i] == written->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->received_timestamp[i] == written->received_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->binary_mmt[i] == written->binary_mmt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->orig_trade_ref[i] == written->orig_trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_timestamp[i] == written->orig_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_transact_time[i] == written->orig_transact_time[i]); }
}

/* Trade Report Cancel Message: written and read back, then read and written back */
static void check_trade_report_cancel_message(void) {
  TradeReportCancelMessage sent;
  TradeReportCancelMessage got;
  uint8_t wire[59];
  uint8_t again[59];

  any_trade_report_cancel_message(&sent);
  assert(encode_trade_report_cancel_message(&sent, wire, 0) == 59);
  lies_trade_report_cancel_message(&sent, wire, 0);
  assert(decode_trade_report_cancel_message(&got, wire, 0) == 59);
  equal_trade_report_cancel_message(&got, &sent);

  for (size_t i = 0; i < 59; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_report_cancel_message(&got, wire, 0) == 59);
  assert(encode_trade_report_cancel_message(&got, again, 0) == 59);
  for (size_t i = 0; i < 59; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Bust Message: 30 bytes -------------------------------------------- */

/* If a trade has been declared erroneous by AQSE then a Trade Bust message is published. This message is only applicable to order generated trades. */
typedef struct {
  uint8_t security_id[2];      /* bytes 0 to 1 */
  uint8_t traded_quantity[4];  /* bytes 2 to 5 */
  uint8_t execution_price[8];  /* bytes 6 to 13 */
  uint8_t trade_ref[4];        /* bytes 14 to 17 */
  uint8_t timestamp[8];        /* bytes 18 to 25 */
  uint8_t binary_mmt[4];       /* bytes 26 to 29 */
} TradeBustMessage;

/* any Trade Bust Message at all: every byte one the checker chooses */
static void any_trade_bust_message(TradeBustMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->traded_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->execution_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = arbitrary(); }
}

/* Trade Bust Message to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_trade_bust_message(const TradeBustMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->traded_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->binary_mmt[i]; }

  return at;
}

/* Trade Bust Message off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_trade_bust_message(TradeBustMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->traded_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->binary_mmt[i] = wire[at++]; }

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
}

/* what was read of Trade Bust Message is what was written, byte for byte */
static void equal_trade_bust_message(const TradeBustMessage *read, const TradeBustMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->traded_quantity[i] == written->traded_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->execution_price[i] == written->execution_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_ref[i] == written->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->binary_mmt[i] == written->binary_mmt[i]); }
}

/* Trade Bust Message: written and read back, then read and written back */
static void check_trade_bust_message(void) {
  TradeBustMessage sent;
  TradeBustMessage got;
  uint8_t wire[30];
  uint8_t again[30];

  any_trade_bust_message(&sent);
  assert(encode_trade_bust_message(&sent, wire, 0) == 30);
  lies_trade_bust_message(&sent, wire, 0);
  assert(decode_trade_bust_message(&got, wire, 0) == 30);
  equal_trade_bust_message(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_bust_message(&got, wire, 0) == 30);
  assert(encode_trade_bust_message(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Statistics Message: 19 bytes ----------------------------------- */

/* The Security Statistics message is published to disseminate the opening and closing prices of a security. */
typedef struct {
  uint8_t security_id[2];       /* bytes 0 to 1 */
  uint8_t statistics_price[8];  /* bytes 2 to 9 */
  uint8_t price_type;           /* byte 10 */
  uint8_t timestamp[8];         /* bytes 11 to 18 */
} SecurityStatisticsMessage;

/* any Security Statistics Message at all: every byte one the checker chooses */
static void any_security_statistics_message(SecurityStatisticsMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->statistics_price[i] = arbitrary(); }
  record->price_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
}

/* Security Statistics Message to the wire: 19 bytes from at, returning where the next byte goes */
static size_t encode_security_statistics_message(const SecurityStatisticsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->statistics_price[i]; }
  wire[at++] = record->price_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }

  return at;
}

/* Security Statistics Message off the wire: 19 bytes from at, returning where the next byte lies */
static size_t decode_security_statistics_message(SecurityStatisticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->statistics_price[i] = wire[at++]; }
  record->price_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Security Statistics Message lies on the wire at its own offset */
static void lies_security_statistics_message(const SecurityStatisticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->statistics_price[i]); }
  assert(wire[at + 10] == record->price_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 11 + i] == record->timestamp[i]); }
}

/* what was read of Security Statistics Message is what was written, byte for byte */
static void equal_security_statistics_message(const SecurityStatisticsMessage *read, const SecurityStatisticsMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->statistics_price[i] == written->statistics_price[i]); }
  assert(read->price_type == written->price_type);
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
}

/* Security Statistics Message: written and read back, then read and written back */
static void check_security_statistics_message(void) {
  SecurityStatisticsMessage sent;
  SecurityStatisticsMessage got;
  uint8_t wire[19];
  uint8_t again[19];

  any_security_statistics_message(&sent);
  assert(encode_security_statistics_message(&sent, wire, 0) == 19);
  lies_security_statistics_message(&sent, wire, 0);
  assert(decode_security_statistics_message(&got, wire, 0) == 19);
  equal_security_statistics_message(&got, &sent);

  for (size_t i = 0; i < 19; i++) { wire[i] = arbitrary(); }
  assert(decode_security_statistics_message(&got, wire, 0) == 19);
  assert(encode_security_statistics_message(&got, again, 0) == 19);
  for (size_t i = 0; i < 19; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trader Definition Message: 18 bytes ------------------------------------- */

/* A series of Trader Definition messages are published pre-market to identify the quote originators. */
typedef struct {
  uint8_t trader_id[2];   /* bytes 0 to 1 */
  uint8_t sender_id[16];  /* bytes 2 to 17 */
} TraderDefinitionMessage;

/* any Trader Definition Message at all: every byte one the checker chooses */
static void any_trader_definition_message(TraderDefinitionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->trader_id[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->sender_id[i] = arbitrary(); }
}

/* Trader Definition Message to the wire: 18 bytes from at, returning where the next byte goes */
static size_t encode_trader_definition_message(const TraderDefinitionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trader_id[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->sender_id[i]; }

  return at;
}

/* Trader Definition Message off the wire: 18 bytes from at, returning where the next byte lies */
static size_t decode_trader_definition_message(TraderDefinitionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->trader_id[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->sender_id[i] = wire[at++]; }

  return at;
}

/* every field of Trader Definition Message lies on the wire at its own offset */
static void lies_trader_definition_message(const TraderDefinitionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->trader_id[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 2 + i] == record->sender_id[i]); }
}

/* what was read of Trader Definition Message is what was written, byte for byte */
static void equal_trader_definition_message(const TraderDefinitionMessage *read, const TraderDefinitionMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
}

/* Trader Definition Message: written and read back, then read and written back */
static void check_trader_definition_message(void) {
  TraderDefinitionMessage sent;
  TraderDefinitionMessage got;
  uint8_t wire[18];
  uint8_t again[18];

  any_trader_definition_message(&sent);
  assert(encode_trader_definition_message(&sent, wire, 0) == 18);
  lies_trader_definition_message(&sent, wire, 0);
  assert(decode_trader_definition_message(&got, wire, 0) == 18);
  equal_trader_definition_message(&got, &sent);

  for (size_t i = 0; i < 18; i++) { wire[i] = arbitrary(); }
  assert(decode_trader_definition_message(&got, wire, 0) == 18);
  assert(encode_trader_definition_message(&got, again, 0) == 18);
  for (size_t i = 0; i < 18; i++) { assert(again[i] == wire[i]); }
}

/* ---- Tick Table Data Message: 27 bytes --------------------------------------- */

/* A series of Tick Table Data messages are published pre-market to specify the dynamic tick tables and static ticks that apply to the securities traded on AQSE. */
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

/* ---- Security Definition Message: 28 bytes ----------------------------------- */

/* A series of Security Definition messages are published pre-market to identify the securities traded on AQSE (those relevant to the particular feed e.g. Euronext securities). */
typedef struct {
  uint8_t security_id[2];  /* bytes 0 to 1 */
  uint8_t umtf[6];         /* bytes 2 to 7 */
  uint8_t isin[12];        /* bytes 8 to 19 */
  uint8_t currency[3];     /* bytes 20 to 22 */
  uint8_t mic[4];          /* bytes 23 to 26 */
  uint8_t tick_table_id;   /* byte 27 */
} SecurityDefinitionMessage;

/* any Security Definition Message at all: every byte one the checker chooses */
static void any_security_definition_message(SecurityDefinitionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->umtf[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mic[i] = arbitrary(); }
  record->tick_table_id = arbitrary();
}

/* Security Definition Message to the wire: 28 bytes from at, returning where the next byte goes */
static size_t encode_security_definition_message(const SecurityDefinitionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->umtf[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mic[i]; }
  wire[at++] = record->tick_table_id;

  return at;
}

/* Security Definition Message off the wire: 28 bytes from at, returning where the next byte lies */
static size_t decode_security_definition_message(SecurityDefinitionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->umtf[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mic[i] = wire[at++]; }
  record->tick_table_id = wire[at++];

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
}

/* what was read of Security Definition Message is what was written, byte for byte */
static void equal_security_definition_message(const SecurityDefinitionMessage *read, const SecurityDefinitionMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->umtf[i] == written->umtf[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mic[i] == written->mic[i]); }
  assert(read->tick_table_id == written->tick_table_id);
}

/* Security Definition Message: written and read back, then read and written back */
static void check_security_definition_message(void) {
  SecurityDefinitionMessage sent;
  SecurityDefinitionMessage got;
  uint8_t wire[28];
  uint8_t again[28];

  any_security_definition_message(&sent);
  assert(encode_security_definition_message(&sent, wire, 0) == 28);
  lies_security_definition_message(&sent, wire, 0);
  assert(decode_security_definition_message(&got, wire, 0) == 28);
  equal_security_definition_message(&got, &sent);

  for (size_t i = 0; i < 28; i++) { wire[i] = arbitrary(); }
  assert(decode_security_definition_message(&got, wire, 0) == 28);
  assert(encode_security_definition_message(&got, again, 0) == 28);
  for (size_t i = 0; i < 28; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Status Message: 12 bytes --------------------------------------- */

/* The Security Status message is published when the trading status of a security changes or when there is a change to the status of the market on AQSE to which the security belongs. */
typedef struct {
  uint8_t security_id[2];  /* bytes 0 to 1 */
  uint8_t trading_status;  /* byte 2 */
  uint8_t market_flags;    /* byte 3 */
  uint8_t timestamp[8];    /* bytes 4 to 11 */
} SecurityStatusMessage;

/* any Security Status Message at all: every byte one the checker chooses */
static void any_security_status_message(SecurityStatusMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  record->trading_status = arbitrary();
  record->market_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
}

/* Security Status Message to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_security_status_message(const SecurityStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->trading_status;
  wire[at++] = record->market_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }

  return at;
}

/* Security Status Message off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_security_status_message(SecurityStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  record->trading_status = wire[at++];
  record->market_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Security Status Message lies on the wire at its own offset */
static void lies_security_status_message(const SecurityStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 2] == record->trading_status);
  assert(wire[at + 3] == record->market_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
}

/* what was read of Security Status Message is what was written, byte for byte */
static void equal_security_status_message(const SecurityStatusMessage *read, const SecurityStatusMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->trading_status == written->trading_status);
  assert(read->market_flags == written->market_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
}

/* Security Status Message: written and read back, then read and written back */
static void check_security_status_message(void) {
  SecurityStatusMessage sent;
  SecurityStatusMessage got;
  uint8_t wire[12];
  uint8_t again[12];

  any_security_status_message(&sent);
  assert(encode_security_status_message(&sent, wire, 0) == 12);
  lies_security_status_message(&sent, wire, 0);
  assert(decode_security_status_message(&got, wire, 0) == 12);
  equal_security_status_message(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_security_status_message(&got, wire, 0) == 12);
  assert(encode_security_status_message(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Aod Update Message: 22 bytes -------------------------------------------- */

/* During the AoD this message is used to publish the indicative price and indicative matched volume. The first AoD update message signals the start of an auction. */
typedef struct {
  uint8_t security_id[2];       /* bytes 0 to 1 */
  uint8_t indicative_price[8];  /* bytes 2 to 9 */
  uint8_t match_vol[4];         /* bytes 10 to 13 */
  uint8_t timestamp[8];         /* bytes 14 to 21 */
} AodUpdateMessage;

/* any Aod Update Message at all: every byte one the checker chooses */
static void any_aod_update_message(AodUpdateMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->indicative_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->match_vol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
}

/* Aod Update Message to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_aod_update_message(const AodUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->indicative_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->match_vol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }

  return at;
}

/* Aod Update Message off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_aod_update_message(AodUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->indicative_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->match_vol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Aod Update Message lies on the wire at its own offset */
static void lies_aod_update_message(const AodUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->indicative_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->match_vol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->timestamp[i]); }
}

/* what was read of Aod Update Message is what was written, byte for byte */
static void equal_aod_update_message(const AodUpdateMessage *read, const AodUpdateMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->indicative_price[i] == written->indicative_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->match_vol[i] == written->match_vol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
}

/* Aod Update Message: written and read back, then read and written back */
static void check_aod_update_message(void) {
  AodUpdateMessage sent;
  AodUpdateMessage got;
  uint8_t wire[22];
  uint8_t again[22];

  any_aod_update_message(&sent);
  assert(encode_aod_update_message(&sent, wire, 0) == 22);
  lies_aod_update_message(&sent, wire, 0);
  assert(decode_aod_update_message(&got, wire, 0) == 22);
  equal_aod_update_message(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_aod_update_message(&got, wire, 0) == 22);
  assert(encode_aod_update_message(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_order_add_message();
  check_order_cancel_message();
  check_order_modify_message();
  check_quote_add_replace_message();
  check_quote_cancel_message();
  check_trade_message();
  check_trade_report_message();
  check_trade_report_modify_message();
  check_trade_report_cancel_message();
  check_trade_bust_message();
  check_security_statistics_message();
  check_trader_definition_message();
  check_tick_table_data_message();
  check_security_definition_message();
  check_security_status_message();
  check_aod_update_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
