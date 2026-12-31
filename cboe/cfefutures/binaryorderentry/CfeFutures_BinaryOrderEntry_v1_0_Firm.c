// cboe/cfefutures/binaryorderentry/CfeFutures_BinaryOrderEntry_v1_0_Firm.c
/*
 * Chicago Board Options Exchange Futures Binary Order Entry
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
 *   - a run of a stated number of entries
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

/* ---- Firm Message Header: 12 bytes ------------------------------------------- */

/* Message header of a packet sent by the firm */
typedef struct {
  uint8_t start_of_message[2];   /* bytes 0 to 1 */
  uint8_t message_length[2];     /* bytes 2 to 3 */
  uint8_t firm_message_type[2];  /* bytes 4 to 5 */
  uint8_t matching_unit;         /* byte 6 */
  uint8_t reserved_field;        /* byte 7 */
  uint8_t sequence_number[4];    /* bytes 8 to 11 */
} FirmMessageHeader;

/* any Firm Message Header at all: every byte one the checker chooses */
static void any_firm_message_header(FirmMessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->start_of_message[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->firm_message_type[i] = arbitrary(); }
  record->matching_unit = arbitrary();
  record->reserved_field = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
}

/* Firm Message Header to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_firm_message_header(const FirmMessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->start_of_message[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->firm_message_type[i]; }
  wire[at++] = record->matching_unit;
  wire[at++] = record->reserved_field;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }

  return at;
}

/* Firm Message Header off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_firm_message_header(FirmMessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->start_of_message[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->firm_message_type[i] = wire[at++]; }
  record->matching_unit = wire[at++];
  record->reserved_field = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Firm Message Header lies on the wire at its own offset */
static void lies_firm_message_header(const FirmMessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->start_of_message[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->firm_message_type[i]); }
  assert(wire[at + 6] == record->matching_unit);
  assert(wire[at + 7] == record->reserved_field);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->sequence_number[i]); }
}

/* what was read of Firm Message Header is what was written, byte for byte */
static void equal_firm_message_header(const FirmMessageHeader *read, const FirmMessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->start_of_message[i] == written->start_of_message[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->firm_message_type[i] == written->firm_message_type[i]); }
  assert(read->matching_unit == written->matching_unit);
  assert(read->reserved_field == written->reserved_field);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
}

