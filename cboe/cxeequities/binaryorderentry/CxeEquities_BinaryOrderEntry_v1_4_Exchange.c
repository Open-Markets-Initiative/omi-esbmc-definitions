// cboe/cxeequities/binaryorderentry/CxeEquities_BinaryOrderEntry_v1_4_Exchange.c
/*
 * Chicago Board Options Exchange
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

/* ---- Exchange Message Header: 12 bytes --------------------------------------- */

/* Message header of a packet sent by the exchange */
typedef struct {
  uint8_t start_of_message[2];       /* bytes 0 to 1 */
  uint8_t message_length[2];         /* bytes 2 to 3 */
  uint8_t exchange_message_type[2];  /* bytes 4 to 5 */
  uint8_t matching_unit;             /* byte 6 */
  uint8_t reserved_field;            /* byte 7 */
  uint8_t sequence_number[4];        /* bytes 8 to 11 */
} ExchangeMessageHeader;

/* any Exchange Message Header at all: every byte one the checker chooses */
static void any_exchange_message_header(ExchangeMessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->start_of_message[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->exchange_message_type[i] = arbitrary(); }
  record->matching_unit = arbitrary();
  record->reserved_field = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
}

/* Exchange Message Header to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_exchange_message_header(const ExchangeMessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->start_of_message[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->exchange_message_type[i]; }
  wire[at++] = record->matching_unit;
  wire[at++] = record->reserved_field;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }

  return at;
}

/* Exchange Message Header off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_exchange_message_header(ExchangeMessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->start_of_message[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->exchange_message_type[i] = wire[at++]; }
  record->matching_unit = wire[at++];
  record->reserved_field = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Exchange Message Header lies on the wire at its own offset */
static void lies_exchange_message_header(const ExchangeMessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->start_of_message[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->exchange_message_type[i]); }
  assert(wire[at + 6] == record->matching_unit);
  assert(wire[at + 7] == record->reserved_field);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->sequence_number[i]); }
}

/* what was read of Exchange Message Header is what was written, byte for byte */
static void equal_exchange_message_header(const ExchangeMessageHeader *read, const ExchangeMessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->start_of_message[i] == written->start_of_message[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->exchange_message_type[i] == written->exchange_message_type[i]); }
  assert(read->matching_unit == written->matching_unit);
  assert(read->reserved_field == written->reserved_field);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
}

/* Exchange Message Header: written and read back, then read and written back */
static void check_exchange_message_header(void) {
  ExchangeMessageHeader sent;
  ExchangeMessageHeader got;
  uint8_t wire[12];
  uint8_t again[12];

  any_exchange_message_header(&sent);
  assert(encode_exchange_message_header(&sent, wire, 0) == 12);
  lies_exchange_message_header(&sent, wire, 0);
  assert(decode_exchange_message_header(&got, wire, 0) == 12);
  equal_exchange_message_header(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_exchange_message_header(&got, wire, 0) == 12);
  assert(encode_exchange_message_header(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logout Response Message: 61 bytes --------------------------------------- */

/* A Logout Response is usually sent in response to a Logout Request */
typedef struct {
  uint8_t logout_reason;           /* byte 0 */
  uint8_t logout_reason_text[60];  /* bytes 1 to 60 */
} LogoutResponseMessage;

/* any Logout Response Message at all: every byte one the checker chooses */
static void any_logout_response_message(LogoutResponseMessage *record) {
  record->logout_reason = arbitrary();
  for (size_t i = 0; i < 60; i++) { record->logout_reason_text[i] = arbitrary(); }
}

/* Logout Response Message to the wire: 61 bytes from at, returning where the next byte goes */
static size_t encode_logout_response_message(const LogoutResponseMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->logout_reason;
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->logout_reason_text[i]; }

  return at;
}

/* Logout Response Message off the wire: 61 bytes from at, returning where the next byte lies */
static size_t decode_logout_response_message(LogoutResponseMessage *record, const uint8_t *wire, size_t at) {
  record->logout_reason = wire[at++];
  for (size_t i = 0; i < 60; i++) { record->logout_reason_text[i] = wire[at++]; }

  return at;
}

/* every field of Logout Response Message lies on the wire at its own offset */
static void lies_logout_response_message(const LogoutResponseMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->logout_reason);
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 1 + i] == record->logout_reason_text[i]); }
}

/* what was read of Logout Response Message is what was written, byte for byte */
static void equal_logout_response_message(const LogoutResponseMessage *read, const LogoutResponseMessage *written) {
  assert(read->logout_reason == written->logout_reason);
  for (size_t i = 0; i < 60; i++) { assert(read->logout_reason_text[i] == written->logout_reason_text[i]); }
}

/* Logout Response Message: written and read back, then read and written back */
static void check_logout_response_message(void) {
  LogoutResponseMessage sent;
  LogoutResponseMessage got;
  uint8_t wire[61];
  uint8_t again[61];

  any_logout_response_message(&sent);
  assert(encode_logout_response_message(&sent, wire, 0) == 61);
  lies_logout_response_message(&sent, wire, 0);
  assert(decode_logout_response_message(&got, wire, 0) == 61);
  equal_logout_response_message(&got, &sent);

  for (size_t i = 0; i < 61; i++) { wire[i] = arbitrary(); }
  assert(decode_logout_response_message(&got, wire, 0) == 61);
  assert(encode_logout_response_message(&got, again, 0) == 61);
  for (size_t i = 0; i < 61; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Acknowledgement Eu Equities V 1: 90 bytes ------------------------- */

/* Confirms that a new order has been accepted, or that a GTC or GTD order was carried from a previous day */
typedef struct {
  uint8_t in_flight[2];              /* bytes 0 to 1 */
  uint8_t transaction_time[8];       /* bytes 2 to 9 */
  uint8_t order_id[8];               /* bytes 10 to 17 */
  uint8_t clearing_firm[4];          /* bytes 18 to 21 */
  uint8_t clearing_account[4];       /* bytes 22 to 25 */
  uint8_t cl_ord_id[20];             /* bytes 26 to 45 */
  uint8_t symbol[8];                 /* bytes 46 to 53 */
  uint8_t order_qty[4];              /* bytes 54 to 57 */
  uint8_t price[8];                  /* bytes 58 to 65 */
  uint8_t display_price[8];          /* bytes 66 to 73 */
  uint8_t working_price[8];          /* bytes 74 to 81 */
  uint8_t leaves_qty[4];             /* bytes 82 to 85 */
  uint8_t side;                      /* byte 86 */
  uint8_t ord_type;                  /* byte 87 */
  uint8_t base_liquidity_indicator;  /* byte 88 */
  uint8_t sub_liquidity_indicator;   /* byte 89 */
} OrderAcknowledgementEuEquitiesV1;

/* any Order Acknowledgement Eu Equities V 1 at all: every byte one the checker chooses */
static void any_order_acknowledgement_eu_equities_v1(OrderAcknowledgementEuEquitiesV1 *record) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_account[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->display_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->working_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = arbitrary(); }
  record->side = arbitrary();
  record->ord_type = arbitrary();
  record->base_liquidity_indicator = arbitrary();
  record->sub_liquidity_indicator = arbitrary();
}

/* Order Acknowledgement Eu Equities V 1 to the wire: 90 bytes from at, returning where the next byte goes */
static size_t encode_order_acknowledgement_eu_equities_v1(const OrderAcknowledgementEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->in_flight[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_account[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->display_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->working_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_qty[i]; }
  wire[at++] = record->side;
  wire[at++] = record->ord_type;
  wire[at++] = record->base_liquidity_indicator;
  wire[at++] = record->sub_liquidity_indicator;

  return at;
}

/* Order Acknowledgement Eu Equities V 1 off the wire: 90 bytes from at, returning where the next byte lies */
static size_t decode_order_acknowledgement_eu_equities_v1(OrderAcknowledgementEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_account[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->display_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->working_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = wire[at++]; }
  record->side = wire[at++];
  record->ord_type = wire[at++];
  record->base_liquidity_indicator = wire[at++];
  record->sub_liquidity_indicator = wire[at++];

  return at;
}

/* every field of Order Acknowledgement Eu Equities V 1 lies on the wire at its own offset */
static void lies_order_acknowledgement_eu_equities_v1(const OrderAcknowledgementEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->clearing_account[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 26 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 54 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 58 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 66 + i] == record->display_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 74 + i] == record->working_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 82 + i] == record->leaves_qty[i]); }
  assert(wire[at + 86] == record->side);
  assert(wire[at + 87] == record->ord_type);
  assert(wire[at + 88] == record->base_liquidity_indicator);
  assert(wire[at + 89] == record->sub_liquidity_indicator);
}

