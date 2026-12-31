// txse/txseequities/seed/TxseEquities_Seed_v1_5_Server.c
/*
 * Texas Stock Exchange Session Enabled Entry Daemon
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
 *   - a length prefix framing what follows
 *   - a field present only on a condition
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

/* ---- Rake Message Header: 3 bytes -------------------------------------------- */

/* Rake Tcp per-message header carrying the frame length and packet-level dispatch byte */
typedef struct {
  uint8_t message_length[2];  /* bytes 0 to 1 */
  uint8_t packet_type;        /* byte 2 */
} RakeMessageHeader;

/* any Rake Message Header at all: every byte one the checker chooses */
static void any_rake_message_header(RakeMessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
  record->packet_type = arbitrary();
}

/* Rake Message Header to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_rake_message_header(const RakeMessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }
  wire[at++] = record->packet_type;

  return at;
}

/* Rake Message Header off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_rake_message_header(RakeMessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }
  record->packet_type = wire[at++];

  return at;
}

/* every field of Rake Message Header lies on the wire at its own offset */
static void lies_rake_message_header(const RakeMessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->message_length[i]); }
  assert(wire[at + 2] == record->packet_type);
}

/* what was read of Rake Message Header is what was written, byte for byte */
static void equal_rake_message_header(const RakeMessageHeader *read, const RakeMessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
  assert(read->packet_type == written->packet_type);
}

/* Rake Message Header: written and read back, then read and written back */
static void check_rake_message_header(void) {
  RakeMessageHeader sent;
  RakeMessageHeader got;
  uint8_t wire[3];
  uint8_t again[3];

  any_rake_message_header(&sent);
  assert(encode_rake_message_header(&sent, wire, 0) == 3);
  lies_rake_message_header(&sent, wire, 0);
  assert(decode_rake_message_header(&got, wire, 0) == 3);
  equal_rake_message_header(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_rake_message_header(&got, wire, 0) == 3);
  assert(encode_rake_message_header(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logon Response Message: 30 bytes ---------------------------------------- */

/* Response to a logon request */
typedef struct {
  uint8_t session[8];                        /* bytes 0 to 7 */
  uint8_t next_sequence_number[8];           /* bytes 8 to 15 */
  uint8_t highest_known_sequence_number[8];  /* bytes 16 to 23 */
  uint8_t logon_response_code;               /* byte 24 */
  uint8_t number_stream_ids;                 /* byte 25 */
  uint8_t instance[4];                       /* bytes 26 to 29 */
} LogonResponseMessage;

/* any Logon Response Message at all: every byte one the checker chooses */
static void any_logon_response_message(LogonResponseMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->session[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->next_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->highest_known_sequence_number[i] = arbitrary(); }
  record->logon_response_code = arbitrary();
  record->number_stream_ids = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->instance[i] = arbitrary(); }
}

/* Logon Response Message to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_logon_response_message(const LogonResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->session[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->next_sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->highest_known_sequence_number[i]; }
  wire[at++] = record->logon_response_code;
  wire[at++] = record->number_stream_ids;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instance[i]; }

  return at;
}

/* Logon Response Message off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_logon_response_message(LogonResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->session[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->next_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->highest_known_sequence_number[i] = wire[at++]; }
  record->logon_response_code = wire[at++];
  record->number_stream_ids = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->instance[i] = wire[at++]; }

  return at;
}

/* every field of Logon Response Message lies on the wire at its own offset */
static void lies_logon_response_message(const LogonResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->session[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->next_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->highest_known_sequence_number[i]); }
  assert(wire[at + 24] == record->logon_response_code);
  assert(wire[at + 25] == record->number_stream_ids);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->instance[i]); }
}

/* what was read of Logon Response Message is what was written, byte for byte */
static void equal_logon_response_message(const LogonResponseMessage *read, const LogonResponseMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->session[i] == written->session[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->next_sequence_number[i] == written->next_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->highest_known_sequence_number[i] == written->highest_known_sequence_number[i]); }
  assert(read->logon_response_code == written->logon_response_code);
  assert(read->number_stream_ids == written->number_stream_ids);
  for (size_t i = 0; i < 4; i++) { assert(read->instance[i] == written->instance[i]); }
}