/* Firm Message Header: written and read back, then read and written back */
static void check_firm_message_header(void) {
  FirmMessageHeader sent;
  FirmMessageHeader got;
  uint8_t wire[12];
  uint8_t again[12];

  any_firm_message_header(&sent);
  assert(encode_firm_message_header(&sent, wire, 0) == 12);
  lies_firm_message_header(&sent, wire, 0);
  assert(decode_firm_message_header(&got, wire, 0) == 12);
  equal_firm_message_header(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_firm_message_header(&got, wire, 0) == 12);
  assert(encode_firm_message_header(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Prevent Match: 3 bytes -------------------------------------------------- */

typedef struct {
  uint8_t mtp_modifier;      /* byte 0 */
  uint8_t unique_id_level;   /* byte 1 */
  uint8_t trading_group_id;  /* byte 2 */
} PreventMatch;

/* any Prevent Match at all: every byte one the checker chooses */
static void any_prevent_match(PreventMatch *record) {
  record->mtp_modifier = arbitrary();
  record->unique_id_level = arbitrary();
  record->trading_group_id = arbitrary();
}

/* Prevent Match to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_prevent_match(const PreventMatch *record, uint8_t *wire, size_t at) {
  wire[at++] = record->mtp_modifier;
  wire[at++] = record->unique_id_level;
  wire[at++] = record->trading_group_id;

  return at;
}

/* Prevent Match off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_prevent_match(PreventMatch *record, const uint8_t *wire, size_t at) {
  record->mtp_modifier = wire[at++];
  record->unique_id_level = wire[at++];
  record->trading_group_id = wire[at++];

  return at;
}

/* every field of Prevent Match lies on the wire at its own offset */
static void lies_prevent_match(const PreventMatch *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->mtp_modifier);
  assert(wire[at + 1] == record->unique_id_level);
  assert(wire[at + 2] == record->trading_group_id);
}

/* what was read of Prevent Match is what was written, byte for byte */
static void equal_prevent_match(const PreventMatch *read, const PreventMatch *written) {
  assert(read->mtp_modifier == written->mtp_modifier);
  assert(read->unique_id_level == written->unique_id_level);
  assert(read->trading_group_id == written->trading_group_id);
}

/* Prevent Match: written and read back, then read and written back */
static void check_prevent_match(void) {
  PreventMatch sent;
  PreventMatch got;
  uint8_t wire[3];
  uint8_t again[3];

  any_prevent_match(&sent);
  assert(encode_prevent_match(&sent, wire, 0) == 3);
  lies_prevent_match(&sent, wire, 0);
  assert(decode_prevent_match(&got, wire, 0) == 3);
  equal_prevent_match(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_prevent_match(&got, wire, 0) == 3);
  assert(encode_prevent_match(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- New Order: 129 bytes ---------------------------------------------------- */

/* New order futures message */
typedef struct {
  uint8_t cl_ord_id[20];             /* bytes 0 to 19 */
  uint8_t side;                      /* byte 20 */
  uint8_t order_qty[4];              /* bytes 21 to 24 */
  uint8_t clearing_firm[4];          /* bytes 25 to 28 */
  uint8_t clearing_account[4];       /* bytes 29 to 32 */
  uint8_t price[8];                  /* bytes 33 to 40 */
  uint8_t ord_type;                  /* byte 41 */
  uint8_t time_in_force;             /* byte 42 */
  uint8_t min_qty[4];                /* bytes 43 to 46 */
  uint8_t symbol[8];                 /* bytes 47 to 54 */
  uint8_t capacity;                  /* byte 55 */
  uint8_t account[16];               /* bytes 56 to 71 */
  PreventMatch prevent_match;        /* bytes 72 to 74 */
  uint8_t expire_time[8];            /* bytes 75 to 82 */
  uint8_t maturity_date[4];          /* bytes 83 to 86 */
  uint8_t open_close;                /* byte 87 */
  uint8_t cmta_number[4];            /* bytes 88 to 91 */
  uint8_t stop_px[8];                /* bytes 92 to 99 */
  uint8_t custom_group_id[2];        /* bytes 100 to 101 */
  uint8_t cti_code;                  /* byte 102 */
  uint8_t manual_order_indicator;    /* byte 103 */
  uint8_t oeo_id[18];                /* bytes 104 to 121 */
  uint8_t frequent_trader_id[6];     /* bytes 122 to 127 */
  uint8_t cust_order_handling_inst;  /* byte 128 */
} NewOrder;

/* any New Order at all: every byte one the checker chooses */
static void any_new_order(NewOrder *record) {
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_account[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->ord_type = arbitrary();
  record->time_in_force = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  record->capacity = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->account[i] = arbitrary(); }
  any_prevent_match(&record->prevent_match);
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->maturity_date[i] = arbitrary(); }
  record->open_close = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->cmta_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->custom_group_id[i] = arbitrary(); }
  record->cti_code = arbitrary();
  record->manual_order_indicator = arbitrary();
  for (size_t i = 0; i < 18; i++) { record->oeo_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->frequent_trader_id[i] = arbitrary(); }
  record->cust_order_handling_inst = arbitrary();
}

/* New Order to the wire: 129 bytes from at, returning where the next byte goes */
static size_t encode_new_order(const NewOrder *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_account[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->ord_type;
  wire[at++] = record->time_in_force;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->capacity;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->account[i]; }
  at = encode_prevent_match(&record->prevent_match, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expire_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->maturity_date[i]; }
  wire[at++] = record->open_close;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cmta_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stop_px[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->custom_group_id[i]; }
  wire[at++] = record->cti_code;
  wire[at++] = record->manual_order_indicator;
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->oeo_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->frequent_trader_id[i]; }
  wire[at++] = record->cust_order_handling_inst;

  return at;
}

/* New Order off the wire: 129 bytes from at, returning where the next byte lies */
static size_t decode_new_order(NewOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_account[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->ord_type = wire[at++];
  record->time_in_force = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  record->capacity = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->account[i] = wire[at++]; }
  at = decode_prevent_match(&record->prevent_match, wire, at);
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->maturity_date[i] = wire[at++]; }
  record->open_close = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->cmta_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->custom_group_id[i] = wire[at++]; }
  record->cti_code = wire[at++];
  record->manual_order_indicator = wire[at++];
  for (size_t i = 0; i < 18; i++) { record->oeo_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->frequent_trader_id[i] = wire[at++]; }
  record->cust_order_handling_inst = wire[at++];

  return at;
}