/* what was read of Order Acknowledgement Eu Equities V 1 is what was written, byte for byte */
static void equal_order_acknowledgement_eu_equities_v1(const OrderAcknowledgementEuEquitiesV1 *read, const OrderAcknowledgementEuEquitiesV1 *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->in_flight[i] == written->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_account[i] == written->clearing_account[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->display_price[i] == written->display_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->working_price[i] == written->working_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
  assert(read->side == written->side);
  assert(read->ord_type == written->ord_type);
  assert(read->base_liquidity_indicator == written->base_liquidity_indicator);
  assert(read->sub_liquidity_indicator == written->sub_liquidity_indicator);
}

/* Order Acknowledgement Eu Equities V 1: written and read back, then read and written back */
static void check_order_acknowledgement_eu_equities_v1(void) {
  OrderAcknowledgementEuEquitiesV1 sent;
  OrderAcknowledgementEuEquitiesV1 got;
  uint8_t wire[90];
  uint8_t again[90];

  any_order_acknowledgement_eu_equities_v1(&sent);
  assert(encode_order_acknowledgement_eu_equities_v1(&sent, wire, 0) == 90);
  lies_order_acknowledgement_eu_equities_v1(&sent, wire, 0);
  assert(decode_order_acknowledgement_eu_equities_v1(&got, wire, 0) == 90);
  equal_order_acknowledgement_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 90; i++) { wire[i] = arbitrary(); }
  assert(decode_order_acknowledgement_eu_equities_v1(&got, wire, 0) == 90);
  assert(encode_order_acknowledgement_eu_equities_v1(&got, again, 0) == 90);
  for (size_t i = 0; i < 90; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Rejected Eu Equities V 1: 95 bytes -------------------------------- */

/* Sent when a new order is rejected */
typedef struct {
  uint8_t in_flight[2];         /* bytes 0 to 1 */
  uint8_t transaction_time[8];  /* bytes 2 to 9 */
  uint8_t clearing_firm[4];     /* bytes 10 to 13 */
  uint8_t cl_ord_id[20];        /* bytes 14 to 33 */
  uint8_t order_reject_reason;  /* byte 34 */
  uint8_t text[60];             /* bytes 35 to 94 */
} OrderRejectedEuEquitiesV1;

/* any Order Rejected Eu Equities V 1 at all: every byte one the checker chooses */
static void any_order_rejected_eu_equities_v1(OrderRejectedEuEquitiesV1 *record) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  record->order_reject_reason = arbitrary();
  for (size_t i = 0; i < 60; i++) { record->text[i] = arbitrary(); }
}

/* Order Rejected Eu Equities V 1 to the wire: 95 bytes from at, returning where the next byte goes */
static size_t encode_order_rejected_eu_equities_v1(const OrderRejectedEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->in_flight[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  wire[at++] = record->order_reject_reason;
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->text[i]; }

  return at;
}

/* Order Rejected Eu Equities V 1 off the wire: 95 bytes from at, returning where the next byte lies */
static size_t decode_order_rejected_eu_equities_v1(OrderRejectedEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  record->order_reject_reason = wire[at++];
  for (size_t i = 0; i < 60; i++) { record->text[i] = wire[at++]; }

  return at;
}

/* every field of Order Rejected Eu Equities V 1 lies on the wire at its own offset */
static void lies_order_rejected_eu_equities_v1(const OrderRejectedEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 14 + i] == record->cl_ord_id[i]); }
  assert(wire[at + 34] == record->order_reject_reason);
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 35 + i] == record->text[i]); }
}

/* what was read of Order Rejected Eu Equities V 1 is what was written, byte for byte */
static void equal_order_rejected_eu_equities_v1(const OrderRejectedEuEquitiesV1 *read, const OrderRejectedEuEquitiesV1 *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->in_flight[i] == written->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  assert(read->order_reject_reason == written->order_reject_reason);
  for (size_t i = 0; i < 60; i++) { assert(read->text[i] == written->text[i]); }
}

/* Order Rejected Eu Equities V 1: written and read back, then read and written back */
static void check_order_rejected_eu_equities_v1(void) {
  OrderRejectedEuEquitiesV1 sent;
  OrderRejectedEuEquitiesV1 got;
  uint8_t wire[95];
  uint8_t again[95];

  any_order_rejected_eu_equities_v1(&sent);
  assert(encode_order_rejected_eu_equities_v1(&sent, wire, 0) == 95);
  lies_order_rejected_eu_equities_v1(&sent, wire, 0);
  assert(decode_order_rejected_eu_equities_v1(&got, wire, 0) == 95);
  equal_order_rejected_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 95; i++) { wire[i] = arbitrary(); }
  assert(decode_order_rejected_eu_equities_v1(&got, wire, 0) == 95);
  assert(encode_order_rejected_eu_equities_v1(&got, again, 0) == 95);
  for (size_t i = 0; i < 95; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancelled Eu Equities V 1: 35 bytes ------------------------------- */

/* Confirms that an order has been cancelled, solicited or unsolicited */
typedef struct {
  uint8_t in_flight[2];         /* bytes 0 to 1 */
  uint8_t transaction_time[8];  /* bytes 2 to 9 */
  uint8_t clearing_firm[4];     /* bytes 10 to 13 */
  uint8_t cl_ord_id[20];        /* bytes 14 to 33 */
  uint8_t cancel_reason;        /* byte 34 */
} OrderCancelledEuEquitiesV1;

/* any Order Cancelled Eu Equities V 1 at all: every byte one the checker chooses */
static void any_order_cancelled_eu_equities_v1(OrderCancelledEuEquitiesV1 *record) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  record->cancel_reason = arbitrary();
}

