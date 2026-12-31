// moex/asts/orderentry/Moex_Asts_OrderEntry_v1_2_Client.c
/*
 * Moscow Exchange ASTS Order Entry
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
 *   - a block whose stated length holds more than its fields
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

/* ---- Sbe Header: 8 bytes ----------------------------------------------------- */

/* Message body length, message id, message scheme id and message scheme version */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t template_id[2];   /* bytes 2 to 3 */
  uint8_t schema_id[2];     /* bytes 4 to 5 */
  uint8_t version[2];       /* bytes 6 to 7 */
} SbeHeader;

/* any Sbe Header at all: every byte one the checker chooses */
static void any_sbe_header(SbeHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
}

/* Sbe Header to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_sbe_header(const SbeHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->template_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->schema_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }

  return at;
}

/* Sbe Header off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_sbe_header(SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }

  return at;
}

/* every field of Sbe Header lies on the wire at its own offset */
static void lies_sbe_header(const SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->version[i]); }
}

/* what was read of Sbe Header is what was written, byte for byte */
static void equal_sbe_header(const SbeHeader *read, const SbeHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->template_id[i] == written->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->schema_id[i] == written->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
}

/* Sbe Header: written and read back, then read and written back */
static void check_sbe_header(void) {
  SbeHeader sent;
  SbeHeader got;
  uint8_t wire[8];
  uint8_t again[8];

  any_sbe_header(&sent);
  assert(encode_sbe_header(&sent, wire, 0) == 8);
  lies_sbe_header(&sent, wire, 0);
  assert(decode_sbe_header(&got, wire, 0) == 8);
  equal_sbe_header(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_sbe_header(&got, wire, 0) == 8);
  assert(encode_sbe_header(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sequence Message: 16 bytes ---------------------------------------------- */

/* SequenceMessage */
typedef struct {
  uint8_t sending_time[8];          /* bytes 0 to 7 */
  uint8_t next_seq_no_optional[8];  /* bytes 8 to 15 */
} SequenceMessage;

/* any Sequence Message at all: every byte one the checker chooses */
static void any_sequence_message(SequenceMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->next_seq_no_optional[i] = arbitrary(); }
}

/* Sequence Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_sequence_message(const SequenceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->next_seq_no_optional[i]; }

  return at;
}

/* Sequence Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_sequence_message(SequenceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->next_seq_no_optional[i] = wire[at++]; }

  return at;
}

/* every field of Sequence Message lies on the wire at its own offset */
static void lies_sequence_message(const SequenceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->next_seq_no_optional[i]); }
}

/* what was read of Sequence Message is what was written, byte for byte */
static void equal_sequence_message(const SequenceMessage *read, const SequenceMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->next_seq_no_optional[i] == written->next_seq_no_optional[i]); }
}

/* Sequence Message: written and read back, then read and written back */
static void check_sequence_message(void) {
  SequenceMessage sent;
  SequenceMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_sequence_message(&sent);
  assert(encode_sequence_message(&sent, wire, 0) == 16);
  lies_sequence_message(&sent, wire, 0);
  assert(decode_sequence_message(&got, wire, 0) == 16);
  equal_sequence_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_sequence_message(&got, wire, 0) == 16);
  assert(encode_sequence_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Retransmit Request Message: 20 bytes ------------------------------------ */

/* RetransmitRequestMessage */
typedef struct {
  uint8_t sending_time[8];  /* bytes 0 to 7 */
  uint8_t begin_seq_no[8];  /* bytes 8 to 15 */
  uint8_t count[4];         /* bytes 16 to 19 */
} RetransmitRequestMessage;

/* any Retransmit Request Message at all: every byte one the checker chooses */
static void any_retransmit_request_message(RetransmitRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->begin_seq_no[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->count[i] = arbitrary(); }
}

/* Retransmit Request Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_retransmit_request_message(const RetransmitRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->begin_seq_no[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->count[i]; }

  return at;
}

/* Retransmit Request Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_retransmit_request_message(RetransmitRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->begin_seq_no[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->count[i] = wire[at++]; }

  return at;
}

/* every field of Retransmit Request Message lies on the wire at its own offset */
static void lies_retransmit_request_message(const RetransmitRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->begin_seq_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->count[i]); }
}

