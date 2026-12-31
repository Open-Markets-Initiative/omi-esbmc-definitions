// moex/asts/orderentry/Moex_Asts_OrderEntry_v1_2_Server.c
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

/* ---- Retransmission Message: 28 bytes ---------------------------------------- */

/* RetransmissionMessage */
typedef struct {
  uint8_t sending_time[8];       /* bytes 0 to 7 */
  uint8_t request_timestamp[8];  /* bytes 8 to 15 */
  uint8_t next_seq_no[8];        /* bytes 16 to 23 */
  uint8_t count[4];              /* bytes 24 to 27 */
} RetransmissionMessage;

/* any Retransmission Message at all: every byte one the checker chooses */
static void any_retransmission_message(RetransmissionMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->next_seq_no[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->count[i] = arbitrary(); }
}

/* Retransmission Message to the wire: 28 bytes from at, returning where the next byte goes */
static size_t encode_retransmission_message(const RetransmissionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->next_seq_no[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->count[i]; }

  return at;
}

/* Retransmission Message off the wire: 28 bytes from at, returning where the next byte lies */
static size_t decode_retransmission_message(RetransmissionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->next_seq_no[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->count[i] = wire[at++]; }

  return at;
}

/* every field of Retransmission Message lies on the wire at its own offset */
static void lies_retransmission_message(const RetransmissionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->request_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->next_seq_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->count[i]); }
}

/* what was read of Retransmission Message is what was written, byte for byte */
static void equal_retransmission_message(const RetransmissionMessage *read, const RetransmissionMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_timestamp[i] == written->request_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->next_seq_no[i] == written->next_seq_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->count[i] == written->count[i]); }
}

/* Retransmission Message: written and read back, then read and written back */
static void check_retransmission_message(void) {
  RetransmissionMessage sent;
  RetransmissionMessage got;
  uint8_t wire[28];
  uint8_t again[28];

  any_retransmission_message(&sent);
  assert(encode_retransmission_message(&sent, wire, 0) == 28);
  lies_retransmission_message(&sent, wire, 0);
  assert(decode_retransmission_message(&got, wire, 0) == 28);
  equal_retransmission_message(&got, &sent);

  for (size_t i = 0; i < 28; i++) { wire[i] = arbitrary(); }
  assert(decode_retransmission_message(&got, wire, 0) == 28);
  assert(encode_retransmission_message(&got, again, 0) == 28);
  for (size_t i = 0; i < 28; i++) { assert(again[i] == wire[i]); }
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

/* ---- Session Reject Message: 21 bytes ---------------------------------------- */

/* SessionRejectMessage */
typedef struct {
  uint8_t sending_time[8];        /* bytes 0 to 7 */
  uint8_t cl_ord_id[8];           /* bytes 8 to 15 */
  uint8_t ref_tag_id[4];          /* bytes 16 to 19 */
  uint8_t session_reject_reason;  /* byte 20 */
} SessionRejectMessage;

/* any Session Reject Message at all: every byte one the checker chooses */
static void any_session_reject_message(SessionRejectMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ref_tag_id[i] = arbitrary(); }
  record->session_reject_reason = arbitrary();
}

/* Session Reject Message to the wire: 21 bytes from at, returning where the next byte goes */
static size_t encode_session_reject_message(const SessionRejectMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ref_tag_id[i]; }
  wire[at++] = record->session_reject_reason;

  return at;
}

/* Session Reject Message off the wire: 21 bytes from at, returning where the next byte lies */
static size_t decode_session_reject_message(SessionRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ref_tag_id[i] = wire[at++]; }
  record->session_reject_reason = wire[at++];

  return at;
}

/* every field of Session Reject Message lies on the wire at its own offset */
static void lies_session_reject_message(const SessionRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->ref_tag_id[i]); }
  assert(wire[at + 20] == record->session_reject_reason);
}

/* what was read of Session Reject Message is what was written, byte for byte */
static void equal_session_reject_message(const SessionRejectMessage *read, const SessionRejectMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ref_tag_id[i] == written->ref_tag_id[i]); }
  assert(read->session_reject_reason == written->session_reject_reason);
}

