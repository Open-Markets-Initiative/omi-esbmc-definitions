// moex/spectra/orderentry/Spectra_OrderEntry_v9_12_0_Client.c
/*
 * Moscow Exchange Spectra Order Entry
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

/* ---- Establish Message: 32 bytes --------------------------------------------- */

/* EstablishMessage */
typedef struct {
  uint8_t timestamp[8];           /* bytes 0 to 7 */
  uint8_t keepalive_interval[4];  /* bytes 8 to 11 */
  uint8_t credentials[20];        /* bytes 12 to 31 */
} EstablishMessage;

/* any Establish Message at all: every byte one the checker chooses */
static void any_establish_message(EstablishMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->keepalive_interval[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->credentials[i] = arbitrary(); }
}

/* Establish Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_establish_message(const EstablishMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->keepalive_interval[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->credentials[i]; }

  return at;
}

/* Establish Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_establish_message(EstablishMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->keepalive_interval[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->credentials[i] = wire[at++]; }

  return at;
}

/* every field of Establish Message lies on the wire at its own offset */
static void lies_establish_message(const EstablishMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->keepalive_interval[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->credentials[i]); }
}

/* what was read of Establish Message is what was written, byte for byte */
static void equal_establish_message(const EstablishMessage *read, const EstablishMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->keepalive_interval[i] == written->keepalive_interval[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->credentials[i] == written->credentials[i]); }
}

/* Establish Message: written and read back, then read and written back */
static void check_establish_message(void) {
  EstablishMessage sent;
  EstablishMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_establish_message(&sent);
  assert(encode_establish_message(&sent, wire, 0) == 32);
  lies_establish_message(&sent, wire, 0);
  assert(decode_establish_message(&got, wire, 0) == 32);
  equal_establish_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_establish_message(&got, wire, 0) == 32);
  assert(encode_establish_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Terminate Message: 1 byte ----------------------------------------------- */

/* TerminateMessage */
typedef struct {
  uint8_t termination_code;  /* byte 0 */
} TerminateMessage;

/* any Terminate Message at all: every byte one the checker chooses */
static void any_terminate_message(TerminateMessage *record) {
  record->termination_code = arbitrary();
}

/* Terminate Message to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_terminate_message(const TerminateMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->termination_code;

  return at;
}

/* Terminate Message off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_terminate_message(TerminateMessage *record, const uint8_t *wire, size_t at) {
  record->termination_code = wire[at++];

  return at;
}

/* every field of Terminate Message lies on the wire at its own offset */
static void lies_terminate_message(const TerminateMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->termination_code);
}

/* what was read of Terminate Message is what was written, byte for byte */
static void equal_terminate_message(const TerminateMessage *read, const TerminateMessage *written) {
  assert(read->termination_code == written->termination_code);
}

/* Terminate Message: written and read back, then read and written back */
static void check_terminate_message(void) {
  TerminateMessage sent;
  TerminateMessage got;
  uint8_t wire[1];
  uint8_t again[1];

  any_terminate_message(&sent);
  assert(encode_terminate_message(&sent, wire, 0) == 1);
  lies_terminate_message(&sent, wire, 0);
  assert(decode_terminate_message(&got, wire, 0) == 1);
  equal_terminate_message(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_terminate_message(&got, wire, 0) == 1);
  assert(encode_terminate_message(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- Retransmit Request Message: 20 bytes ------------------------------------ */

/* RetransmitRequestMessage */
typedef struct {
  uint8_t timestamp[8];    /* bytes 0 to 7 */
  uint8_t from_seq_no[8];  /* bytes 8 to 15 */
  uint8_t count[4];        /* bytes 16 to 19 */
} RetransmitRequestMessage;

/* any Retransmit Request Message at all: every byte one the checker chooses */
static void any_retransmit_request_message(RetransmitRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->from_seq_no[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->count[i] = arbitrary(); }
}

/* Retransmit Request Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_retransmit_request_message(const RetransmitRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->from_seq_no[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->count[i]; }

  return at;
}

/* Retransmit Request Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_retransmit_request_message(RetransmitRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->from_seq_no[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->count[i] = wire[at++]; }

  return at;
}

/* every field of Retransmit Request Message lies on the wire at its own offset */
static void lies_retransmit_request_message(const RetransmitRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->from_seq_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->count[i]); }
}

/* what was read of Retransmit Request Message is what was written, byte for byte */
static void equal_retransmit_request_message(const RetransmitRequestMessage *read, const RetransmitRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->from_seq_no[i] == written->from_seq_no[i]); }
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