/* every field of New Order lies on the wire at its own offset */
static void lies_new_order(const NewOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->cl_ord_id[i]); }
  assert(wire[at + 20] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 21 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->clearing_account[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 33 + i] == record->price[i]); }
  assert(wire[at + 41] == record->ord_type);
  assert(wire[at + 42] == record->time_in_force);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 43 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 47 + i] == record->symbol[i]); }
  assert(wire[at + 55] == record->capacity);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 56 + i] == record->account[i]); }
  lies_prevent_match(&record->prevent_match, wire, at + 72);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 75 + i] == record->expire_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 83 + i] == record->maturity_date[i]); }
  assert(wire[at + 87] == record->open_close);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 88 + i] == record->cmta_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 92 + i] == record->stop_px[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 100 + i] == record->custom_group_id[i]); }
  assert(wire[at + 102] == record->cti_code);
  assert(wire[at + 103] == record->manual_order_indicator);
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 104 + i] == record->oeo_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 122 + i] == record->frequent_trader_id[i]); }
  assert(wire[at + 128] == record->cust_order_handling_inst);
}

/* what was read of New Order is what was written, byte for byte */
static void equal_new_order(const NewOrder *read, const NewOrder *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_account[i] == written->clearing_account[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->ord_type == written->ord_type);
  assert(read->time_in_force == written->time_in_force);
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->capacity == written->capacity);
  for (size_t i = 0; i < 16; i++) { assert(read->account[i] == written->account[i]); }
  equal_prevent_match(&read->prevent_match, &written->prevent_match);
  for (size_t i = 0; i < 8; i++) { assert(read->expire_time[i] == written->expire_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->maturity_date[i] == written->maturity_date[i]); }
  assert(read->open_close == written->open_close);
  for (size_t i = 0; i < 4; i++) { assert(read->cmta_number[i] == written->cmta_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stop_px[i] == written->stop_px[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->custom_group_id[i] == written->custom_group_id[i]); }
  assert(read->cti_code == written->cti_code);
  assert(read->manual_order_indicator == written->manual_order_indicator);
  for (size_t i = 0; i < 18; i++) { assert(read->oeo_id[i] == written->oeo_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->frequent_trader_id[i] == written->frequent_trader_id[i]); }
  assert(read->cust_order_handling_inst == written->cust_order_handling_inst);
}

/* New Order: written and read back, then read and written back */
static void check_new_order(void) {
  NewOrder sent;
  NewOrder got;
  uint8_t wire[129];
  uint8_t again[129];

  any_new_order(&sent);
  assert(encode_new_order(&sent, wire, 0) == 129);
  lies_new_order(&sent, wire, 0);
  assert(decode_new_order(&got, wire, 0) == 129);
  equal_new_order(&got, &sent);

  for (size_t i = 0; i < 129; i++) { wire[i] = arbitrary(); }
  assert(decode_new_order(&got, wire, 0) == 129);
  assert(encode_new_order(&got, again, 0) == 129);
  for (size_t i = 0; i < 129; i++) { assert(again[i] == wire[i]); }
}