/* Order Cancelled Eu Equities V 1 to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_order_cancelled_eu_equities_v1(const OrderCancelledEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->in_flight[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  wire[at++] = record->cancel_reason;

  return at;
}

/* Order Cancelled Eu Equities V 1 off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_order_cancelled_eu_equities_v1(OrderCancelledEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  record->cancel_reason = wire[at++];

  return at;
}

/* every field of Order Cancelled Eu Equities V 1 lies on the wire at its own offset */
static void lies_order_cancelled_eu_equities_v1(const OrderCancelledEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 14 + i] == record->cl_ord_id[i]); }
  assert(wire[at + 34] == record->cancel_reason);
}

/* what was read of Order Cancelled Eu Equities V 1 is what was written, byte for byte */
static void equal_order_cancelled_eu_equities_v1(const OrderCancelledEuEquitiesV1 *read, const OrderCancelledEuEquitiesV1 *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->in_flight[i] == written->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  assert(read->cancel_reason == written->cancel_reason);
}

/* Order Cancelled Eu Equities V 1: written and read back, then read and written back */
static void check_order_cancelled_eu_equities_v1(void) {
  OrderCancelledEuEquitiesV1 sent;
  OrderCancelledEuEquitiesV1 got;
  uint8_t wire[35];
  uint8_t again[35];

  any_order_cancelled_eu_equities_v1(&sent);
  assert(encode_order_cancelled_eu_equities_v1(&sent, wire, 0) == 35);
  lies_order_cancelled_eu_equities_v1(&sent, wire, 0);
  assert(decode_order_cancelled_eu_equities_v1(&got, wire, 0) == 35);
  equal_order_cancelled_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancelled_eu_equities_v1(&got, wire, 0) == 35);
  assert(encode_order_cancelled_eu_equities_v1(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cancel Rejected Eu Equities V 1: 95 bytes ------------------------------- */

/* Sent when a cancel request is rejected */
typedef struct {
  uint8_t in_flight[2];          /* bytes 0 to 1 */
  uint8_t transaction_time[8];   /* bytes 2 to 9 */
  uint8_t clearing_firm[4];      /* bytes 10 to 13 */
  uint8_t cl_ord_id[20];         /* bytes 14 to 33 */
  uint8_t cancel_reject_reason;  /* byte 34 */
  uint8_t text[60];              /* bytes 35 to 94 */
} CancelRejectedEuEquitiesV1;

/* any Cancel Rejected Eu Equities V 1 at all: every byte one the checker chooses */
static void any_cancel_rejected_eu_equities_v1(CancelRejectedEuEquitiesV1 *record) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  record->cancel_reject_reason = arbitrary();
  for (size_t i = 0; i < 60; i++) { record->text[i] = arbitrary(); }
}

/* Cancel Rejected Eu Equities V 1 to the wire: 95 bytes from at, returning where the next byte goes */
static size_t encode_cancel_rejected_eu_equities_v1(const CancelRejectedEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->in_flight[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  wire[at++] = record->cancel_reject_reason;
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->text[i]; }

  return at;
}

/* Cancel Rejected Eu Equities V 1 off the wire: 95 bytes from at, returning where the next byte lies */
static size_t decode_cancel_rejected_eu_equities_v1(CancelRejectedEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  record->cancel_reject_reason = wire[at++];
  for (size_t i = 0; i < 60; i++) { record->text[i] = wire[at++]; }

  return at;
}

/* every field of Cancel Rejected Eu Equities V 1 lies on the wire at its own offset */
static void lies_cancel_rejected_eu_equities_v1(const CancelRejectedEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 14 + i] == record->cl_ord_id[i]); }
  assert(wire[at + 34] == record->cancel_reject_reason);
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 35 + i] == record->text[i]); }
}

/* what was read of Cancel Rejected Eu Equities V 1 is what was written, byte for byte */
static void equal_cancel_rejected_eu_equities_v1(const CancelRejectedEuEquitiesV1 *read, const CancelRejectedEuEquitiesV1 *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->in_flight[i] == written->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  assert(read->cancel_reject_reason == written->cancel_reject_reason);
  for (size_t i = 0; i < 60; i++) { assert(read->text[i] == written->text[i]); }
}

/* Cancel Rejected Eu Equities V 1: written and read back, then read and written back */
static void check_cancel_rejected_eu_equities_v1(void) {
  CancelRejectedEuEquitiesV1 sent;
  CancelRejectedEuEquitiesV1 got;
  uint8_t wire[95];
  uint8_t again[95];

  any_cancel_rejected_eu_equities_v1(&sent);
  assert(encode_cancel_rejected_eu_equities_v1(&sent, wire, 0) == 95);
  lies_cancel_rejected_eu_equities_v1(&sent, wire, 0);
  assert(decode_cancel_rejected_eu_equities_v1(&got, wire, 0) == 95);
  equal_cancel_rejected_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 95; i++) { wire[i] = arbitrary(); }
  assert(decode_cancel_rejected_eu_equities_v1(&got, wire, 0) == 95);
  assert(encode_cancel_rejected_eu_equities_v1(&got, again, 0) == 95);
  for (size_t i = 0; i < 95; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Modified Eu Equities V 1: 112 bytes ------------------------------- */

/* Confirms that an order has been modified */
typedef struct {
  uint8_t in_flight[2];              /* bytes 0 to 1 */
  uint8_t transaction_time[8];       /* bytes 2 to 9 */
  uint8_t clearing_firm[4];          /* bytes 10 to 13 */
  uint8_t cl_ord_id[20];             /* bytes 14 to 33 */
  uint8_t orig_cl_ord_id[20];        /* bytes 34 to 53 */
  uint8_t ord_type;                  /* byte 54 */
  uint8_t base_liquidity_indicator;  /* byte 55 */
  uint8_t order_id[8];               /* bytes 56 to 63 */
  uint8_t secondary_order_id[8];     /* bytes 64 to 71 */
  uint8_t price[8];                  /* bytes 72 to 79 */
  uint8_t expire_time[8];            /* bytes 80 to 87 */
  uint8_t display_price[8];          /* bytes 88 to 95 */
  uint8_t working_price[8];          /* bytes 96 to 103 */
  uint8_t order_qty[4];              /* bytes 104 to 107 */
  uint8_t leaves_qty[4];             /* bytes 108 to 111 */
} OrderModifiedEuEquitiesV1;

/* any Order Modified Eu Equities V 1 at all: every byte one the checker chooses */
static void any_order_modified_eu_equities_v1(OrderModifiedEuEquitiesV1 *record) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->orig_cl_ord_id[i] = arbitrary(); }
  record->ord_type = arbitrary();
  record->base_liquidity_indicator = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->display_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->working_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = arbitrary(); }
}