/* ---- Sequence Message: 8 bytes ----------------------------------------------- */

/* SequenceMessage */
typedef struct {
  uint8_t next_seq_no[8];  /* bytes 0 to 7 */
} SequenceMessage;

/* any Sequence Message at all: every byte one the checker chooses */
static void any_sequence_message(SequenceMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->next_seq_no[i] = arbitrary(); }
}

/* Sequence Message to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_sequence_message(const SequenceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->next_seq_no[i]; }

  return at;
}

/* Sequence Message off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_sequence_message(SequenceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->next_seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Sequence Message lies on the wire at its own offset */
static void lies_sequence_message(const SequenceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->next_seq_no[i]); }
}

/* what was read of Sequence Message is what was written, byte for byte */
static void equal_sequence_message(const SequenceMessage *read, const SequenceMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->next_seq_no[i] == written->next_seq_no[i]); }
}

/* Sequence Message: written and read back, then read and written back */
static void check_sequence_message(void) {
  SequenceMessage sent;
  SequenceMessage got;
  uint8_t wire[8];
  uint8_t again[8];

  any_sequence_message(&sent);
  assert(encode_sequence_message(&sent, wire, 0) == 8);
  lies_sequence_message(&sent, wire, 0);
  assert(decode_sequence_message(&got, wire, 0) == 8);
  equal_sequence_message(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_sequence_message(&got, wire, 0) == 8);
  assert(encode_sequence_message(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- New Order Single Message: 47 bytes -------------------------------------- */

/* NewOrderSingleMessage */
typedef struct {
  uint8_t cl_ord_id[8];       /* bytes 0 to 7 */
  uint8_t expire_date[8];     /* bytes 8 to 15 */
  uint8_t price[8];           /* bytes 16 to 23 */
  uint8_t security_id[4];     /* bytes 24 to 27 */
  uint8_t cl_ord_link_id[4];  /* bytes 28 to 31 */
  uint8_t order_qty[4];       /* bytes 32 to 35 */
  uint8_t compliance_id;      /* byte 36 */
  uint8_t time_in_force;      /* byte 37 */
  uint8_t side;               /* byte 38 */
  uint8_t client_flags;       /* byte 39 */
  uint8_t account[7];         /* bytes 40 to 46 */
} NewOrderSingleMessage;

/* any New Order Single Message at all: every byte one the checker chooses */
static void any_new_order_single_message(NewOrderSingleMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->expire_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cl_ord_link_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  record->compliance_id = arbitrary();
  record->time_in_force = arbitrary();
  record->side = arbitrary();
  record->client_flags = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->account[i] = arbitrary(); }
}

/* New Order Single Message to the wire: 47 bytes from at, returning where the next byte goes */
static size_t encode_new_order_single_message(const NewOrderSingleMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expire_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_ord_link_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  wire[at++] = record->compliance_id;
  wire[at++] = record->time_in_force;
  wire[at++] = record->side;
  wire[at++] = record->client_flags;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->account[i]; }

  return at;
}

/* New Order Single Message off the wire: 47 bytes from at, returning where the next byte lies */
static size_t decode_new_order_single_message(NewOrderSingleMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->expire_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cl_ord_link_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  record->compliance_id = wire[at++];
  record->time_in_force = wire[at++];
  record->side = wire[at++];
  record->client_flags = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->account[i] = wire[at++]; }

  return at;
}

/* every field of New Order Single Message lies on the wire at its own offset */
static void lies_new_order_single_message(const NewOrderSingleMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->expire_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->cl_ord_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->order_qty[i]); }
  assert(wire[at + 36] == record->compliance_id);
  assert(wire[at + 37] == record->time_in_force);
  assert(wire[at + 38] == record->side);
  assert(wire[at + 39] == record->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 40 + i] == record->account[i]); }
}

/* what was read of New Order Single Message is what was written, byte for byte */
static void equal_new_order_single_message(const NewOrderSingleMessage *read, const NewOrderSingleMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->expire_date[i] == written->expire_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cl_ord_link_id[i] == written->cl_ord_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  assert(read->compliance_id == written->compliance_id);
  assert(read->time_in_force == written->time_in_force);
  assert(read->side == written->side);
  assert(read->client_flags == written->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(read->account[i] == written->account[i]); }
}