/* Logon Response Message: written and read back, then read and written back */
static void check_logon_response_message(void) {
  LogonResponseMessage sent;
  LogonResponseMessage got;
  uint8_t wire[30];
  uint8_t again[30];

  any_logon_response_message(&sent);
  assert(encode_logon_response_message(&sent, wire, 0) == 30);
  lies_logon_response_message(&sent, wire, 0);
  assert(decode_logon_response_message(&got, wire, 0) == 30);
  equal_logon_response_message(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_logon_response_message(&got, wire, 0) == 30);
  assert(encode_logon_response_message(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Define Symbol Message: 33 bytes ----------------------------------------- */

/* Symbol definition containing instrument details and trading parameters. A DefineSymbol will be followed by a SymbolStatus message establishing the initial trading state for the symbol. Clients must treat a symbol as operationally HALTED while awaiting the accompanying SymbolStatus. */
typedef struct {
  uint8_t transact_time[8];          /* bytes 0 to 7 */
  uint8_t symbol_id[2];              /* bytes 8 to 9 */
  uint8_t symbol[8];                 /* bytes 10 to 17 */
  uint8_t suffix[8];                 /* bytes 18 to 25 */
  uint8_t matching_engine_id;        /* byte 26 */
  uint8_t define_symbol_bit_fields;  /* byte 27 */
  uint8_t lot_size[4];               /* bytes 28 to 31 */
  uint8_t listing_market;            /* byte 32 */
} DefineSymbolMessage;

/* any Define Symbol Message at all: every byte one the checker chooses */
static void any_define_symbol_message(DefineSymbolMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->suffix[i] = arbitrary(); }
  record->matching_engine_id = arbitrary();
  record->define_symbol_bit_fields = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->lot_size[i] = arbitrary(); }
  record->listing_market = arbitrary();
}

/* Define Symbol Message to the wire: 33 bytes from at, returning where the next byte goes */
static size_t encode_define_symbol_message(const DefineSymbolMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->suffix[i]; }
  wire[at++] = record->matching_engine_id;
  wire[at++] = record->define_symbol_bit_fields;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->lot_size[i]; }
  wire[at++] = record->listing_market;

  return at;
}

/* Define Symbol Message off the wire: 33 bytes from at, returning where the next byte lies */
static size_t decode_define_symbol_message(DefineSymbolMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->suffix[i] = wire[at++]; }
  record->matching_engine_id = wire[at++];
  record->define_symbol_bit_fields = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->lot_size[i] = wire[at++]; }
  record->listing_market = wire[at++];

  return at;
}

/* every field of Define Symbol Message lies on the wire at its own offset */
static void lies_define_symbol_message(const DefineSymbolMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->suffix[i]); }
  assert(wire[at + 26] == record->matching_engine_id);
  assert(wire[at + 27] == record->define_symbol_bit_fields);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->lot_size[i]); }
  assert(wire[at + 32] == record->listing_market);
}

/* what was read of Define Symbol Message is what was written, byte for byte */
static void equal_define_symbol_message(const DefineSymbolMessage *read, const DefineSymbolMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->suffix[i] == written->suffix[i]); }
  assert(read->matching_engine_id == written->matching_engine_id);
  assert(read->define_symbol_bit_fields == written->define_symbol_bit_fields);
  for (size_t i = 0; i < 4; i++) { assert(read->lot_size[i] == written->lot_size[i]); }
  assert(read->listing_market == written->listing_market);
}

/* Define Symbol Message: written and read back, then read and written back */
static void check_define_symbol_message(void) {
  DefineSymbolMessage sent;
  DefineSymbolMessage got;
  uint8_t wire[33];
  uint8_t again[33];

  any_define_symbol_message(&sent);
  assert(encode_define_symbol_message(&sent, wire, 0) == 33);
  lies_define_symbol_message(&sent, wire, 0);
  assert(decode_define_symbol_message(&got, wire, 0) == 33);
  equal_define_symbol_message(&got, &sent);

  for (size_t i = 0; i < 33; i++) { wire[i] = arbitrary(); }
  assert(decode_define_symbol_message(&got, wire, 0) == 33);
  assert(encode_define_symbol_message(&got, again, 0) == 33);
  for (size_t i = 0; i < 33; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Canceled Message: 25 bytes ---------------------------------------- */

/* This order has been canceled. No shares are left on the Exchange. The Member will receive this message in response to a CancelOrder message, as well as unsolicited messages from the Exchange for various reasons. */
typedef struct {
  uint8_t transact_time[8];   /* bytes 0 to 7 */
  uint8_t order_id[8];        /* bytes 8 to 15 */
  uint8_t orig_cl_ord_id[8];  /* bytes 16 to 23 */
  uint8_t cancel_reason;      /* byte 24 */
} OrderCanceledMessage;

/* any Order Canceled Message at all: every byte one the checker chooses */
static void any_order_canceled_message(OrderCanceledMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_cl_ord_id[i] = arbitrary(); }
  record->cancel_reason = arbitrary();
}

/* Order Canceled Message to the wire: 25 bytes from at, returning where the next byte goes */
static size_t encode_order_canceled_message(const OrderCanceledMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_cl_ord_id[i]; }
  wire[at++] = record->cancel_reason;

  return at;
}