/* ---- Modify Order: 92 bytes -------------------------------------------------- */

/* Request to modify an order */
typedef struct {
  uint8_t cl_ord_id[20];             /* bytes 0 to 19 */
  uint8_t orig_cl_ord_id[20];        /* bytes 20 to 39 */
  uint8_t clearing_firm[4];          /* bytes 40 to 43 */
  uint8_t order_qty[4];              /* bytes 44 to 47 */
  uint8_t price[8];                  /* bytes 48 to 55 */
  uint8_t ord_type;                  /* byte 56 */
  uint8_t cancel_orig_on_reject;     /* byte 57 */
  uint8_t stop_px[8];                /* bytes 58 to 65 */
  uint8_t manual_order_indicator;    /* byte 66 */
  uint8_t oeo_id[18];                /* bytes 67 to 84 */
  uint8_t frequent_trader_id[6];     /* bytes 85 to 90 */
  uint8_t cust_order_handling_inst;  /* byte 91 */
} ModifyOrder;

/* any Modify Order at all: every byte one the checker chooses */
static void any_modify_order(ModifyOrder *record) {
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->orig_cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->ord_type = arbitrary();
  record->cancel_orig_on_reject = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = arbitrary(); }
  record->manual_order_indicator = arbitrary();
  for (size_t i = 0; i < 18; i++) { record->oeo_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->frequent_trader_id[i] = arbitrary(); }
  record->cust_order_handling_inst = arbitrary();
}

/* Modify Order to the wire: 92 bytes from at, returning where the next byte goes */
static size_t encode_modify_order(const ModifyOrder *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->orig_cl_ord_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->ord_type;
  wire[at++] = record->cancel_orig_on_reject;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stop_px[i]; }
  wire[at++] = record->manual_order_indicator;
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->oeo_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->frequent_trader_id[i]; }
  wire[at++] = record->cust_order_handling_inst;

  return at;
}

/* Modify Order off the wire: 92 bytes from at, returning where the next byte lies */
static size_t decode_modify_order(ModifyOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->orig_cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->ord_type = wire[at++];
  record->cancel_orig_on_reject = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = wire[at++]; }
  record->manual_order_indicator = wire[at++];
  for (size_t i = 0; i < 18; i++) { record->oeo_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->frequent_trader_id[i] = wire[at++]; }
  record->cust_order_handling_inst = wire[at++];

  return at;
}

/* every field of Modify Order lies on the wire at its own offset */
static void lies_modify_order(const ModifyOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 20 + i] == record->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->price[i]); }
  assert(wire[at + 56] == record->ord_type);
  assert(wire[at + 57] == record->cancel_orig_on_reject);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 58 + i] == record->stop_px[i]); }
  assert(wire[at + 66] == record->manual_order_indicator);
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 67 + i] == record->oeo_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 85 + i] == record->frequent_trader_id[i]); }
  assert(wire[at + 91] == record->cust_order_handling_inst);
}

/* what was read of Modify Order is what was written, byte for byte */
static void equal_modify_order(const ModifyOrder *read, const ModifyOrder *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->orig_cl_ord_id[i] == written->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->ord_type == written->ord_type);
  assert(read->cancel_orig_on_reject == written->cancel_orig_on_reject);
  for (size_t i = 0; i < 8; i++) { assert(read->stop_px[i] == written->stop_px[i]); }
  assert(read->manual_order_indicator == written->manual_order_indicator);
  for (size_t i = 0; i < 18; i++) { assert(read->oeo_id[i] == written->oeo_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->frequent_trader_id[i] == written->frequent_trader_id[i]); }
  assert(read->cust_order_handling_inst == written->cust_order_handling_inst);
}