/* Order Modified Eu Equities V 1 to the wire: 112 bytes from at, returning where the next byte goes */
static size_t encode_order_modified_eu_equities_v1(const OrderModifiedEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->in_flight[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->orig_cl_ord_id[i]; }
  wire[at++] = record->ord_type;
  wire[at++] = record->base_liquidity_indicator;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->secondary_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expire_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->display_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->working_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_qty[i]; }

  return at;
}

/* Order Modified Eu Equities V 1 off the wire: 112 bytes from at, returning where the next byte lies */
static size_t decode_order_modified_eu_equities_v1(OrderModifiedEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->orig_cl_ord_id[i] = wire[at++]; }
  record->ord_type = wire[at++];
  record->base_liquidity_indicator = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->display_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->working_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = wire[at++]; }

  return at;
}

/* every field of Order Modified Eu Equities V 1 lies on the wire at its own offset */
static void lies_order_modified_eu_equities_v1(const OrderModifiedEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 14 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 34 + i] == record->orig_cl_ord_id[i]); }
  assert(wire[at + 54] == record->ord_type);
  assert(wire[at + 55] == record->base_liquidity_indicator);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 64 + i] == record->secondary_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 72 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 80 + i] == record->expire_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 88 + i] == record->display_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 96 + i] == record->working_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 104 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 108 + i] == record->leaves_qty[i]); }
}

/* what was read of Order Modified Eu Equities V 1 is what was written, byte for byte */
static void equal_order_modified_eu_equities_v1(const OrderModifiedEuEquitiesV1 *read, const OrderModifiedEuEquitiesV1 *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->in_flight[i] == written->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->orig_cl_ord_id[i] == written->orig_cl_ord_id[i]); }
  assert(read->ord_type == written->ord_type);
  assert(read->base_liquidity_indicator == written->base_liquidity_indicator);
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->secondary_order_id[i] == written->secondary_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->expire_time[i] == written->expire_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->display_price[i] == written->display_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->working_price[i] == written->working_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
}

/* Order Modified Eu Equities V 1: written and read back, then read and written back */
static void check_order_modified_eu_equities_v1(void) {
  OrderModifiedEuEquitiesV1 sent;
  OrderModifiedEuEquitiesV1 got;
  uint8_t wire[112];
  uint8_t again[112];

  any_order_modified_eu_equities_v1(&sent);
  assert(encode_order_modified_eu_equities_v1(&sent, wire, 0) == 112);
  lies_order_modified_eu_equities_v1(&sent, wire, 0);
  assert(decode_order_modified_eu_equities_v1(&got, wire, 0) == 112);
  equal_order_modified_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 112; i++) { wire[i] = arbitrary(); }
  assert(decode_order_modified_eu_equities_v1(&got, wire, 0) == 112);
  assert(encode_order_modified_eu_equities_v1(&got, again, 0) == 112);
  for (size_t i = 0; i < 112; i++) { assert(again[i] == wire[i]); }
}

/* ---- Modify Rejected Eu Equities V 1: 115 bytes ------------------------------ */

/* Sent when a modify request is rejected */
typedef struct {
  uint8_t in_flight[2];          /* bytes 0 to 1 */
  uint8_t transaction_time[8];   /* bytes 2 to 9 */
  uint8_t clearing_firm[4];      /* bytes 10 to 13 */
  uint8_t cl_ord_id[20];         /* bytes 14 to 33 */
  uint8_t orig_cl_ord_id[20];    /* bytes 34 to 53 */
  uint8_t modify_reject_reason;  /* byte 54 */
  uint8_t text[60];              /* bytes 55 to 114 */
} ModifyRejectedEuEquitiesV1;

/* any Modify Rejected Eu Equities V 1 at all: every byte one the checker chooses */
static void any_modify_rejected_eu_equities_v1(ModifyRejectedEuEquitiesV1 *record) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->orig_cl_ord_id[i] = arbitrary(); }
  record->modify_reject_reason = arbitrary();
  for (size_t i = 0; i < 60; i++) { record->text[i] = arbitrary(); }
}

/* Modify Rejected Eu Equities V 1 to the wire: 115 bytes from at, returning where the next byte goes */
static size_t encode_modify_rejected_eu_equities_v1(const ModifyRejectedEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->in_flight[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->orig_cl_ord_id[i]; }
  wire[at++] = record->modify_reject_reason;
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->text[i]; }

  return at;
}

/* Modify Rejected Eu Equities V 1 off the wire: 115 bytes from at, returning where the next byte lies */
static size_t decode_modify_rejected_eu_equities_v1(ModifyRejectedEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->orig_cl_ord_id[i] = wire[at++]; }
  record->modify_reject_reason = wire[at++];
  for (size_t i = 0; i < 60; i++) { record->text[i] = wire[at++]; }

  return at;
}

/* every field of Modify Rejected Eu Equities V 1 lies on the wire at its own offset */
static void lies_modify_rejected_eu_equities_v1(const ModifyRejectedEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 14 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 34 + i] == record->orig_cl_ord_id[i]); }
  assert(wire[at + 54] == record->modify_reject_reason);
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 55 + i] == record->text[i]); }
}

/* what was read of Modify Rejected Eu Equities V 1 is what was written, byte for byte */
static void equal_modify_rejected_eu_equities_v1(const ModifyRejectedEuEquitiesV1 *read, const ModifyRejectedEuEquitiesV1 *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->in_flight[i] == written->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->orig_cl_ord_id[i] == written->orig_cl_ord_id[i]); }
  assert(read->modify_reject_reason == written->modify_reject_reason);
  for (size_t i = 0; i < 60; i++) { assert(read->text[i] == written->text[i]); }
}