/* Session Reject Message: written and read back, then read and written back */
static void check_session_reject_message(void) {
  SessionRejectMessage sent;
  SessionRejectMessage got;
  uint8_t wire[21];
  uint8_t again[21];

  any_session_reject_message(&sent);
  assert(encode_session_reject_message(&sent, wire, 0) == 21);
  lies_session_reject_message(&sent, wire, 0);
  assert(decode_session_reject_message(&got, wire, 0) == 21);
  equal_session_reject_message(&got, &sent);

  for (size_t i = 0; i < 21; i++) { wire[i] = arbitrary(); }
  assert(decode_session_reject_message(&got, wire, 0) == 21);
  assert(encode_session_reject_message(&got, again, 0) == 21);
  for (size_t i = 0; i < 21; i++) { assert(again[i] == wire[i]); }
}

/* ---- Establishment Ack Message: 34 bytes ------------------------------------- */

/* EstablishmentAckMessage */
typedef struct {
  uint8_t sending_time[8];         /* bytes 0 to 7 */
  uint8_t time_stamp[8];           /* bytes 8 to 15 */
  uint8_t request_time[8];         /* bytes 16 to 23 */
  uint8_t next_seq_no[8];          /* bytes 24 to 31 */
  uint8_t keep_alive_interval[2];  /* bytes 32 to 33 */
} EstablishmentAckMessage;

/* any Establishment Ack Message at all: every byte one the checker chooses */
static void any_establishment_ack_message(EstablishmentAckMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->next_seq_no[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->keep_alive_interval[i] = arbitrary(); }
}

/* Establishment Ack Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_establishment_ack_message(const EstablishmentAckMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time_stamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->next_seq_no[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->keep_alive_interval[i]; }

  return at;
}

/* Establishment Ack Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_establishment_ack_message(EstablishmentAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->next_seq_no[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->keep_alive_interval[i] = wire[at++]; }

  return at;
}

/* every field of Establishment Ack Message lies on the wire at its own offset */
static void lies_establishment_ack_message(const EstablishmentAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->request_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->next_seq_no[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->keep_alive_interval[i]); }
}

/* what was read of Establishment Ack Message is what was written, byte for byte */
static void equal_establishment_ack_message(const EstablishmentAckMessage *read, const EstablishmentAckMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time_stamp[i] == written->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_time[i] == written->request_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->next_seq_no[i] == written->next_seq_no[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->keep_alive_interval[i] == written->keep_alive_interval[i]); }
}

/* Establishment Ack Message: written and read back, then read and written back */
static void check_establishment_ack_message(void) {
  EstablishmentAckMessage sent;
  EstablishmentAckMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_establishment_ack_message(&sent);
  assert(encode_establishment_ack_message(&sent, wire, 0) == 34);
  lies_establishment_ack_message(&sent, wire, 0);
  assert(decode_establishment_ack_message(&got, wire, 0) == 34);
  equal_establishment_ack_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_establishment_ack_message(&got, wire, 0) == 34);
  assert(encode_establishment_ack_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Establishment Reject Message: 26 bytes ---------------------------------- */

/* EstablishmentRejectMessage */
typedef struct {
  uint8_t sending_time[8];               /* bytes 0 to 7 */
  uint8_t time_stamp[8];                 /* bytes 8 to 15 */
  uint8_t request_time[8];               /* bytes 16 to 23 */
  uint8_t establishment_reject_code[2];  /* bytes 24 to 25 */
} EstablishmentRejectMessage;

/* any Establishment Reject Message at all: every byte one the checker chooses */
static void any_establishment_reject_message(EstablishmentRejectMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->establishment_reject_code[i] = arbitrary(); }
}