/* Order Canceled Message off the wire: 25 bytes from at, returning where the next byte lies */
static size_t decode_order_canceled_message(OrderCanceledMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_cl_ord_id[i] = wire[at++]; }
  record->cancel_reason = wire[at++];

  return at;
}

/* every field of Order Canceled Message lies on the wire at its own offset */
static void lies_order_canceled_message(const OrderCanceledMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->orig_cl_ord_id[i]); }
  assert(wire[at + 24] == record->cancel_reason);
}

/* what was read of Order Canceled Message is what was written, byte for byte */
static void equal_order_canceled_message(const OrderCanceledMessage *read, const OrderCanceledMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_cl_ord_id[i] == written->orig_cl_ord_id[i]); }
  assert(read->cancel_reason == written->cancel_reason);
}

/* Order Canceled Message: written and read back, then read and written back */
static void check_order_canceled_message(void) {
  OrderCanceledMessage sent;
  OrderCanceledMessage got;
  uint8_t wire[25];
  uint8_t again[25];

  any_order_canceled_message(&sent);
  assert(encode_order_canceled_message(&sent, wire, 0) == 25);
  lies_order_canceled_message(&sent, wire, 0);
  assert(decode_order_canceled_message(&got, wire, 0) == 25);
  equal_order_canceled_message(&got, &sent);

  for (size_t i = 0; i < 25; i++) { wire[i] = arbitrary(); }
  assert(decode_order_canceled_message(&got, wire, 0) == 25);
  assert(encode_order_canceled_message(&got, again, 0) == 25);
  for (size_t i = 0; i < 25; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cancel Rejected Message: 17 bytes --------------------------------------- */

/* The requested CancelOrder has been rejected. */
typedef struct {
  uint8_t transact_time[8];        /* bytes 0 to 7 */
  uint8_t orig_cl_ord_id[8];       /* bytes 8 to 15 */
  uint8_t cancel_rejected_reason;  /* byte 16 */
} CancelRejectedMessage;

/* any Cancel Rejected Message at all: every byte one the checker chooses */
static void any_cancel_rejected_message(CancelRejectedMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_cl_ord_id[i] = arbitrary(); }
  record->cancel_rejected_reason = arbitrary();
}

/* Cancel Rejected Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_cancel_rejected_message(const CancelRejectedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_cl_ord_id[i]; }
  wire[at++] = record->cancel_rejected_reason;

  return at;
}

/* Cancel Rejected Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_cancel_rejected_message(CancelRejectedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_cl_ord_id[i] = wire[at++]; }
  record->cancel_rejected_reason = wire[at++];

  return at;
}

/* every field of Cancel Rejected Message lies on the wire at its own offset */
static void lies_cancel_rejected_message(const CancelRejectedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->orig_cl_ord_id[i]); }
  assert(wire[at + 16] == record->cancel_rejected_reason);
}

/* what was read of Cancel Rejected Message is what was written, byte for byte */
static void equal_cancel_rejected_message(const CancelRejectedMessage *read, const CancelRejectedMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_cl_ord_id[i] == written->orig_cl_ord_id[i]); }
  assert(read->cancel_rejected_reason == written->cancel_rejected_reason);
}

/* Cancel Rejected Message: written and read back, then read and written back */
static void check_cancel_rejected_message(void) {
  CancelRejectedMessage sent;
  CancelRejectedMessage got;
  uint8_t wire[17];
  uint8_t again[17];

  any_cancel_rejected_message(&sent);
  assert(encode_cancel_rejected_message(&sent, wire, 0) == 17);
  lies_cancel_rejected_message(&sent, wire, 0);
  assert(decode_cancel_rejected_message(&got, wire, 0) == 17);
  equal_cancel_rejected_message(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_cancel_rejected_message(&got, wire, 0) == 17);
  assert(encode_cancel_rejected_message(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Executed Message: 49 bytes ---------------------------------------- */

/* An order has executed. */
typedef struct {
  uint8_t transact_time[8];     /* bytes 0 to 7 */
  uint8_t order_id[8];          /* bytes 8 to 15 */
  uint8_t cl_ord_id[8];         /* bytes 16 to 23 */
  uint8_t exec_price[8];        /* bytes 24 to 31 */
  uint8_t exec_id[8];           /* bytes 32 to 39 */
  uint8_t exec_qty[4];          /* bytes 40 to 43 */
  uint8_t leaves_qty[4];        /* bytes 44 to 47 */
  uint8_t liquidity_indicator;  /* byte 48 */
} OrderExecutedMessage;

/* any Order Executed Message at all: every byte one the checker chooses */
static void any_order_executed_message(OrderExecutedMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->exec_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->exec_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->exec_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = arbitrary(); }
  record->liquidity_indicator = arbitrary();
}

/* Order Executed Message to the wire: 49 bytes from at, returning where the next byte goes */
static size_t encode_order_executed_message(const OrderExecutedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->exec_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->exec_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->exec_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_qty[i]; }
  wire[at++] = record->liquidity_indicator;

  return at;
}

/* Order Executed Message off the wire: 49 bytes from at, returning where the next byte lies */
static size_t decode_order_executed_message(OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->exec_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->exec_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->exec_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = wire[at++]; }
  record->liquidity_indicator = wire[at++];

  return at;
}