/* New Order Single Message: written and read back, then read and written back */
static void check_new_order_single_message(void) {
  NewOrderSingleMessage sent;
  NewOrderSingleMessage got;
  uint8_t wire[47];
  uint8_t again[47];

  any_new_order_single_message(&sent);
  assert(encode_new_order_single_message(&sent, wire, 0) == 47);
  lies_new_order_single_message(&sent, wire, 0);
  assert(decode_new_order_single_message(&got, wire, 0) == 47);
  equal_new_order_single_message(&got, &sent);

  for (size_t i = 0; i < 47; i++) { wire[i] = arbitrary(); }
  assert(decode_new_order_single_message(&got, wire, 0) == 47);
  assert(encode_new_order_single_message(&got, again, 0) == 47);
  for (size_t i = 0; i < 47; i++) { assert(again[i] == wire[i]); }
}

/* ---- New Order Iceberg Message: 54 bytes ------------------------------------- */

/* NewOrderIcebergMessage */
typedef struct {
  uint8_t cl_ord_id[8];             /* bytes 0 to 7 */
  uint8_t expire_date[8];           /* bytes 8 to 15 */
  uint8_t price[8];                 /* bytes 16 to 23 */
  uint8_t security_id[4];           /* bytes 24 to 27 */
  uint8_t cl_ord_link_id[4];        /* bytes 28 to 31 */
  uint8_t display_qty[4];           /* bytes 32 to 35 */
  uint8_t display_variance_qty[4];  /* bytes 36 to 39 */
  uint8_t order_qty[4];             /* bytes 40 to 43 */
  uint8_t compliance_id;            /* byte 44 */
  uint8_t side;                     /* byte 45 */
  uint8_t client_flags;             /* byte 46 */
  uint8_t account[7];               /* bytes 47 to 53 */
} NewOrderIcebergMessage;

/* any New Order Iceberg Message at all: every byte one the checker chooses */
static void any_new_order_iceberg_message(NewOrderIcebergMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->expire_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cl_ord_link_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_variance_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  record->compliance_id = arbitrary();
  record->side = arbitrary();
  record->client_flags = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->account[i] = arbitrary(); }
}

/* New Order Iceberg Message to the wire: 54 bytes from at, returning where the next byte goes */
static size_t encode_new_order_iceberg_message(const NewOrderIcebergMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expire_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_ord_link_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_variance_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  wire[at++] = record->compliance_id;
  wire[at++] = record->side;
  wire[at++] = record->client_flags;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->account[i]; }

  return at;
}

/* New Order Iceberg Message off the wire: 54 bytes from at, returning where the next byte lies */
static size_t decode_new_order_iceberg_message(NewOrderIcebergMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->expire_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cl_ord_link_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_variance_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  record->compliance_id = wire[at++];
  record->side = wire[at++];
  record->client_flags = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->account[i] = wire[at++]; }

  return at;
}

/* every field of New Order Iceberg Message lies on the wire at its own offset */
static void lies_new_order_iceberg_message(const NewOrderIcebergMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->expire_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->cl_ord_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->display_variance_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->order_qty[i]); }
  assert(wire[at + 44] == record->compliance_id);
  assert(wire[at + 45] == record->side);
  assert(wire[at + 46] == record->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 47 + i] == record->account[i]); }
}

/* what was read of New Order Iceberg Message is what was written, byte for byte */
static void equal_new_order_iceberg_message(const NewOrderIcebergMessage *read, const NewOrderIcebergMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->expire_date[i] == written->expire_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cl_ord_link_id[i] == written->cl_ord_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_variance_qty[i] == written->display_variance_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  assert(read->compliance_id == written->compliance_id);
  assert(read->side == written->side);
  assert(read->client_flags == written->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(read->account[i] == written->account[i]); }
}

/* New Order Iceberg Message: written and read back, then read and written back */
static void check_new_order_iceberg_message(void) {
  NewOrderIcebergMessage sent;
  NewOrderIcebergMessage got;
  uint8_t wire[54];
  uint8_t again[54];

  any_new_order_iceberg_message(&sent);
  assert(encode_new_order_iceberg_message(&sent, wire, 0) == 54);
  lies_new_order_iceberg_message(&sent, wire, 0);
  assert(decode_new_order_iceberg_message(&got, wire, 0) == 54);
  equal_new_order_iceberg_message(&got, &sent);

  for (size_t i = 0; i < 54; i++) { wire[i] = arbitrary(); }
  assert(decode_new_order_iceberg_message(&got, wire, 0) == 54);
  assert(encode_new_order_iceberg_message(&got, again, 0) == 54);
  for (size_t i = 0; i < 54; i++) { assert(again[i] == wire[i]); }
}