/* Establishment Reject Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_establishment_reject_message(const EstablishmentRejectMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time_stamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->establishment_reject_code[i]; }

  return at;
}

/* Establishment Reject Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_establishment_reject_message(EstablishmentRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->establishment_reject_code[i] = wire[at++]; }

  return at;
}

/* every field of Establishment Reject Message lies on the wire at its own offset */
static void lies_establishment_reject_message(const EstablishmentRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->request_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->establishment_reject_code[i]); }
}

/* what was read of Establishment Reject Message is what was written, byte for byte */
static void equal_establishment_reject_message(const EstablishmentRejectMessage *read, const EstablishmentRejectMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time_stamp[i] == written->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_time[i] == written->request_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->establishment_reject_code[i] == written->establishment_reject_code[i]); }
}

/* Establishment Reject Message: written and read back, then read and written back */
static void check_establishment_reject_message(void) {
  EstablishmentRejectMessage sent;
  EstablishmentRejectMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_establishment_reject_message(&sent);
  assert(encode_establishment_reject_message(&sent, wire, 0) == 26);
  lies_establishment_reject_message(&sent, wire, 0);
  assert(decode_establishment_reject_message(&got, wire, 0) == 26);
  equal_establishment_reject_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_establishment_reject_message(&got, wire, 0) == 26);
  assert(encode_establishment_reject_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- Change Password Ack Message: 32 bytes ----------------------------------- */

/* ChangePasswordAckMessage */
typedef struct {
  uint8_t sending_time[8];  /* bytes 0 to 7 */
  uint8_t time_stamp[8];    /* bytes 8 to 15 */
  uint8_t request_time[8];  /* bytes 16 to 23 */
  uint8_t password[8];      /* bytes 24 to 31 */
} ChangePasswordAckMessage;

/* any Change Password Ack Message at all: every byte one the checker chooses */
static void any_change_password_ack_message(ChangePasswordAckMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->password[i] = arbitrary(); }
}

/* Change Password Ack Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_change_password_ack_message(const ChangePasswordAckMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time_stamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->password[i]; }

  return at;
}

/* Change Password Ack Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_change_password_ack_message(ChangePasswordAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->password[i] = wire[at++]; }

  return at;
}

/* every field of Change Password Ack Message lies on the wire at its own offset */
static void lies_change_password_ack_message(const ChangePasswordAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->request_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->password[i]); }
}

/* what was read of Change Password Ack Message is what was written, byte for byte */
static void equal_change_password_ack_message(const ChangePasswordAckMessage *read, const ChangePasswordAckMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time_stamp[i] == written->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_time[i] == written->request_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->password[i] == written->password[i]); }
}

/* Change Password Ack Message: written and read back, then read and written back */
static void check_change_password_ack_message(void) {
  ChangePasswordAckMessage sent;
  ChangePasswordAckMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_change_password_ack_message(&sent);
  assert(encode_change_password_ack_message(&sent, wire, 0) == 32);
  lies_change_password_ack_message(&sent, wire, 0);
  assert(decode_change_password_ack_message(&got, wire, 0) == 32);
  equal_change_password_ack_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_change_password_ack_message(&got, wire, 0) == 32);
  assert(encode_change_password_ack_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Change Password Reject Message: 26 bytes -------------------------------- */

/* ChangePasswordRejectMessage */
typedef struct {
  uint8_t sending_time[8];  /* bytes 0 to 7 */
  uint8_t time_stamp[8];    /* bytes 8 to 15 */
  uint8_t request_time[8];  /* bytes 16 to 23 */
  uint8_t rej_reason[2];    /* bytes 24 to 25 */
} ChangePasswordRejectMessage;

/* any Change Password Reject Message at all: every byte one the checker chooses */
static void any_change_password_reject_message(ChangePasswordRejectMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->rej_reason[i] = arbitrary(); }
}

/* Change Password Reject Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_change_password_reject_message(const ChangePasswordRejectMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time_stamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->rej_reason[i]; }

  return at;
}

/* Change Password Reject Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_change_password_reject_message(ChangePasswordRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->rej_reason[i] = wire[at++]; }

  return at;
}

/* every field of Change Password Reject Message lies on the wire at its own offset */
static void lies_change_password_reject_message(const ChangePasswordRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->request_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->rej_reason[i]); }
}