/* every field of Order Executed Message lies on the wire at its own offset */
static void lies_order_executed_message(const OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->exec_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->exec_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->exec_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->leaves_qty[i]); }
  assert(wire[at + 48] == record->liquidity_indicator);
}

/* what was read of Order Executed Message is what was written, byte for byte */
static void equal_order_executed_message(const OrderExecutedMessage *read, const OrderExecutedMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->exec_price[i] == written->exec_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->exec_id[i] == written->exec_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->exec_qty[i] == written->exec_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
  assert(read->liquidity_indicator == written->liquidity_indicator);
}

/* Order Executed Message: written and read back, then read and written back */
static void check_order_executed_message(void) {
  OrderExecutedMessage sent;
  OrderExecutedMessage got;
  uint8_t wire[49];
  uint8_t again[49];

  any_order_executed_message(&sent);
  assert(encode_order_executed_message(&sent, wire, 0) == 49);
  lies_order_executed_message(&sent, wire, 0);
  assert(decode_order_executed_message(&got, wire, 0) == 49);
  equal_order_executed_message(&got, &sent);

  for (size_t i = 0; i < 49; i++) { wire[i] = arbitrary(); }
  assert(decode_order_executed_message(&got, wire, 0) == 49);
  assert(encode_order_executed_message(&got, again, 0) == 49);
  for (size_t i = 0; i < 49; i++) { assert(again[i] == wire[i]); }
}

/* ---- Self Match Prevented Message: 54 bytes ---------------------------------- */

/* Notification that a self-match was detected and prevented according to the order's self-match prevention instructions. The message reports the quantity that would have executed, the quantity that was canceled, and the remaining quantity still active on the book. */
typedef struct {
  uint8_t transact_time[8];        /* bytes 0 to 7 */
  uint8_t order_id[8];             /* bytes 8 to 15 */
  uint8_t cl_ord_id[8];            /* bytes 16 to 23 */
  uint8_t exec_price[8];           /* bytes 24 to 31 */
  uint8_t exec_id[8];              /* bytes 32 to 39 */
  uint8_t exec_qty[4];             /* bytes 40 to 43 */
  uint8_t canceled_qty[4];         /* bytes 44 to 47 */
  uint8_t leaves_qty[4];           /* bytes 48 to 51 */
  uint8_t liquidity_indicator;     /* byte 52 */
  uint8_t self_match_instruction;  /* byte 53 */
} SelfMatchPreventedMessage;

/* any Self Match Prevented Message at all: every byte one the checker chooses */
static void any_self_match_prevented_message(SelfMatchPreventedMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->exec_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->exec_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->exec_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->canceled_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = arbitrary(); }
  record->liquidity_indicator = arbitrary();
  record->self_match_instruction = arbitrary();
}

/* Self Match Prevented Message to the wire: 54 bytes from at, returning where the next byte goes */
static size_t encode_self_match_prevented_message(const SelfMatchPreventedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->exec_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->exec_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->exec_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->canceled_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_qty[i]; }
  wire[at++] = record->liquidity_indicator;
  wire[at++] = record->self_match_instruction;

  return at;
}

/* Self Match Prevented Message off the wire: 54 bytes from at, returning where the next byte lies */
static size_t decode_self_match_prevented_message(SelfMatchPreventedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->exec_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->exec_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->exec_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->canceled_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = wire[at++]; }
  record->liquidity_indicator = wire[at++];
  record->self_match_instruction = wire[at++];

  return at;
}