/* ---- New Order Iceberg X Message: 55 bytes ----------------------------------- */

/* NewOrderIcebergXMessage */
typedef struct {
  uint8_t cl_ord_id[8];             /* bytes 0 to 7 */
  uint8_t expire_date[8];           /* bytes 8 to 15 */
  uint8_t price[8];                 /* bytes 16 to 23 */
  uint8_t security_id[4];           /* bytes 24 to 27 */
  uint8_t cl_ord_link_id[4];        /* bytes 28 to 31 */
  uint8_t display_qty[4];           /* bytes 32 to 35 */
  uint8_t display_variance_qty[4];  /* bytes 36 to 39 */
  uint8_t order_qty[4];             /* bytes 40 to 43 */
  uint8_t compliance_id;            /* byte 44 */
  uint8_t time_in_force;            /* byte 45 */
  uint8_t side;                     /* byte 46 */
  uint8_t client_flags;             /* byte 47 */
  uint8_t account[7];               /* bytes 48 to 54 */
} NewOrderIcebergXMessage;

/* any New Order Iceberg X Message at all: every byte one the checker chooses */
static void any_new_order_iceberg_x_message(NewOrderIcebergXMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->expire_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cl_ord_link_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_variance_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  record->compliance_id = arbitrary();
  record->time_in_force = arbitrary();
  record->side = arbitrary();
  record->client_flags = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->account[i] = arbitrary(); }
}

/* New Order Iceberg X Message to the wire: 55 bytes from at, returning where the next byte goes */
static size_t encode_new_order_iceberg_x_message(const NewOrderIcebergXMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expire_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_ord_link_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_variance_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  wire[at++] = record->compliance_id;
  wire[at++] = record->time_in_force;
  wire[at++] = record->side;
  wire[at++] = record->client_flags;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->account[i]; }

  return at;
}

/* New Order Iceberg X Message off the wire: 55 bytes from at, returning where the next byte lies */
static size_t decode_new_order_iceberg_x_message(NewOrderIcebergXMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->expire_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cl_ord_link_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_variance_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  record->compliance_id = wire[at++];
  record->time_in_force = wire[at++];
  record->side = wire[at++];
  record->client_flags = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->account[i] = wire[at++]; }

  return at;
}

/* every field of New Order Iceberg X Message lies on the wire at its own offset */
static void lies_new_order_iceberg_x_message(const NewOrderIcebergXMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->expire_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->cl_ord_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->display_variance_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->order_qty[i]); }
  assert(wire[at + 44] == record->compliance_id);
  assert(wire[at + 45] == record->time_in_force);
  assert(wire[at + 46] == record->side);
  assert(wire[at + 47] == record->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 48 + i] == record->account[i]); }
}

/* what was read of New Order Iceberg X Message is what was written, byte for byte */
static void equal_new_order_iceberg_x_message(const NewOrderIcebergXMessage *read, const NewOrderIcebergXMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->expire_date[i] == written->expire_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cl_ord_link_id[i] == written->cl_ord_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_variance_qty[i] == written->display_variance_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  assert(read->compliance_id == written->compliance_id);
  assert(read->time_in_force == written->time_in_force);
  assert(read->side == written->side);
  assert(read->client_flags == written->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(read->account[i] == written->account[i]); }
}

/* New Order Iceberg X Message: written and read back, then read and written back */
static void check_new_order_iceberg_x_message(void) {
  NewOrderIcebergXMessage sent;
  NewOrderIcebergXMessage got;
  uint8_t wire[55];
  uint8_t again[55];

  any_new_order_iceberg_x_message(&sent);
  assert(encode_new_order_iceberg_x_message(&sent, wire, 0) == 55);
  lies_new_order_iceberg_x_message(&sent, wire, 0);
  assert(decode_new_order_iceberg_x_message(&got, wire, 0) == 55);
  equal_new_order_iceberg_x_message(&got, &sent);

  for (size_t i = 0; i < 55; i++) { wire[i] = arbitrary(); }
  assert(decode_new_order_iceberg_x_message(&got, wire, 0) == 55);
  assert(encode_new_order_iceberg_x_message(&got, again, 0) == 55);
  for (size_t i = 0; i < 55; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Request Message: 28 bytes ---------------------------------- */

/* OrderCancelRequestMessage */
typedef struct {
  uint8_t cl_ord_id[8];    /* bytes 0 to 7 */
  uint8_t order_id[8];     /* bytes 8 to 15 */
  uint8_t security_id[4];  /* bytes 16 to 19 */
  uint8_t client_flags;    /* byte 20 */
  uint8_t account[7];      /* bytes 21 to 27 */
} OrderCancelRequestMessage;

/* any Order Cancel Request Message at all: every byte one the checker chooses */
static void any_order_cancel_request_message(OrderCancelRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->client_flags = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->account[i] = arbitrary(); }
}

/* Order Cancel Request Message to the wire: 28 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_request_message(const OrderCancelRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->client_flags;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->account[i]; }

  return at;
}

/* Order Cancel Request Message off the wire: 28 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_request_message(OrderCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->client_flags = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->account[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Request Message lies on the wire at its own offset */
static void lies_order_cancel_request_message(const OrderCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->security_id[i]); }
  assert(wire[at + 20] == record->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 21 + i] == record->account[i]); }
}

