// cboe/cxeequities/binaryorderentry/CxeEquities_BinaryOrderEntry_v1_3_Firm.c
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
 *   - a run of a stated number of entries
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

/* ---- New Order Eu Equities V 1: 122 bytes ------------------------------------ */

/* Submits a new order; every field is fixed and must be present */
typedef struct {
  uint8_t clearing_firm[4];         /* bytes 0 to 3 */
  uint8_t clearing_account[4];      /* bytes 4 to 7 */
  uint8_t cl_ord_id[20];            /* bytes 8 to 27 */
  uint8_t symbol[8];                /* bytes 28 to 35 */
  uint8_t price[8];                 /* bytes 36 to 43 */
  uint8_t order_qty[4];             /* bytes 44 to 47 */
  uint8_t min_qty[4];               /* bytes 48 to 51 */
  uint8_t max_floor[4];             /* bytes 52 to 55 */
  uint8_t peg_difference[8];        /* bytes 56 to 63 */
  uint8_t expire_time[8];           /* bytes 64 to 71 */
  uint8_t routing_inst_2[2];        /* bytes 72 to 73 */
  uint8_t book_inst[2];             /* bytes 74 to 75 */
  uint8_t side;                     /* byte 76 */
  uint8_t ord_type;                 /* byte 77 */
  uint8_t time_in_force;            /* byte 78 */
  uint8_t exec_inst;                /* byte 79 */
  uint8_t ext_exec_inst;            /* byte 80 */
  uint8_t display_indicator;        /* byte 81 */
  uint8_t capacity;                 /* byte 82 */
  uint8_t liquidity_provision;      /* byte 83 */
  uint8_t account[16];              /* bytes 84 to 99 */
  uint8_t client_id[4];             /* bytes 100 to 103 */
  uint8_t investor_id[4];           /* bytes 104 to 107 */
  uint8_t executor_id[4];           /* bytes 108 to 111 */
  uint8_t risk_group_id[2];         /* bytes 112 to 113 */
  uint8_t client_qualified_role;    /* byte 114 */
  uint8_t investor_qualified_role;  /* byte 115 */
  uint8_t executor_qualified_role;  /* byte 116 */
  uint8_t order_origination;        /* byte 117 */
  uint8_t algorithmic_indicator;    /* byte 118 */
  PreventMatch prevent_match;       /* bytes 119 to 121 */
} NewOrderEuEquitiesV1;