/* Modify Rejected Eu Equities V 1: written and read back, then read and written back */
static void check_modify_rejected_eu_equities_v1(void) {
  ModifyRejectedEuEquitiesV1 sent;
  ModifyRejectedEuEquitiesV1 got;
  uint8_t wire[115];
  uint8_t again[115];

  any_modify_rejected_eu_equities_v1(&sent);
  assert(encode_modify_rejected_eu_equities_v1(&sent, wire, 0) == 115);
  lies_modify_rejected_eu_equities_v1(&sent, wire, 0);
  assert(decode_modify_rejected_eu_equities_v1(&got, wire, 0) == 115);
  equal_modify_rejected_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 115; i++) { wire[i] = arbitrary(); }
  assert(decode_modify_rejected_eu_equities_v1(&got, wire, 0) == 115);
  assert(encode_modify_rejected_eu_equities_v1(&got, again, 0) == 115);
  for (size_t i = 0; i < 115; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Execution Eu Equities V 1: 101 bytes ------------------------------ */

/* Sent when an order is partially or fully executed */
typedef struct {
  uint8_t in_flight[2];              /* bytes 0 to 1 */
  uint8_t transaction_time[8];       /* bytes 2 to 9 */
  uint8_t order_id[8];               /* bytes 10 to 17 */
  uint8_t secondary_order_id[8];     /* bytes 18 to 25 */
  uint8_t exec_id[8];                /* bytes 26 to 33 */
  uint8_t clearing_firm[4];          /* bytes 34 to 37 */
  uint8_t clearing_account[4];       /* bytes 38 to 41 */
  uint8_t cl_ord_id[20];             /* bytes 42 to 61 */
  uint8_t symbol[8];                 /* bytes 62 to 69 */
  uint8_t last_shares[4];            /* bytes 70 to 73 */
  uint8_t last_px[8];                /* bytes 74 to 81 */
  uint8_t leaves_qty[4];             /* bytes 82 to 85 */
  uint8_t side;                      /* byte 86 */
  uint8_t base_liquidity_indicator;  /* byte 87 */
  uint8_t sub_liquidity_indicator;   /* byte 88 */
  uint8_t contra_broker[4];          /* bytes 89 to 92 */
  uint8_t last_mkt[4];               /* bytes 93 to 96 */
  uint8_t fee_code[2];               /* bytes 97 to 98 */
  uint8_t ccp;                       /* byte 99 */
  uint8_t waiver_type;               /* byte 100 */
} OrderExecutionEuEquitiesV1;

/* any Order Execution Eu Equities V 1 at all: every byte one the checker chooses */
static void any_order_execution_eu_equities_v1(OrderExecutionEuEquitiesV1 *record) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->exec_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_account[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_shares[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = arbitrary(); }
  record->side = arbitrary();
  record->base_liquidity_indicator = arbitrary();
  record->sub_liquidity_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->contra_broker[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_mkt[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->fee_code[i] = arbitrary(); }
  record->ccp = arbitrary();
  record->waiver_type = arbitrary();
}

/* Order Execution Eu Equities V 1 to the wire: 101 bytes from at, returning where the next byte goes */
static size_t encode_order_execution_eu_equities_v1(const OrderExecutionEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->in_flight[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->secondary_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->exec_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_account[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_shares[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_px[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_qty[i]; }
  wire[at++] = record->side;
  wire[at++] = record->base_liquidity_indicator;
  wire[at++] = record->sub_liquidity_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->contra_broker[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_mkt[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->fee_code[i]; }
  wire[at++] = record->ccp;
  wire[at++] = record->waiver_type;

  return at;
}

/* Order Execution Eu Equities V 1 off the wire: 101 bytes from at, returning where the next byte lies */
static size_t decode_order_execution_eu_equities_v1(OrderExecutionEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->exec_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_account[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_shares[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = wire[at++]; }
  record->side = wire[at++];
  record->base_liquidity_indicator = wire[at++];
  record->sub_liquidity_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->contra_broker[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_mkt[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->fee_code[i] = wire[at++]; }
  record->ccp = wire[at++];
  record->waiver_type = wire[at++];

  return at;
}

/* every field of Order Execution Eu Equities V 1 lies on the wire at its own offset */
static void lies_order_execution_eu_equities_v1(const OrderExecutionEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->secondary_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->exec_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 38 + i] == record->clearing_account[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 42 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 62 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 70 + i] == record->last_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 74 + i] == record->last_px[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 82 + i] == record->leaves_qty[i]); }
  assert(wire[at + 86] == record->side);
  assert(wire[at + 87] == record->base_liquidity_indicator);
  assert(wire[at + 88] == record->sub_liquidity_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 89 + i] == record->contra_broker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 93 + i] == record->last_mkt[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 97 + i] == record->fee_code[i]); }
  assert(wire[at + 99] == record->ccp);
  assert(wire[at + 100] == record->waiver_type);
}

/* what was read of Order Execution Eu Equities V 1 is what was written, byte for byte */
static void equal_order_execution_eu_equities_v1(const OrderExecutionEuEquitiesV1 *read, const OrderExecutionEuEquitiesV1 *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->in_flight[i] == written->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->secondary_order_id[i] == written->secondary_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->exec_id[i] == written->exec_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_account[i] == written->clearing_account[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_shares[i] == written->last_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_px[i] == written->last_px[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
  assert(read->side == written->side);
  assert(read->base_liquidity_indicator == written->base_liquidity_indicator);
  assert(read->sub_liquidity_indicator == written->sub_liquidity_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->contra_broker[i] == written->contra_broker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_mkt[i] == written->last_mkt[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->fee_code[i] == written->fee_code[i]); }
  assert(read->ccp == written->ccp);
  assert(read->waiver_type == written->waiver_type);
}

/* Order Execution Eu Equities V 1: written and read back, then read and written back */
static void check_order_execution_eu_equities_v1(void) {
  OrderExecutionEuEquitiesV1 sent;
  OrderExecutionEuEquitiesV1 got;
  uint8_t wire[101];
  uint8_t again[101];

  any_order_execution_eu_equities_v1(&sent);
  assert(encode_order_execution_eu_equities_v1(&sent, wire, 0) == 101);
  lies_order_execution_eu_equities_v1(&sent, wire, 0);
  assert(decode_order_execution_eu_equities_v1(&got, wire, 0) == 101);
  equal_order_execution_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 101; i++) { wire[i] = arbitrary(); }
  assert(decode_order_execution_eu_equities_v1(&got, wire, 0) == 101);
  assert(encode_order_execution_eu_equities_v1(&got, again, 0) == 101);
  for (size_t i = 0; i < 101; i++) { assert(again[i] == wire[i]); }
}

/* ---- Purge Acknowledgement Eu Equities V 1: 34 bytes ------------------------- */

/* Confirms that a purge request has been processed */
typedef struct {
  uint8_t in_flight[2];              /* bytes 0 to 1 */
  uint8_t transaction_time[8];       /* bytes 2 to 9 */
  uint8_t mass_cancel_id[20];        /* bytes 10 to 29 */
  uint8_t cancelled_order_count[4];  /* bytes 30 to 33 */
} PurgeAcknowledgementEuEquitiesV1;

/* any Purge Acknowledgement Eu Equities V 1 at all: every byte one the checker chooses */
static void any_purge_acknowledgement_eu_equities_v1(PurgeAcknowledgementEuEquitiesV1 *record) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->mass_cancel_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cancelled_order_count[i] = arbitrary(); }
}