/* what was read of Change Password Reject Message is what was written, byte for byte */
static void equal_change_password_reject_message(const ChangePasswordRejectMessage *read, const ChangePasswordRejectMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time_stamp[i] == written->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_time[i] == written->request_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->rej_reason[i] == written->rej_reason[i]); }
}

/* Change Password Reject Message: written and read back, then read and written back */
static void check_change_password_reject_message(void) {
  ChangePasswordRejectMessage sent;
  ChangePasswordRejectMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_change_password_reject_message(&sent);
  assert(encode_change_password_reject_message(&sent, wire, 0) == 26);
  lies_change_password_reject_message(&sent, wire, 0);
  assert(decode_change_password_reject_message(&got, wire, 0) == 26);
  equal_change_password_reject_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_change_password_reject_message(&got, wire, 0) == 26);
  assert(encode_change_password_reject_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- Business Message Reject Message: 38 bytes ------------------------------- */

/* BusinessMessageRejectMessage */
typedef struct {
  uint8_t sending_time[8];    /* bytes 0 to 7 */
  uint8_t time_stamp[8];      /* bytes 8 to 15 */
  uint8_t request_time[8];    /* bytes 16 to 23 */
  uint8_t cl_ord_id[8];       /* bytes 24 to 31 */
  uint8_t msg_seq_num[4];     /* bytes 32 to 35 */
  uint8_t ord_rej_reason[2];  /* bytes 36 to 37 */
} BusinessMessageRejectMessage;

/* any Business Message Reject Message at all: every byte one the checker chooses */
static void any_business_message_reject_message(BusinessMessageRejectMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ord_rej_reason[i] = arbitrary(); }
}

/* Business Message Reject Message to the wire: 38 bytes from at, returning where the next byte goes */
static size_t encode_business_message_reject_message(const BusinessMessageRejectMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time_stamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ord_rej_reason[i]; }

  return at;
}

/* Business Message Reject Message off the wire: 38 bytes from at, returning where the next byte lies */
static size_t decode_business_message_reject_message(BusinessMessageRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ord_rej_reason[i] = wire[at++]; }

  return at;
}

/* every field of Business Message Reject Message lies on the wire at its own offset */
static void lies_business_message_reject_message(const BusinessMessageRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->request_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 36 + i] == record->ord_rej_reason[i]); }
}

/* what was read of Business Message Reject Message is what was written, byte for byte */
static void equal_business_message_reject_message(const BusinessMessageRejectMessage *read, const BusinessMessageRejectMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time_stamp[i] == written->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_time[i] == written->request_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ord_rej_reason[i] == written->ord_rej_reason[i]); }
}