/* what was read of Order Cancel Request Message is what was written, byte for byte */
static void equal_order_cancel_request_message(const OrderCancelRequestMessage *read, const OrderCancelRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->client_flags == written->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(read->account[i] == written->account[i]); }
}

/* Order Cancel Request Message: written and read back, then read and written back */
static void check_order_cancel_request_message(void) {
  OrderCancelRequestMessage sent;
  OrderCancelRequestMessage got;
  uint8_t wire[28];
  uint8_t again[28];

  any_order_cancel_request_message(&sent);
  assert(encode_order_cancel_request_message(&sent, wire, 0) == 28);
  lies_order_cancel_request_message(&sent, wire, 0);
  assert(decode_order_cancel_request_message(&got, wire, 0) == 28);
  equal_order_cancel_request_message(&got, &sent);

  for (size_t i = 0; i < 28; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_request_message(&got, wire, 0) == 28);
  assert(encode_order_cancel_request_message(&got, again, 0) == 28);
  for (size_t i = 0; i < 28; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Iceberg Cancel Request Message: 28 bytes -------------------------- */

/* OrderIcebergCancelRequestMessage */
typedef struct {
  uint8_t cl_ord_id[8];    /* bytes 0 to 7 */
  uint8_t order_id[8];     /* bytes 8 to 15 */
  uint8_t security_id[4];  /* bytes 16 to 19 */
  uint8_t client_flags;    /* byte 20 */
  uint8_t account[7];      /* bytes 21 to 27 */
} OrderIcebergCancelRequestMessage;

/* any Order Iceberg Cancel Request Message at all: every byte one the checker chooses */
static void any_order_iceberg_cancel_request_message(OrderIcebergCancelRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->client_flags = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->account[i] = arbitrary(); }
}

/* Order Iceberg Cancel Request Message to the wire: 28 bytes from at, returning where the next byte goes */
static size_t encode_order_iceberg_cancel_request_message(const OrderIcebergCancelRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->client_flags;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->account[i]; }

  return at;
}

/* Order Iceberg Cancel Request Message off the wire: 28 bytes from at, returning where the next byte lies */
static size_t decode_order_iceberg_cancel_request_message(OrderIcebergCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->client_flags = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->account[i] = wire[at++]; }

  return at;
}

/* every field of Order Iceberg Cancel Request Message lies on the wire at its own offset */
static void lies_order_iceberg_cancel_request_message(const OrderIcebergCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->security_id[i]); }
  assert(wire[at + 20] == record->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 21 + i] == record->account[i]); }
}

/* what was read of Order Iceberg Cancel Request Message is what was written, byte for byte */
static void equal_order_iceberg_cancel_request_message(const OrderIcebergCancelRequestMessage *read, const OrderIcebergCancelRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->client_flags == written->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(read->account[i] == written->account[i]); }
}