/* Purge Acknowledgement Eu Equities V 1 to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_purge_acknowledgement_eu_equities_v1(const PurgeAcknowledgementEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->in_flight[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mass_cancel_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cancelled_order_count[i]; }

  return at;
}

/* Purge Acknowledgement Eu Equities V 1 off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_purge_acknowledgement_eu_equities_v1(PurgeAcknowledgementEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->mass_cancel_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cancelled_order_count[i] = wire[at++]; }

  return at;
}

/* every field of Purge Acknowledgement Eu Equities V 1 lies on the wire at its own offset */
static void lies_purge_acknowledgement_eu_equities_v1(const PurgeAcknowledgementEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 10 + i] == record->mass_cancel_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->cancelled_order_count[i]); }
}

/* what was read of Purge Acknowledgement Eu Equities V 1 is what was written, byte for byte */
static void equal_purge_acknowledgement_eu_equities_v1(const PurgeAcknowledgementEuEquitiesV1 *read, const PurgeAcknowledgementEuEquitiesV1 *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->in_flight[i] == written->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->mass_cancel_id[i] == written->mass_cancel_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cancelled_order_count[i] == written->cancelled_order_count[i]); }
}

/* Purge Acknowledgement Eu Equities V 1: written and read back, then read and written back */
static void check_purge_acknowledgement_eu_equities_v1(void) {
  PurgeAcknowledgementEuEquitiesV1 sent;
  PurgeAcknowledgementEuEquitiesV1 got;
  uint8_t wire[34];
  uint8_t again[34];

  any_purge_acknowledgement_eu_equities_v1(&sent);
  assert(encode_purge_acknowledgement_eu_equities_v1(&sent, wire, 0) == 34);
  lies_purge_acknowledgement_eu_equities_v1(&sent, wire, 0);
  assert(decode_purge_acknowledgement_eu_equities_v1(&got, wire, 0) == 34);
  equal_purge_acknowledgement_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_purge_acknowledgement_eu_equities_v1(&got, wire, 0) == 34);
  assert(encode_purge_acknowledgement_eu_equities_v1(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Purge Rejected Eu Equities V 1: 91 bytes -------------------------------- */

/* Sent when a purge request is rejected */
typedef struct {
  uint8_t in_flight[2];         /* bytes 0 to 1 */
  uint8_t transaction_time[8];  /* bytes 2 to 9 */
  uint8_t mass_cancel_id[20];   /* bytes 10 to 29 */
  uint8_t purge_reject_reason;  /* byte 30 */
  uint8_t text[60];             /* bytes 31 to 90 */
} PurgeRejectedEuEquitiesV1;

/* any Purge Rejected Eu Equities V 1 at all: every byte one the checker chooses */
static void any_purge_rejected_eu_equities_v1(PurgeRejectedEuEquitiesV1 *record) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->mass_cancel_id[i] = arbitrary(); }
  record->purge_reject_reason = arbitrary();
  for (size_t i = 0; i < 60; i++) { record->text[i] = arbitrary(); }
}

/* Purge Rejected Eu Equities V 1 to the wire: 91 bytes from at, returning where the next byte goes */
static size_t encode_purge_rejected_eu_equities_v1(const PurgeRejectedEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->in_flight[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mass_cancel_id[i]; }
  wire[at++] = record->purge_reject_reason;
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->text[i]; }

  return at;
}

/* Purge Rejected Eu Equities V 1 off the wire: 91 bytes from at, returning where the next byte lies */
static size_t decode_purge_rejected_eu_equities_v1(PurgeRejectedEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->mass_cancel_id[i] = wire[at++]; }
  record->purge_reject_reason = wire[at++];
  for (size_t i = 0; i < 60; i++) { record->text[i] = wire[at++]; }

  return at;
}

/* every field of Purge Rejected Eu Equities V 1 lies on the wire at its own offset */
static void lies_purge_rejected_eu_equities_v1(const PurgeRejectedEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 10 + i] == record->mass_cancel_id[i]); }
  assert(wire[at + 30] == record->purge_reject_reason);
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 31 + i] == record->text[i]); }
}

/* what was read of Purge Rejected Eu Equities V 1 is what was written, byte for byte */
static void equal_purge_rejected_eu_equities_v1(const PurgeRejectedEuEquitiesV1 *read, const PurgeRejectedEuEquitiesV1 *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->in_flight[i] == written->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->mass_cancel_id[i] == written->mass_cancel_id[i]); }
  assert(read->purge_reject_reason == written->purge_reject_reason);
  for (size_t i = 0; i < 60; i++) { assert(read->text[i] == written->text[i]); }
}

/* Purge Rejected Eu Equities V 1: written and read back, then read and written back */
static void check_purge_rejected_eu_equities_v1(void) {
  PurgeRejectedEuEquitiesV1 sent;
  PurgeRejectedEuEquitiesV1 got;
  uint8_t wire[91];
  uint8_t again[91];

  any_purge_rejected_eu_equities_v1(&sent);
  assert(encode_purge_rejected_eu_equities_v1(&sent, wire, 0) == 91);
  lies_purge_rejected_eu_equities_v1(&sent, wire, 0);
  assert(decode_purge_rejected_eu_equities_v1(&got, wire, 0) == 91);
  equal_purge_rejected_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 91; i++) { wire[i] = arbitrary(); }
  assert(decode_purge_rejected_eu_equities_v1(&got, wire, 0) == 91);
  assert(encode_purge_rejected_eu_equities_v1(&got, again, 0) == 91);
  for (size_t i = 0; i < 91; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Restated Eu Equities V 1: 96 bytes -------------------------------- */

/* An order was modified without an explicit Modify Order request */
typedef struct {
  uint8_t in_flight[2];              /* bytes 0 to 1 */
  uint8_t transaction_time[8];       /* bytes 2 to 9 */
  uint8_t clearing_firm[4];          /* bytes 10 to 13 */
  uint8_t cl_ord_id[20];             /* bytes 14 to 33 */
  uint8_t order_restatement_reason;  /* byte 34 */
  uint8_t base_liquidity_indicator;  /* byte 35 */
  uint8_t order_id[8];               /* bytes 36 to 43 */
  uint8_t secondary_order_id[8];     /* bytes 44 to 51 */
  uint8_t price[8];                  /* bytes 52 to 59 */
  uint8_t display_price[8];          /* bytes 60 to 67 */
  uint8_t working_price[8];          /* bytes 68 to 75 */
  uint8_t order_qty[4];              /* bytes 76 to 79 */
  uint8_t leaves_qty[4];             /* bytes 80 to 83 */
  uint8_t last_px[8];                /* bytes 84 to 91 */
  uint8_t last_shares[4];            /* bytes 92 to 95 */
} OrderRestatedEuEquitiesV1;

/* any Order Restated Eu Equities V 1 at all: every byte one the checker chooses */
static void any_order_restated_eu_equities_v1(OrderRestatedEuEquitiesV1 *record) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  record->order_restatement_reason = arbitrary();
  record->base_liquidity_indicator = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->display_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->working_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_shares[i] = arbitrary(); }
}