/* any New Order Eu Equities V 1 at all: every byte one the checker chooses */
static void any_new_order_eu_equities_v1(NewOrderEuEquitiesV1 *record) {
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_account[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->max_floor[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->peg_difference[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->routing_inst_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->book_inst[i] = arbitrary(); }
  record->side = arbitrary();
  record->ord_type = arbitrary();
  record->time_in_force = arbitrary();
  record->exec_inst = arbitrary();
  record->ext_exec_inst = arbitrary();
  record->display_indicator = arbitrary();
  record->capacity = arbitrary();
  record->liquidity_provision = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->account[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->client_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->investor_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executor_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->risk_group_id[i] = arbitrary(); }
  record->client_qualified_role = arbitrary();
  record->investor_qualified_role = arbitrary();
  record->executor_qualified_role = arbitrary();
  record->order_origination = arbitrary();
  record->algorithmic_indicator = arbitrary();
  any_prevent_match(&record->prevent_match);
}

/* New Order Eu Equities V 1 to the wire: 122 bytes from at, returning where the next byte goes */
static size_t encode_new_order_eu_equities_v1(const NewOrderEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_account[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->max_floor[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->peg_difference[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expire_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->routing_inst_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->book_inst[i]; }
  wire[at++] = record->side;
  wire[at++] = record->ord_type;
  wire[at++] = record->time_in_force;
  wire[at++] = record->exec_inst;
  wire[at++] = record->ext_exec_inst;
  wire[at++] = record->display_indicator;
  wire[at++] = record->capacity;
  wire[at++] = record->liquidity_provision;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->account[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->investor_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executor_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->risk_group_id[i]; }
  wire[at++] = record->client_qualified_role;
  wire[at++] = record->investor_qualified_role;
  wire[at++] = record->executor_qualified_role;
  wire[at++] = record->order_origination;
  wire[at++] = record->algorithmic_indicator;
  at = encode_prevent_match(&record->prevent_match, wire, at);

  return at;
}

/* New Order Eu Equities V 1 off the wire: 122 bytes from at, returning where the next byte lies */
static size_t decode_new_order_eu_equities_v1(NewOrderEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_account[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->max_floor[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->peg_difference[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->routing_inst_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->book_inst[i] = wire[at++]; }
  record->side = wire[at++];
  record->ord_type = wire[at++];
  record->time_in_force = wire[at++];
  record->exec_inst = wire[at++];
  record->ext_exec_inst = wire[at++];
  record->display_indicator = wire[at++];
  record->capacity = wire[at++];
  record->liquidity_provision = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->account[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->client_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->investor_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executor_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->risk_group_id[i] = wire[at++]; }
  record->client_qualified_role = wire[at++];
  record->investor_qualified_role = wire[at++];
  record->executor_qualified_role = wire[at++];
  record->order_origination = wire[at++];
  record->algorithmic_indicator = wire[at++];
  at = decode_prevent_match(&record->prevent_match, wire, at);

  return at;
}

/* every field of New Order Eu Equities V 1 lies on the wire at its own offset */
static void lies_new_order_eu_equities_v1(const NewOrderEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->clearing_account[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 8 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 48 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->max_floor[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->peg_difference[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 64 + i] == record->expire_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 72 + i] == record->routing_inst_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 74 + i] == record->book_inst[i]); }
  assert(wire[at + 76] == record->side);
  assert(wire[at + 77] == record->ord_type);
  assert(wire[at + 78] == record->time_in_force);
  assert(wire[at + 79] == record->exec_inst);
  assert(wire[at + 80] == record->ext_exec_inst);
  assert(wire[at + 81] == record->display_indicator);
  assert(wire[at + 82] == record->capacity);
  assert(wire[at + 83] == record->liquidity_provision);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 84 + i] == record->account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 100 + i] == record->client_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 104 + i] == record->investor_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 108 + i] == record->executor_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 112 + i] == record->risk_group_id[i]); }
  assert(wire[at + 114] == record->client_qualified_role);
  assert(wire[at + 115] == record->investor_qualified_role);
  assert(wire[at + 116] == record->executor_qualified_role);
  assert(wire[at + 117] == record->order_origination);
  assert(wire[at + 118] == record->algorithmic_indicator);
  lies_prevent_match(&record->prevent_match, wire, at + 119);
}

/* what was read of New Order Eu Equities V 1 is what was written, byte for byte */
static void equal_new_order_eu_equities_v1(const NewOrderEuEquitiesV1 *read, const NewOrderEuEquitiesV1 *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_account[i] == written->clearing_account[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->max_floor[i] == written->max_floor[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->peg_difference[i] == written->peg_difference[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->expire_time[i] == written->expire_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->routing_inst_2[i] == written->routing_inst_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->book_inst[i] == written->book_inst[i]); }
  assert(read->side == written->side);
  assert(read->ord_type == written->ord_type);
  assert(read->time_in_force == written->time_in_force);
  assert(read->exec_inst == written->exec_inst);
  assert(read->ext_exec_inst == written->ext_exec_inst);
  assert(read->display_indicator == written->display_indicator);
  assert(read->capacity == written->capacity);
  assert(read->liquidity_provision == written->liquidity_provision);
  for (size_t i = 0; i < 16; i++) { assert(read->account[i] == written->account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->client_id[i] == written->client_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->investor_id[i] == written->investor_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executor_id[i] == written->executor_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->risk_group_id[i] == written->risk_group_id[i]); }
  assert(read->client_qualified_role == written->client_qualified_role);
  assert(read->investor_qualified_role == written->investor_qualified_role);
  assert(read->executor_qualified_role == written->executor_qualified_role);
  assert(read->order_origination == written->order_origination);
  assert(read->algorithmic_indicator == written->algorithmic_indicator);
  equal_prevent_match(&read->prevent_match, &written->prevent_match);
}

/* New Order Eu Equities V 1: written and read back, then read and written back */
static void check_new_order_eu_equities_v1(void) {
  NewOrderEuEquitiesV1 sent;
  NewOrderEuEquitiesV1 got;
  uint8_t wire[122];
  uint8_t again[122];

  any_new_order_eu_equities_v1(&sent);
  assert(encode_new_order_eu_equities_v1(&sent, wire, 0) == 122);
  lies_new_order_eu_equities_v1(&sent, wire, 0);
  assert(decode_new_order_eu_equities_v1(&got, wire, 0) == 122);
  equal_new_order_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 122; i++) { wire[i] = arbitrary(); }
  assert(decode_new_order_eu_equities_v1(&got, wire, 0) == 122);
  assert(encode_new_order_eu_equities_v1(&got, again, 0) == 122);
  for (size_t i = 0; i < 122; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cancel Order Eu Equities V 1: 24 bytes ---------------------------------- */

/* Requests cancellation of a resting order */
typedef struct {
  uint8_t clearing_firm[4];    /* bytes 0 to 3 */
  uint8_t orig_cl_ord_id[20];  /* bytes 4 to 23 */
} CancelOrderEuEquitiesV1;

/* any Cancel Order Eu Equities V 1 at all: every byte one the checker chooses */
static void any_cancel_order_eu_equities_v1(CancelOrderEuEquitiesV1 *record) {
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->orig_cl_ord_id[i] = arbitrary(); }
}

/* Cancel Order Eu Equities V 1 to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_cancel_order_eu_equities_v1(const CancelOrderEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->orig_cl_ord_id[i]; }

  return at;
}

/* Cancel Order Eu Equities V 1 off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_cancel_order_eu_equities_v1(CancelOrderEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->orig_cl_ord_id[i] = wire[at++]; }

  return at;
}

/* every field of Cancel Order Eu Equities V 1 lies on the wire at its own offset */
static void lies_cancel_order_eu_equities_v1(const CancelOrderEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 4 + i] == record->orig_cl_ord_id[i]); }
}