/* Order Iceberg Cancel Request Message: written and read back, then read and written back */
static void check_order_iceberg_cancel_request_message(void) {
  OrderIcebergCancelRequestMessage sent;
  OrderIcebergCancelRequestMessage got;
  uint8_t wire[28];
  uint8_t again[28];

  any_order_iceberg_cancel_request_message(&sent);
  assert(encode_order_iceberg_cancel_request_message(&sent, wire, 0) == 28);
  lies_order_iceberg_cancel_request_message(&sent, wire, 0);
  assert(decode_order_iceberg_cancel_request_message(&got, wire, 0) == 28);
  equal_order_iceberg_cancel_request_message(&got, &sent);

  for (size_t i = 0; i < 28; i++) { wire[i] = arbitrary(); }
  assert(decode_order_iceberg_cancel_request_message(&got, wire, 0) == 28);
  assert(encode_order_iceberg_cancel_request_message(&got, again, 0) == 28);
  for (size_t i = 0; i < 28; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Replace Request Message: 46 bytes --------------------------------- */

/* OrderReplaceRequestMessage */
typedef struct {
  uint8_t cl_ord_id[8];       /* bytes 0 to 7 */
  uint8_t order_id[8];        /* bytes 8 to 15 */
  uint8_t price[8];           /* bytes 16 to 23 */
  uint8_t order_qty[4];       /* bytes 24 to 27 */
  uint8_t cl_ord_link_id[4];  /* bytes 28 to 31 */
  uint8_t security_id[4];     /* bytes 32 to 35 */
  uint8_t compliance_id;      /* byte 36 */
  uint8_t mode;               /* byte 37 */
  uint8_t client_flags;       /* byte 38 */
  uint8_t account[7];         /* bytes 39 to 45 */
} OrderReplaceRequestMessage;

/* any Order Replace Request Message at all: every byte one the checker chooses */
static void any_order_replace_request_message(OrderReplaceRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cl_ord_link_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->compliance_id = arbitrary();
  record->mode = arbitrary();
  record->client_flags = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->account[i] = arbitrary(); }
}

/* Order Replace Request Message to the wire: 46 bytes from at, returning where the next byte goes */
static size_t encode_order_replace_request_message(const OrderReplaceRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_ord_link_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->compliance_id;
  wire[at++] = record->mode;
  wire[at++] = record->client_flags;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->account[i]; }

  return at;
}

/* Order Replace Request Message off the wire: 46 bytes from at, returning where the next byte lies */
static size_t decode_order_replace_request_message(OrderReplaceRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cl_ord_link_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->compliance_id = wire[at++];
  record->mode = wire[at++];
  record->client_flags = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->account[i] = wire[at++]; }

  return at;
}

/* every field of Order Replace Request Message lies on the wire at its own offset */
static void lies_order_replace_request_message(const OrderReplaceRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->cl_ord_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->security_id[i]); }
  assert(wire[at + 36] == record->compliance_id);
  assert(wire[at + 37] == record->mode);
  assert(wire[at + 38] == record->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 39 + i] == record->account[i]); }
}

/* what was read of Order Replace Request Message is what was written, byte for byte */
static void equal_order_replace_request_message(const OrderReplaceRequestMessage *read, const OrderReplaceRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cl_ord_link_id[i] == written->cl_ord_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->compliance_id == written->compliance_id);
  assert(read->mode == written->mode);
  assert(read->client_flags == written->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(read->account[i] == written->account[i]); }
}

/* Order Replace Request Message: written and read back, then read and written back */
static void check_order_replace_request_message(void) {
  OrderReplaceRequestMessage sent;
  OrderReplaceRequestMessage got;
  uint8_t wire[46];
  uint8_t again[46];

  any_order_replace_request_message(&sent);
  assert(encode_order_replace_request_message(&sent, wire, 0) == 46);
  lies_order_replace_request_message(&sent, wire, 0);
  assert(decode_order_replace_request_message(&got, wire, 0) == 46);
  equal_order_replace_request_message(&got, &sent);

  for (size_t i = 0; i < 46; i++) { wire[i] = arbitrary(); }
  assert(decode_order_replace_request_message(&got, wire, 0) == 46);
  assert(encode_order_replace_request_message(&got, again, 0) == 46);
  for (size_t i = 0; i < 46; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Iceberg Replace Request Message: 41 bytes ------------------------- */

/* OrderIcebergReplaceRequestMessage */
typedef struct {
  uint8_t cl_ord_id[8];       /* bytes 0 to 7 */
  uint8_t order_id[8];        /* bytes 8 to 15 */
  uint8_t price[8];           /* bytes 16 to 23 */
  uint8_t cl_ord_link_id[4];  /* bytes 24 to 27 */
  uint8_t security_id[4];     /* bytes 28 to 31 */
  uint8_t compliance_id;      /* byte 32 */
  uint8_t client_flags;       /* byte 33 */
  uint8_t account[7];         /* bytes 34 to 40 */
} OrderIcebergReplaceRequestMessage;

/* any Order Iceberg Replace Request Message at all: every byte one the checker chooses */
static void any_order_iceberg_replace_request_message(OrderIcebergReplaceRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cl_ord_link_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->compliance_id = arbitrary();
  record->client_flags = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->account[i] = arbitrary(); }
}

/* Order Iceberg Replace Request Message to the wire: 41 bytes from at, returning where the next byte goes */
static size_t encode_order_iceberg_replace_request_message(const OrderIcebergReplaceRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_ord_link_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->compliance_id;
  wire[at++] = record->client_flags;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->account[i]; }

  return at;
}