/* Order Restated Eu Equities V 1 to the wire: 96 bytes from at, returning where the next byte goes */
static size_t encode_order_restated_eu_equities_v1(const OrderRestatedEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->in_flight[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  wire[at++] = record->order_restatement_reason;
  wire[at++] = record->base_liquidity_indicator;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->secondary_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->display_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->working_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_px[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_shares[i]; }

  return at;
}

/* Order Restated Eu Equities V 1 off the wire: 96 bytes from at, returning where the next byte lies */
static size_t decode_order_restated_eu_equities_v1(OrderRestatedEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  record->order_restatement_reason = wire[at++];
  record->base_liquidity_indicator = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->display_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->working_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_shares[i] = wire[at++]; }

  return at;
}

/* every field of Order Restated Eu Equities V 1 lies on the wire at its own offset */
static void lies_order_restated_eu_equities_v1(const OrderRestatedEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 14 + i] == record->cl_ord_id[i]); }
  assert(wire[at + 34] == record->order_restatement_reason);
  assert(wire[at + 35] == record->base_liquidity_indicator);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->secondary_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->display_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 68 + i] == record->working_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 76 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 80 + i] == record->leaves_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 84 + i] == record->last_px[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 92 + i] == record->last_shares[i]); }
}

/* what was read of Order Restated Eu Equities V 1 is what was written, byte for byte */
static void equal_order_restated_eu_equities_v1(const OrderRestatedEuEquitiesV1 *read, const OrderRestatedEuEquitiesV1 *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->in_flight[i] == written->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  assert(read->order_restatement_reason == written->order_restatement_reason);
  assert(read->base_liquidity_indicator == written->base_liquidity_indicator);
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->secondary_order_id[i] == written->secondary_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->display_price[i] == written->display_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->working_price[i] == written->working_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_px[i] == written->last_px[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_shares[i] == written->last_shares[i]); }
}

/* Order Restated Eu Equities V 1: written and read back, then read and written back */
static void check_order_restated_eu_equities_v1(void) {
  OrderRestatedEuEquitiesV1 sent;
  OrderRestatedEuEquitiesV1 got;
  uint8_t wire[96];
  uint8_t again[96];

  any_order_restated_eu_equities_v1(&sent);
  assert(encode_order_restated_eu_equities_v1(&sent, wire, 0) == 96);
  lies_order_restated_eu_equities_v1(&sent, wire, 0);
  assert(decode_order_restated_eu_equities_v1(&got, wire, 0) == 96);
  equal_order_restated_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 96; i++) { wire[i] = arbitrary(); }
  assert(decode_order_restated_eu_equities_v1(&got, wire, 0) == 96);
  assert(encode_order_restated_eu_equities_v1(&got, again, 0) == 96);
  for (size_t i = 0; i < 96; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Cancel Correct Eu Equities V 1: 58 bytes -------------------------- */

/* Sent when a previously reported execution is cancelled (busted); trade corrections are not supported in Europe */
typedef struct {
  uint8_t in_flight[2];         /* bytes 0 to 1 */
  uint8_t transaction_time[8];  /* bytes 2 to 9 */
  uint8_t clearing_firm[4];     /* bytes 10 to 13 */
  uint8_t cl_ord_id[20];        /* bytes 14 to 33 */
  uint8_t order_id[8];          /* bytes 34 to 41 */
  uint8_t exec_ref_id[8];       /* bytes 42 to 49 */
  uint8_t orig_time[8];         /* bytes 50 to 57 */
} TradeCancelCorrectEuEquitiesV1;

/* any Trade Cancel Correct Eu Equities V 1 at all: every byte one the checker chooses */
static void any_trade_cancel_correct_eu_equities_v1(TradeCancelCorrectEuEquitiesV1 *record) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->exec_ref_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_time[i] = arbitrary(); }
}

/* Trade Cancel Correct Eu Equities V 1 to the wire: 58 bytes from at, returning where the next byte goes */
static size_t encode_trade_cancel_correct_eu_equities_v1(const TradeCancelCorrectEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->in_flight[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->exec_ref_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_time[i]; }

  return at;
}

/* Trade Cancel Correct Eu Equities V 1 off the wire: 58 bytes from at, returning where the next byte lies */
static size_t decode_trade_cancel_correct_eu_equities_v1(TradeCancelCorrectEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->exec_ref_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_time[i] = wire[at++]; }

  return at;
}

/* every field of Trade Cancel Correct Eu Equities V 1 lies on the wire at its own offset */
static void lies_trade_cancel_correct_eu_equities_v1(const TradeCancelCorrectEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 14 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->exec_ref_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 50 + i] == record->orig_time[i]); }
}

/* what was read of Trade Cancel Correct Eu Equities V 1 is what was written, byte for byte */
static void equal_trade_cancel_correct_eu_equities_v1(const TradeCancelCorrectEuEquitiesV1 *read, const TradeCancelCorrectEuEquitiesV1 *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->in_flight[i] == written->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->exec_ref_id[i] == written->exec_ref_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_time[i] == written->orig_time[i]); }
}

/* Trade Cancel Correct Eu Equities V 1: written and read back, then read and written back */
static void check_trade_cancel_correct_eu_equities_v1(void) {
  TradeCancelCorrectEuEquitiesV1 sent;
  TradeCancelCorrectEuEquitiesV1 got;
  uint8_t wire[58];
  uint8_t again[58];

  any_trade_cancel_correct_eu_equities_v1(&sent);
  assert(encode_trade_cancel_correct_eu_equities_v1(&sent, wire, 0) == 58);
  lies_trade_cancel_correct_eu_equities_v1(&sent, wire, 0);
  assert(decode_trade_cancel_correct_eu_equities_v1(&got, wire, 0) == 58);
  equal_trade_cancel_correct_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 58; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_cancel_correct_eu_equities_v1(&got, wire, 0) == 58);
  assert(encode_trade_cancel_correct_eu_equities_v1(&got, again, 0) == 58);
  for (size_t i = 0; i < 58; i++) { assert(again[i] == wire[i]); }
}