/* Business Message Reject Message: written and read back, then read and written back */
static void check_business_message_reject_message(void) {
  BusinessMessageRejectMessage sent;
  BusinessMessageRejectMessage got;
  uint8_t wire[38];
  uint8_t again[38];

  any_business_message_reject_message(&sent);
  assert(encode_business_message_reject_message(&sent, wire, 0) == 38);
  lies_business_message_reject_message(&sent, wire, 0);
  assert(decode_business_message_reject_message(&got, wire, 0) == 38);
  equal_business_message_reject_message(&got, &sent);

  for (size_t i = 0; i < 38; i++) { wire[i] = arbitrary(); }
  assert(decode_business_message_reject_message(&got, wire, 0) == 38);
  assert(encode_business_message_reject_message(&got, again, 0) == 38);
  for (size_t i = 0; i < 38; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Report Message: 241 bytes ------------------------------------- */

/* ExecutionReportMessage */
typedef struct {
  uint8_t sending_time[8];          /* bytes 0 to 7 */
  uint8_t time_stamp[8];            /* bytes 8 to 15 */
  uint8_t request_time[8];          /* bytes 16 to 23 */
  uint8_t cl_ord_id[8];             /* bytes 24 to 31 */
  uint8_t effective_time[8];        /* bytes 32 to 39 */
  uint8_t order_id[8];              /* bytes 40 to 47 */
  uint8_t orig_order_id[8];         /* bytes 48 to 55 */
  uint8_t md_entry_id[8];           /* bytes 56 to 63 */
  uint8_t orig_cl_ord_id[8];        /* bytes 64 to 71 */
  uint8_t trd_match_id[8];          /* bytes 72 to 79 */
  uint8_t price[8];                 /* bytes 80 to 87 */
  uint8_t order_qty[8];             /* bytes 88 to 95 */
  uint8_t max_floor[8];             /* bytes 96 to 103 */
  uint8_t cash_order_qty[8];        /* bytes 104 to 111 */
  uint8_t last_px[8];               /* bytes 112 to 119 */
  uint8_t last_qty[8];              /* bytes 120 to 127 */
  uint8_t leaves_qty[8];            /* bytes 128 to 135 */
  uint8_t cxl_qty[8];               /* bytes 136 to 143 */
  uint8_t pre_matched_cum_qty[8];   /* bytes 144 to 151 */
  uint8_t msg_seq_num[4];           /* bytes 152 to 155 */
  uint8_t ord_cancel_reason;        /* byte 156 */
  uint8_t exec_type;                /* byte 157 */
  uint8_t ord_status;               /* byte 158 */
  uint8_t stipulation_value;        /* byte 159 */
  uint8_t side;                     /* byte 160 */
  uint8_t ord_type;                 /* byte 161 */
  uint8_t max_price_levels;         /* byte 162 */
  uint8_t time_in_force;            /* byte 163 */
  uint8_t order_restriction;        /* byte 164 */
  uint8_t trade_thru_time;          /* byte 165 */
  uint8_t liquidity_type;           /* byte 166 */
  uint8_t last_liquidity_ind;       /* byte 167 */
  uint8_t account[12];              /* bytes 168 to 179 */
  uint8_t secondary_cl_ord_id[12];  /* bytes 180 to 191 */
  uint8_t client_code[12];          /* bytes 192 to 203 */
  uint8_t board[4];                 /* bytes 204 to 207 */
  uint8_t symbol[12];               /* bytes 208 to 219 */
  uint8_t broker_ref[20];           /* bytes 220 to 239 */
  uint8_t compliance_id;            /* byte 240 */
} ExecutionReportMessage;

/* any Execution Report Message at all: every byte one the checker chooses */
static void any_execution_report_message(ExecutionReportMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->effective_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trd_match_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->max_floor[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cash_order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->leaves_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cxl_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->pre_matched_cum_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  record->ord_cancel_reason = arbitrary();
  record->exec_type = arbitrary();
  record->ord_status = arbitrary();
  record->stipulation_value = arbitrary();
  record->side = arbitrary();
  record->ord_type = arbitrary();
  record->max_price_levels = arbitrary();
  record->time_in_force = arbitrary();
  record->order_restriction = arbitrary();
  record->trade_thru_time = arbitrary();
  record->liquidity_type = arbitrary();
  record->last_liquidity_ind = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->account[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->secondary_cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->client_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->board[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->broker_ref[i] = arbitrary(); }
  record->compliance_id = arbitrary();
}

/* Execution Report Message to the wire: 241 bytes from at, returning where the next byte goes */
static size_t encode_execution_report_message(const ExecutionReportMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time_stamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->effective_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trd_match_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->max_floor[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cash_order_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->leaves_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cxl_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->pre_matched_cum_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  wire[at++] = record->ord_cancel_reason;
  wire[at++] = record->exec_type;
  wire[at++] = record->ord_status;
  wire[at++] = record->stipulation_value;
  wire[at++] = record->side;
  wire[at++] = record->ord_type;
  wire[at++] = record->max_price_levels;
  wire[at++] = record->time_in_force;
  wire[at++] = record->order_restriction;
  wire[at++] = record->trade_thru_time;
  wire[at++] = record->liquidity_type;
  wire[at++] = record->last_liquidity_ind;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->account[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->secondary_cl_ord_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->client_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->board[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->broker_ref[i]; }
  wire[at++] = record->compliance_id;

  return at;
}

/* Execution Report Message off the wire: 241 bytes from at, returning where the next byte lies */
static size_t decode_execution_report_message(ExecutionReportMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->effective_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trd_match_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->max_floor[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cash_order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->leaves_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cxl_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->pre_matched_cum_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  record->ord_cancel_reason = wire[at++];
  record->exec_type = wire[at++];
  record->ord_status = wire[at++];
  record->stipulation_value = wire[at++];
  record->side = wire[at++];
  record->ord_type = wire[at++];
  record->max_price_levels = wire[at++];
  record->time_in_force = wire[at++];
  record->order_restriction = wire[at++];
  record->trade_thru_time = wire[at++];
  record->liquidity_type = wire[at++];
  record->last_liquidity_ind = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->account[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->secondary_cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->client_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->board[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->broker_ref[i] = wire[at++]; }
  record->compliance_id = wire[at++];

  return at;
}

/* every field of Execution Report Message lies on the wire at its own offset */
static void lies_execution_report_message(const ExecutionReportMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->request_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->effective_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->orig_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->md_entry_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 64 + i] == record->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 72 + i] == record->trd_match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 80 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 88 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 96 + i] == record->max_floor[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 104 + i] == record->cash_order_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 112 + i] == record->last_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 120 + i] == record->last_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 128 + i] == record->leaves_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 136 + i] == record->cxl_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 144 + i] == record->pre_matched_cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 152 + i] == record->msg_seq_num[i]); }
  assert(wire[at + 156] == record->ord_cancel_reason);
  assert(wire[at + 157] == record->exec_type);
  assert(wire[at + 158] == record->ord_status);
  assert(wire[at + 159] == record->stipulation_value);
  assert(wire[at + 160] == record->side);
  assert(wire[at + 161] == record->ord_type);
  assert(wire[at + 162] == record->max_price_levels);
  assert(wire[at + 163] == record->time_in_force);
  assert(wire[at + 164] == record->order_restriction);
  assert(wire[at + 165] == record->trade_thru_time);
  assert(wire[at + 166] == record->liquidity_type);
  assert(wire[at + 167] == record->last_liquidity_ind);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 168 + i] == record->account[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 180 + i] == record->secondary_cl_ord_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 192 + i] == record->client_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 204 + i] == record->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 208 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 220 + i] == record->broker_ref[i]); }
  assert(wire[at + 240] == record->compliance_id);
}