/* every field of Self Match Prevented Message lies on the wire at its own offset */
static void lies_self_match_prevented_message(const SelfMatchPreventedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->exec_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->exec_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->exec_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->canceled_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 48 + i] == record->leaves_qty[i]); }
  assert(wire[at + 52] == record->liquidity_indicator);
  assert(wire[at + 53] == record->self_match_instruction);
}

/* what was read of Self Match Prevented Message is what was written, byte for byte */
static void equal_self_match_prevented_message(const SelfMatchPreventedMessage *read, const SelfMatchPreventedMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->exec_price[i] == written->exec_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->exec_id[i] == written->exec_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->exec_qty[i] == written->exec_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->canceled_qty[i] == written->canceled_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
  assert(read->liquidity_indicator == written->liquidity_indicator);
  assert(read->self_match_instruction == written->self_match_instruction);
}

/* Self Match Prevented Message: written and read back, then read and written back */
static void check_self_match_prevented_message(void) {
  SelfMatchPreventedMessage sent;
  SelfMatchPreventedMessage got;
  uint8_t wire[54];
  uint8_t again[54];

  any_self_match_prevented_message(&sent);
  assert(encode_self_match_prevented_message(&sent, wire, 0) == 54);
  lies_self_match_prevented_message(&sent, wire, 0);
  assert(decode_self_match_prevented_message(&got, wire, 0) == 54);
  equal_self_match_prevented_message(&got, &sent);

  for (size_t i = 0; i < 54; i++) { wire[i] = arbitrary(); }
  assert(decode_self_match_prevented_message(&got, wire, 0) == 54);
  assert(encode_self_match_prevented_message(&got, again, 0) == 54);
  for (size_t i = 0; i < 54; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mass Cancel Result Message: 28 bytes ------------------------------------ */

/* Confirms sweep completion. Sent after all affected orders have been canceled. */
typedef struct {
  uint8_t transact_time[8];           /* bytes 0 to 7 */
  uint8_t mass_cancel_request_id[8];  /* bytes 8 to 15 */
  uint8_t mass_cancel_id[8];          /* bytes 16 to 23 */
  uint8_t canceled_count[4];          /* bytes 24 to 27 */
} MassCancelResultMessage;

/* any Mass Cancel Result Message at all: every byte one the checker chooses */
static void any_mass_cancel_result_message(MassCancelResultMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->mass_cancel_request_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->mass_cancel_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->canceled_count[i] = arbitrary(); }
}

/* Mass Cancel Result Message to the wire: 28 bytes from at, returning where the next byte goes */
static size_t encode_mass_cancel_result_message(const MassCancelResultMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mass_cancel_request_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mass_cancel_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->canceled_count[i]; }

  return at;
}

/* Mass Cancel Result Message off the wire: 28 bytes from at, returning where the next byte lies */
static size_t decode_mass_cancel_result_message(MassCancelResultMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->mass_cancel_request_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->mass_cancel_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->canceled_count[i] = wire[at++]; }

  return at;
}

/* every field of Mass Cancel Result Message lies on the wire at its own offset */
static void lies_mass_cancel_result_message(const MassCancelResultMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->mass_cancel_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->mass_cancel_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->canceled_count[i]); }
}

/* what was read of Mass Cancel Result Message is what was written, byte for byte */
static void equal_mass_cancel_result_message(const MassCancelResultMessage *read, const MassCancelResultMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->mass_cancel_request_id[i] == written->mass_cancel_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->mass_cancel_id[i] == written->mass_cancel_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->canceled_count[i] == written->canceled_count[i]); }
}

/* Mass Cancel Result Message: written and read back, then read and written back */
static void check_mass_cancel_result_message(void) {
  MassCancelResultMessage sent;
  MassCancelResultMessage got;
  uint8_t wire[28];
  uint8_t again[28];

  any_mass_cancel_result_message(&sent);
  assert(encode_mass_cancel_result_message(&sent, wire, 0) == 28);
  lies_mass_cancel_result_message(&sent, wire, 0);
  assert(decode_mass_cancel_result_message(&got, wire, 0) == 28);
  equal_mass_cancel_result_message(&got, &sent);

  for (size_t i = 0; i < 28; i++) { wire[i] = arbitrary(); }
  assert(decode_mass_cancel_result_message(&got, wire, 0) == 28);
  assert(encode_mass_cancel_result_message(&got, again, 0) == 28);
  for (size_t i = 0; i < 28; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_rake_message_header();
  check_logon_response_message();
  check_define_symbol_message();
  check_order_canceled_message();
  check_cancel_rejected_message();
  check_order_executed_message();
  check_self_match_prevented_message();
  check_mass_cancel_result_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