/* ---- Done For Day Eu Equities V 1: 42 bytes ---------------------------------- */

/* Sent at the end of the trading day for each GTC or GTD order that persists to a later trading day */
typedef struct {
  uint8_t in_flight[2];         /* bytes 0 to 1 */
  uint8_t transaction_time[8];  /* bytes 2 to 9 */
  uint8_t clearing_firm[4];     /* bytes 10 to 13 */
  uint8_t cl_ord_id[20];        /* bytes 14 to 33 */
  uint8_t symbol[8];            /* bytes 34 to 41 */
} DoneForDayEuEquitiesV1;

/* any Done For Day Eu Equities V 1 at all: every byte one the checker chooses */
static void any_done_for_day_eu_equities_v1(DoneForDayEuEquitiesV1 *record) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
}

/* Done For Day Eu Equities V 1 to the wire: 42 bytes from at, returning where the next byte goes */
static size_t encode_done_for_day_eu_equities_v1(const DoneForDayEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->in_flight[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }

  return at;
}

/* Done For Day Eu Equities V 1 off the wire: 42 bytes from at, returning where the next byte lies */
static size_t decode_done_for_day_eu_equities_v1(DoneForDayEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }

  return at;
}

/* every field of Done For Day Eu Equities V 1 lies on the wire at its own offset */
static void lies_done_for_day_eu_equities_v1(const DoneForDayEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 14 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->symbol[i]); }
}

/* what was read of Done For Day Eu Equities V 1 is what was written, byte for byte */
static void equal_done_for_day_eu_equities_v1(const DoneForDayEuEquitiesV1 *read, const DoneForDayEuEquitiesV1 *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->in_flight[i] == written->in_flight[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
}

/* Done For Day Eu Equities V 1: written and read back, then read and written back */
static void check_done_for_day_eu_equities_v1(void) {
  DoneForDayEuEquitiesV1 sent;
  DoneForDayEuEquitiesV1 got;
  uint8_t wire[42];
  uint8_t again[42];

  any_done_for_day_eu_equities_v1(&sent);
  assert(encode_done_for_day_eu_equities_v1(&sent, wire, 0) == 42);
  lies_done_for_day_eu_equities_v1(&sent, wire, 0);
  assert(decode_done_for_day_eu_equities_v1(&got, wire, 0) == 42);
  equal_done_for_day_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 42; i++) { wire[i] = arbitrary(); }
  assert(decode_done_for_day_eu_equities_v1(&got, wire, 0) == 42);
  assert(encode_done_for_day_eu_equities_v1(&got, again, 0) == 42);
  for (size_t i = 0; i < 42; i++) { assert(again[i] == wire[i]); }
}

/* ---- Purge Reset Acknowledgement Eu Equities V 1: 19 bytes ------------------- */

/* Sent in response to every Purge Reset message */
typedef struct {
  uint8_t in_flight[2];        /* bytes 0 to 1 */
  uint8_t purge_reset_id[16];  /* bytes 2 to 17 */
  uint8_t purge_reset_result;  /* byte 18 */
} PurgeResetAcknowledgementEuEquitiesV1;

/* any Purge Reset Acknowledgement Eu Equities V 1 at all: every byte one the checker chooses */
static void any_purge_reset_acknowledgement_eu_equities_v1(PurgeResetAcknowledgementEuEquitiesV1 *record) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->purge_reset_id[i] = arbitrary(); }
  record->purge_reset_result = arbitrary();
}

/* Purge Reset Acknowledgement Eu Equities V 1 to the wire: 19 bytes from at, returning where the next byte goes */
static size_t encode_purge_reset_acknowledgement_eu_equities_v1(const PurgeResetAcknowledgementEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->in_flight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->purge_reset_id[i]; }
  wire[at++] = record->purge_reset_result;

  return at;
}

/* Purge Reset Acknowledgement Eu Equities V 1 off the wire: 19 bytes from at, returning where the next byte lies */
static size_t decode_purge_reset_acknowledgement_eu_equities_v1(PurgeResetAcknowledgementEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->in_flight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->purge_reset_id[i] = wire[at++]; }
  record->purge_reset_result = wire[at++];

  return at;
}

/* every field of Purge Reset Acknowledgement Eu Equities V 1 lies on the wire at its own offset */
static void lies_purge_reset_acknowledgement_eu_equities_v1(const PurgeResetAcknowledgementEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->in_flight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 2 + i] == record->purge_reset_id[i]); }
  assert(wire[at + 18] == record->purge_reset_result);
}

/* what was read of Purge Reset Acknowledgement Eu Equities V 1 is what was written, byte for byte */
static void equal_purge_reset_acknowledgement_eu_equities_v1(const PurgeResetAcknowledgementEuEquitiesV1 *read, const PurgeResetAcknowledgementEuEquitiesV1 *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->in_flight[i] == written->in_flight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->purge_reset_id[i] == written->purge_reset_id[i]); }
  assert(read->purge_reset_result == written->purge_reset_result);
}

/* Purge Reset Acknowledgement Eu Equities V 1: written and read back, then read and written back */
static void check_purge_reset_acknowledgement_eu_equities_v1(void) {
  PurgeResetAcknowledgementEuEquitiesV1 sent;
  PurgeResetAcknowledgementEuEquitiesV1 got;
  uint8_t wire[19];
  uint8_t again[19];

  any_purge_reset_acknowledgement_eu_equities_v1(&sent);
  assert(encode_purge_reset_acknowledgement_eu_equities_v1(&sent, wire, 0) == 19);
  lies_purge_reset_acknowledgement_eu_equities_v1(&sent, wire, 0);
  assert(decode_purge_reset_acknowledgement_eu_equities_v1(&got, wire, 0) == 19);
  equal_purge_reset_acknowledgement_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 19; i++) { wire[i] = arbitrary(); }
  assert(decode_purge_reset_acknowledgement_eu_equities_v1(&got, wire, 0) == 19);
  assert(encode_purge_reset_acknowledgement_eu_equities_v1(&got, again, 0) == 19);
  for (size_t i = 0; i < 19; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_exchange_message_header();
  check_logout_response_message();
  check_order_acknowledgement_eu_equities_v1();
  check_order_rejected_eu_equities_v1();
  check_order_cancelled_eu_equities_v1();
  check_cancel_rejected_eu_equities_v1();
  check_order_modified_eu_equities_v1();
  check_modify_rejected_eu_equities_v1();
  check_order_execution_eu_equities_v1();
  check_purge_acknowledgement_eu_equities_v1();
  check_purge_rejected_eu_equities_v1();
  check_order_restated_eu_equities_v1();
  check_trade_cancel_correct_eu_equities_v1();
  check_done_for_day_eu_equities_v1();
  check_purge_reset_acknowledgement_eu_equities_v1();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