/* what was read of Cancel Order Eu Equities V 1 is what was written, byte for byte */
static void equal_cancel_order_eu_equities_v1(const CancelOrderEuEquitiesV1 *read, const CancelOrderEuEquitiesV1 *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->orig_cl_ord_id[i] == written->orig_cl_ord_id[i]); }
}

/* Cancel Order Eu Equities V 1: written and read back, then read and written back */
static void check_cancel_order_eu_equities_v1(void) {
  CancelOrderEuEquitiesV1 sent;
  CancelOrderEuEquitiesV1 got;
  uint8_t wire[24];
  uint8_t again[24];

  any_cancel_order_eu_equities_v1(&sent);
  assert(encode_cancel_order_eu_equities_v1(&sent, wire, 0) == 24);
  lies_cancel_order_eu_equities_v1(&sent, wire, 0);
  assert(decode_cancel_order_eu_equities_v1(&got, wire, 0) == 24);
  equal_cancel_order_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_cancel_order_eu_equities_v1(&got, wire, 0) == 24);
  assert(encode_cancel_order_eu_equities_v1(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Modify Order Eu Equities V 1: 74 bytes ---------------------------------- */

/* Requests modification of the price, quantity, type or expiry of a resting order */
typedef struct {
  uint8_t clearing_firm[4];       /* bytes 0 to 3 */
  uint8_t cl_ord_id[20];          /* bytes 4 to 23 */
  uint8_t orig_cl_ord_id[20];     /* bytes 24 to 43 */
  uint8_t symbol[8];              /* bytes 44 to 51 */
  uint8_t price[8];               /* bytes 52 to 59 */
  uint8_t expire_time[8];         /* bytes 60 to 67 */
  uint8_t order_qty[4];           /* bytes 68 to 71 */
  uint8_t ord_type;               /* byte 72 */
  uint8_t cancel_orig_on_reject;  /* byte 73 */
} ModifyOrderEuEquitiesV1;

/* any Modify Order Eu Equities V 1 at all: every byte one the checker chooses */
static void any_modify_order_eu_equities_v1(ModifyOrderEuEquitiesV1 *record) {
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->orig_cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  record->ord_type = arbitrary();
  record->cancel_orig_on_reject = arbitrary();
}

/* Modify Order Eu Equities V 1 to the wire: 74 bytes from at, returning where the next byte goes */
static size_t encode_modify_order_eu_equities_v1(const ModifyOrderEuEquitiesV1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_firm[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->orig_cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expire_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  wire[at++] = record->ord_type;
  wire[at++] = record->cancel_orig_on_reject;

  return at;
}

/* Modify Order Eu Equities V 1 off the wire: 74 bytes from at, returning where the next byte lies */
static size_t decode_modify_order_eu_equities_v1(ModifyOrderEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->clearing_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->orig_cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  record->ord_type = wire[at++];
  record->cancel_orig_on_reject = wire[at++];

  return at;
}

/* every field of Modify Order Eu Equities V 1 lies on the wire at its own offset */
static void lies_modify_order_eu_equities_v1(const ModifyOrderEuEquitiesV1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 4 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 24 + i] == record->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->expire_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 68 + i] == record->order_qty[i]); }
  assert(wire[at + 72] == record->ord_type);
  assert(wire[at + 73] == record->cancel_orig_on_reject);
}