/* Order Iceberg Replace Request Message off the wire: 41 bytes from at, returning where the next byte lies */
static size_t decode_order_iceberg_replace_request_message(OrderIcebergReplaceRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cl_ord_link_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->compliance_id = wire[at++];
  record->client_flags = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->account[i] = wire[at++]; }

  return at;
}

/* every field of Order Iceberg Replace Request Message lies on the wire at its own offset */
static void lies_order_iceberg_replace_request_message(const OrderIcebergReplaceRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->cl_ord_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->security_id[i]); }
  assert(wire[at + 32] == record->compliance_id);
  assert(wire[at + 33] == record->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 34 + i] == record->account[i]); }
}

/* what was read of Order Iceberg Replace Request Message is what was written, byte for byte */
static void equal_order_iceberg_replace_request_message(const OrderIcebergReplaceRequestMessage *read, const OrderIcebergReplaceRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cl_ord_link_id[i] == written->cl_ord_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->compliance_id == written->compliance_id);
  assert(read->client_flags == written->client_flags);
  for (size_t i = 0; i < 7; i++) { assert(read->account[i] == written->account[i]); }
}

/* Order Iceberg Replace Request Message: written and read back, then read and written back */
static void check_order_iceberg_replace_request_message(void) {
  OrderIcebergReplaceRequestMessage sent;
  OrderIcebergReplaceRequestMessage got;
  uint8_t wire[41];
  uint8_t again[41];

  any_order_iceberg_replace_request_message(&sent);
  assert(encode_order_iceberg_replace_request_message(&sent, wire, 0) == 41);
  lies_order_iceberg_replace_request_message(&sent, wire, 0);
  assert(decode_order_iceberg_replace_request_message(&got, wire, 0) == 41);
  equal_order_iceberg_replace_request_message(&got, &sent);

  for (size_t i = 0; i < 41; i++) { wire[i] = arbitrary(); }
  assert(decode_order_iceberg_replace_request_message(&got, wire, 0) == 41);
  assert(encode_order_iceberg_replace_request_message(&got, again, 0) == 41);
  for (size_t i = 0; i < 41; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Mass Cancel Request Message: 50 bytes ----------------------------- */

/* OrderMassCancelRequestMessage */
typedef struct {
  uint8_t cl_ord_id[8];        /* bytes 0 to 7 */
  uint8_t cl_ord_link_id[4];   /* bytes 8 to 11 */
  uint8_t security_id[4];      /* bytes 12 to 15 */
  uint8_t security_type;       /* byte 16 */
  uint8_t side;                /* byte 17 */
  uint8_t account[7];          /* bytes 18 to 24 */
  uint8_t security_group[25];  /* bytes 25 to 49 */
} OrderMassCancelRequestMessage;

/* any Order Mass Cancel Request Message at all: every byte one the checker chooses */
static void any_order_mass_cancel_request_message(OrderMassCancelRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cl_ord_link_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->security_type = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->account[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->security_group[i] = arbitrary(); }
}

/* Order Mass Cancel Request Message to the wire: 50 bytes from at, returning where the next byte goes */
static size_t encode_order_mass_cancel_request_message(const OrderMassCancelRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_ord_link_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->security_type;
  wire[at++] = record->side;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->account[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->security_group[i]; }

  return at;
}

/* Order Mass Cancel Request Message off the wire: 50 bytes from at, returning where the next byte lies */
static size_t decode_order_mass_cancel_request_message(OrderMassCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cl_ord_link_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->security_type = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->account[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->security_group[i] = wire[at++]; }

  return at;
}

/* every field of Order Mass Cancel Request Message lies on the wire at its own offset */
static void lies_order_mass_cancel_request_message(const OrderMassCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->cl_ord_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->security_id[i]); }
  assert(wire[at + 16] == record->security_type);
  assert(wire[at + 17] == record->side);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 18 + i] == record->account[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 25 + i] == record->security_group[i]); }
}

/* what was read of Order Mass Cancel Request Message is what was written, byte for byte */
static void equal_order_mass_cancel_request_message(const OrderMassCancelRequestMessage *read, const OrderMassCancelRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cl_ord_link_id[i] == written->cl_ord_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->security_type == written->security_type);
  assert(read->side == written->side);
  for (size_t i = 0; i < 7; i++) { assert(read->account[i] == written->account[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->security_group[i] == written->security_group[i]); }
}