/* what was read of Execution Report Message is what was written, byte for byte */
static void equal_execution_report_message(const ExecutionReportMessage *read, const ExecutionReportMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time_stamp[i] == written->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_time[i] == written->request_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->effective_time[i] == written->effective_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_order_id[i] == written->orig_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_id[i] == written->md_entry_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_cl_ord_id[i] == written->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trd_match_id[i] == written->trd_match_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->max_floor[i] == written->max_floor[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cash_order_qty[i] == written->cash_order_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_px[i] == written->last_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_qty[i] == written->last_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cxl_qty[i] == written->cxl_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->pre_matched_cum_qty[i] == written->pre_matched_cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  assert(read->ord_cancel_reason == written->ord_cancel_reason);
  assert(read->exec_type == written->exec_type);
  assert(read->ord_status == written->ord_status);
  assert(read->stipulation_value == written->stipulation_value);
  assert(read->side == written->side);
  assert(read->ord_type == written->ord_type);
  assert(read->max_price_levels == written->max_price_levels);
  assert(read->time_in_force == written->time_in_force);
  assert(read->order_restriction == written->order_restriction);
  assert(read->trade_thru_time == written->trade_thru_time);
  assert(read->liquidity_type == written->liquidity_type);
  assert(read->last_liquidity_ind == written->last_liquidity_ind);
  for (size_t i = 0; i < 12; i++) { assert(read->account[i] == written->account[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->secondary_cl_ord_id[i] == written->secondary_cl_ord_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->client_code[i] == written->client_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->board[i] == written->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->broker_ref[i] == written->broker_ref[i]); }
  assert(read->compliance_id == written->compliance_id);
}

/* Execution Report Message: written and read back, then read and written back */
static void check_execution_report_message(void) {
  ExecutionReportMessage sent;
  ExecutionReportMessage got;
  uint8_t wire[241];
  uint8_t again[241];

  any_execution_report_message(&sent);
  assert(encode_execution_report_message(&sent, wire, 0) == 241);
  lies_execution_report_message(&sent, wire, 0);
  assert(decode_execution_report_message(&got, wire, 0) == 241);
  equal_execution_report_message(&got, &sent);

  for (size_t i = 0; i < 241; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_report_message(&got, wire, 0) == 241);
  assert(encode_execution_report_message(&got, again, 0) == 241);
  for (size_t i = 0; i < 241; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Mass Cancel Report Message: 44 bytes ------------------------------ */

/* OrderMassCancelReportMessage */
typedef struct {
  uint8_t sending_time[8];           /* bytes 0 to 7 */
  uint8_t time_stamp[8];             /* bytes 8 to 15 */
  uint8_t request_time[8];           /* bytes 16 to 23 */
  uint8_t cl_ord_id[8];              /* bytes 24 to 31 */
  uint8_t total_affected_orders[8];  /* bytes 32 to 39 */
  uint8_t msg_seq_num[4];            /* bytes 40 to 43 */
} OrderMassCancelReportMessage;

/* any Order Mass Cancel Report Message at all: every byte one the checker chooses */
static void any_order_mass_cancel_report_message(OrderMassCancelReportMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->total_affected_orders[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
}

/* Order Mass Cancel Report Message to the wire: 44 bytes from at, returning where the next byte goes */
static size_t encode_order_mass_cancel_report_message(const OrderMassCancelReportMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time_stamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->total_affected_orders[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }

  return at;
}

/* Order Mass Cancel Report Message off the wire: 44 bytes from at, returning where the next byte lies */
static size_t decode_order_mass_cancel_report_message(OrderMassCancelReportMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time_stamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->total_affected_orders[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of Order Mass Cancel Report Message lies on the wire at its own offset */
static void lies_order_mass_cancel_report_message(const OrderMassCancelReportMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->request_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->total_affected_orders[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->msg_seq_num[i]); }
}

/* what was read of Order Mass Cancel Report Message is what was written, byte for byte */
static void equal_order_mass_cancel_report_message(const OrderMassCancelReportMessage *read, const OrderMassCancelReportMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time_stamp[i] == written->time_stamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_time[i] == written->request_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->total_affected_orders[i] == written->total_affected_orders[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
}

/* Order Mass Cancel Report Message: written and read back, then read and written back */
static void check_order_mass_cancel_report_message(void) {
  OrderMassCancelReportMessage sent;
  OrderMassCancelReportMessage got;
  uint8_t wire[44];
  uint8_t again[44];

  any_order_mass_cancel_report_message(&sent);
  assert(encode_order_mass_cancel_report_message(&sent, wire, 0) == 44);
  lies_order_mass_cancel_report_message(&sent, wire, 0);
  assert(decode_order_mass_cancel_report_message(&got, wire, 0) == 44);
  equal_order_mass_cancel_report_message(&got, &sent);

  for (size_t i = 0; i < 44; i++) { wire[i] = arbitrary(); }
  assert(decode_order_mass_cancel_report_message(&got, wire, 0) == 44);
  assert(encode_order_mass_cancel_report_message(&got, again, 0) == 44);
  for (size_t i = 0; i < 44; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_sbe_header();
  check_sequence_message();
  check_retransmission_message();
  check_terminate_message();
  check_session_reject_message();
  check_establishment_ack_message();
  check_establishment_reject_message();
  check_change_password_ack_message();
  check_change_password_reject_message();
  check_business_message_reject_message();
  check_execution_report_message();
  check_order_mass_cancel_report_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