/* what was read of Modify Order Eu Equities V 1 is what was written, byte for byte */
static void equal_modify_order_eu_equities_v1(const ModifyOrderEuEquitiesV1 *read, const ModifyOrderEuEquitiesV1 *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_firm[i] == written->clearing_firm[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->orig_cl_ord_id[i] == written->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->expire_time[i] == written->expire_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  assert(read->ord_type == written->ord_type);
  assert(read->cancel_orig_on_reject == written->cancel_orig_on_reject);
}

/* Modify Order Eu Equities V 1: written and read back, then read and written back */
static void check_modify_order_eu_equities_v1(void) {
  ModifyOrderEuEquitiesV1 sent;
  ModifyOrderEuEquitiesV1 got;
  uint8_t wire[74];
  uint8_t again[74];

  any_modify_order_eu_equities_v1(&sent);
  assert(encode_modify_order_eu_equities_v1(&sent, wire, 0) == 74);
  lies_modify_order_eu_equities_v1(&sent, wire, 0);
  assert(decode_modify_order_eu_equities_v1(&got, wire, 0) == 74);
  equal_modify_order_eu_equities_v1(&got, &sent);

  for (size_t i = 0; i < 74; i++) { wire[i] = arbitrary(); }
  assert(decode_modify_order_eu_equities_v1(&got, wire, 0) == 74);
  assert(encode_modify_order_eu_equities_v1(&got, again, 0) == 74);
  for (size_t i = 0; i < 74; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mass Cancel Inst: 16 bytes ---------------------------------------------- */

typedef struct {
  uint8_t clearing_firm_filter;     /* byte 0 */
  uint8_t acknowledgement_style;    /* byte 1 */
  uint8_t lockout_instruction;      /* byte 2 */
  uint8_t instruction_details[13];  /* bytes 3 to 15 */
} MassCancelInst;

/* any Mass Cancel Inst at all: every byte one the checker chooses */
static void any_mass_cancel_inst(MassCancelInst *record) {
  record->clearing_firm_filter = arbitrary();
  record->acknowledgement_style = arbitrary();
  record->lockout_instruction = arbitrary();
  for (size_t i = 0; i < 13; i++) { record->instruction_details[i] = arbitrary(); }
}

/* Mass Cancel Inst to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_mass_cancel_inst(const MassCancelInst *record, uint8_t *wire, size_t at) {
  wire[at++] = record->clearing_firm_filter;
  wire[at++] = record->acknowledgement_style;
  wire[at++] = record->lockout_instruction;
  for (size_t i = 0; i < 13; i++) { wire[at++] = record->instruction_details[i]; }

  return at;
}

/* Mass Cancel Inst off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_mass_cancel_inst(MassCancelInst *record, const uint8_t *wire, size_t at) {
  record->clearing_firm_filter = wire[at++];
  record->acknowledgement_style = wire[at++];
  record->lockout_instruction = wire[at++];
  for (size_t i = 0; i < 13; i++) { record->instruction_details[i] = wire[at++]; }

  return at;
}

/* every field of Mass Cancel Inst lies on the wire at its own offset */
static void lies_mass_cancel_inst(const MassCancelInst *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->clearing_firm_filter);
  assert(wire[at + 1] == record->acknowledgement_style);
  assert(wire[at + 2] == record->lockout_instruction);
  for (size_t i = 0; i < 13; i++) { assert(wire[at + 3 + i] == record->instruction_details[i]); }
}

/* what was read of Mass Cancel Inst is what was written, byte for byte */
static void equal_mass_cancel_inst(const MassCancelInst *read, const MassCancelInst *written) {
  assert(read->clearing_firm_filter == written->clearing_firm_filter);
  assert(read->acknowledgement_style == written->acknowledgement_style);
  assert(read->lockout_instruction == written->lockout_instruction);
  for (size_t i = 0; i < 13; i++) { assert(read->instruction_details[i] == written->instruction_details[i]); }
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

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_firm_message_header();
  check_prevent_match();
  check_new_order_eu_equities_v1();
  check_cancel_order_eu_equities_v1();
  check_modify_order_eu_equities_v1();
  check_mass_cancel_inst();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