/* Modify Order: written and read back, then read and written back */
static void check_modify_order(void) {
  ModifyOrder sent;
  ModifyOrder got;
  uint8_t wire[92];
  uint8_t again[92];

  any_modify_order(&sent);
  assert(encode_modify_order(&sent, wire, 0) == 92);
  lies_modify_order(&sent, wire, 0);
  assert(decode_modify_order(&got, wire, 0) == 92);
  equal_modify_order(&got, &sent);

  for (size_t i = 0; i < 92; i++) { wire[i] = arbitrary(); }
  assert(decode_modify_order(&got, wire, 0) == 92);
  assert(encode_modify_order(&got, again, 0) == 92);
  for (size_t i = 0; i < 92; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cancel Order: 43 bytes -------------------------------------------------- */

/* Request to cancel a single order or quote */
typedef struct {
  uint8_t orig_cl_ord_id[20];      /* bytes 0 to 19 */
  uint8_t clearing_firm[4];        /* bytes 20 to 23 */
  uint8_t manual_order_indicator;  /* byte 24 */
  uint8_t oeo_id[18];              /* bytes 25 to 42 */
} CancelOrder;

/* any Cancel Order at all: every byte one the checker chooses */
static void any_cancel_order(CancelOrder *record) {
  for (size_t i = 0; i < 20; i++) { record->orig_cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  record->manual_order_indicator = arbitrary();
  for (size_t i = 0; i < 18; i++) { record->oeo_id[i] = arbitrary(); }
}

/* Cancel Order to the wire: 43 bytes from at, returning where the next byte goes */
static size_t encode_cancel_order(const CancelOrder *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->orig_cl_ord_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  wire[at++] = record->manual_order_indicator;
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->oeo_id[i]; }

  return at;
}

/* Cancel Order off the wire: 43 bytes from at, returning where the next byte lies */
static size_t decode_cancel_order(CancelOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->orig_cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  record->manual_order_indicator = wire[at++];
  for (size_t i = 0; i < 18; i++) { record->oeo_id[i] = wire[at++]; }

  return at;
}

/* every field of Cancel Order lies on the wire at its own offset */
static void lies_cancel_order(const CancelOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->clearing_firm[i]); }
  assert(wire[at + 24] == record->manual_order_indicator);
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 25 + i] == record->oeo_id[i]); }
}

/* what was read of Cancel Order is what was written, byte for byte */
static void equal_cancel_order(const CancelOrder *read, const CancelOrder *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->orig_cl_ord_id[i] == written->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  assert(read->manual_order_indicator == written->manual_order_indicator);
  for (size_t i = 0; i < 18; i++) { assert(read->oeo_id[i] == written->oeo_id[i]); }
}