/* Order Mass Cancel Request Message: written and read back, then read and written back */
static void check_order_mass_cancel_request_message(void) {
  OrderMassCancelRequestMessage sent;
  OrderMassCancelRequestMessage got;
  uint8_t wire[50];
  uint8_t again[50];

  any_order_mass_cancel_request_message(&sent);
  assert(encode_order_mass_cancel_request_message(&sent, wire, 0) == 50);
  lies_order_mass_cancel_request_message(&sent, wire, 0);
  assert(decode_order_mass_cancel_request_message(&got, wire, 0) == 50);
  equal_order_mass_cancel_request_message(&got, &sent);

  for (size_t i = 0; i < 50; i++) { wire[i] = arbitrary(); }
  assert(decode_order_mass_cancel_request_message(&got, wire, 0) == 50);
  assert(encode_order_mass_cancel_request_message(&got, again, 0) == 50);
  for (size_t i = 0; i < 50; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Mass Cancel By Bf Limit Request Message: 15 bytes ----------------- */

/* OrderMassCancelByBFLimitRequestMessage */
typedef struct {
  uint8_t cl_ord_id[8];  /* bytes 0 to 7 */
  uint8_t account[7];    /* bytes 8 to 14 */
} OrderMassCancelByBfLimitRequestMessage;

/* any Order Mass Cancel By Bf Limit Request Message at all: every byte one the checker chooses */
static void any_order_mass_cancel_by_bf_limit_request_message(OrderMassCancelByBfLimitRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->account[i] = arbitrary(); }
}

/* Order Mass Cancel By Bf Limit Request Message to the wire: 15 bytes from at, returning where the next byte goes */
static size_t encode_order_mass_cancel_by_bf_limit_request_message(const OrderMassCancelByBfLimitRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->account[i]; }

  return at;
}

/* Order Mass Cancel By Bf Limit Request Message off the wire: 15 bytes from at, returning where the next byte lies */
static size_t decode_order_mass_cancel_by_bf_limit_request_message(OrderMassCancelByBfLimitRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->account[i] = wire[at++]; }

  return at;
}

/* every field of Order Mass Cancel By Bf Limit Request Message lies on the wire at its own offset */
static void lies_order_mass_cancel_by_bf_limit_request_message(const OrderMassCancelByBfLimitRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 8 + i] == record->account[i]); }
}

/* what was read of Order Mass Cancel By Bf Limit Request Message is what was written, byte for byte */
static void equal_order_mass_cancel_by_bf_limit_request_message(const OrderMassCancelByBfLimitRequestMessage *read, const OrderMassCancelByBfLimitRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->account[i] == written->account[i]); }
}

/* Order Mass Cancel By Bf Limit Request Message: written and read back, then read and written back */
static void check_order_mass_cancel_by_bf_limit_request_message(void) {
  OrderMassCancelByBfLimitRequestMessage sent;
  OrderMassCancelByBfLimitRequestMessage got;
  uint8_t wire[15];
  uint8_t again[15];

  any_order_mass_cancel_by_bf_limit_request_message(&sent);
  assert(encode_order_mass_cancel_by_bf_limit_request_message(&sent, wire, 0) == 15);
  lies_order_mass_cancel_by_bf_limit_request_message(&sent, wire, 0);
  assert(decode_order_mass_cancel_by_bf_limit_request_message(&got, wire, 0) == 15);
  equal_order_mass_cancel_by_bf_limit_request_message(&got, &sent);

  for (size_t i = 0; i < 15; i++) { wire[i] = arbitrary(); }
  assert(decode_order_mass_cancel_by_bf_limit_request_message(&got, wire, 0) == 15);
  assert(encode_order_mass_cancel_by_bf_limit_request_message(&got, again, 0) == 15);
  for (size_t i = 0; i < 15; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_sbe_header();
  check_establish_message();
  check_terminate_message();
  check_retransmit_request_message();
  check_sequence_message();
  check_new_order_single_message();
  check_new_order_iceberg_message();
  check_new_order_iceberg_x_message();
  check_order_cancel_request_message();
  check_order_iceberg_cancel_request_message();
  check_order_replace_request_message();
  check_order_iceberg_replace_request_message();
  check_order_mass_cancel_request_message();
  check_order_mass_cancel_by_bf_limit_request_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