/* what was read of Retransmit Request Message is what was written, byte for byte */
static void equal_retransmit_request_message(const RetransmitRequestMessage *read, const RetransmitRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->begin_seq_no[i] == written->begin_seq_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->count[i] == written->count[i]); }
}

/* Retransmit Request Message: written and read back, then read and written back */
static void check_retransmit_request_message(void) {
  RetransmitRequestMessage sent;
  RetransmitRequestMessage got;
  uint8_t wire[20];
  uint8_t again[20];

  any_retransmit_request_message(&sent);
  assert(encode_retransmit_request_message(&sent, wire, 0) == 20);
  lies_retransmit_request_message(&sent, wire, 0);
  assert(decode_retransmit_request_message(&got, wire, 0) == 20);
  equal_retransmit_request_message(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_retransmit_request_message(&got, wire, 0) == 20);
  assert(encode_retransmit_request_message(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Terminate Message: 9 bytes ---------------------------------------------- */

/* TerminateMessage */
typedef struct {
  uint8_t sending_time[8];   /* bytes 0 to 7 */
  uint8_t termination_code;  /* byte 8 */
} TerminateMessage;

/* any Terminate Message at all: every byte one the checker chooses */
static void any_terminate_message(TerminateMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  record->termination_code = arbitrary();
}

/* Terminate Message to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_terminate_message(const TerminateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  wire[at++] = record->termination_code;

  return at;
}

/* Terminate Message off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_terminate_message(TerminateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  record->termination_code = wire[at++];

  return at;
}

/* every field of Terminate Message lies on the wire at its own offset */
static void lies_terminate_message(const TerminateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  assert(wire[at + 8] == record->termination_code);
}

/* what was read of Terminate Message is what was written, byte for byte */
static void equal_terminate_message(const TerminateMessage *read, const TerminateMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  assert(read->termination_code == written->termination_code);
}

/* Terminate Message: written and read back, then read and written back */
static void check_terminate_message(void) {
  TerminateMessage sent;
  TerminateMessage got;
  uint8_t wire[9];
  uint8_t again[9];

  any_terminate_message(&sent);
  assert(encode_terminate_message(&sent, wire, 0) == 9);
  lies_terminate_message(&sent, wire, 0);
  assert(decode_terminate_message(&got, wire, 0) == 9);
  equal_terminate_message(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_terminate_message(&got, wire, 0) == 9);
  assert(encode_terminate_message(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Establish Message: 30 bytes --------------------------------------------- */

/* EstablishMessage */
typedef struct {
  uint8_t sending_time[8];         /* bytes 0 to 7 */
  uint8_t keep_alive_interval[2];  /* bytes 8 to 9 */
  uint8_t username[12];            /* bytes 10 to 21 */
  uint8_t password[8];             /* bytes 22 to 29 */
} EstablishMessage;

/* any Establish Message at all: every byte one the checker chooses */
static void any_establish_message(EstablishMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->keep_alive_interval[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->username[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->password[i] = arbitrary(); }
}

/* Establish Message to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_establish_message(const EstablishMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->keep_alive_interval[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->username[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->password[i]; }

  return at;
}

/* Establish Message off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_establish_message(EstablishMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->keep_alive_interval[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->username[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->password[i] = wire[at++]; }

  return at;
}

/* every field of Establish Message lies on the wire at its own offset */
static void lies_establish_message(const EstablishMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->keep_alive_interval[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 10 + i] == record->username[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->password[i]); }
}

/* what was read of Establish Message is what was written, byte for byte */
static void equal_establish_message(const EstablishMessage *read, const EstablishMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->keep_alive_interval[i] == written->keep_alive_interval[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->username[i] == written->username[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->password[i] == written->password[i]); }
}

/* Establish Message: written and read back, then read and written back */
static void check_establish_message(void) {
  EstablishMessage sent;
  EstablishMessage got;
  uint8_t wire[30];
  uint8_t again[30];

  any_establish_message(&sent);
  assert(encode_establish_message(&sent, wire, 0) == 30);
  lies_establish_message(&sent, wire, 0);
  assert(decode_establish_message(&got, wire, 0) == 30);
  equal_establish_message(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_establish_message(&got, wire, 0) == 30);
  assert(encode_establish_message(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Change Password Message: 24 bytes --------------------------------------- */

/* ChangePasswordMessage */
typedef struct {
  uint8_t sending_time[8];  /* bytes 0 to 7 */
  uint8_t password[8];      /* bytes 8 to 15 */
  uint8_t new_password[8];  /* bytes 16 to 23 */
} ChangePasswordMessage;

/* any Change Password Message at all: every byte one the checker chooses */
static void any_change_password_message(ChangePasswordMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->password[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->new_password[i] = arbitrary(); }
}

/* Change Password Message to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_change_password_message(const ChangePasswordMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->password[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->new_password[i]; }

  return at;
}

/* Change Password Message off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_change_password_message(ChangePasswordMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->password[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->new_password[i] = wire[at++]; }

  return at;
}

/* every field of Change Password Message lies on the wire at its own offset */
static void lies_change_password_message(const ChangePasswordMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->password[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->new_password[i]); }
}

/* what was read of Change Password Message is what was written, byte for byte */
static void equal_change_password_message(const ChangePasswordMessage *read, const ChangePasswordMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->password[i] == written->password[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->new_password[i] == written->new_password[i]); }
}

/* Change Password Message: written and read back, then read and written back */
static void check_change_password_message(void) {
  ChangePasswordMessage sent;
  ChangePasswordMessage got;
  uint8_t wire[24];
  uint8_t again[24];

  any_change_password_message(&sent);
  assert(encode_change_password_message(&sent, wire, 0) == 24);
  lies_change_password_message(&sent, wire, 0);
  assert(decode_change_password_message(&got, wire, 0) == 24);
  equal_change_password_message(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_change_password_message(&got, wire, 0) == 24);
  assert(encode_change_password_message(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- New Order Single Message: 136 bytes ------------------------------------- */

/* NewOrderSingleMessage */
typedef struct {
  uint8_t sending_time[8];             /* bytes 0 to 7 */
  uint8_t cl_ord_id[8];                /* bytes 8 to 15 */
  uint8_t effective_time[8];           /* bytes 16 to 23 */
  uint8_t price[8];                    /* bytes 24 to 31 */
  uint8_t order_qty[8];                /* bytes 32 to 39 */
  uint8_t max_floor[8];                /* bytes 40 to 47 */
  uint8_t cash_order_qty[8];           /* bytes 48 to 55 */
  uint8_t side;                        /* byte 56 */
  uint8_t ord_type;                    /* byte 57 */
  uint8_t max_price_levels;            /* byte 58 */
  uint8_t time_in_force_optional;      /* byte 59 */
  uint8_t order_restriction_optional;  /* byte 60 */
  uint8_t trade_thru_time;             /* byte 61 */
  uint8_t liquidity_type;              /* byte 62 */
  uint8_t account[12];                 /* bytes 63 to 74 */
  uint8_t secondary_cl_ord_id[12];     /* bytes 75 to 86 */
  uint8_t client_code[12];             /* bytes 87 to 98 */
  uint8_t board[4];                    /* bytes 99 to 102 */
  uint8_t symbol[12];                  /* bytes 103 to 114 */
  uint8_t broker_ref[20];              /* bytes 115 to 134 */
  uint8_t compliance_id;               /* byte 135 */
} NewOrderSingleMessage;

/* any New Order Single Message at all: every byte one the checker chooses */
static void any_new_order_single_message(NewOrderSingleMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->effective_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->max_floor[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cash_order_qty[i] = arbitrary(); }
  record->side = arbitrary();
  record->ord_type = arbitrary();
  record->max_price_levels = arbitrary();
  record->time_in_force_optional = arbitrary();
  record->order_restriction_optional = arbitrary();
  record->trade_thru_time = arbitrary();
  record->liquidity_type = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->account[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->secondary_cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->client_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->board[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->broker_ref[i] = arbitrary(); }
  record->compliance_id = arbitrary();
}

/* New Order Single Message to the wire: 136 bytes from at, returning where the next byte goes */
static size_t encode_new_order_single_message(const NewOrderSingleMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->effective_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->max_floor[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cash_order_qty[i]; }
  wire[at++] = record->side;
  wire[at++] = record->ord_type;
  wire[at++] = record->max_price_levels;
  wire[at++] = record->time_in_force_optional;
  wire[at++] = record->order_restriction_optional;
  wire[at++] = record->trade_thru_time;
  wire[at++] = record->liquidity_type;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->account[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->secondary_cl_ord_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->client_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->board[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->broker_ref[i]; }
  wire[at++] = record->compliance_id;

  return at;
}

/* New Order Single Message off the wire: 136 bytes from at, returning where the next byte lies */
static size_t decode_new_order_single_message(NewOrderSingleMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->effective_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->max_floor[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cash_order_qty[i] = wire[at++]; }
  record->side = wire[at++];
  record->ord_type = wire[at++];
  record->max_price_levels = wire[at++];
  record->time_in_force_optional = wire[at++];
  record->order_restriction_optional = wire[at++];
  record->trade_thru_time = wire[at++];
  record->liquidity_type = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->account[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->secondary_cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->client_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->board[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->broker_ref[i] = wire[at++]; }
  record->compliance_id = wire[at++];

  return at;
}

/* every field of New Order Single Message lies on the wire at its own offset */
static void lies_new_order_single_message(const NewOrderSingleMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->effective_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->max_floor[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->cash_order_qty[i]); }
  assert(wire[at + 56] == record->side);
  assert(wire[at + 57] == record->ord_type);
  assert(wire[at + 58] == record->max_price_levels);
  assert(wire[at + 59] == record->time_in_force_optional);
  assert(wire[at + 60] == record->order_restriction_optional);
  assert(wire[at + 61] == record->trade_thru_time);
  assert(wire[at + 62] == record->liquidity_type);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 63 + i] == record->account[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 75 + i] == record->secondary_cl_ord_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 87 + i] == record->client_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 99 + i] == record->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 103 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 115 + i] == record->broker_ref[i]); }
  assert(wire[at + 135] == record->compliance_id);
}

/* what was read of New Order Single Message is what was written, byte for byte */
static void equal_new_order_single_message(const NewOrderSingleMessage *read, const NewOrderSingleMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->effective_time[i] == written->effective_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->max_floor[i] == written->max_floor[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cash_order_qty[i] == written->cash_order_qty[i]); }
  assert(read->side == written->side);
  assert(read->ord_type == written->ord_type);
  assert(read->max_price_levels == written->max_price_levels);
  assert(read->time_in_force_optional == written->time_in_force_optional);
  assert(read->order_restriction_optional == written->order_restriction_optional);
  assert(read->trade_thru_time == written->trade_thru_time);
  assert(read->liquidity_type == written->liquidity_type);
  for (size_t i = 0; i < 12; i++) { assert(read->account[i] == written->account[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->secondary_cl_ord_id[i] == written->secondary_cl_ord_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->client_code[i] == written->client_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->board[i] == written->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->broker_ref[i] == written->broker_ref[i]); }
  assert(read->compliance_id == written->compliance_id);
}

/* New Order Single Message: written and read back, then read and written back */
static void check_new_order_single_message(void) {
  NewOrderSingleMessage sent;
  NewOrderSingleMessage got;
  uint8_t wire[136];
  uint8_t again[136];

  any_new_order_single_message(&sent);
  assert(encode_new_order_single_message(&sent, wire, 0) == 136);
  lies_new_order_single_message(&sent, wire, 0);
  assert(decode_new_order_single_message(&got, wire, 0) == 136);
  equal_new_order_single_message(&got, &sent);

  for (size_t i = 0; i < 136; i++) { wire[i] = arbitrary(); }
  assert(decode_new_order_single_message(&got, wire, 0) == 136);
  assert(encode_new_order_single_message(&got, again, 0) == 136);
  for (size_t i = 0; i < 136; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Request Message: 32 bytes ---------------------------------- */

/* OrderCancelRequestMessage */
typedef struct {
  uint8_t sending_time[8];    /* bytes 0 to 7 */
  uint8_t cl_ord_id[8];       /* bytes 8 to 15 */
  uint8_t orig_cl_ord_id[8];  /* bytes 16 to 23 */
  uint8_t order_id[8];        /* bytes 24 to 31 */
} OrderCancelRequestMessage;

/* any Order Cancel Request Message at all: every byte one the checker chooses */
static void any_order_cancel_request_message(OrderCancelRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
}

/* Order Cancel Request Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_request_message(const OrderCancelRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }

  return at;
}

/* Order Cancel Request Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_request_message(OrderCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Request Message lies on the wire at its own offset */
static void lies_order_cancel_request_message(const OrderCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->order_id[i]); }
}

/* what was read of Order Cancel Request Message is what was written, byte for byte */
static void equal_order_cancel_request_message(const OrderCancelRequestMessage *read, const OrderCancelRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_cl_ord_id[i] == written->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
}

/* Order Cancel Request Message: written and read back, then read and written back */
static void check_order_cancel_request_message(void) {
  OrderCancelRequestMessage sent;
  OrderCancelRequestMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_order_cancel_request_message(&sent);
  assert(encode_order_cancel_request_message(&sent, wire, 0) == 32);
  lies_order_cancel_request_message(&sent, wire, 0);
  assert(decode_order_cancel_request_message(&got, wire, 0) == 32);
  equal_order_cancel_request_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_request_message(&got, wire, 0) == 32);
  assert(encode_order_cancel_request_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Mass Cancel Request Message: 69 bytes ----------------------------- */

/* OrderMassCancelRequestMessage */
typedef struct {
  uint8_t sending_time[8];          /* bytes 0 to 7 */
  uint8_t cl_ord_id[8];             /* bytes 8 to 15 */
  uint8_t side_optional;            /* byte 16 */
  uint8_t account[12];              /* bytes 17 to 28 */
  uint8_t secondary_cl_ord_id[12];  /* bytes 29 to 40 */
  uint8_t client_code[12];          /* bytes 41 to 52 */
  uint8_t board[4];                 /* bytes 53 to 56 */
  uint8_t symbol[12];               /* bytes 57 to 68 */
} OrderMassCancelRequestMessage;

/* any Order Mass Cancel Request Message at all: every byte one the checker chooses */
static void any_order_mass_cancel_request_message(OrderMassCancelRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  record->side_optional = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->account[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->secondary_cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->client_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->board[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
}

/* Order Mass Cancel Request Message to the wire: 69 bytes from at, returning where the next byte goes */
static size_t encode_order_mass_cancel_request_message(const OrderMassCancelRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  wire[at++] = record->side_optional;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->account[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->secondary_cl_ord_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->client_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->board[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }

  return at;
}

/* Order Mass Cancel Request Message off the wire: 69 bytes from at, returning where the next byte lies */
static size_t decode_order_mass_cancel_request_message(OrderMassCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  record->side_optional = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->account[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->secondary_cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->client_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->board[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }

  return at;
}

/* every field of Order Mass Cancel Request Message lies on the wire at its own offset */
static void lies_order_mass_cancel_request_message(const OrderMassCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->cl_ord_id[i]); }
  assert(wire[at + 16] == record->side_optional);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 17 + i] == record->account[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 29 + i] == record->secondary_cl_ord_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 41 + i] == record->client_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 53 + i] == record->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 57 + i] == record->symbol[i]); }
}

/* what was read of Order Mass Cancel Request Message is what was written, byte for byte */
static void equal_order_mass_cancel_request_message(const OrderMassCancelRequestMessage *read, const OrderMassCancelRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  assert(read->side_optional == written->side_optional);
  for (size_t i = 0; i < 12; i++) { assert(read->account[i] == written->account[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->secondary_cl_ord_id[i] == written->secondary_cl_ord_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->client_code[i] == written->client_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->board[i] == written->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
}

/* Order Mass Cancel Request Message: written and read back, then read and written back */
static void check_order_mass_cancel_request_message(void) {
  OrderMassCancelRequestMessage sent;
  OrderMassCancelRequestMessage got;
  uint8_t wire[69];
  uint8_t again[69];

  any_order_mass_cancel_request_message(&sent);
  assert(encode_order_mass_cancel_request_message(&sent, wire, 0) == 69);
  lies_order_mass_cancel_request_message(&sent, wire, 0);
  assert(decode_order_mass_cancel_request_message(&got, wire, 0) == 69);
  equal_order_mass_cancel_request_message(&got, &sent);

  for (size_t i = 0; i < 69; i++) { wire[i] = arbitrary(); }
  assert(decode_order_mass_cancel_request_message(&got, wire, 0) == 69);
  assert(encode_order_mass_cancel_request_message(&got, again, 0) == 69);
  for (size_t i = 0; i < 69; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Replace Request Message: 122 bytes -------------------------------- */

/* OrderReplaceRequestMessage */
typedef struct {
  uint8_t sending_time[8];          /* bytes 0 to 7 */
  uint8_t cl_ord_id[8];             /* bytes 8 to 15 */
  uint8_t order_id[8];              /* bytes 16 to 23 */
  uint8_t orig_cl_ord_id[8];        /* bytes 24 to 31 */
  uint8_t price[8];                 /* bytes 32 to 39 */
  uint8_t order_qty[8];             /* bytes 40 to 47 */
  uint8_t side;                     /* byte 48 */
  uint8_t account[12];              /* bytes 49 to 60 */
  uint8_t secondary_cl_ord_id[12];  /* bytes 61 to 72 */
  uint8_t client_code[12];          /* bytes 73 to 84 */
  uint8_t board[4];                 /* bytes 85 to 88 */
  uint8_t symbol[12];               /* bytes 89 to 100 */
  uint8_t broker_ref[20];           /* bytes 101 to 120 */
  uint8_t compliance_id;            /* byte 121 */
} OrderReplaceRequestMessage;

/* any Order Replace Request Message at all: every byte one the checker chooses */
static void any_order_replace_request_message(OrderReplaceRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_qty[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->account[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->secondary_cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->client_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->board[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->broker_ref[i] = arbitrary(); }
  record->compliance_id = arbitrary();
}

/* Order Replace Request Message to the wire: 122 bytes from at, returning where the next byte goes */
static size_t encode_order_replace_request_message(const OrderReplaceRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_qty[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->account[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->secondary_cl_ord_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->client_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->board[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->broker_ref[i]; }
  wire[at++] = record->compliance_id;

  return at;
}

/* Order Replace Request Message off the wire: 122 bytes from at, returning where the next byte lies */
static size_t decode_order_replace_request_message(OrderReplaceRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_qty[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->account[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->secondary_cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->client_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->board[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->broker_ref[i] = wire[at++]; }
  record->compliance_id = wire[at++];

  return at;
}

/* every field of Order Replace Request Message lies on the wire at its own offset */
static void lies_order_replace_request_message(const OrderReplaceRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->order_qty[i]); }
  assert(wire[at + 48] == record->side);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 49 + i] == record->account[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 61 + i] == record->secondary_cl_ord_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 73 + i] == record->client_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 85 + i] == record->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 89 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 101 + i] == record->broker_ref[i]); }
  assert(wire[at + 121] == record->compliance_id);
}

/* what was read of Order Replace Request Message is what was written, byte for byte */
static void equal_order_replace_request_message(const OrderReplaceRequestMessage *read, const OrderReplaceRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_cl_ord_id[i] == written->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 12; i++) { assert(read->account[i] == written->account[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->secondary_cl_ord_id[i] == written->secondary_cl_ord_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->client_code[i] == written->client_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->board[i] == written->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->broker_ref[i] == written->broker_ref[i]); }
  assert(read->compliance_id == written->compliance_id);
}

/* Order Replace Request Message: written and read back, then read and written back */
static void check_order_replace_request_message(void) {
  OrderReplaceRequestMessage sent;
  OrderReplaceRequestMessage got;
  uint8_t wire[122];
  uint8_t again[122];

  any_order_replace_request_message(&sent);
  assert(encode_order_replace_request_message(&sent, wire, 0) == 122);
  lies_order_replace_request_message(&sent, wire, 0);
  assert(decode_order_replace_request_message(&got, wire, 0) == 122);
  equal_order_replace_request_message(&got, &sent);

  for (size_t i = 0; i < 122; i++) { wire[i] = arbitrary(); }
  assert(decode_order_replace_request_message(&got, wire, 0) == 122);
  assert(encode_order_replace_request_message(&got, again, 0) == 122);
  for (size_t i = 0; i < 122; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_sbe_header();
  check_sequence_message();
  check_retransmit_request_message();
  check_terminate_message();
  check_establish_message();
  check_change_password_message();
  check_new_order_single_message();
  check_order_cancel_request_message();
  check_order_mass_cancel_request_message();
  check_order_replace_request_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