/* Cancel Order: written and read back, then read and written back */
static void check_cancel_order(void) {
  CancelOrder sent;
  CancelOrder got;
  uint8_t wire[43];
  uint8_t again[43];

  any_cancel_order(&sent);
  assert(encode_cancel_order(&sent, wire, 0) == 43);
  lies_cancel_order(&sent, wire, 0);
  assert(decode_cancel_order(&got, wire, 0) == 43);
  equal_cancel_order(&got, &sent);

  for (size_t i = 0; i < 43; i++) { wire[i] = arbitrary(); }
  assert(decode_cancel_order(&got, wire, 0) == 43);
  assert(encode_cancel_order(&got, again, 0) == 43);
  for (size_t i = 0; i < 43; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mass Cancel Inst: 16 bytes ---------------------------------------------- */

typedef struct {
  uint8_t clearing_firm_filter;     /* byte 0 */
  uint8_t acknowledgement_style;    /* byte 1 */
  uint8_t lockout_instruction;      /* byte 2 */
  uint8_t instrument_type_filter;   /* byte 3 */
  uint8_t gtc_order_filter;         /* byte 4 */
  uint8_t instruction_details[11];  /* bytes 5 to 15 */
} MassCancelInst;

/* any Mass Cancel Inst at all: every byte one the checker chooses */
static void any_mass_cancel_inst(MassCancelInst *record) {
  record->clearing_firm_filter = arbitrary();
  record->acknowledgement_style = arbitrary();
  record->lockout_instruction = arbitrary();
  record->instrument_type_filter = arbitrary();
  record->gtc_order_filter = arbitrary();
  for (size_t i = 0; i < 11; i++) { record->instruction_details[i] = arbitrary(); }
}

/* Mass Cancel Inst to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_mass_cancel_inst(const MassCancelInst *record, uint8_t *wire, size_t at) {
  wire[at++] = record->clearing_firm_filter;
  wire[at++] = record->acknowledgement_style;
  wire[at++] = record->lockout_instruction;
  wire[at++] = record->instrument_type_filter;
  wire[at++] = record->gtc_order_filter;
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->instruction_details[i]; }

  return at;
}

/* Mass Cancel Inst off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_mass_cancel_inst(MassCancelInst *record, const uint8_t *wire, size_t at) {
  record->clearing_firm_filter = wire[at++];
  record->acknowledgement_style = wire[at++];
  record->lockout_instruction = wire[at++];
  record->instrument_type_filter = wire[at++];
  record->gtc_order_filter = wire[at++];
  for (size_t i = 0; i < 11; i++) { record->instruction_details[i] = wire[at++]; }

  return at;
}

/* every field of Mass Cancel Inst lies on the wire at its own offset */
static void lies_mass_cancel_inst(const MassCancelInst *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->clearing_firm_filter);
  assert(wire[at + 1] == record->acknowledgement_style);
  assert(wire[at + 2] == record->lockout_instruction);
  assert(wire[at + 3] == record->instrument_type_filter);
  assert(wire[at + 4] == record->gtc_order_filter);
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 5 + i] == record->instruction_details[i]); }
}

/* what was read of Mass Cancel Inst is what was written, byte for byte */
static void equal_mass_cancel_inst(const MassCancelInst *read, const MassCancelInst *written) {
  assert(read->clearing_firm_filter == written->clearing_firm_filter);
  assert(read->acknowledgement_style == written->acknowledgement_style);
  assert(read->lockout_instruction == written->lockout_instruction);
  assert(read->instrument_type_filter == written->instrument_type_filter);
  assert(read->gtc_order_filter == written->gtc_order_filter);
  for (size_t i = 0; i < 11; i++) { assert(read->instruction_details[i] == written->instruction_details[i]); }
}

/* Mass Cancel Inst: written and read back, then read and written back */
static void check_mass_cancel_inst(void) {
  MassCancelInst sent;
  MassCancelInst got;
  uint8_t wire[16];
  uint8_t again[16];

  any_mass_cancel_inst(&sent);
  assert(encode_mass_cancel_inst(&sent, wire, 0) == 16);
  lies_mass_cancel_inst(&sent, wire, 0);
  assert(decode_mass_cancel_inst(&got, wire, 0) == 16);
  equal_mass_cancel_inst(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_mass_cancel_inst(&got, wire, 0) == 16);
  assert(encode_mass_cancel_inst(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mass Cancel Order: 65 bytes --------------------------------------------- */

/* A Mass Cancel Order message is a request to cancel a group of orders or quotes */
typedef struct {
  uint8_t mass_cancel_id[20];       /* bytes 0 to 19 */
  uint8_t clearing_firm[4];         /* bytes 20 to 23 */
  uint8_t product_name[6];          /* bytes 24 to 29 */
  MassCancelInst mass_cancel_inst;  /* bytes 30 to 45 */
  uint8_t manual_order_indicator;   /* byte 46 */
  uint8_t oeo_id[18];               /* bytes 47 to 64 */
} MassCancelOrder;

/* any Mass Cancel Order at all: every byte one the checker chooses */
static void any_mass_cancel_order(MassCancelOrder *record) {
  for (size_t i = 0; i < 20; i++) { record->mass_cancel_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->product_name[i] = arbitrary(); }
  any_mass_cancel_inst(&record->mass_cancel_inst);
  record->manual_order_indicator = arbitrary();
  for (size_t i = 0; i < 18; i++) { record->oeo_id[i] = arbitrary(); }
}

/* Mass Cancel Order to the wire: 65 bytes from at, returning where the next byte goes */
static size_t encode_mass_cancel_order(const MassCancelOrder *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mass_cancel_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->product_name[i]; }
  at = encode_mass_cancel_inst(&record->mass_cancel_inst, wire, at);
  wire[at++] = record->manual_order_indicator;
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->oeo_id[i]; }

  return at;
}

/* Mass Cancel Order off the wire: 65 bytes from at, returning where the next byte lies */
static size_t decode_mass_cancel_order(MassCancelOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->mass_cancel_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->product_name[i] = wire[at++]; }
  at = decode_mass_cancel_inst(&record->mass_cancel_inst, wire, at);
  record->manual_order_indicator = wire[at++];
  for (size_t i = 0; i < 18; i++) { record->oeo_id[i] = wire[at++]; }

  return at;
}

/* every field of Mass Cancel Order lies on the wire at its own offset */
static void lies_mass_cancel_order(const MassCancelOrder *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->mass_cancel_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 24 + i] == record->product_name[i]); }
  lies_mass_cancel_inst(&record->mass_cancel_inst, wire, at + 30);
  assert(wire[at + 46] == record->manual_order_indicator);
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 47 + i] == record->oeo_id[i]); }
}

/* what was read of Mass Cancel Order is what was written, byte for byte */
static void equal_mass_cancel_order(const MassCancelOrder *read, const MassCancelOrder *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->mass_cancel_id[i] == written->mass_cancel_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->product_name[i] == written->product_name[i]); }
  equal_mass_cancel_inst(&read->mass_cancel_inst, &written->mass_cancel_inst);
  assert(read->manual_order_indicator == written->manual_order_indicator);
  for (size_t i = 0; i < 18; i++) { assert(read->oeo_id[i] == written->oeo_id[i]); }
}

/* Mass Cancel Order: written and read back, then read and written back */
static void check_mass_cancel_order(void) {
  MassCancelOrder sent;
  MassCancelOrder got;
  uint8_t wire[65];
  uint8_t again[65];

  any_mass_cancel_order(&sent);
  assert(encode_mass_cancel_order(&sent, wire, 0) == 65);
  lies_mass_cancel_order(&sent, wire, 0);
  assert(decode_mass_cancel_order(&got, wire, 0) == 65);
  equal_mass_cancel_order(&got, &sent);

  for (size_t i = 0; i < 65; i++) { wire[i] = arbitrary(); }
  assert(decode_mass_cancel_order(&got, wire, 0) == 65);
  assert(encode_mass_cancel_order(&got, again, 0) == 65);
  for (size_t i = 0; i < 65; i++) { assert(again[i] == wire[i]); }
}

/* ---- Purge Orders: 68 bytes -------------------------------------------------- */

/* Request to cancel a group of orders or quotes across all the TPH's sessions for that port’s matching unit */
typedef struct {
  uint8_t mass_cancel_id[20];       /* bytes 0 to 19 */
  uint8_t clearing_firm[4];         /* bytes 20 to 23 */
  uint8_t product_name[6];          /* bytes 24 to 29 */
  MassCancelInst mass_cancel_inst;  /* bytes 30 to 45 */
  uint8_t manual_order_indicator;   /* byte 46 */
  uint8_t oeo_id[18];               /* bytes 47 to 64 */
  uint8_t custom_group_id_cnt;      /* byte 65 */
  uint8_t custom_group_id[2];       /* bytes 66 to 67 */
} PurgeOrders;

/* any Purge Orders at all: every byte one the checker chooses */
static void any_purge_orders(PurgeOrders *record) {
  for (size_t i = 0; i < 20; i++) { record->mass_cancel_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->product_name[i] = arbitrary(); }
  any_mass_cancel_inst(&record->mass_cancel_inst);
  record->manual_order_indicator = arbitrary();
  for (size_t i = 0; i < 18; i++) { record->oeo_id[i] = arbitrary(); }
  record->custom_group_id_cnt = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->custom_group_id[i] = arbitrary(); }
}

/* Purge Orders to the wire: 68 bytes from at, returning where the next byte goes */
static size_t encode_purge_orders(const PurgeOrders *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mass_cancel_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->product_name[i]; }
  at = encode_mass_cancel_inst(&record->mass_cancel_inst, wire, at);
  wire[at++] = record->manual_order_indicator;
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->oeo_id[i]; }
  wire[at++] = record->custom_group_id_cnt;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->custom_group_id[i]; }

  return at;
}

/* Purge Orders off the wire: 68 bytes from at, returning where the next byte lies */
static size_t decode_purge_orders(PurgeOrders *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->mass_cancel_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->product_name[i] = wire[at++]; }
  at = decode_mass_cancel_inst(&record->mass_cancel_inst, wire, at);
  record->manual_order_indicator = wire[at++];
  for (size_t i = 0; i < 18; i++) { record->oeo_id[i] = wire[at++]; }
  record->custom_group_id_cnt = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->custom_group_id[i] = wire[at++]; }

  return at;
}

/* every field of Purge Orders lies on the wire at its own offset */
static void lies_purge_orders(const PurgeOrders *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->mass_cancel_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 24 + i] == record->product_name[i]); }
  lies_mass_cancel_inst(&record->mass_cancel_inst, wire, at + 30);
  assert(wire[at + 46] == record->manual_order_indicator);
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 47 + i] == record->oeo_id[i]); }
  assert(wire[at + 65] == record->custom_group_id_cnt);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 66 + i] == record->custom_group_id[i]); }
}

/* what was read of Purge Orders is what was written, byte for byte */
static void equal_purge_orders(const PurgeOrders *read, const PurgeOrders *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->mass_cancel_id[i] == written->mass_cancel_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->product_name[i] == written->product_name[i]); }
  equal_mass_cancel_inst(&read->mass_cancel_inst, &written->mass_cancel_inst);
  assert(read->manual_order_indicator == written->manual_order_indicator);
  for (size_t i = 0; i < 18; i++) { assert(read->oeo_id[i] == written->oeo_id[i]); }
  assert(read->custom_group_id_cnt == written->custom_group_id_cnt);
  for (size_t i = 0; i < 2; i++) { assert(read->custom_group_id[i] == written->custom_group_id[i]); }
}

/* Purge Orders: written and read back, then read and written back */
static void check_purge_orders(void) {
  PurgeOrders sent;
  PurgeOrders got;
  uint8_t wire[68];
  uint8_t again[68];

  any_purge_orders(&sent);
  assert(encode_purge_orders(&sent, wire, 0) == 68);
  lies_purge_orders(&sent, wire, 0);
  assert(decode_purge_orders(&got, wire, 0) == 68);
  equal_purge_orders(&got, &sent);

  for (size_t i = 0; i < 68; i++) { wire[i] = arbitrary(); }
  assert(decode_purge_orders(&got, wire, 0) == 68);
  assert(encode_purge_orders(&got, again, 0) == 68);
  for (size_t i = 0; i < 68; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_firm_message_header();
  check_prevent_match();
  check_new_order();
  check_modify_order();
  check_cancel_order();
  check_mass_cancel_inst();
  check_mass_cancel_order();
  check_purge_orders();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
