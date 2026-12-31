// cme/ebs/ilink3/Ebs_iLink3_v8_9_Server.c
/*
 * CME Group iLink 3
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
 *   - a field present only on a condition
 *   - a block whose stated length holds more than its fields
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

/* ---- Simple Open Framing Header: 4 bytes ------------------------------------- */

/* Simple Open Framing Header */
typedef struct {
  uint8_t message_length[2];  /* bytes 0 to 1 */
  uint8_t encoding_type[2];   /* bytes 2 to 3 */
} SimpleOpenFramingHeader;

/* any Simple Open Framing Header at all: every byte one the checker chooses */
static void any_simple_open_framing_header(SimpleOpenFramingHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->encoding_type[i] = arbitrary(); }
}

/* Simple Open Framing Header to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_simple_open_framing_header(const SimpleOpenFramingHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->encoding_type[i]; }

  return at;
}

/* Simple Open Framing Header off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_simple_open_framing_header(SimpleOpenFramingHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->encoding_type[i] = wire[at++]; }

  return at;
}

/* every field of Simple Open Framing Header lies on the wire at its own offset */
static void lies_simple_open_framing_header(const SimpleOpenFramingHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->encoding_type[i]); }
}

/* what was read of Simple Open Framing Header is what was written, byte for byte */
static void equal_simple_open_framing_header(const SimpleOpenFramingHeader *read, const SimpleOpenFramingHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->encoding_type[i] == written->encoding_type[i]); }
}

/* Simple Open Framing Header: written and read back, then read and written back */
static void check_simple_open_framing_header(void) {
  SimpleOpenFramingHeader sent;
  SimpleOpenFramingHeader got;
  uint8_t wire[4];
  uint8_t again[4];

  any_simple_open_framing_header(&sent);
  assert(encode_simple_open_framing_header(&sent, wire, 0) == 4);
  lies_simple_open_framing_header(&sent, wire, 0);
  assert(decode_simple_open_framing_header(&got, wire, 0) == 4);
  equal_simple_open_framing_header(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_open_framing_header(&got, wire, 0) == 4);
  assert(encode_simple_open_framing_header(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 8 bytes ------------------------------------------------- */

/* Template ID and length of message root */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t template_id[2];   /* bytes 2 to 3 */
  uint8_t schema_id[2];     /* bytes 4 to 5 */
  uint8_t version[2];       /* bytes 6 to 7 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
}

/* Message Header to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->template_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->schema_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }

  return at;
}

/* Message Header off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->version[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->template_id[i] == written->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->schema_id[i] == written->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[8];
  uint8_t again[8];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 8);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 8);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 8);
  assert(encode_message_header(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Negotiation Reject: 69 bytes -------------------------------------------- */

/* The Negotiation Reject message is sent when CME rejects a Negotiate message sent by the customer. */
typedef struct {
  uint8_t reason[48];                 /* bytes 0 to 47 */
  uint8_t uuid[8];                    /* bytes 48 to 55 */
  uint8_t request_timestamp[8];       /* bytes 56 to 63 */
  uint8_t error_codes[2];             /* bytes 64 to 65 */
  uint8_t fault_tolerance_indicator;  /* byte 66 */
  uint8_t split_msg;                  /* byte 67 */
  uint8_t environment_indicator;      /* byte 68 */
} NegotiationReject;

/* any Negotiation Reject at all: every byte one the checker chooses */
static void any_negotiation_reject(NegotiationReject *record) {
  for (size_t i = 0; i < 48; i++) { record->reason[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->error_codes[i] = arbitrary(); }
  record->fault_tolerance_indicator = arbitrary();
  record->split_msg = arbitrary();
  record->environment_indicator = arbitrary();
}

/* Negotiation Reject to the wire: 69 bytes from at, returning where the next byte goes */
static size_t encode_negotiation_reject(const NegotiationReject *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { wire[at++] = record->reason[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_timestamp[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->error_codes[i]; }
  wire[at++] = record->fault_tolerance_indicator;
  wire[at++] = record->split_msg;
  wire[at++] = record->environment_indicator;

  return at;
}

/* Negotiation Reject off the wire: 69 bytes from at, returning where the next byte lies */
static size_t decode_negotiation_reject(NegotiationReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { record->reason[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->error_codes[i] = wire[at++]; }
  record->fault_tolerance_indicator = wire[at++];
  record->split_msg = wire[at++];
  record->environment_indicator = wire[at++];

  return at;
}

/* every field of Negotiation Reject lies on the wire at its own offset */
static void lies_negotiation_reject(const NegotiationReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { assert(wire[at + 0 + i] == record->reason[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->request_timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 64 + i] == record->error_codes[i]); }
  assert(wire[at + 66] == record->fault_tolerance_indicator);
  assert(wire[at + 67] == record->split_msg);
  assert(wire[at + 68] == record->environment_indicator);
}

/* what was read of Negotiation Reject is what was written, byte for byte */
static void equal_negotiation_reject(const NegotiationReject *read, const NegotiationReject *written) {
  for (size_t i = 0; i < 48; i++) { assert(read->reason[i] == written->reason[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_timestamp[i] == written->request_timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->error_codes[i] == written->error_codes[i]); }
  assert(read->fault_tolerance_indicator == written->fault_tolerance_indicator);
  assert(read->split_msg == written->split_msg);
  assert(read->environment_indicator == written->environment_indicator);
}

/* Negotiation Reject: written and read back, then read and written back */
static void check_negotiation_reject(void) {
  NegotiationReject sent;
  NegotiationReject got;
  uint8_t wire[69];
  uint8_t again[69];

  any_negotiation_reject(&sent);
  assert(encode_negotiation_reject(&sent, wire, 0) == 69);
  lies_negotiation_reject(&sent, wire, 0);
  assert(decode_negotiation_reject(&got, wire, 0) == 69);
  equal_negotiation_reject(&got, &sent);

  for (size_t i = 0; i < 69; i++) { wire[i] = arbitrary(); }
  assert(decode_negotiation_reject(&got, wire, 0) == 69);
  assert(encode_negotiation_reject(&got, again, 0) == 69);
  for (size_t i = 0; i < 69; i++) { assert(again[i] == wire[i]); }
}

/* ---- Establishment Ack: 39 bytes --------------------------------------------- */

/* The Establishment Acknowledgment message is sent when an Establish message from a customer is accepted by CME. */
typedef struct {
  uint8_t uuid[8];                             /* bytes 0 to 7 */
  uint8_t request_timestamp[8];                /* bytes 8 to 15 */
  uint8_t next_seq_no[4];                      /* bytes 16 to 19 */
  uint8_t previous_seq_no[4];                  /* bytes 20 to 23 */
  uint8_t previous_uuid[8];                    /* bytes 24 to 31 */
  uint8_t keep_alive_interval[2];              /* bytes 32 to 33 */
  uint8_t secret_key_secure_id_expiration[2];  /* bytes 34 to 35 */
  uint8_t fault_tolerance_indicator;           /* byte 36 */
  uint8_t split_msg;                           /* byte 37 */
  uint8_t environment_indicator;               /* byte 38 */
} EstablishmentAck;

/* any Establishment Ack at all: every byte one the checker chooses */
static void any_establishment_ack(EstablishmentAck *record) {
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->next_seq_no[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->previous_seq_no[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->previous_uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->keep_alive_interval[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->secret_key_secure_id_expiration[i] = arbitrary(); }
  record->fault_tolerance_indicator = arbitrary();
  record->split_msg = arbitrary();
  record->environment_indicator = arbitrary();
}

/* Establishment Ack to the wire: 39 bytes from at, returning where the next byte goes */
static size_t encode_establishment_ack(const EstablishmentAck *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->next_seq_no[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->previous_seq_no[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->previous_uuid[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->keep_alive_interval[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->secret_key_secure_id_expiration[i]; }
  wire[at++] = record->fault_tolerance_indicator;
  wire[at++] = record->split_msg;
  wire[at++] = record->environment_indicator;

  return at;
}

/* Establishment Ack off the wire: 39 bytes from at, returning where the next byte lies */
static size_t decode_establishment_ack(EstablishmentAck *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->next_seq_no[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->previous_seq_no[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->previous_uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->keep_alive_interval[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->secret_key_secure_id_expiration[i] = wire[at++]; }
  record->fault_tolerance_indicator = wire[at++];
  record->split_msg = wire[at++];
  record->environment_indicator = wire[at++];

  return at;
}

/* every field of Establishment Ack lies on the wire at its own offset */
static void lies_establishment_ack(const EstablishmentAck *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->request_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->next_seq_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->previous_seq_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->previous_uuid[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->keep_alive_interval[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 34 + i] == record->secret_key_secure_id_expiration[i]); }
  assert(wire[at + 36] == record->fault_tolerance_indicator);
  assert(wire[at + 37] == record->split_msg);
  assert(wire[at + 38] == record->environment_indicator);
}

/* what was read of Establishment Ack is what was written, byte for byte */
static void equal_establishment_ack(const EstablishmentAck *read, const EstablishmentAck *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_timestamp[i] == written->request_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->next_seq_no[i] == written->next_seq_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->previous_seq_no[i] == written->previous_seq_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->previous_uuid[i] == written->previous_uuid[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->keep_alive_interval[i] == written->keep_alive_interval[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->secret_key_secure_id_expiration[i] == written->secret_key_secure_id_expiration[i]); }
  assert(read->fault_tolerance_indicator == written->fault_tolerance_indicator);
  assert(read->split_msg == written->split_msg);
  assert(read->environment_indicator == written->environment_indicator);
}

/* Establishment Ack: written and read back, then read and written back */
static void check_establishment_ack(void) {
  EstablishmentAck sent;
  EstablishmentAck got;
  uint8_t wire[39];
  uint8_t again[39];

  any_establishment_ack(&sent);
  assert(encode_establishment_ack(&sent, wire, 0) == 39);
  lies_establishment_ack(&sent, wire, 0);
  assert(decode_establishment_ack(&got, wire, 0) == 39);
  equal_establishment_ack(&got, &sent);

  for (size_t i = 0; i < 39; i++) { wire[i] = arbitrary(); }
  assert(decode_establishment_ack(&got, wire, 0) == 39);
  assert(encode_establishment_ack(&got, again, 0) == 39);
  for (size_t i = 0; i < 39; i++) { assert(again[i] == wire[i]); }
}

/* ---- Establishment Reject: 73 bytes ------------------------------------------ */

/* The Establishment Reject message is sent when an Establish message from the customer is rejected by CME. */
typedef struct {
  uint8_t reason[48];                 /* bytes 0 to 47 */
  uint8_t uuid[8];                    /* bytes 48 to 55 */
  uint8_t request_timestamp[8];       /* bytes 56 to 63 */
  uint8_t next_seq_no[4];             /* bytes 64 to 67 */
  uint8_t error_codes[2];             /* bytes 68 to 69 */
  uint8_t fault_tolerance_indicator;  /* byte 70 */
  uint8_t split_msg;                  /* byte 71 */
  uint8_t environment_indicator;      /* byte 72 */
} EstablishmentReject;

/* any Establishment Reject at all: every byte one the checker chooses */
static void any_establishment_reject(EstablishmentReject *record) {
  for (size_t i = 0; i < 48; i++) { record->reason[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->next_seq_no[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->error_codes[i] = arbitrary(); }
  record->fault_tolerance_indicator = arbitrary();
  record->split_msg = arbitrary();
  record->environment_indicator = arbitrary();
}

/* Establishment Reject to the wire: 73 bytes from at, returning where the next byte goes */
static size_t encode_establishment_reject(const EstablishmentReject *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { wire[at++] = record->reason[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->next_seq_no[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->error_codes[i]; }
  wire[at++] = record->fault_tolerance_indicator;
  wire[at++] = record->split_msg;
  wire[at++] = record->environment_indicator;

  return at;
}

/* Establishment Reject off the wire: 73 bytes from at, returning where the next byte lies */
static size_t decode_establishment_reject(EstablishmentReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { record->reason[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->next_seq_no[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->error_codes[i] = wire[at++]; }
  record->fault_tolerance_indicator = wire[at++];
  record->split_msg = wire[at++];
  record->environment_indicator = wire[at++];

  return at;
}

/* every field of Establishment Reject lies on the wire at its own offset */
static void lies_establishment_reject(const EstablishmentReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { assert(wire[at + 0 + i] == record->reason[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->request_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 64 + i] == record->next_seq_no[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 68 + i] == record->error_codes[i]); }
  assert(wire[at + 70] == record->fault_tolerance_indicator);
  assert(wire[at + 71] == record->split_msg);
  assert(wire[at + 72] == record->environment_indicator);
}

/* what was read of Establishment Reject is what was written, byte for byte */
static void equal_establishment_reject(const EstablishmentReject *read, const EstablishmentReject *written) {
  for (size_t i = 0; i < 48; i++) { assert(read->reason[i] == written->reason[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_timestamp[i] == written->request_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->next_seq_no[i] == written->next_seq_no[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->error_codes[i] == written->error_codes[i]); }
  assert(read->fault_tolerance_indicator == written->fault_tolerance_indicator);
  assert(read->split_msg == written->split_msg);
  assert(read->environment_indicator == written->environment_indicator);
}

/* Establishment Reject: written and read back, then read and written back */
static void check_establishment_reject(void) {
  EstablishmentReject sent;
  EstablishmentReject got;
  uint8_t wire[73];
  uint8_t again[73];

  any_establishment_reject(&sent);
  assert(encode_establishment_reject(&sent, wire, 0) == 73);
  lies_establishment_reject(&sent, wire, 0);
  assert(decode_establishment_reject(&got, wire, 0) == 73);
  equal_establishment_reject(&got, &sent);

  for (size_t i = 0; i < 73; i++) { wire[i] = arbitrary(); }
  assert(decode_establishment_reject(&got, wire, 0) == 73);
  assert(encode_establishment_reject(&got, again, 0) == 73);
  for (size_t i = 0; i < 73; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sequence: 14 bytes ------------------------------------------------------ */

/* The Sequence message is used in both Recoverable (CME to customer) and Idempotent (customer to CME) flows. */
typedef struct {
  uint8_t uuid[8];                     /* bytes 0 to 7 */
  uint8_t next_seq_no[4];              /* bytes 8 to 11 */
  uint8_t fault_tolerance_indicator;   /* byte 12 */
  uint8_t keep_alive_interval_lapsed;  /* byte 13 */
} Sequence;

/* any Sequence at all: every byte one the checker chooses */
static void any_sequence(Sequence *record) {
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->next_seq_no[i] = arbitrary(); }
  record->fault_tolerance_indicator = arbitrary();
  record->keep_alive_interval_lapsed = arbitrary();
}

/* Sequence to the wire: 14 bytes from at, returning where the next byte goes */
static size_t encode_sequence(const Sequence *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->next_seq_no[i]; }
  wire[at++] = record->fault_tolerance_indicator;
  wire[at++] = record->keep_alive_interval_lapsed;

  return at;
}

/* Sequence off the wire: 14 bytes from at, returning where the next byte lies */
static size_t decode_sequence(Sequence *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->next_seq_no[i] = wire[at++]; }
  record->fault_tolerance_indicator = wire[at++];
  record->keep_alive_interval_lapsed = wire[at++];

  return at;
}

/* every field of Sequence lies on the wire at its own offset */
static void lies_sequence(const Sequence *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->next_seq_no[i]); }
  assert(wire[at + 12] == record->fault_tolerance_indicator);
  assert(wire[at + 13] == record->keep_alive_interval_lapsed);
}

/* what was read of Sequence is what was written, byte for byte */
static void equal_sequence(const Sequence *read, const Sequence *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->next_seq_no[i] == written->next_seq_no[i]); }
  assert(read->fault_tolerance_indicator == written->fault_tolerance_indicator);
  assert(read->keep_alive_interval_lapsed == written->keep_alive_interval_lapsed);
}

/* Sequence: written and read back, then read and written back */
static void check_sequence(void) {
  Sequence sent;
  Sequence got;
  uint8_t wire[14];
  uint8_t again[14];

  any_sequence(&sent);
  assert(encode_sequence(&sent, wire, 0) == 14);
  lies_sequence(&sent, wire, 0);
  assert(decode_sequence(&got, wire, 0) == 14);
  equal_sequence(&got, &sent);

  for (size_t i = 0; i < 14; i++) { wire[i] = arbitrary(); }
  assert(decode_sequence(&got, wire, 0) == 14);
  assert(encode_sequence(&got, again, 0) == 14);
  for (size_t i = 0; i < 14; i++) { assert(again[i] == wire[i]); }
}

/* ---- Terminate: 67 bytes ----------------------------------------------------- */

/* The Terminate message is sent to indicate that the sender is going to disconnect the TCP socket connection. */
typedef struct {
  uint8_t reason[48];            /* bytes 0 to 47 */
  uint8_t uuid[8];               /* bytes 48 to 55 */
  uint8_t request_timestamp[8];  /* bytes 56 to 63 */
  uint8_t error_codes[2];        /* bytes 64 to 65 */
  uint8_t split_msg;             /* byte 66 */
} Terminate;

/* any Terminate at all: every byte one the checker chooses */
static void any_terminate(Terminate *record) {
  for (size_t i = 0; i < 48; i++) { record->reason[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->error_codes[i] = arbitrary(); }
  record->split_msg = arbitrary();
}

/* Terminate to the wire: 67 bytes from at, returning where the next byte goes */
static size_t encode_terminate(const Terminate *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { wire[at++] = record->reason[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_timestamp[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->error_codes[i]; }
  wire[at++] = record->split_msg;

  return at;
}

/* Terminate off the wire: 67 bytes from at, returning where the next byte lies */
static size_t decode_terminate(Terminate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { record->reason[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->error_codes[i] = wire[at++]; }
  record->split_msg = wire[at++];

  return at;
}

/* every field of Terminate lies on the wire at its own offset */
static void lies_terminate(const Terminate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { assert(wire[at + 0 + i] == record->reason[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->request_timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 64 + i] == record->error_codes[i]); }
  assert(wire[at + 66] == record->split_msg);
}

/* what was read of Terminate is what was written, byte for byte */
static void equal_terminate(const Terminate *read, const Terminate *written) {
  for (size_t i = 0; i < 48; i++) { assert(read->reason[i] == written->reason[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_timestamp[i] == written->request_timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->error_codes[i] == written->error_codes[i]); }
  assert(read->split_msg == written->split_msg);
}

/* Terminate: written and read back, then read and written back */
static void check_terminate(void) {
  Terminate sent;
  Terminate got;
  uint8_t wire[67];
  uint8_t again[67];

  any_terminate(&sent);
  assert(encode_terminate(&sent, wire, 0) == 67);
  lies_terminate(&sent, wire, 0);
  assert(decode_terminate(&got, wire, 0) == 67);
  equal_terminate(&got, &sent);

  for (size_t i = 0; i < 67; i++) { wire[i] = arbitrary(); }
  assert(decode_terminate(&got, wire, 0) == 67);
  assert(encode_terminate(&got, again, 0) == 67);
  for (size_t i = 0; i < 67; i++) { assert(again[i] == wire[i]); }
}

/* ---- Retransmission: 31 bytes ------------------------------------------------ */

/* The Retransmission message is sent when a Retransmit Request message from the customer is accepted by CME. */
typedef struct {
  uint8_t uuid[8];               /* bytes 0 to 7 */
  uint8_t last_uuid[8];          /* bytes 8 to 15 */
  uint8_t request_timestamp[8];  /* bytes 16 to 23 */
  uint8_t from_seq_no[4];        /* bytes 24 to 27 */
  uint8_t msg_count_16[2];       /* bytes 28 to 29 */
  uint8_t split_msg;             /* byte 30 */
} Retransmission;

/* any Retransmission at all: every byte one the checker chooses */
static void any_retransmission(Retransmission *record) {
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->from_seq_no[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->msg_count_16[i] = arbitrary(); }
  record->split_msg = arbitrary();
}

/* Retransmission to the wire: 31 bytes from at, returning where the next byte goes */
static size_t encode_retransmission(const Retransmission *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_uuid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->from_seq_no[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->msg_count_16[i]; }
  wire[at++] = record->split_msg;

  return at;
}

/* Retransmission off the wire: 31 bytes from at, returning where the next byte lies */
static size_t decode_retransmission(Retransmission *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->from_seq_no[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->msg_count_16[i] = wire[at++]; }
  record->split_msg = wire[at++];

  return at;
}

/* every field of Retransmission lies on the wire at its own offset */
static void lies_retransmission(const Retransmission *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->last_uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->request_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->from_seq_no[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 28 + i] == record->msg_count_16[i]); }
  assert(wire[at + 30] == record->split_msg);
}

/* what was read of Retransmission is what was written, byte for byte */
static void equal_retransmission(const Retransmission *read, const Retransmission *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_uuid[i] == written->last_uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_timestamp[i] == written->request_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->from_seq_no[i] == written->from_seq_no[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->msg_count_16[i] == written->msg_count_16[i]); }
  assert(read->split_msg == written->split_msg);
}

/* Retransmission: written and read back, then read and written back */
static void check_retransmission(void) {
  Retransmission sent;
  Retransmission got;
  uint8_t wire[31];
  uint8_t again[31];

  any_retransmission(&sent);
  assert(encode_retransmission(&sent, wire, 0) == 31);
  lies_retransmission(&sent, wire, 0);
  assert(decode_retransmission(&got, wire, 0) == 31);
  equal_retransmission(&got, &sent);

  for (size_t i = 0; i < 31; i++) { wire[i] = arbitrary(); }
  assert(decode_retransmission(&got, wire, 0) == 31);
  assert(encode_retransmission(&got, again, 0) == 31);
  for (size_t i = 0; i < 31; i++) { assert(again[i] == wire[i]); }
}

/* ---- Retransmit Reject: 75 bytes --------------------------------------------- */

/* CME Globex sends a Retransmit Reject message when a Retransmit Request message from the customer is rejected. */
typedef struct {
  uint8_t reason[48];            /* bytes 0 to 47 */
  uint8_t uuid[8];               /* bytes 48 to 55 */
  uint8_t last_uuid[8];          /* bytes 56 to 63 */
  uint8_t request_timestamp[8];  /* bytes 64 to 71 */
  uint8_t error_codes[2];        /* bytes 72 to 73 */
  uint8_t split_msg;             /* byte 74 */
} RetransmitReject;

/* any Retransmit Reject at all: every byte one the checker chooses */
static void any_retransmit_reject(RetransmitReject *record) {
  for (size_t i = 0; i < 48; i++) { record->reason[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->error_codes[i] = arbitrary(); }
  record->split_msg = arbitrary();
}

/* Retransmit Reject to the wire: 75 bytes from at, returning where the next byte goes */
static size_t encode_retransmit_reject(const RetransmitReject *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { wire[at++] = record->reason[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_uuid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_timestamp[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->error_codes[i]; }
  wire[at++] = record->split_msg;

  return at;
}

/* Retransmit Reject off the wire: 75 bytes from at, returning where the next byte lies */
static size_t decode_retransmit_reject(RetransmitReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { record->reason[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->error_codes[i] = wire[at++]; }
  record->split_msg = wire[at++];

  return at;
}

/* every field of Retransmit Reject lies on the wire at its own offset */
static void lies_retransmit_reject(const RetransmitReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { assert(wire[at + 0 + i] == record->reason[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->last_uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 64 + i] == record->request_timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 72 + i] == record->error_codes[i]); }
  assert(wire[at + 74] == record->split_msg);
}

/* what was read of Retransmit Reject is what was written, byte for byte */
static void equal_retransmit_reject(const RetransmitReject *read, const RetransmitReject *written) {
  for (size_t i = 0; i < 48; i++) { assert(read->reason[i] == written->reason[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_uuid[i] == written->last_uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_timestamp[i] == written->request_timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->error_codes[i] == written->error_codes[i]); }
  assert(read->split_msg == written->split_msg);
}

/* Retransmit Reject: written and read back, then read and written back */
static void check_retransmit_reject(void) {
  RetransmitReject sent;
  RetransmitReject got;
  uint8_t wire[75];
  uint8_t again[75];

  any_retransmit_reject(&sent);
  assert(encode_retransmit_reject(&sent, wire, 0) == 75);
  lies_retransmit_reject(&sent, wire, 0);
  assert(decode_retransmit_reject(&got, wire, 0) == 75);
  equal_retransmit_reject(&got, &sent);

  for (size_t i = 0; i < 75; i++) { wire[i] = arbitrary(); }
  assert(decode_retransmit_reject(&got, wire, 0) == 75);
  assert(encode_retransmit_reject(&got, again, 0) == 75);
  for (size_t i = 0; i < 75; i++) { assert(again[i] == wire[i]); }
}

/* ---- Not Applied: 17 bytes --------------------------------------------------- */

/* The Not Applied message is sent when CME detects a sequence gap from the customer. */
typedef struct {
  uint8_t uuid[8];         /* bytes 0 to 7 */
  uint8_t from_seq_no[4];  /* bytes 8 to 11 */
  uint8_t msg_count[4];    /* bytes 12 to 15 */
  uint8_t split_msg;       /* byte 16 */
} NotApplied;

/* any Not Applied at all: every byte one the checker chooses */
static void any_not_applied(NotApplied *record) {
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->from_seq_no[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->msg_count[i] = arbitrary(); }
  record->split_msg = arbitrary();
}

/* Not Applied to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_not_applied(const NotApplied *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->from_seq_no[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_count[i]; }
  wire[at++] = record->split_msg;

  return at;
}

/* Not Applied off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_not_applied(NotApplied *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->from_seq_no[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->msg_count[i] = wire[at++]; }
  record->split_msg = wire[at++];

  return at;
}

/* every field of Not Applied lies on the wire at its own offset */
static void lies_not_applied(const NotApplied *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->from_seq_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->msg_count[i]); }
  assert(wire[at + 16] == record->split_msg);
}

/* what was read of Not Applied is what was written, byte for byte */
static void equal_not_applied(const NotApplied *read, const NotApplied *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->from_seq_no[i] == written->from_seq_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->msg_count[i] == written->msg_count[i]); }
  assert(read->split_msg == written->split_msg);
}

/* Not Applied: written and read back, then read and written back */
static void check_not_applied(void) {
  NotApplied sent;
  NotApplied got;
  uint8_t wire[17];
  uint8_t again[17];

  any_not_applied(&sent);
  assert(encode_not_applied(&sent, wire, 0) == 17);
  lies_not_applied(&sent, wire, 0);
  assert(decode_not_applied(&got, wire, 0) == 17);
  equal_not_applied(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_not_applied(&got, wire, 0) == 17);
  assert(encode_not_applied(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- Group Size: 3 bytes ----------------------------------------------------- */

/* Repeating group dimensions */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t num_in_group;     /* byte 2 */
} GroupSize;

/* any Group Size at all: every byte one the checker chooses */
static void any_group_size(GroupSize *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  record->num_in_group = arbitrary();
}

/* Group Size to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_group_size(const GroupSize *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  wire[at++] = record->num_in_group;

  return at;
}

/* Group Size off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_group_size(GroupSize *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  record->num_in_group = wire[at++];

  return at;
}

/* every field of Group Size lies on the wire at its own offset */
static void lies_group_size(const GroupSize *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  assert(wire[at + 2] == record->num_in_group);
}

/* what was read of Group Size is what was written, byte for byte */
static void equal_group_size(const GroupSize *read, const GroupSize *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  assert(read->num_in_group == written->num_in_group);
}

/* Group Size: written and read back, then read and written back */
static void check_group_size(void) {
  GroupSize sent;
  GroupSize got;
  uint8_t wire[3];
  uint8_t again[3];

  any_group_size(&sent);
  assert(encode_group_size(&sent, wire, 0) == 3);
  lies_group_size(&sent, wire, 0);
  assert(decode_group_size(&got, wire, 0) == 3);
  equal_group_size(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_group_size(&got, wire, 0) == 3);
  assert(encode_group_size(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Business Reject: 330 bytes ---------------------------------------------- */

/* The Business Message Reject message can reject an application-level message, which fulfills session level rules but fails the business rules. */
typedef struct {
  uint8_t seq_num[4];                             /* bytes 0 to 3 */
  uint8_t uuid[8];                                /* bytes 4 to 11 */
  uint8_t text[256];                              /* bytes 12 to 267 */
  uint8_t sender_id_optional[20];                 /* bytes 268 to 287 */
  uint8_t party_details_list_req_id_optional[8];  /* bytes 288 to 295 */
  uint8_t sending_time_epoch[8];                  /* bytes 296 to 303 */
  uint8_t business_reject_ref_id[8];              /* bytes 304 to 311 */
  uint8_t location_optional[5];                   /* bytes 312 to 316 */
  uint8_t ref_seq_num[4];                         /* bytes 317 to 320 */
  uint8_t ref_tag_id[2];                          /* bytes 321 to 322 */
  uint8_t business_reject_reason[2];              /* bytes 323 to 324 */
  uint8_t ref_msg_type[2];                        /* bytes 325 to 326 */
  uint8_t poss_retrans_flag;                      /* byte 327 */
  uint8_t manual_order_indicator_optional;        /* byte 328 */
  uint8_t split_msg;                              /* byte 329 */
} BusinessReject;

/* any Business Reject at all: every byte one the checker chooses */
static void any_business_reject(BusinessReject *record) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 256; i++) { record->text[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->sender_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->business_reject_ref_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->location_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ref_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ref_tag_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->business_reject_reason[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ref_msg_type[i] = arbitrary(); }
  record->poss_retrans_flag = arbitrary();
  record->manual_order_indicator_optional = arbitrary();
  record->split_msg = arbitrary();
}

/* Business Reject to the wire: 330 bytes from at, returning where the next byte goes */
static size_t encode_business_reject(const BusinessReject *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 256; i++) { wire[at++] = record->text[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->sender_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->party_details_list_req_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_epoch[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->business_reject_ref_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->location_optional[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ref_seq_num[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ref_tag_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->business_reject_reason[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ref_msg_type[i]; }
  wire[at++] = record->poss_retrans_flag;
  wire[at++] = record->manual_order_indicator_optional;
  wire[at++] = record->split_msg;

  return at;
}

/* Business Reject off the wire: 330 bytes from at, returning where the next byte lies */
static size_t decode_business_reject(BusinessReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 256; i++) { record->text[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->sender_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->business_reject_ref_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->location_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ref_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ref_tag_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->business_reject_reason[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ref_msg_type[i] = wire[at++]; }
  record->poss_retrans_flag = wire[at++];
  record->manual_order_indicator_optional = wire[at++];
  record->split_msg = wire[at++];

  return at;
}

/* every field of Business Reject lies on the wire at its own offset */
static void lies_business_reject(const BusinessReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 256; i++) { assert(wire[at + 12 + i] == record->text[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 268 + i] == record->sender_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 288 + i] == record->party_details_list_req_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 296 + i] == record->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 304 + i] == record->business_reject_ref_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 312 + i] == record->location_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 317 + i] == record->ref_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 321 + i] == record->ref_tag_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 323 + i] == record->business_reject_reason[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 325 + i] == record->ref_msg_type[i]); }
  assert(wire[at + 327] == record->poss_retrans_flag);
  assert(wire[at + 328] == record->manual_order_indicator_optional);
  assert(wire[at + 329] == record->split_msg);
}

/* what was read of Business Reject is what was written, byte for byte */
static void equal_business_reject(const BusinessReject *read, const BusinessReject *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 256; i++) { assert(read->text[i] == written->text[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->sender_id_optional[i] == written->sender_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->party_details_list_req_id_optional[i] == written->party_details_list_req_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_epoch[i] == written->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->business_reject_ref_id[i] == written->business_reject_ref_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->location_optional[i] == written->location_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ref_seq_num[i] == written->ref_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ref_tag_id[i] == written->ref_tag_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->business_reject_reason[i] == written->business_reject_reason[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ref_msg_type[i] == written->ref_msg_type[i]); }
  assert(read->poss_retrans_flag == written->poss_retrans_flag);
  assert(read->manual_order_indicator_optional == written->manual_order_indicator_optional);
  assert(read->split_msg == written->split_msg);
}

/* Business Reject: written and read back, then read and written back */
static void check_business_reject(void) {
  BusinessReject sent;
  BusinessReject got;
  uint8_t wire[330];
  uint8_t again[330];

  any_business_reject(&sent);
  assert(encode_business_reject(&sent, wire, 0) == 330);
  lies_business_reject(&sent, wire, 0);
  assert(decode_business_reject(&got, wire, 0) == 330);
  equal_business_reject(&got, &sent);

  for (size_t i = 0; i < 330; i++) { wire[i] = arbitrary(); }
  assert(decode_business_reject(&got, wire, 0) == 330);
  assert(encode_business_reject(&got, again, 0) == 330);
  for (size_t i = 0; i < 330; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Report New: 226 bytes ----------------------------------------- */

/* Execution Report - New message is sent in response to New Order Single as well as activation of stop orders. */
typedef struct {
  uint8_t seq_num[4];                    /* bytes 0 to 3 */
  uint8_t uuid[8];                       /* bytes 4 to 11 */
  uint8_t exec_id[40];                   /* bytes 12 to 51 */
  uint8_t sender_id[20];                 /* bytes 52 to 71 */
  uint8_t cl_ord_id[20];                 /* bytes 72 to 91 */
  uint8_t party_details_list_req_id[8];  /* bytes 92 to 99 */
  uint8_t order_id[8];                   /* bytes 100 to 107 */
  uint8_t price[8];                      /* bytes 108 to 115 */
  uint8_t stop_px[8];                    /* bytes 116 to 123 */
  uint8_t transact_time[8];              /* bytes 124 to 131 */
  uint8_t sending_time_epoch[8];         /* bytes 132 to 139 */
  uint8_t order_request_id[8];           /* bytes 140 to 147 */
  uint8_t cross_id_optional[8];          /* bytes 148 to 155 */
  uint8_t host_cross_id[8];              /* bytes 156 to 163 */
  uint8_t location[5];                   /* bytes 164 to 168 */
  uint8_t security_id[4];                /* bytes 169 to 172 */
  uint8_t order_qty[4];                  /* bytes 173 to 176 */
  uint8_t min_qty[4];                    /* bytes 177 to 180 */
  uint8_t display_qty[4];                /* bytes 181 to 184 */
  uint8_t expire_date[2];                /* bytes 185 to 186 */
  uint8_t delay_duration[2];             /* bytes 187 to 188 */
  uint8_t ord_type_optional;             /* byte 189 */
  uint8_t side;                          /* byte 190 */
  uint8_t time_in_force;                 /* byte 191 */
  uint8_t manual_order_indicator;        /* byte 192 */
  uint8_t poss_retrans_flag;             /* byte 193 */
  uint8_t split_msg;                     /* byte 194 */
  uint8_t cross_type_optional;           /* byte 195 */
  uint8_t exec_inst;                     /* byte 196 */
  uint8_t execution_mode;                /* byte 197 */
  uint8_t liquidity_flag;                /* byte 198 */
  uint8_t managed_order;                 /* byte 199 */
  uint8_t short_sale_type;               /* byte 200 */
  uint8_t delay_to_time[8];              /* bytes 201 to 208 */
  uint8_t discretion_price[8];           /* bytes 209 to 216 */
  uint8_t reservation_price[8];          /* bytes 217 to 224 */
  uint8_t priority_indicator;            /* byte 225 */
} ExecutionReportNew;

/* any Execution Report New at all: every byte one the checker chooses */
static void any_execution_report_new(ExecutionReportNew *record) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cross_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->host_cross_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->location[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = arbitrary(); }
  record->ord_type_optional = arbitrary();
  record->side = arbitrary();
  record->time_in_force = arbitrary();
  record->manual_order_indicator = arbitrary();
  record->poss_retrans_flag = arbitrary();
  record->split_msg = arbitrary();
  record->cross_type_optional = arbitrary();
  record->exec_inst = arbitrary();
  record->execution_mode = arbitrary();
  record->liquidity_flag = arbitrary();
  record->managed_order = arbitrary();
  record->short_sale_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reservation_price[i] = arbitrary(); }
  record->priority_indicator = arbitrary();
}

/* Execution Report New to the wire: 226 bytes from at, returning where the next byte goes */
static size_t encode_execution_report_new(const ExecutionReportNew *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->exec_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->sender_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->party_details_list_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stop_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_epoch[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_request_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cross_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->host_cross_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->location[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expire_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->delay_duration[i]; }
  wire[at++] = record->ord_type_optional;
  wire[at++] = record->side;
  wire[at++] = record->time_in_force;
  wire[at++] = record->manual_order_indicator;
  wire[at++] = record->poss_retrans_flag;
  wire[at++] = record->split_msg;
  wire[at++] = record->cross_type_optional;
  wire[at++] = record->exec_inst;
  wire[at++] = record->execution_mode;
  wire[at++] = record->liquidity_flag;
  wire[at++] = record->managed_order;
  wire[at++] = record->short_sale_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->delay_to_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->discretion_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reservation_price[i]; }
  wire[at++] = record->priority_indicator;

  return at;
}

/* Execution Report New off the wire: 226 bytes from at, returning where the next byte lies */
static size_t decode_execution_report_new(ExecutionReportNew *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cross_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->host_cross_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->location[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = wire[at++]; }
  record->ord_type_optional = wire[at++];
  record->side = wire[at++];
  record->time_in_force = wire[at++];
  record->manual_order_indicator = wire[at++];
  record->poss_retrans_flag = wire[at++];
  record->split_msg = wire[at++];
  record->cross_type_optional = wire[at++];
  record->exec_inst = wire[at++];
  record->execution_mode = wire[at++];
  record->liquidity_flag = wire[at++];
  record->managed_order = wire[at++];
  record->short_sale_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reservation_price[i] = wire[at++]; }
  record->priority_indicator = wire[at++];

  return at;
}

/* every field of Execution Report New lies on the wire at its own offset */
static void lies_execution_report_new(const ExecutionReportNew *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 12 + i] == record->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 52 + i] == record->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 72 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 92 + i] == record->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 100 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 108 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 116 + i] == record->stop_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 124 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 132 + i] == record->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 140 + i] == record->order_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 148 + i] == record->cross_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 156 + i] == record->host_cross_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 164 + i] == record->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 169 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 173 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 177 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 181 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 185 + i] == record->expire_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 187 + i] == record->delay_duration[i]); }
  assert(wire[at + 189] == record->ord_type_optional);
  assert(wire[at + 190] == record->side);
  assert(wire[at + 191] == record->time_in_force);
  assert(wire[at + 192] == record->manual_order_indicator);
  assert(wire[at + 193] == record->poss_retrans_flag);
  assert(wire[at + 194] == record->split_msg);
  assert(wire[at + 195] == record->cross_type_optional);
  assert(wire[at + 196] == record->exec_inst);
  assert(wire[at + 197] == record->execution_mode);
  assert(wire[at + 198] == record->liquidity_flag);
  assert(wire[at + 199] == record->managed_order);
  assert(wire[at + 200] == record->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 201 + i] == record->delay_to_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 209 + i] == record->discretion_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 217 + i] == record->reservation_price[i]); }
  assert(wire[at + 225] == record->priority_indicator);
}

/* what was read of Execution Report New is what was written, byte for byte */
static void equal_execution_report_new(const ExecutionReportNew *read, const ExecutionReportNew *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->exec_id[i] == written->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->party_details_list_req_id[i] == written->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stop_px[i] == written->stop_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_epoch[i] == written->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_request_id[i] == written->order_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cross_id_optional[i] == written->cross_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->host_cross_id[i] == written->host_cross_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->location[i] == written->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expire_date[i] == written->expire_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->delay_duration[i] == written->delay_duration[i]); }
  assert(read->ord_type_optional == written->ord_type_optional);
  assert(read->side == written->side);
  assert(read->time_in_force == written->time_in_force);
  assert(read->manual_order_indicator == written->manual_order_indicator);
  assert(read->poss_retrans_flag == written->poss_retrans_flag);
  assert(read->split_msg == written->split_msg);
  assert(read->cross_type_optional == written->cross_type_optional);
  assert(read->exec_inst == written->exec_inst);
  assert(read->execution_mode == written->execution_mode);
  assert(read->liquidity_flag == written->liquidity_flag);
  assert(read->managed_order == written->managed_order);
  assert(read->short_sale_type == written->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(read->delay_to_time[i] == written->delay_to_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->discretion_price[i] == written->discretion_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reservation_price[i] == written->reservation_price[i]); }
  assert(read->priority_indicator == written->priority_indicator);
}

/* Execution Report New: written and read back, then read and written back */
static void check_execution_report_new(void) {
  ExecutionReportNew sent;
  ExecutionReportNew got;
  uint8_t wire[226];
  uint8_t again[226];

  any_execution_report_new(&sent);
  assert(encode_execution_report_new(&sent, wire, 0) == 226);
  lies_execution_report_new(&sent, wire, 0);
  assert(decode_execution_report_new(&got, wire, 0) == 226);
  equal_execution_report_new(&got, &sent);

  for (size_t i = 0; i < 226; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_report_new(&got, wire, 0) == 226);
  assert(encode_execution_report_new(&got, again, 0) == 226);
  for (size_t i = 0; i < 226; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Report Reject: 483 bytes -------------------------------------- */

/* The Execution Report - Reject message notifies the client system of a rejected order. */
typedef struct {
  uint8_t seq_num[4];                    /* bytes 0 to 3 */
  uint8_t uuid[8];                       /* bytes 4 to 11 */
  uint8_t text[256];                     /* bytes 12 to 267 */
  uint8_t exec_id[40];                   /* bytes 268 to 307 */
  uint8_t sender_id[20];                 /* bytes 308 to 327 */
  uint8_t cl_ord_id[20];                 /* bytes 328 to 347 */
  uint8_t party_details_list_req_id[8];  /* bytes 348 to 355 */
  uint8_t order_id[8];                   /* bytes 356 to 363 */
  uint8_t price_optional[8];             /* bytes 364 to 371 */
  uint8_t stop_px[8];                    /* bytes 372 to 379 */
  uint8_t transact_time[8];              /* bytes 380 to 387 */
  uint8_t sending_time_epoch[8];         /* bytes 388 to 395 */
  uint8_t order_request_id[8];           /* bytes 396 to 403 */
  uint8_t cross_id_optional[8];          /* bytes 404 to 411 */
  uint8_t host_cross_id[8];              /* bytes 412 to 419 */
  uint8_t location[5];                   /* bytes 420 to 424 */
  uint8_t security_id[4];                /* bytes 425 to 428 */
  uint8_t order_qty[4];                  /* bytes 429 to 432 */
  uint8_t min_qty[4];                    /* bytes 433 to 436 */
  uint8_t display_qty[4];                /* bytes 437 to 440 */
  uint8_t ord_rej_reason[2];             /* bytes 441 to 442 */
  uint8_t expire_date[2];                /* bytes 443 to 444 */
  uint8_t delay_duration[2];             /* bytes 445 to 446 */
  uint8_t ord_type_optional;             /* byte 447 */
  uint8_t side;                          /* byte 448 */
  uint8_t time_in_force;                 /* byte 449 */
  uint8_t manual_order_indicator;        /* byte 450 */
  uint8_t poss_retrans_flag;             /* byte 451 */
  uint8_t split_msg;                     /* byte 452 */
  uint8_t cross_type_optional;           /* byte 453 */
  uint8_t exec_inst;                     /* byte 454 */
  uint8_t execution_mode;                /* byte 455 */
  uint8_t liquidity_flag;                /* byte 456 */
  uint8_t managed_order;                 /* byte 457 */
  uint8_t short_sale_type;               /* byte 458 */
  uint8_t delay_to_time[8];              /* bytes 459 to 466 */
  uint8_t discretion_price[8];           /* bytes 467 to 474 */
  uint8_t reservation_price[8];          /* bytes 475 to 482 */
} ExecutionReportReject;

/* any Execution Report Reject at all: every byte one the checker chooses */
static void any_execution_report_reject(ExecutionReportReject *record) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 256; i++) { record->text[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cross_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->host_cross_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->location[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ord_rej_reason[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = arbitrary(); }
  record->ord_type_optional = arbitrary();
  record->side = arbitrary();
  record->time_in_force = arbitrary();
  record->manual_order_indicator = arbitrary();
  record->poss_retrans_flag = arbitrary();
  record->split_msg = arbitrary();
  record->cross_type_optional = arbitrary();
  record->exec_inst = arbitrary();
  record->execution_mode = arbitrary();
  record->liquidity_flag = arbitrary();
  record->managed_order = arbitrary();
  record->short_sale_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reservation_price[i] = arbitrary(); }
}

/* Execution Report Reject to the wire: 483 bytes from at, returning where the next byte goes */
static size_t encode_execution_report_reject(const ExecutionReportReject *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 256; i++) { wire[at++] = record->text[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->exec_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->sender_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->party_details_list_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stop_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_epoch[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_request_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cross_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->host_cross_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->location[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ord_rej_reason[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expire_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->delay_duration[i]; }
  wire[at++] = record->ord_type_optional;
  wire[at++] = record->side;
  wire[at++] = record->time_in_force;
  wire[at++] = record->manual_order_indicator;
  wire[at++] = record->poss_retrans_flag;
  wire[at++] = record->split_msg;
  wire[at++] = record->cross_type_optional;
  wire[at++] = record->exec_inst;
  wire[at++] = record->execution_mode;
  wire[at++] = record->liquidity_flag;
  wire[at++] = record->managed_order;
  wire[at++] = record->short_sale_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->delay_to_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->discretion_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reservation_price[i]; }

  return at;
}

/* Execution Report Reject off the wire: 483 bytes from at, returning where the next byte lies */
static size_t decode_execution_report_reject(ExecutionReportReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 256; i++) { record->text[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cross_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->host_cross_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->location[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ord_rej_reason[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = wire[at++]; }
  record->ord_type_optional = wire[at++];
  record->side = wire[at++];
  record->time_in_force = wire[at++];
  record->manual_order_indicator = wire[at++];
  record->poss_retrans_flag = wire[at++];
  record->split_msg = wire[at++];
  record->cross_type_optional = wire[at++];
  record->exec_inst = wire[at++];
  record->execution_mode = wire[at++];
  record->liquidity_flag = wire[at++];
  record->managed_order = wire[at++];
  record->short_sale_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reservation_price[i] = wire[at++]; }

  return at;
}

/* every field of Execution Report Reject lies on the wire at its own offset */
static void lies_execution_report_reject(const ExecutionReportReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 256; i++) { assert(wire[at + 12 + i] == record->text[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 268 + i] == record->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 308 + i] == record->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 328 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 348 + i] == record->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 356 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 364 + i] == record->price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 372 + i] == record->stop_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 380 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 388 + i] == record->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 396 + i] == record->order_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 404 + i] == record->cross_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 412 + i] == record->host_cross_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 420 + i] == record->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 425 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 429 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 433 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 437 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 441 + i] == record->ord_rej_reason[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 443 + i] == record->expire_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 445 + i] == record->delay_duration[i]); }
  assert(wire[at + 447] == record->ord_type_optional);
  assert(wire[at + 448] == record->side);
  assert(wire[at + 449] == record->time_in_force);
  assert(wire[at + 450] == record->manual_order_indicator);
  assert(wire[at + 451] == record->poss_retrans_flag);
  assert(wire[at + 452] == record->split_msg);
  assert(wire[at + 453] == record->cross_type_optional);
  assert(wire[at + 454] == record->exec_inst);
  assert(wire[at + 455] == record->execution_mode);
  assert(wire[at + 456] == record->liquidity_flag);
  assert(wire[at + 457] == record->managed_order);
  assert(wire[at + 458] == record->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 459 + i] == record->delay_to_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 467 + i] == record->discretion_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 475 + i] == record->reservation_price[i]); }
}

/* what was read of Execution Report Reject is what was written, byte for byte */
static void equal_execution_report_reject(const ExecutionReportReject *read, const ExecutionReportReject *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 256; i++) { assert(read->text[i] == written->text[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->exec_id[i] == written->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->party_details_list_req_id[i] == written->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_optional[i] == written->price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stop_px[i] == written->stop_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_epoch[i] == written->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_request_id[i] == written->order_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cross_id_optional[i] == written->cross_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->host_cross_id[i] == written->host_cross_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->location[i] == written->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ord_rej_reason[i] == written->ord_rej_reason[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expire_date[i] == written->expire_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->delay_duration[i] == written->delay_duration[i]); }
  assert(read->ord_type_optional == written->ord_type_optional);
  assert(read->side == written->side);
  assert(read->time_in_force == written->time_in_force);
  assert(read->manual_order_indicator == written->manual_order_indicator);
  assert(read->poss_retrans_flag == written->poss_retrans_flag);
  assert(read->split_msg == written->split_msg);
  assert(read->cross_type_optional == written->cross_type_optional);
  assert(read->exec_inst == written->exec_inst);
  assert(read->execution_mode == written->execution_mode);
  assert(read->liquidity_flag == written->liquidity_flag);
  assert(read->managed_order == written->managed_order);
  assert(read->short_sale_type == written->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(read->delay_to_time[i] == written->delay_to_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->discretion_price[i] == written->discretion_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reservation_price[i] == written->reservation_price[i]); }
}

/* Execution Report Reject: written and read back, then read and written back */
static void check_execution_report_reject(void) {
  ExecutionReportReject sent;
  ExecutionReportReject got;
  uint8_t wire[483];
  uint8_t again[483];

  any_execution_report_reject(&sent);
  assert(encode_execution_report_reject(&sent, wire, 0) == 483);
  lies_execution_report_reject(&sent, wire, 0);
  assert(decode_execution_report_reject(&got, wire, 0) == 483);
  equal_execution_report_reject(&got, &sent);

  for (size_t i = 0; i < 483; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_report_reject(&got, wire, 0) == 483);
  assert(encode_execution_report_reject(&got, again, 0) == 483);
  for (size_t i = 0; i < 483; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Report Elimination: 219 bytes --------------------------------- */

/* The Execution Report - Elimination message is sent at order elimination. */
typedef struct {
  uint8_t seq_num[4];                    /* bytes 0 to 3 */
  uint8_t uuid[8];                       /* bytes 4 to 11 */
  uint8_t exec_id[40];                   /* bytes 12 to 51 */
  uint8_t sender_id[20];                 /* bytes 52 to 71 */
  uint8_t cl_ord_id[20];                 /* bytes 72 to 91 */
  uint8_t party_details_list_req_id[8];  /* bytes 92 to 99 */
  uint8_t order_id[8];                   /* bytes 100 to 107 */
  uint8_t price[8];                      /* bytes 108 to 115 */
  uint8_t stop_px[8];                    /* bytes 116 to 123 */
  uint8_t transact_time[8];              /* bytes 124 to 131 */
  uint8_t sending_time_epoch[8];         /* bytes 132 to 139 */
  uint8_t order_request_id[8];           /* bytes 140 to 147 */
  uint8_t cross_id_optional[8];          /* bytes 148 to 155 */
  uint8_t host_cross_id[8];              /* bytes 156 to 163 */
  uint8_t location[5];                   /* bytes 164 to 168 */
  uint8_t security_id[4];                /* bytes 169 to 172 */
  uint8_t cum_qty[4];                    /* bytes 173 to 176 */
  uint8_t order_qty[4];                  /* bytes 177 to 180 */
  uint8_t min_qty[4];                    /* bytes 181 to 184 */
  uint8_t display_qty[4];                /* bytes 185 to 188 */
  uint8_t expire_date[2];                /* bytes 189 to 190 */
  uint8_t ord_type_optional;             /* byte 191 */
  uint8_t side;                          /* byte 192 */
  uint8_t time_in_force;                 /* byte 193 */
  uint8_t manual_order_indicator;        /* byte 194 */
  uint8_t poss_retrans_flag;             /* byte 195 */
  uint8_t cross_type_optional;           /* byte 196 */
  uint8_t exec_inst;                     /* byte 197 */
  uint8_t execution_mode;                /* byte 198 */
  uint8_t liquidity_flag;                /* byte 199 */
  uint8_t managed_order;                 /* byte 200 */
  uint8_t short_sale_type;               /* byte 201 */
  uint8_t discretion_price[8];           /* bytes 202 to 209 */
  uint8_t reservation_price[8];          /* bytes 210 to 217 */
  uint8_t priority_indicator;            /* byte 218 */
} ExecutionReportElimination;

/* any Execution Report Elimination at all: every byte one the checker chooses */
static void any_execution_report_elimination(ExecutionReportElimination *record) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cross_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->host_cross_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->location[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cum_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = arbitrary(); }
  record->ord_type_optional = arbitrary();
  record->side = arbitrary();
  record->time_in_force = arbitrary();
  record->manual_order_indicator = arbitrary();
  record->poss_retrans_flag = arbitrary();
  record->cross_type_optional = arbitrary();
  record->exec_inst = arbitrary();
  record->execution_mode = arbitrary();
  record->liquidity_flag = arbitrary();
  record->managed_order = arbitrary();
  record->short_sale_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reservation_price[i] = arbitrary(); }
  record->priority_indicator = arbitrary();
}

/* Execution Report Elimination to the wire: 219 bytes from at, returning where the next byte goes */
static size_t encode_execution_report_elimination(const ExecutionReportElimination *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->exec_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->sender_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->party_details_list_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stop_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_epoch[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_request_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cross_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->host_cross_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->location[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cum_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expire_date[i]; }
  wire[at++] = record->ord_type_optional;
  wire[at++] = record->side;
  wire[at++] = record->time_in_force;
  wire[at++] = record->manual_order_indicator;
  wire[at++] = record->poss_retrans_flag;
  wire[at++] = record->cross_type_optional;
  wire[at++] = record->exec_inst;
  wire[at++] = record->execution_mode;
  wire[at++] = record->liquidity_flag;
  wire[at++] = record->managed_order;
  wire[at++] = record->short_sale_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->discretion_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reservation_price[i]; }
  wire[at++] = record->priority_indicator;

  return at;
}

/* Execution Report Elimination off the wire: 219 bytes from at, returning where the next byte lies */
static size_t decode_execution_report_elimination(ExecutionReportElimination *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cross_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->host_cross_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->location[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cum_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = wire[at++]; }
  record->ord_type_optional = wire[at++];
  record->side = wire[at++];
  record->time_in_force = wire[at++];
  record->manual_order_indicator = wire[at++];
  record->poss_retrans_flag = wire[at++];
  record->cross_type_optional = wire[at++];
  record->exec_inst = wire[at++];
  record->execution_mode = wire[at++];
  record->liquidity_flag = wire[at++];
  record->managed_order = wire[at++];
  record->short_sale_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reservation_price[i] = wire[at++]; }
  record->priority_indicator = wire[at++];

  return at;
}

/* every field of Execution Report Elimination lies on the wire at its own offset */
static void lies_execution_report_elimination(const ExecutionReportElimination *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 12 + i] == record->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 52 + i] == record->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 72 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 92 + i] == record->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 100 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 108 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 116 + i] == record->stop_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 124 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 132 + i] == record->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 140 + i] == record->order_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 148 + i] == record->cross_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 156 + i] == record->host_cross_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 164 + i] == record->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 169 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 173 + i] == record->cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 177 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 181 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 185 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 189 + i] == record->expire_date[i]); }
  assert(wire[at + 191] == record->ord_type_optional);
  assert(wire[at + 192] == record->side);
  assert(wire[at + 193] == record->time_in_force);
  assert(wire[at + 194] == record->manual_order_indicator);
  assert(wire[at + 195] == record->poss_retrans_flag);
  assert(wire[at + 196] == record->cross_type_optional);
  assert(wire[at + 197] == record->exec_inst);
  assert(wire[at + 198] == record->execution_mode);
  assert(wire[at + 199] == record->liquidity_flag);
  assert(wire[at + 200] == record->managed_order);
  assert(wire[at + 201] == record->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 202 + i] == record->discretion_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 210 + i] == record->reservation_price[i]); }
  assert(wire[at + 218] == record->priority_indicator);
}

/* what was read of Execution Report Elimination is what was written, byte for byte */
static void equal_execution_report_elimination(const ExecutionReportElimination *read, const ExecutionReportElimination *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->exec_id[i] == written->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->party_details_list_req_id[i] == written->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stop_px[i] == written->stop_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_epoch[i] == written->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_request_id[i] == written->order_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cross_id_optional[i] == written->cross_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->host_cross_id[i] == written->host_cross_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->location[i] == written->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cum_qty[i] == written->cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expire_date[i] == written->expire_date[i]); }
  assert(read->ord_type_optional == written->ord_type_optional);
  assert(read->side == written->side);
  assert(read->time_in_force == written->time_in_force);
  assert(read->manual_order_indicator == written->manual_order_indicator);
  assert(read->poss_retrans_flag == written->poss_retrans_flag);
  assert(read->cross_type_optional == written->cross_type_optional);
  assert(read->exec_inst == written->exec_inst);
  assert(read->execution_mode == written->execution_mode);
  assert(read->liquidity_flag == written->liquidity_flag);
  assert(read->managed_order == written->managed_order);
  assert(read->short_sale_type == written->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(read->discretion_price[i] == written->discretion_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reservation_price[i] == written->reservation_price[i]); }
  assert(read->priority_indicator == written->priority_indicator);
}

/* Execution Report Elimination: written and read back, then read and written back */
static void check_execution_report_elimination(void) {
  ExecutionReportElimination sent;
  ExecutionReportElimination got;
  uint8_t wire[219];
  uint8_t again[219];

  any_execution_report_elimination(&sent);
  assert(encode_execution_report_elimination(&sent, wire, 0) == 219);
  lies_execution_report_elimination(&sent, wire, 0);
  assert(decode_execution_report_elimination(&got, wire, 0) == 219);
  equal_execution_report_elimination(&got, &sent);

  for (size_t i = 0; i < 219; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_report_elimination(&got, wire, 0) == 219);
  assert(encode_execution_report_elimination(&got, again, 0) == 219);
  for (size_t i = 0; i < 219; i++) { assert(again[i] == wire[i]); }
}

/* ---- Calculated Ccy Last Qty: 9 bytes ---------------------------------------- */

/* ExecutionReportTradeOutright */
typedef struct {
  uint8_t mantissa[8];  /* bytes 0 to 7 */
  uint8_t exponent;     /* byte 8 */
} CalculatedCcyLastQty;

/* any Calculated Ccy Last Qty at all: every byte one the checker chooses */
static void any_calculated_ccy_last_qty(CalculatedCcyLastQty *record) {
  for (size_t i = 0; i < 8; i++) { record->mantissa[i] = arbitrary(); }
  record->exponent = arbitrary();
}

/* Calculated Ccy Last Qty to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_calculated_ccy_last_qty(const CalculatedCcyLastQty *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mantissa[i]; }
  wire[at++] = record->exponent;

  return at;
}

/* Calculated Ccy Last Qty off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_calculated_ccy_last_qty(CalculatedCcyLastQty *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->mantissa[i] = wire[at++]; }
  record->exponent = wire[at++];

  return at;
}

/* every field of Calculated Ccy Last Qty lies on the wire at its own offset */
static void lies_calculated_ccy_last_qty(const CalculatedCcyLastQty *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->mantissa[i]); }
  assert(wire[at + 8] == record->exponent);
}

/* what was read of Calculated Ccy Last Qty is what was written, byte for byte */
static void equal_calculated_ccy_last_qty(const CalculatedCcyLastQty *read, const CalculatedCcyLastQty *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->mantissa[i] == written->mantissa[i]); }
  assert(read->exponent == written->exponent);
}

/* Calculated Ccy Last Qty: written and read back, then read and written back */
static void check_calculated_ccy_last_qty(void) {
  CalculatedCcyLastQty sent;
  CalculatedCcyLastQty got;
  uint8_t wire[9];
  uint8_t again[9];

  any_calculated_ccy_last_qty(&sent);
  assert(encode_calculated_ccy_last_qty(&sent, wire, 0) == 9);
  lies_calculated_ccy_last_qty(&sent, wire, 0);
  assert(decode_calculated_ccy_last_qty(&got, wire, 0) == 9);
  equal_calculated_ccy_last_qty(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_calculated_ccy_last_qty(&got, wire, 0) == 9);
  assert(encode_calculated_ccy_last_qty(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Gross Trade Amt: 9 bytes ------------------------------------------------ */

/* ExecutionReportTradeOutright */
typedef struct {
  uint8_t mantissa[8];  /* bytes 0 to 7 */
  uint8_t exponent;     /* byte 8 */
} GrossTradeAmt;

/* any Gross Trade Amt at all: every byte one the checker chooses */
static void any_gross_trade_amt(GrossTradeAmt *record) {
  for (size_t i = 0; i < 8; i++) { record->mantissa[i] = arbitrary(); }
  record->exponent = arbitrary();
}

/* Gross Trade Amt to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_gross_trade_amt(const GrossTradeAmt *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mantissa[i]; }
  wire[at++] = record->exponent;

  return at;
}

/* Gross Trade Amt off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_gross_trade_amt(GrossTradeAmt *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->mantissa[i] = wire[at++]; }
  record->exponent = wire[at++];

  return at;
}

/* every field of Gross Trade Amt lies on the wire at its own offset */
static void lies_gross_trade_amt(const GrossTradeAmt *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->mantissa[i]); }
  assert(wire[at + 8] == record->exponent);
}

/* what was read of Gross Trade Amt is what was written, byte for byte */
static void equal_gross_trade_amt(const GrossTradeAmt *read, const GrossTradeAmt *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->mantissa[i] == written->mantissa[i]); }
  assert(read->exponent == written->exponent);
}

/* Gross Trade Amt: written and read back, then read and written back */
static void check_gross_trade_amt(void) {
  GrossTradeAmt sent;
  GrossTradeAmt got;
  uint8_t wire[9];
  uint8_t again[9];

  any_gross_trade_amt(&sent);
  assert(encode_gross_trade_amt(&sent, wire, 0) == 9);
  lies_gross_trade_amt(&sent, wire, 0);
  assert(decode_gross_trade_amt(&got, wire, 0) == 9);
  equal_gross_trade_amt(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_gross_trade_amt(&got, wire, 0) == 9);
  assert(encode_gross_trade_amt(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Contra Gross Trade Amt: 9 bytes ----------------------------------------- */

/* Number of fills which comprise fill quantity */
typedef struct {
  uint8_t mantissa[8];  /* bytes 0 to 7 */
  uint8_t exponent;     /* byte 8 */
} ContraGrossTradeAmt;

/* any Contra Gross Trade Amt at all: every byte one the checker chooses */
static void any_contra_gross_trade_amt(ContraGrossTradeAmt *record) {
  for (size_t i = 0; i < 8; i++) { record->mantissa[i] = arbitrary(); }
  record->exponent = arbitrary();
}

/* Contra Gross Trade Amt to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_contra_gross_trade_amt(const ContraGrossTradeAmt *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mantissa[i]; }
  wire[at++] = record->exponent;

  return at;
}

/* Contra Gross Trade Amt off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_contra_gross_trade_amt(ContraGrossTradeAmt *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->mantissa[i] = wire[at++]; }
  record->exponent = wire[at++];

  return at;
}

/* every field of Contra Gross Trade Amt lies on the wire at its own offset */
static void lies_contra_gross_trade_amt(const ContraGrossTradeAmt *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->mantissa[i]); }
  assert(wire[at + 8] == record->exponent);
}

/* what was read of Contra Gross Trade Amt is what was written, byte for byte */
static void equal_contra_gross_trade_amt(const ContraGrossTradeAmt *read, const ContraGrossTradeAmt *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->mantissa[i] == written->mantissa[i]); }
  assert(read->exponent == written->exponent);
}

/* Contra Gross Trade Amt: written and read back, then read and written back */
static void check_contra_gross_trade_amt(void) {
  ContraGrossTradeAmt sent;
  ContraGrossTradeAmt got;
  uint8_t wire[9];
  uint8_t again[9];

  any_contra_gross_trade_amt(&sent);
  assert(encode_contra_gross_trade_amt(&sent, wire, 0) == 9);
  lies_contra_gross_trade_amt(&sent, wire, 0);
  assert(decode_contra_gross_trade_amt(&got, wire, 0) == 9);
  equal_contra_gross_trade_amt(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_contra_gross_trade_amt(&got, wire, 0) == 9);
  assert(encode_contra_gross_trade_amt(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Contra Calculated Ccy Last Qty: 9 bytes --------------------------------- */

/* Number of fills which comprise fill quantity */
typedef struct {
  uint8_t mantissa[8];  /* bytes 0 to 7 */
  uint8_t exponent;     /* byte 8 */
} ContraCalculatedCcyLastQty;

/* any Contra Calculated Ccy Last Qty at all: every byte one the checker chooses */
static void any_contra_calculated_ccy_last_qty(ContraCalculatedCcyLastQty *record) {
  for (size_t i = 0; i < 8; i++) { record->mantissa[i] = arbitrary(); }
  record->exponent = arbitrary();
}

/* Contra Calculated Ccy Last Qty to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_contra_calculated_ccy_last_qty(const ContraCalculatedCcyLastQty *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mantissa[i]; }
  wire[at++] = record->exponent;

  return at;
}

/* Contra Calculated Ccy Last Qty off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_contra_calculated_ccy_last_qty(ContraCalculatedCcyLastQty *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->mantissa[i] = wire[at++]; }
  record->exponent = wire[at++];

  return at;
}

/* every field of Contra Calculated Ccy Last Qty lies on the wire at its own offset */
static void lies_contra_calculated_ccy_last_qty(const ContraCalculatedCcyLastQty *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->mantissa[i]); }
  assert(wire[at + 8] == record->exponent);
}

/* what was read of Contra Calculated Ccy Last Qty is what was written, byte for byte */
static void equal_contra_calculated_ccy_last_qty(const ContraCalculatedCcyLastQty *read, const ContraCalculatedCcyLastQty *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->mantissa[i] == written->mantissa[i]); }
  assert(read->exponent == written->exponent);
}

/* Contra Calculated Ccy Last Qty: written and read back, then read and written back */
static void check_contra_calculated_ccy_last_qty(void) {
  ContraCalculatedCcyLastQty sent;
  ContraCalculatedCcyLastQty got;
  uint8_t wire[9];
  uint8_t again[9];

  any_contra_calculated_ccy_last_qty(&sent);
  assert(encode_contra_calculated_ccy_last_qty(&sent, wire, 0) == 9);
  lies_contra_calculated_ccy_last_qty(&sent, wire, 0);
  assert(decode_contra_calculated_ccy_last_qty(&got, wire, 0) == 9);
  equal_contra_calculated_ccy_last_qty(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_contra_calculated_ccy_last_qty(&got, wire, 0) == 9);
  assert(encode_contra_calculated_ccy_last_qty(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Volatility: 9 bytes ----------------------------------------------------- */

/* ExecutionReportTradeSpreadLeg */
typedef struct {
  uint8_t mantissa[8];  /* bytes 0 to 7 */
  uint8_t exponent;     /* byte 8 */
} Volatility;

/* any Volatility at all: every byte one the checker chooses */
static void any_volatility(Volatility *record) {
  for (size_t i = 0; i < 8; i++) { record->mantissa[i] = arbitrary(); }
  record->exponent = arbitrary();
}

/* Volatility to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_volatility(const Volatility *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mantissa[i]; }
  wire[at++] = record->exponent;

  return at;
}

/* Volatility off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_volatility(Volatility *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->mantissa[i] = wire[at++]; }
  record->exponent = wire[at++];

  return at;
}

/* every field of Volatility lies on the wire at its own offset */
static void lies_volatility(const Volatility *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->mantissa[i]); }
  assert(wire[at + 8] == record->exponent);
}

/* what was read of Volatility is what was written, byte for byte */
static void equal_volatility(const Volatility *read, const Volatility *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->mantissa[i] == written->mantissa[i]); }
  assert(read->exponent == written->exponent);
}

/* Volatility: written and read back, then read and written back */
static void check_volatility(void) {
  Volatility sent;
  Volatility got;
  uint8_t wire[9];
  uint8_t again[9];

  any_volatility(&sent);
  assert(encode_volatility(&sent, wire, 0) == 9);
  lies_volatility(&sent, wire, 0);
  assert(decode_volatility(&got, wire, 0) == 9);
  equal_volatility(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_volatility(&got, wire, 0) == 9);
  assert(encode_volatility(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Option Delta: 5 bytes --------------------------------------------------- */

/* ExecutionReportTradeSpreadLeg */
typedef struct {
  uint8_t mantissa_32[4];  /* bytes 0 to 3 */
  uint8_t exponent;        /* byte 4 */
} OptionDelta;

/* any Option Delta at all: every byte one the checker chooses */
static void any_option_delta(OptionDelta *record) {
  for (size_t i = 0; i < 4; i++) { record->mantissa_32[i] = arbitrary(); }
  record->exponent = arbitrary();
}

/* Option Delta to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_option_delta(const OptionDelta *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mantissa_32[i]; }
  wire[at++] = record->exponent;

  return at;
}

/* Option Delta off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_option_delta(OptionDelta *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->mantissa_32[i] = wire[at++]; }
  record->exponent = wire[at++];

  return at;
}

/* every field of Option Delta lies on the wire at its own offset */
static void lies_option_delta(const OptionDelta *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->mantissa_32[i]); }
  assert(wire[at + 4] == record->exponent);
}

/* what was read of Option Delta is what was written, byte for byte */
static void equal_option_delta(const OptionDelta *read, const OptionDelta *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->mantissa_32[i] == written->mantissa_32[i]); }
  assert(read->exponent == written->exponent);
}

/* Option Delta: written and read back, then read and written back */
static void check_option_delta(void) {
  OptionDelta sent;
  OptionDelta got;
  uint8_t wire[5];
  uint8_t again[5];

  any_option_delta(&sent);
  assert(encode_option_delta(&sent, wire, 0) == 5);
  lies_option_delta(&sent, wire, 0);
  assert(decode_option_delta(&got, wire, 0) == 5);
  equal_option_delta(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_option_delta(&got, wire, 0) == 5);
  assert(encode_option_delta(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Time To Expiration: 5 bytes --------------------------------------------- */

/* ExecutionReportTradeSpreadLeg */
typedef struct {
  uint8_t mantissa_32[4];  /* bytes 0 to 3 */
  uint8_t exponent;        /* byte 4 */
} TimeToExpiration;

/* any Time To Expiration at all: every byte one the checker chooses */
static void any_time_to_expiration(TimeToExpiration *record) {
  for (size_t i = 0; i < 4; i++) { record->mantissa_32[i] = arbitrary(); }
  record->exponent = arbitrary();
}

/* Time To Expiration to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_time_to_expiration(const TimeToExpiration *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mantissa_32[i]; }
  wire[at++] = record->exponent;

  return at;
}

/* Time To Expiration off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_time_to_expiration(TimeToExpiration *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->mantissa_32[i] = wire[at++]; }
  record->exponent = wire[at++];

  return at;
}

/* every field of Time To Expiration lies on the wire at its own offset */
static void lies_time_to_expiration(const TimeToExpiration *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->mantissa_32[i]); }
  assert(wire[at + 4] == record->exponent);
}

/* what was read of Time To Expiration is what was written, byte for byte */
static void equal_time_to_expiration(const TimeToExpiration *read, const TimeToExpiration *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->mantissa_32[i] == written->mantissa_32[i]); }
  assert(read->exponent == written->exponent);
}

/* Time To Expiration: written and read back, then read and written back */
static void check_time_to_expiration(void) {
  TimeToExpiration sent;
  TimeToExpiration got;
  uint8_t wire[5];
  uint8_t again[5];

  any_time_to_expiration(&sent);
  assert(encode_time_to_expiration(&sent, wire, 0) == 5);
  lies_time_to_expiration(&sent, wire, 0);
  assert(decode_time_to_expiration(&got, wire, 0) == 5);
  equal_time_to_expiration(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_time_to_expiration(&got, wire, 0) == 5);
  assert(encode_time_to_expiration(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Risk Free Rate: 5 bytes ------------------------------------------------- */

/* ExecutionReportTradeSpreadLeg */
typedef struct {
  uint8_t mantissa_32[4];  /* bytes 0 to 3 */
  uint8_t exponent;        /* byte 4 */
} RiskFreeRate;

/* any Risk Free Rate at all: every byte one the checker chooses */
static void any_risk_free_rate(RiskFreeRate *record) {
  for (size_t i = 0; i < 4; i++) { record->mantissa_32[i] = arbitrary(); }
  record->exponent = arbitrary();
}

/* Risk Free Rate to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_risk_free_rate(const RiskFreeRate *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mantissa_32[i]; }
  wire[at++] = record->exponent;

  return at;
}

/* Risk Free Rate off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_risk_free_rate(RiskFreeRate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->mantissa_32[i] = wire[at++]; }
  record->exponent = wire[at++];

  return at;
}

/* every field of Risk Free Rate lies on the wire at its own offset */
static void lies_risk_free_rate(const RiskFreeRate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->mantissa_32[i]); }
  assert(wire[at + 4] == record->exponent);
}

/* what was read of Risk Free Rate is what was written, byte for byte */
static void equal_risk_free_rate(const RiskFreeRate *read, const RiskFreeRate *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->mantissa_32[i] == written->mantissa_32[i]); }
  assert(read->exponent == written->exponent);
}

/* Risk Free Rate: written and read back, then read and written back */
static void check_risk_free_rate(void) {
  RiskFreeRate sent;
  RiskFreeRate got;
  uint8_t wire[5];
  uint8_t again[5];

  any_risk_free_rate(&sent);
  assert(encode_risk_free_rate(&sent, wire, 0) == 5);
  lies_risk_free_rate(&sent, wire, 0);
  assert(decode_risk_free_rate(&got, wire, 0) == 5);
  equal_risk_free_rate(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_risk_free_rate(&got, wire, 0) == 5);
  assert(encode_risk_free_rate(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Report Modify: 226 bytes -------------------------------------- */

/* Execution Report - Modify message is sent in response to Order Cancel Replace Request. */
typedef struct {
  uint8_t seq_num[4];                    /* bytes 0 to 3 */
  uint8_t uuid[8];                       /* bytes 4 to 11 */
  uint8_t exec_id[40];                   /* bytes 12 to 51 */
  uint8_t sender_id[20];                 /* bytes 52 to 71 */
  uint8_t cl_ord_id[20];                 /* bytes 72 to 91 */
  uint8_t party_details_list_req_id[8];  /* bytes 92 to 99 */
  uint8_t order_id[8];                   /* bytes 100 to 107 */
  uint8_t price[8];                      /* bytes 108 to 115 */
  uint8_t stop_px[8];                    /* bytes 116 to 123 */
  uint8_t transact_time[8];              /* bytes 124 to 131 */
  uint8_t sending_time_epoch[8];         /* bytes 132 to 139 */
  uint8_t order_request_id[8];           /* bytes 140 to 147 */
  uint8_t cross_id_optional[8];          /* bytes 148 to 155 */
  uint8_t host_cross_id[8];              /* bytes 156 to 163 */
  uint8_t location[5];                   /* bytes 164 to 168 */
  uint8_t security_id[4];                /* bytes 169 to 172 */
  uint8_t order_qty[4];                  /* bytes 173 to 176 */
  uint8_t cum_qty[4];                    /* bytes 177 to 180 */
  uint8_t leaves[4];                     /* bytes 181 to 184 */
  uint8_t min_qty[4];                    /* bytes 185 to 188 */
  uint8_t display_qty[4];                /* bytes 189 to 192 */
  uint8_t expire_date[2];                /* bytes 193 to 194 */
  uint8_t delay_duration[2];             /* bytes 195 to 196 */
  uint8_t ord_type_optional;             /* byte 197 */
  uint8_t side;                          /* byte 198 */
  uint8_t time_in_force;                 /* byte 199 */
  uint8_t manual_order_indicator;        /* byte 200 */
  uint8_t poss_retrans_flag;             /* byte 201 */
  uint8_t split_msg;                     /* byte 202 */
  uint8_t cross_type_optional;           /* byte 203 */
  uint8_t exec_inst;                     /* byte 204 */
  uint8_t execution_mode;                /* byte 205 */
  uint8_t liquidity_flag;                /* byte 206 */
  uint8_t managed_order;                 /* byte 207 */
  uint8_t short_sale_type;               /* byte 208 */
  uint8_t delay_to_time[8];              /* bytes 209 to 216 */
  uint8_t discretion_price[8];           /* bytes 217 to 224 */
  uint8_t priority_indicator;            /* byte 225 */
} ExecutionReportModify;

/* any Execution Report Modify at all: every byte one the checker chooses */
static void any_execution_report_modify(ExecutionReportModify *record) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cross_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->host_cross_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->location[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cum_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = arbitrary(); }
  record->ord_type_optional = arbitrary();
  record->side = arbitrary();
  record->time_in_force = arbitrary();
  record->manual_order_indicator = arbitrary();
  record->poss_retrans_flag = arbitrary();
  record->split_msg = arbitrary();
  record->cross_type_optional = arbitrary();
  record->exec_inst = arbitrary();
  record->execution_mode = arbitrary();
  record->liquidity_flag = arbitrary();
  record->managed_order = arbitrary();
  record->short_sale_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = arbitrary(); }
  record->priority_indicator = arbitrary();
}

/* Execution Report Modify to the wire: 226 bytes from at, returning where the next byte goes */
static size_t encode_execution_report_modify(const ExecutionReportModify *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->exec_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->sender_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->party_details_list_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stop_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_epoch[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_request_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cross_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->host_cross_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->location[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cum_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expire_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->delay_duration[i]; }
  wire[at++] = record->ord_type_optional;
  wire[at++] = record->side;
  wire[at++] = record->time_in_force;
  wire[at++] = record->manual_order_indicator;
  wire[at++] = record->poss_retrans_flag;
  wire[at++] = record->split_msg;
  wire[at++] = record->cross_type_optional;
  wire[at++] = record->exec_inst;
  wire[at++] = record->execution_mode;
  wire[at++] = record->liquidity_flag;
  wire[at++] = record->managed_order;
  wire[at++] = record->short_sale_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->delay_to_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->discretion_price[i]; }
  wire[at++] = record->priority_indicator;

  return at;
}

/* Execution Report Modify off the wire: 226 bytes from at, returning where the next byte lies */
static size_t decode_execution_report_modify(ExecutionReportModify *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cross_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->host_cross_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->location[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cum_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = wire[at++]; }
  record->ord_type_optional = wire[at++];
  record->side = wire[at++];
  record->time_in_force = wire[at++];
  record->manual_order_indicator = wire[at++];
  record->poss_retrans_flag = wire[at++];
  record->split_msg = wire[at++];
  record->cross_type_optional = wire[at++];
  record->exec_inst = wire[at++];
  record->execution_mode = wire[at++];
  record->liquidity_flag = wire[at++];
  record->managed_order = wire[at++];
  record->short_sale_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = wire[at++]; }
  record->priority_indicator = wire[at++];

  return at;
}

/* every field of Execution Report Modify lies on the wire at its own offset */
static void lies_execution_report_modify(const ExecutionReportModify *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 12 + i] == record->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 52 + i] == record->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 72 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 92 + i] == record->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 100 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 108 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 116 + i] == record->stop_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 124 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 132 + i] == record->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 140 + i] == record->order_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 148 + i] == record->cross_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 156 + i] == record->host_cross_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 164 + i] == record->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 169 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 173 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 177 + i] == record->cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 181 + i] == record->leaves[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 185 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 189 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 193 + i] == record->expire_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 195 + i] == record->delay_duration[i]); }
  assert(wire[at + 197] == record->ord_type_optional);
  assert(wire[at + 198] == record->side);
  assert(wire[at + 199] == record->time_in_force);
  assert(wire[at + 200] == record->manual_order_indicator);
  assert(wire[at + 201] == record->poss_retrans_flag);
  assert(wire[at + 202] == record->split_msg);
  assert(wire[at + 203] == record->cross_type_optional);
  assert(wire[at + 204] == record->exec_inst);
  assert(wire[at + 205] == record->execution_mode);
  assert(wire[at + 206] == record->liquidity_flag);
  assert(wire[at + 207] == record->managed_order);
  assert(wire[at + 208] == record->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 209 + i] == record->delay_to_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 217 + i] == record->discretion_price[i]); }
  assert(wire[at + 225] == record->priority_indicator);
}

/* what was read of Execution Report Modify is what was written, byte for byte */
static void equal_execution_report_modify(const ExecutionReportModify *read, const ExecutionReportModify *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->exec_id[i] == written->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->party_details_list_req_id[i] == written->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stop_px[i] == written->stop_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_epoch[i] == written->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_request_id[i] == written->order_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cross_id_optional[i] == written->cross_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->host_cross_id[i] == written->host_cross_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->location[i] == written->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cum_qty[i] == written->cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves[i] == written->leaves[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expire_date[i] == written->expire_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->delay_duration[i] == written->delay_duration[i]); }
  assert(read->ord_type_optional == written->ord_type_optional);
  assert(read->side == written->side);
  assert(read->time_in_force == written->time_in_force);
  assert(read->manual_order_indicator == written->manual_order_indicator);
  assert(read->poss_retrans_flag == written->poss_retrans_flag);
  assert(read->split_msg == written->split_msg);
  assert(read->cross_type_optional == written->cross_type_optional);
  assert(read->exec_inst == written->exec_inst);
  assert(read->execution_mode == written->execution_mode);
  assert(read->liquidity_flag == written->liquidity_flag);
  assert(read->managed_order == written->managed_order);
  assert(read->short_sale_type == written->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(read->delay_to_time[i] == written->delay_to_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->discretion_price[i] == written->discretion_price[i]); }
  assert(read->priority_indicator == written->priority_indicator);
}

/* Execution Report Modify: written and read back, then read and written back */
static void check_execution_report_modify(void) {
  ExecutionReportModify sent;
  ExecutionReportModify got;
  uint8_t wire[226];
  uint8_t again[226];

  any_execution_report_modify(&sent);
  assert(encode_execution_report_modify(&sent, wire, 0) == 226);
  lies_execution_report_modify(&sent, wire, 0);
  assert(decode_execution_report_modify(&got, wire, 0) == 226);
  equal_execution_report_modify(&got, &sent);

  for (size_t i = 0; i < 226; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_report_modify(&got, wire, 0) == 226);
  assert(encode_execution_report_modify(&got, again, 0) == 226);
  for (size_t i = 0; i < 226; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Report Status: 513 bytes -------------------------------------- */

/* Execution Report - Status message is sent in response to Order Status Request or Order Mass Status Request. */
typedef struct {
  uint8_t seq_num[4];                      /* bytes 0 to 3 */
  uint8_t uuid[8];                         /* bytes 4 to 11 */
  uint8_t text[256];                       /* bytes 12 to 267 */
  uint8_t exec_id[40];                     /* bytes 268 to 307 */
  uint8_t sender_id[20];                   /* bytes 308 to 327 */
  uint8_t cl_ord_id[20];                   /* bytes 328 to 347 */
  uint8_t party_details_list_req_id[8];    /* bytes 348 to 355 */
  uint8_t order_id[8];                     /* bytes 356 to 363 */
  uint8_t price_optional[8];               /* bytes 364 to 371 */
  uint8_t stop_px[8];                      /* bytes 372 to 379 */
  uint8_t transact_time[8];                /* bytes 380 to 387 */
  uint8_t sending_time_epoch[8];           /* bytes 388 to 395 */
  uint8_t order_request_id[8];             /* bytes 396 to 403 */
  uint8_t ord_status_req_id_optional[8];   /* bytes 404 to 411 */
  uint8_t mass_status_req_id_optional[8];  /* bytes 412 to 419 */
  uint8_t cross_id_optional[8];            /* bytes 420 to 427 */
  uint8_t host_cross_id[8];                /* bytes 428 to 435 */
  uint8_t location[5];                     /* bytes 436 to 440 */
  uint8_t security_id[4];                  /* bytes 441 to 444 */
  uint8_t order_qty[4];                    /* bytes 445 to 448 */
  uint8_t cum_qty[4];                      /* bytes 449 to 452 */
  uint8_t leaves[4];                       /* bytes 453 to 456 */
  uint8_t min_qty[4];                      /* bytes 457 to 460 */
  uint8_t display_qty[4];                  /* bytes 461 to 464 */
  uint8_t expire_date[2];                  /* bytes 465 to 466 */
  uint8_t ord_status;                      /* byte 467 */
  uint8_t ord_type_optional;               /* byte 468 */
  uint8_t side;                            /* byte 469 */
  uint8_t time_in_force;                   /* byte 470 */
  uint8_t manual_order_indicator;          /* byte 471 */
  uint8_t poss_retrans_flag;               /* byte 472 */
  uint8_t last_rpt_requested;              /* byte 473 */
  uint8_t cross_type_optional;             /* byte 474 */
  uint8_t exec_inst;                       /* byte 475 */
  uint8_t execution_mode;                  /* byte 476 */
  uint8_t liquidity_flag;                  /* byte 477 */
  uint8_t managed_order;                   /* byte 478 */
  uint8_t short_sale_type;                 /* byte 479 */
  uint8_t discretion_price[8];             /* bytes 480 to 487 */
  uint8_t reservation_price[8];            /* bytes 488 to 495 */
  uint8_t priority_indicator;              /* byte 496 */
  uint8_t orig_order_user[8];              /* bytes 497 to 504 */
  uint8_t cancel_text[8];                  /* bytes 505 to 512 */
} ExecutionReportStatus;

/* any Execution Report Status at all: every byte one the checker chooses */
static void any_execution_report_status(ExecutionReportStatus *record) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 256; i++) { record->text[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ord_status_req_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->mass_status_req_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cross_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->host_cross_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->location[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cum_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = arbitrary(); }
  record->ord_status = arbitrary();
  record->ord_type_optional = arbitrary();
  record->side = arbitrary();
  record->time_in_force = arbitrary();
  record->manual_order_indicator = arbitrary();
  record->poss_retrans_flag = arbitrary();
  record->last_rpt_requested = arbitrary();
  record->cross_type_optional = arbitrary();
  record->exec_inst = arbitrary();
  record->execution_mode = arbitrary();
  record->liquidity_flag = arbitrary();
  record->managed_order = arbitrary();
  record->short_sale_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reservation_price[i] = arbitrary(); }
  record->priority_indicator = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->orig_order_user[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cancel_text[i] = arbitrary(); }
}

/* Execution Report Status to the wire: 513 bytes from at, returning where the next byte goes */
static size_t encode_execution_report_status(const ExecutionReportStatus *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 256; i++) { wire[at++] = record->text[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->exec_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->sender_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->party_details_list_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stop_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_epoch[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_request_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ord_status_req_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mass_status_req_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cross_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->host_cross_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->location[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cum_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expire_date[i]; }
  wire[at++] = record->ord_status;
  wire[at++] = record->ord_type_optional;
  wire[at++] = record->side;
  wire[at++] = record->time_in_force;
  wire[at++] = record->manual_order_indicator;
  wire[at++] = record->poss_retrans_flag;
  wire[at++] = record->last_rpt_requested;
  wire[at++] = record->cross_type_optional;
  wire[at++] = record->exec_inst;
  wire[at++] = record->execution_mode;
  wire[at++] = record->liquidity_flag;
  wire[at++] = record->managed_order;
  wire[at++] = record->short_sale_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->discretion_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reservation_price[i]; }
  wire[at++] = record->priority_indicator;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_order_user[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cancel_text[i]; }

  return at;
}

/* Execution Report Status off the wire: 513 bytes from at, returning where the next byte lies */
static size_t decode_execution_report_status(ExecutionReportStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 256; i++) { record->text[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ord_status_req_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->mass_status_req_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cross_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->host_cross_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->location[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cum_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = wire[at++]; }
  record->ord_status = wire[at++];
  record->ord_type_optional = wire[at++];
  record->side = wire[at++];
  record->time_in_force = wire[at++];
  record->manual_order_indicator = wire[at++];
  record->poss_retrans_flag = wire[at++];
  record->last_rpt_requested = wire[at++];
  record->cross_type_optional = wire[at++];
  record->exec_inst = wire[at++];
  record->execution_mode = wire[at++];
  record->liquidity_flag = wire[at++];
  record->managed_order = wire[at++];
  record->short_sale_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reservation_price[i] = wire[at++]; }
  record->priority_indicator = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->orig_order_user[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cancel_text[i] = wire[at++]; }

  return at;
}

/* every field of Execution Report Status lies on the wire at its own offset */
static void lies_execution_report_status(const ExecutionReportStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 256; i++) { assert(wire[at + 12 + i] == record->text[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 268 + i] == record->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 308 + i] == record->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 328 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 348 + i] == record->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 356 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 364 + i] == record->price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 372 + i] == record->stop_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 380 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 388 + i] == record->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 396 + i] == record->order_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 404 + i] == record->ord_status_req_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 412 + i] == record->mass_status_req_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 420 + i] == record->cross_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 428 + i] == record->host_cross_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 436 + i] == record->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 441 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 445 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 449 + i] == record->cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 453 + i] == record->leaves[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 457 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 461 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 465 + i] == record->expire_date[i]); }
  assert(wire[at + 467] == record->ord_status);
  assert(wire[at + 468] == record->ord_type_optional);
  assert(wire[at + 469] == record->side);
  assert(wire[at + 470] == record->time_in_force);
  assert(wire[at + 471] == record->manual_order_indicator);
  assert(wire[at + 472] == record->poss_retrans_flag);
  assert(wire[at + 473] == record->last_rpt_requested);
  assert(wire[at + 474] == record->cross_type_optional);
  assert(wire[at + 475] == record->exec_inst);
  assert(wire[at + 476] == record->execution_mode);
  assert(wire[at + 477] == record->liquidity_flag);
  assert(wire[at + 478] == record->managed_order);
  assert(wire[at + 479] == record->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 480 + i] == record->discretion_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 488 + i] == record->reservation_price[i]); }
  assert(wire[at + 496] == record->priority_indicator);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 497 + i] == record->orig_order_user[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 505 + i] == record->cancel_text[i]); }
}

/* what was read of Execution Report Status is what was written, byte for byte */
static void equal_execution_report_status(const ExecutionReportStatus *read, const ExecutionReportStatus *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 256; i++) { assert(read->text[i] == written->text[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->exec_id[i] == written->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->party_details_list_req_id[i] == written->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_optional[i] == written->price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stop_px[i] == written->stop_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_epoch[i] == written->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_request_id[i] == written->order_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ord_status_req_id_optional[i] == written->ord_status_req_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->mass_status_req_id_optional[i] == written->mass_status_req_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cross_id_optional[i] == written->cross_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->host_cross_id[i] == written->host_cross_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->location[i] == written->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cum_qty[i] == written->cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves[i] == written->leaves[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expire_date[i] == written->expire_date[i]); }
  assert(read->ord_status == written->ord_status);
  assert(read->ord_type_optional == written->ord_type_optional);
  assert(read->side == written->side);
  assert(read->time_in_force == written->time_in_force);
  assert(read->manual_order_indicator == written->manual_order_indicator);
  assert(read->poss_retrans_flag == written->poss_retrans_flag);
  assert(read->last_rpt_requested == written->last_rpt_requested);
  assert(read->cross_type_optional == written->cross_type_optional);
  assert(read->exec_inst == written->exec_inst);
  assert(read->execution_mode == written->execution_mode);
  assert(read->liquidity_flag == written->liquidity_flag);
  assert(read->managed_order == written->managed_order);
  assert(read->short_sale_type == written->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(read->discretion_price[i] == written->discretion_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reservation_price[i] == written->reservation_price[i]); }
  assert(read->priority_indicator == written->priority_indicator);
  for (size_t i = 0; i < 8; i++) { assert(read->orig_order_user[i] == written->orig_order_user[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cancel_text[i] == written->cancel_text[i]); }
}

/* Execution Report Status: written and read back, then read and written back */
static void check_execution_report_status(void) {
  ExecutionReportStatus sent;
  ExecutionReportStatus got;
  uint8_t wire[513];
  uint8_t again[513];

  any_execution_report_status(&sent);
  assert(encode_execution_report_status(&sent, wire, 0) == 513);
  lies_execution_report_status(&sent, wire, 0);
  assert(decode_execution_report_status(&got, wire, 0) == 513);
  equal_execution_report_status(&got, &sent);

  for (size_t i = 0; i < 513; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_report_status(&got, wire, 0) == 513);
  assert(encode_execution_report_status(&got, again, 0) == 513);
  for (size_t i = 0; i < 513; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Report Cancel: 247 bytes -------------------------------------- */

/* Execution Report - Cancel message is sent in response to Order Cancel Request as well as to report unsolicited cancellation of orders. */
typedef struct {
  uint8_t seq_num[4];                    /* bytes 0 to 3 */
  uint8_t uuid[8];                       /* bytes 4 to 11 */
  uint8_t exec_id[40];                   /* bytes 12 to 51 */
  uint8_t sender_id[20];                 /* bytes 52 to 71 */
  uint8_t cl_ord_id[20];                 /* bytes 72 to 91 */
  uint8_t party_details_list_req_id[8];  /* bytes 92 to 99 */
  uint8_t order_id[8];                   /* bytes 100 to 107 */
  uint8_t price[8];                      /* bytes 108 to 115 */
  uint8_t stop_px[8];                    /* bytes 116 to 123 */
  uint8_t transact_time[8];              /* bytes 124 to 131 */
  uint8_t sending_time_epoch[8];         /* bytes 132 to 139 */
  uint8_t order_request_id[8];           /* bytes 140 to 147 */
  uint8_t cross_id_optional[8];          /* bytes 148 to 155 */
  uint8_t host_cross_id[8];              /* bytes 156 to 163 */
  uint8_t location[5];                   /* bytes 164 to 168 */
  uint8_t security_id[4];                /* bytes 169 to 172 */
  uint8_t order_qty[4];                  /* bytes 173 to 176 */
  uint8_t cum_qty[4];                    /* bytes 177 to 180 */
  uint8_t min_qty[4];                    /* bytes 181 to 184 */
  uint8_t display_qty[4];                /* bytes 185 to 188 */
  uint8_t expire_date[2];                /* bytes 189 to 190 */
  uint8_t delay_duration[2];             /* bytes 191 to 192 */
  uint8_t ord_type_optional;             /* byte 193 */
  uint8_t side;                          /* byte 194 */
  uint8_t time_in_force;                 /* byte 195 */
  uint8_t manual_order_indicator;        /* byte 196 */
  uint8_t poss_retrans_flag;             /* byte 197 */
  uint8_t split_msg;                     /* byte 198 */
  uint8_t exec_restatement_reason;       /* byte 199 */
  uint8_t cross_type_optional;           /* byte 200 */
  uint8_t exec_inst;                     /* byte 201 */
  uint8_t execution_mode;                /* byte 202 */
  uint8_t liquidity_flag;                /* byte 203 */
  uint8_t managed_order;                 /* byte 204 */
  uint8_t short_sale_type;               /* byte 205 */
  uint8_t delay_to_time[8];              /* bytes 206 to 213 */
  uint8_t discretion_price[8];           /* bytes 214 to 221 */
  uint8_t reservation_price[8];          /* bytes 222 to 229 */
  uint8_t priority_indicator;            /* byte 230 */
  uint8_t orig_order_user[8];            /* bytes 231 to 238 */
  uint8_t cancel_text[8];                /* bytes 239 to 246 */
} ExecutionReportCancel;

/* any Execution Report Cancel at all: every byte one the checker chooses */
static void any_execution_report_cancel(ExecutionReportCancel *record) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cross_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->host_cross_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->location[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cum_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = arbitrary(); }
  record->ord_type_optional = arbitrary();
  record->side = arbitrary();
  record->time_in_force = arbitrary();
  record->manual_order_indicator = arbitrary();
  record->poss_retrans_flag = arbitrary();
  record->split_msg = arbitrary();
  record->exec_restatement_reason = arbitrary();
  record->cross_type_optional = arbitrary();
  record->exec_inst = arbitrary();
  record->execution_mode = arbitrary();
  record->liquidity_flag = arbitrary();
  record->managed_order = arbitrary();
  record->short_sale_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reservation_price[i] = arbitrary(); }
  record->priority_indicator = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->orig_order_user[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cancel_text[i] = arbitrary(); }
}

/* Execution Report Cancel to the wire: 247 bytes from at, returning where the next byte goes */
static size_t encode_execution_report_cancel(const ExecutionReportCancel *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->exec_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->sender_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->party_details_list_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stop_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_epoch[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_request_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cross_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->host_cross_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->location[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cum_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expire_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->delay_duration[i]; }
  wire[at++] = record->ord_type_optional;
  wire[at++] = record->side;
  wire[at++] = record->time_in_force;
  wire[at++] = record->manual_order_indicator;
  wire[at++] = record->poss_retrans_flag;
  wire[at++] = record->split_msg;
  wire[at++] = record->exec_restatement_reason;
  wire[at++] = record->cross_type_optional;
  wire[at++] = record->exec_inst;
  wire[at++] = record->execution_mode;
  wire[at++] = record->liquidity_flag;
  wire[at++] = record->managed_order;
  wire[at++] = record->short_sale_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->delay_to_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->discretion_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reservation_price[i]; }
  wire[at++] = record->priority_indicator;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_order_user[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cancel_text[i]; }

  return at;
}

/* Execution Report Cancel off the wire: 247 bytes from at, returning where the next byte lies */
static size_t decode_execution_report_cancel(ExecutionReportCancel *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stop_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cross_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->host_cross_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->location[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cum_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = wire[at++]; }
  record->ord_type_optional = wire[at++];
  record->side = wire[at++];
  record->time_in_force = wire[at++];
  record->manual_order_indicator = wire[at++];
  record->poss_retrans_flag = wire[at++];
  record->split_msg = wire[at++];
  record->exec_restatement_reason = wire[at++];
  record->cross_type_optional = wire[at++];
  record->exec_inst = wire[at++];
  record->execution_mode = wire[at++];
  record->liquidity_flag = wire[at++];
  record->managed_order = wire[at++];
  record->short_sale_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reservation_price[i] = wire[at++]; }
  record->priority_indicator = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->orig_order_user[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cancel_text[i] = wire[at++]; }

  return at;
}

/* every field of Execution Report Cancel lies on the wire at its own offset */
static void lies_execution_report_cancel(const ExecutionReportCancel *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 12 + i] == record->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 52 + i] == record->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 72 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 92 + i] == record->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 100 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 108 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 116 + i] == record->stop_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 124 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 132 + i] == record->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 140 + i] == record->order_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 148 + i] == record->cross_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 156 + i] == record->host_cross_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 164 + i] == record->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 169 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 173 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 177 + i] == record->cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 181 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 185 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 189 + i] == record->expire_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 191 + i] == record->delay_duration[i]); }
  assert(wire[at + 193] == record->ord_type_optional);
  assert(wire[at + 194] == record->side);
  assert(wire[at + 195] == record->time_in_force);
  assert(wire[at + 196] == record->manual_order_indicator);
  assert(wire[at + 197] == record->poss_retrans_flag);
  assert(wire[at + 198] == record->split_msg);
  assert(wire[at + 199] == record->exec_restatement_reason);
  assert(wire[at + 200] == record->cross_type_optional);
  assert(wire[at + 201] == record->exec_inst);
  assert(wire[at + 202] == record->execution_mode);
  assert(wire[at + 203] == record->liquidity_flag);
  assert(wire[at + 204] == record->managed_order);
  assert(wire[at + 205] == record->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 206 + i] == record->delay_to_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 214 + i] == record->discretion_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 222 + i] == record->reservation_price[i]); }
  assert(wire[at + 230] == record->priority_indicator);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 231 + i] == record->orig_order_user[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 239 + i] == record->cancel_text[i]); }
}

/* what was read of Execution Report Cancel is what was written, byte for byte */
static void equal_execution_report_cancel(const ExecutionReportCancel *read, const ExecutionReportCancel *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->exec_id[i] == written->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->party_details_list_req_id[i] == written->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stop_px[i] == written->stop_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_epoch[i] == written->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_request_id[i] == written->order_request_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cross_id_optional[i] == written->cross_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->host_cross_id[i] == written->host_cross_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->location[i] == written->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cum_qty[i] == written->cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expire_date[i] == written->expire_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->delay_duration[i] == written->delay_duration[i]); }
  assert(read->ord_type_optional == written->ord_type_optional);
  assert(read->side == written->side);
  assert(read->time_in_force == written->time_in_force);
  assert(read->manual_order_indicator == written->manual_order_indicator);
  assert(read->poss_retrans_flag == written->poss_retrans_flag);
  assert(read->split_msg == written->split_msg);
  assert(read->exec_restatement_reason == written->exec_restatement_reason);
  assert(read->cross_type_optional == written->cross_type_optional);
  assert(read->exec_inst == written->exec_inst);
  assert(read->execution_mode == written->execution_mode);
  assert(read->liquidity_flag == written->liquidity_flag);
  assert(read->managed_order == written->managed_order);
  assert(read->short_sale_type == written->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(read->delay_to_time[i] == written->delay_to_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->discretion_price[i] == written->discretion_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reservation_price[i] == written->reservation_price[i]); }
  assert(read->priority_indicator == written->priority_indicator);
  for (size_t i = 0; i < 8; i++) { assert(read->orig_order_user[i] == written->orig_order_user[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cancel_text[i] == written->cancel_text[i]); }
}

/* Execution Report Cancel: written and read back, then read and written back */
static void check_execution_report_cancel(void) {
  ExecutionReportCancel sent;
  ExecutionReportCancel got;
  uint8_t wire[247];
  uint8_t again[247];

  any_execution_report_cancel(&sent);
  assert(encode_execution_report_cancel(&sent, wire, 0) == 247);
  lies_execution_report_cancel(&sent, wire, 0);
  assert(decode_execution_report_cancel(&got, wire, 0) == 247);
  equal_execution_report_cancel(&got, &sent);

  for (size_t i = 0; i < 247; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_report_cancel(&got, wire, 0) == 247);
  assert(encode_execution_report_cancel(&got, again, 0) == 247);
  for (size_t i = 0; i < 247; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Reject: 409 bytes ------------------------------------------ */

/* The Order Cancel Reject message is issued upon receipt of a cancel request message which cannot be honored. */
typedef struct {
  uint8_t seq_num[4];                    /* bytes 0 to 3 */
  uint8_t uuid[8];                       /* bytes 4 to 11 */
  uint8_t text[256];                     /* bytes 12 to 267 */
  uint8_t exec_id[40];                   /* bytes 268 to 307 */
  uint8_t sender_id[20];                 /* bytes 308 to 327 */
  uint8_t cl_ord_id[20];                 /* bytes 328 to 347 */
  uint8_t party_details_list_req_id[8];  /* bytes 348 to 355 */
  uint8_t order_id[8];                   /* bytes 356 to 363 */
  uint8_t transact_time[8];              /* bytes 364 to 371 */
  uint8_t sending_time_epoch[8];         /* bytes 372 to 379 */
  uint8_t order_request_id[8];           /* bytes 380 to 387 */
  uint8_t location[5];                   /* bytes 388 to 392 */
  uint8_t cxl_rej_reason[2];             /* bytes 393 to 394 */
  uint8_t delay_duration[2];             /* bytes 395 to 396 */
  uint8_t manual_order_indicator;        /* byte 397 */
  uint8_t poss_retrans_flag;             /* byte 398 */
  uint8_t split_msg;                     /* byte 399 */
  uint8_t liquidity_flag;                /* byte 400 */
  uint8_t delay_to_time[8];              /* bytes 401 to 408 */
} OrderCancelReject;

/* any Order Cancel Reject at all: every byte one the checker chooses */
static void any_order_cancel_reject(OrderCancelReject *record) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 256; i++) { record->text[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->location[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->cxl_rej_reason[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = arbitrary(); }
  record->manual_order_indicator = arbitrary();
  record->poss_retrans_flag = arbitrary();
  record->split_msg = arbitrary();
  record->liquidity_flag = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = arbitrary(); }
}

/* Order Cancel Reject to the wire: 409 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_reject(const OrderCancelReject *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 256; i++) { wire[at++] = record->text[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->exec_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->sender_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->party_details_list_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_epoch[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_request_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->location[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->cxl_rej_reason[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->delay_duration[i]; }
  wire[at++] = record->manual_order_indicator;
  wire[at++] = record->poss_retrans_flag;
  wire[at++] = record->split_msg;
  wire[at++] = record->liquidity_flag;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->delay_to_time[i]; }

  return at;
}

/* Order Cancel Reject off the wire: 409 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_reject(OrderCancelReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 256; i++) { record->text[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->location[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->cxl_rej_reason[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = wire[at++]; }
  record->manual_order_indicator = wire[at++];
  record->poss_retrans_flag = wire[at++];
  record->split_msg = wire[at++];
  record->liquidity_flag = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Reject lies on the wire at its own offset */
static void lies_order_cancel_reject(const OrderCancelReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 256; i++) { assert(wire[at + 12 + i] == record->text[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 268 + i] == record->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 308 + i] == record->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 328 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 348 + i] == record->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 356 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 364 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 372 + i] == record->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 380 + i] == record->order_request_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 388 + i] == record->location[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 393 + i] == record->cxl_rej_reason[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 395 + i] == record->delay_duration[i]); }
  assert(wire[at + 397] == record->manual_order_indicator);
  assert(wire[at + 398] == record->poss_retrans_flag);
  assert(wire[at + 399] == record->split_msg);
  assert(wire[at + 400] == record->liquidity_flag);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 401 + i] == record->delay_to_time[i]); }
}

/* what was read of Order Cancel Reject is what was written, byte for byte */
static void equal_order_cancel_reject(const OrderCancelReject *read, const OrderCancelReject *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 256; i++) { assert(read->text[i] == written->text[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->exec_id[i] == written->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->party_details_list_req_id[i] == written->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_epoch[i] == written->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_request_id[i] == written->order_request_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->location[i] == written->location[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->cxl_rej_reason[i] == written->cxl_rej_reason[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->delay_duration[i] == written->delay_duration[i]); }
  assert(read->manual_order_indicator == written->manual_order_indicator);
  assert(read->poss_retrans_flag == written->poss_retrans_flag);
  assert(read->split_msg == written->split_msg);
  assert(read->liquidity_flag == written->liquidity_flag);
  for (size_t i = 0; i < 8; i++) { assert(read->delay_to_time[i] == written->delay_to_time[i]); }
}

/* Order Cancel Reject: written and read back, then read and written back */
static void check_order_cancel_reject(void) {
  OrderCancelReject sent;
  OrderCancelReject got;
  uint8_t wire[409];
  uint8_t again[409];

  any_order_cancel_reject(&sent);
  assert(encode_order_cancel_reject(&sent, wire, 0) == 409);
  lies_order_cancel_reject(&sent, wire, 0);
  assert(decode_order_cancel_reject(&got, wire, 0) == 409);
  equal_order_cancel_reject(&got, &sent);

  for (size_t i = 0; i < 409; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_reject(&got, wire, 0) == 409);
  assert(encode_order_cancel_reject(&got, again, 0) == 409);
  for (size_t i = 0; i < 409; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Replace Reject: 409 bytes ---------------------------------- */

/* The Order Cancel Replace Reject message is issued upon receipt of a cancel replace request message that cannot be honored. */
typedef struct {
  uint8_t seq_num[4];                    /* bytes 0 to 3 */
  uint8_t uuid[8];                       /* bytes 4 to 11 */
  uint8_t text[256];                     /* bytes 12 to 267 */
  uint8_t exec_id[40];                   /* bytes 268 to 307 */
  uint8_t sender_id[20];                 /* bytes 308 to 327 */
  uint8_t cl_ord_id[20];                 /* bytes 328 to 347 */
  uint8_t party_details_list_req_id[8];  /* bytes 348 to 355 */
  uint8_t order_id[8];                   /* bytes 356 to 363 */
  uint8_t transact_time[8];              /* bytes 364 to 371 */
  uint8_t sending_time_epoch[8];         /* bytes 372 to 379 */
  uint8_t order_request_id[8];           /* bytes 380 to 387 */
  uint8_t location[5];                   /* bytes 388 to 392 */
  uint8_t cxl_rej_reason[2];             /* bytes 393 to 394 */
  uint8_t delay_duration[2];             /* bytes 395 to 396 */
  uint8_t manual_order_indicator;        /* byte 397 */
  uint8_t poss_retrans_flag;             /* byte 398 */
  uint8_t split_msg;                     /* byte 399 */
  uint8_t liquidity_flag;                /* byte 400 */
  uint8_t delay_to_time[8];              /* bytes 401 to 408 */
} OrderCancelReplaceReject;

/* any Order Cancel Replace Reject at all: every byte one the checker chooses */
static void any_order_cancel_replace_reject(OrderCancelReplaceReject *record) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 256; i++) { record->text[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->location[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->cxl_rej_reason[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = arbitrary(); }
  record->manual_order_indicator = arbitrary();
  record->poss_retrans_flag = arbitrary();
  record->split_msg = arbitrary();
  record->liquidity_flag = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = arbitrary(); }
}

/* Order Cancel Replace Reject to the wire: 409 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_replace_reject(const OrderCancelReplaceReject *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 256; i++) { wire[at++] = record->text[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->exec_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->sender_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->party_details_list_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_epoch[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_request_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->location[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->cxl_rej_reason[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->delay_duration[i]; }
  wire[at++] = record->manual_order_indicator;
  wire[at++] = record->poss_retrans_flag;
  wire[at++] = record->split_msg;
  wire[at++] = record->liquidity_flag;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->delay_to_time[i]; }

  return at;
}

/* Order Cancel Replace Reject off the wire: 409 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_replace_reject(OrderCancelReplaceReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 256; i++) { record->text[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->location[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->cxl_rej_reason[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = wire[at++]; }
  record->manual_order_indicator = wire[at++];
  record->poss_retrans_flag = wire[at++];
  record->split_msg = wire[at++];
  record->liquidity_flag = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Replace Reject lies on the wire at its own offset */
static void lies_order_cancel_replace_reject(const OrderCancelReplaceReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 256; i++) { assert(wire[at + 12 + i] == record->text[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 268 + i] == record->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 308 + i] == record->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 328 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 348 + i] == record->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 356 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 364 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 372 + i] == record->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 380 + i] == record->order_request_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 388 + i] == record->location[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 393 + i] == record->cxl_rej_reason[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 395 + i] == record->delay_duration[i]); }
  assert(wire[at + 397] == record->manual_order_indicator);
  assert(wire[at + 398] == record->poss_retrans_flag);
  assert(wire[at + 399] == record->split_msg);
  assert(wire[at + 400] == record->liquidity_flag);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 401 + i] == record->delay_to_time[i]); }
}

/* what was read of Order Cancel Replace Reject is what was written, byte for byte */
static void equal_order_cancel_replace_reject(const OrderCancelReplaceReject *read, const OrderCancelReplaceReject *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 256; i++) { assert(read->text[i] == written->text[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->exec_id[i] == written->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->party_details_list_req_id[i] == written->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_epoch[i] == written->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_request_id[i] == written->order_request_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->location[i] == written->location[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->cxl_rej_reason[i] == written->cxl_rej_reason[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->delay_duration[i] == written->delay_duration[i]); }
  assert(read->manual_order_indicator == written->manual_order_indicator);
  assert(read->poss_retrans_flag == written->poss_retrans_flag);
  assert(read->split_msg == written->split_msg);
  assert(read->liquidity_flag == written->liquidity_flag);
  for (size_t i = 0; i < 8; i++) { assert(read->delay_to_time[i] == written->delay_to_time[i]); }
}

/* Order Cancel Replace Reject: written and read back, then read and written back */
static void check_order_cancel_replace_reject(void) {
  OrderCancelReplaceReject sent;
  OrderCancelReplaceReject got;
  uint8_t wire[409];
  uint8_t again[409];

  any_order_cancel_replace_reject(&sent);
  assert(encode_order_cancel_replace_reject(&sent, wire, 0) == 409);
  lies_order_cancel_replace_reject(&sent, wire, 0);
  assert(decode_order_cancel_replace_reject(&got, wire, 0) == 409);
  equal_order_cancel_replace_reject(&got, &sent);

  for (size_t i = 0; i < 409; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_replace_reject(&got, wire, 0) == 409);
  assert(encode_order_cancel_replace_reject(&got, again, 0) == 409);
  for (size_t i = 0; i < 409; i++) { assert(again[i] == wire[i]); }
}

/* ---- Request For Quote Ack: 358 bytes ---------------------------------------- */

/* Request for Quote Acknowledgment message is used in response to a Request for Quote message to either accept it or reject it. */
typedef struct {
  uint8_t seq_num[4];                    /* bytes 0 to 3 */
  uint8_t uuid[8];                       /* bytes 4 to 11 */
  uint8_t text[256];                     /* bytes 12 to 267 */
  uint8_t sender_id[20];                 /* bytes 268 to 287 */
  uint8_t exchange_quote_req_id[17];     /* bytes 288 to 304 */
  uint8_t party_details_list_req_id[8];  /* bytes 305 to 312 */
  uint8_t request_time[8];               /* bytes 313 to 320 */
  uint8_t sending_time_epoch[8];         /* bytes 321 to 328 */
  uint8_t quote_req_id[8];               /* bytes 329 to 336 */
  uint8_t location[5];                   /* bytes 337 to 341 */
  uint8_t quote_reject_reason[2];        /* bytes 342 to 343 */
  uint8_t delay_duration[2];             /* bytes 344 to 345 */
  uint8_t quote_ack_status;              /* byte 346 */
  uint8_t manual_order_indicator;        /* byte 347 */
  uint8_t split_msg;                     /* byte 348 */
  uint8_t poss_retrans_flag;             /* byte 349 */
  uint8_t delay_to_time[8];              /* bytes 350 to 357 */
} RequestForQuoteAck;

/* any Request For Quote Ack at all: every byte one the checker chooses */
static void any_request_for_quote_ack(RequestForQuoteAck *record) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 256; i++) { record->text[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = arbitrary(); }
  for (size_t i = 0; i < 17; i++) { record->exchange_quote_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quote_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->location[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->quote_reject_reason[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = arbitrary(); }
  record->quote_ack_status = arbitrary();
  record->manual_order_indicator = arbitrary();
  record->split_msg = arbitrary();
  record->poss_retrans_flag = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = arbitrary(); }
}

/* Request For Quote Ack to the wire: 358 bytes from at, returning where the next byte goes */
static size_t encode_request_for_quote_ack(const RequestForQuoteAck *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 256; i++) { wire[at++] = record->text[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->sender_id[i]; }
  for (size_t i = 0; i < 17; i++) { wire[at++] = record->exchange_quote_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->party_details_list_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_epoch[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quote_req_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->location[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->quote_reject_reason[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->delay_duration[i]; }
  wire[at++] = record->quote_ack_status;
  wire[at++] = record->manual_order_indicator;
  wire[at++] = record->split_msg;
  wire[at++] = record->poss_retrans_flag;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->delay_to_time[i]; }

  return at;
}

/* Request For Quote Ack off the wire: 358 bytes from at, returning where the next byte lies */
static size_t decode_request_for_quote_ack(RequestForQuoteAck *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 256; i++) { record->text[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = wire[at++]; }
  for (size_t i = 0; i < 17; i++) { record->exchange_quote_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quote_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->location[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->quote_reject_reason[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->delay_duration[i] = wire[at++]; }
  record->quote_ack_status = wire[at++];
  record->manual_order_indicator = wire[at++];
  record->split_msg = wire[at++];
  record->poss_retrans_flag = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = wire[at++]; }

  return at;
}

/* every field of Request For Quote Ack lies on the wire at its own offset */
static void lies_request_for_quote_ack(const RequestForQuoteAck *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 256; i++) { assert(wire[at + 12 + i] == record->text[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 268 + i] == record->sender_id[i]); }
  for (size_t i = 0; i < 17; i++) { assert(wire[at + 288 + i] == record->exchange_quote_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 305 + i] == record->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 313 + i] == record->request_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 321 + i] == record->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 329 + i] == record->quote_req_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 337 + i] == record->location[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 342 + i] == record->quote_reject_reason[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 344 + i] == record->delay_duration[i]); }
  assert(wire[at + 346] == record->quote_ack_status);
  assert(wire[at + 347] == record->manual_order_indicator);
  assert(wire[at + 348] == record->split_msg);
  assert(wire[at + 349] == record->poss_retrans_flag);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 350 + i] == record->delay_to_time[i]); }
}

/* what was read of Request For Quote Ack is what was written, byte for byte */
static void equal_request_for_quote_ack(const RequestForQuoteAck *read, const RequestForQuoteAck *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 256; i++) { assert(read->text[i] == written->text[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
  for (size_t i = 0; i < 17; i++) { assert(read->exchange_quote_req_id[i] == written->exchange_quote_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->party_details_list_req_id[i] == written->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_time[i] == written->request_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_epoch[i] == written->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quote_req_id[i] == written->quote_req_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->location[i] == written->location[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->quote_reject_reason[i] == written->quote_reject_reason[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->delay_duration[i] == written->delay_duration[i]); }
  assert(read->quote_ack_status == written->quote_ack_status);
  assert(read->manual_order_indicator == written->manual_order_indicator);
  assert(read->split_msg == written->split_msg);
  assert(read->poss_retrans_flag == written->poss_retrans_flag);
  for (size_t i = 0; i < 8; i++) { assert(read->delay_to_time[i] == written->delay_to_time[i]); }
}

/* Request For Quote Ack: written and read back, then read and written back */
static void check_request_for_quote_ack(void) {
  RequestForQuoteAck sent;
  RequestForQuoteAck got;
  uint8_t wire[358];
  uint8_t again[358];

  any_request_for_quote_ack(&sent);
  assert(encode_request_for_quote_ack(&sent, wire, 0) == 358);
  lies_request_for_quote_ack(&sent, wire, 0);
  assert(decode_request_for_quote_ack(&got, wire, 0) == 358);
  equal_request_for_quote_ack(&got, &sent);

  for (size_t i = 0; i < 358; i++) { wire[i] = arbitrary(); }
  assert(decode_request_for_quote_ack(&got, wire, 0) == 358);
  assert(encode_request_for_quote_ack(&got, again, 0) == 358);
  for (size_t i = 0; i < 358; i++) { assert(again[i] == wire[i]); }
}

/* ---- Maturity Month Year: 5 bytes -------------------------------------------- */

/* SecurityDefinitionResponse */
typedef struct {
  uint8_t year[2];  /* bytes 0 to 1 */
  uint8_t month;    /* byte 2 */
  uint8_t day;      /* byte 3 */
  uint8_t week;     /* byte 4 */
} MaturityMonthYear;

/* any Maturity Month Year at all: every byte one the checker chooses */
static void any_maturity_month_year(MaturityMonthYear *record) {
  for (size_t i = 0; i < 2; i++) { record->year[i] = arbitrary(); }
  record->month = arbitrary();
  record->day = arbitrary();
  record->week = arbitrary();
}

/* Maturity Month Year to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_maturity_month_year(const MaturityMonthYear *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->year[i]; }
  wire[at++] = record->month;
  wire[at++] = record->day;
  wire[at++] = record->week;

  return at;
}

/* Maturity Month Year off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_maturity_month_year(MaturityMonthYear *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->year[i] = wire[at++]; }
  record->month = wire[at++];
  record->day = wire[at++];
  record->week = wire[at++];

  return at;
}

/* every field of Maturity Month Year lies on the wire at its own offset */
static void lies_maturity_month_year(const MaturityMonthYear *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->year[i]); }
  assert(wire[at + 2] == record->month);
  assert(wire[at + 3] == record->day);
  assert(wire[at + 4] == record->week);
}

/* what was read of Maturity Month Year is what was written, byte for byte */
static void equal_maturity_month_year(const MaturityMonthYear *read, const MaturityMonthYear *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->year[i] == written->year[i]); }
  assert(read->month == written->month);
  assert(read->day == written->day);
  assert(read->week == written->week);
}

/* Maturity Month Year: written and read back, then read and written back */
static void check_maturity_month_year(void) {
  MaturityMonthYear sent;
  MaturityMonthYear got;
  uint8_t wire[5];
  uint8_t again[5];

  any_maturity_month_year(&sent);
  assert(encode_maturity_month_year(&sent, wire, 0) == 5);
  lies_maturity_month_year(&sent, wire, 0);
  assert(decode_maturity_month_year(&got, wire, 0) == 5);
  equal_maturity_month_year(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_maturity_month_year(&got, wire, 0) == 5);
  assert(encode_maturity_month_year(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Leg Option Delta: 5 bytes ----------------------------------------------- */

/* Up to 26 legs (i.e., repeating groups) supported for UDS for options. Up to 40 legs (i.e., repeating groups) supported for UDS for futures. Will be set to 0 for REPO */
typedef struct {
  uint8_t mantissa_32[4];  /* bytes 0 to 3 */
  uint8_t exponent;        /* byte 4 */
} LegOptionDelta;

/* any Leg Option Delta at all: every byte one the checker chooses */
static void any_leg_option_delta(LegOptionDelta *record) {
  for (size_t i = 0; i < 4; i++) { record->mantissa_32[i] = arbitrary(); }
  record->exponent = arbitrary();
}

/* Leg Option Delta to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_leg_option_delta(const LegOptionDelta *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mantissa_32[i]; }
  wire[at++] = record->exponent;

  return at;
}

/* Leg Option Delta off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_leg_option_delta(LegOptionDelta *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->mantissa_32[i] = wire[at++]; }
  record->exponent = wire[at++];

  return at;
}

/* every field of Leg Option Delta lies on the wire at its own offset */
static void lies_leg_option_delta(const LegOptionDelta *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->mantissa_32[i]); }
  assert(wire[at + 4] == record->exponent);
}

/* what was read of Leg Option Delta is what was written, byte for byte */
static void equal_leg_option_delta(const LegOptionDelta *read, const LegOptionDelta *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->mantissa_32[i] == written->mantissa_32[i]); }
  assert(read->exponent == written->exponent);
}

/* Leg Option Delta: written and read back, then read and written back */
static void check_leg_option_delta(void) {
  LegOptionDelta sent;
  LegOptionDelta got;
  uint8_t wire[5];
  uint8_t again[5];

  any_leg_option_delta(&sent);
  assert(encode_leg_option_delta(&sent, wire, 0) == 5);
  lies_leg_option_delta(&sent, wire, 0);
  assert(decode_leg_option_delta(&got, wire, 0) == 5);
  equal_leg_option_delta(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_leg_option_delta(&got, wire, 0) == 5);
  assert(encode_leg_option_delta(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Report Pending Cancel: 219 bytes ------------------------------ */

/* ExecutionReportPendingCancel */
typedef struct {
  uint8_t seq_num[4];                    /* bytes 0 to 3 */
  uint8_t uuid[8];                       /* bytes 4 to 11 */
  uint8_t exec_id[40];                   /* bytes 12 to 51 */
  uint8_t sender_id[20];                 /* bytes 52 to 71 */
  uint8_t cl_ord_id[20];                 /* bytes 72 to 91 */
  uint8_t party_details_list_req_id[8];  /* bytes 92 to 99 */
  uint8_t order_id[8];                   /* bytes 100 to 107 */
  uint8_t price[8];                      /* bytes 108 to 115 */
  uint8_t transact_time[8];              /* bytes 116 to 123 */
  uint8_t sending_time_epoch[8];         /* bytes 124 to 131 */
  uint8_t order_request_id[8];           /* bytes 132 to 139 */
  uint8_t location[5];                   /* bytes 140 to 144 */
  uint8_t security_id[4];                /* bytes 145 to 148 */
  uint8_t order_qty[4];                  /* bytes 149 to 152 */
  uint8_t cum_qty[4];                    /* bytes 153 to 156 */
  uint8_t leaves_qty_optional[4];        /* bytes 157 to 160 */
  uint8_t min_qty[4];                    /* bytes 161 to 164 */
  uint8_t display_qty[4];                /* bytes 165 to 168 */
  uint8_t expire_date[2];                /* bytes 169 to 170 */
  uint8_t ord_type_optional;             /* byte 171 */
  uint8_t side;                          /* byte 172 */
  uint8_t time_in_force;                 /* byte 173 */
  uint8_t manual_order_indicator;        /* byte 174 */
  uint8_t poss_retrans_flag;             /* byte 175 */
  uint8_t split_msg;                     /* byte 176 */
  uint8_t liquidity_flag;                /* byte 177 */
  uint8_t delay_to_time[8];              /* bytes 178 to 185 */
  uint8_t discretion_price[8];           /* bytes 186 to 193 */
  uint8_t reservation_price[8];          /* bytes 194 to 201 */
  uint8_t priority_indicator;            /* byte 202 */
  uint8_t orig_order_user[8];            /* bytes 203 to 210 */
  uint8_t cancel_text[8];                /* bytes 211 to 218 */
} ExecutionReportPendingCancel;

/* any Execution Report Pending Cancel at all: every byte one the checker chooses */
static void any_execution_report_pending_cancel(ExecutionReportPendingCancel *record) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->location[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cum_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = arbitrary(); }
  record->ord_type_optional = arbitrary();
  record->side = arbitrary();
  record->time_in_force = arbitrary();
  record->manual_order_indicator = arbitrary();
  record->poss_retrans_flag = arbitrary();
  record->split_msg = arbitrary();
  record->liquidity_flag = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reservation_price[i] = arbitrary(); }
  record->priority_indicator = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->orig_order_user[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cancel_text[i] = arbitrary(); }
}

/* Execution Report Pending Cancel to the wire: 219 bytes from at, returning where the next byte goes */
static size_t encode_execution_report_pending_cancel(const ExecutionReportPendingCancel *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->exec_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->sender_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->party_details_list_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_epoch[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_request_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->location[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cum_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_qty_optional[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expire_date[i]; }
  wire[at++] = record->ord_type_optional;
  wire[at++] = record->side;
  wire[at++] = record->time_in_force;
  wire[at++] = record->manual_order_indicator;
  wire[at++] = record->poss_retrans_flag;
  wire[at++] = record->split_msg;
  wire[at++] = record->liquidity_flag;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->delay_to_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->discretion_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reservation_price[i]; }
  wire[at++] = record->priority_indicator;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_order_user[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cancel_text[i]; }

  return at;
}

/* Execution Report Pending Cancel off the wire: 219 bytes from at, returning where the next byte lies */
static size_t decode_execution_report_pending_cancel(ExecutionReportPendingCancel *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->location[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cum_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = wire[at++]; }
  record->ord_type_optional = wire[at++];
  record->side = wire[at++];
  record->time_in_force = wire[at++];
  record->manual_order_indicator = wire[at++];
  record->poss_retrans_flag = wire[at++];
  record->split_msg = wire[at++];
  record->liquidity_flag = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reservation_price[i] = wire[at++]; }
  record->priority_indicator = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->orig_order_user[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cancel_text[i] = wire[at++]; }

  return at;
}

/* every field of Execution Report Pending Cancel lies on the wire at its own offset */
static void lies_execution_report_pending_cancel(const ExecutionReportPendingCancel *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 12 + i] == record->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 52 + i] == record->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 72 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 92 + i] == record->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 100 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 108 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 116 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 124 + i] == record->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 132 + i] == record->order_request_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 140 + i] == record->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 145 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 149 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 153 + i] == record->cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 157 + i] == record->leaves_qty_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 161 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 165 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 169 + i] == record->expire_date[i]); }
  assert(wire[at + 171] == record->ord_type_optional);
  assert(wire[at + 172] == record->side);
  assert(wire[at + 173] == record->time_in_force);
  assert(wire[at + 174] == record->manual_order_indicator);
  assert(wire[at + 175] == record->poss_retrans_flag);
  assert(wire[at + 176] == record->split_msg);
  assert(wire[at + 177] == record->liquidity_flag);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 178 + i] == record->delay_to_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 186 + i] == record->discretion_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 194 + i] == record->reservation_price[i]); }
  assert(wire[at + 202] == record->priority_indicator);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 203 + i] == record->orig_order_user[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 211 + i] == record->cancel_text[i]); }
}

/* what was read of Execution Report Pending Cancel is what was written, byte for byte */
static void equal_execution_report_pending_cancel(const ExecutionReportPendingCancel *read, const ExecutionReportPendingCancel *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->exec_id[i] == written->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->party_details_list_req_id[i] == written->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_epoch[i] == written->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_request_id[i] == written->order_request_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->location[i] == written->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cum_qty[i] == written->cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_qty_optional[i] == written->leaves_qty_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expire_date[i] == written->expire_date[i]); }
  assert(read->ord_type_optional == written->ord_type_optional);
  assert(read->side == written->side);
  assert(read->time_in_force == written->time_in_force);
  assert(read->manual_order_indicator == written->manual_order_indicator);
  assert(read->poss_retrans_flag == written->poss_retrans_flag);
  assert(read->split_msg == written->split_msg);
  assert(read->liquidity_flag == written->liquidity_flag);
  for (size_t i = 0; i < 8; i++) { assert(read->delay_to_time[i] == written->delay_to_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->discretion_price[i] == written->discretion_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reservation_price[i] == written->reservation_price[i]); }
  assert(read->priority_indicator == written->priority_indicator);
  for (size_t i = 0; i < 8; i++) { assert(read->orig_order_user[i] == written->orig_order_user[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cancel_text[i] == written->cancel_text[i]); }
}

/* Execution Report Pending Cancel: written and read back, then read and written back */
static void check_execution_report_pending_cancel(void) {
  ExecutionReportPendingCancel sent;
  ExecutionReportPendingCancel got;
  uint8_t wire[219];
  uint8_t again[219];

  any_execution_report_pending_cancel(&sent);
  assert(encode_execution_report_pending_cancel(&sent, wire, 0) == 219);
  lies_execution_report_pending_cancel(&sent, wire, 0);
  assert(decode_execution_report_pending_cancel(&got, wire, 0) == 219);
  equal_execution_report_pending_cancel(&got, &sent);

  for (size_t i = 0; i < 219; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_report_pending_cancel(&got, wire, 0) == 219);
  assert(encode_execution_report_pending_cancel(&got, again, 0) == 219);
  for (size_t i = 0; i < 219; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Report Pending Replace: 196 bytes ----------------------------- */

/* ExecutionReportPendingReplace */
typedef struct {
  uint8_t seq_num[4];                    /* bytes 0 to 3 */
  uint8_t uuid[8];                       /* bytes 4 to 11 */
  uint8_t exec_id[40];                   /* bytes 12 to 51 */
  uint8_t sender_id[20];                 /* bytes 52 to 71 */
  uint8_t cl_ord_id[20];                 /* bytes 72 to 91 */
  uint8_t party_details_list_req_id[8];  /* bytes 92 to 99 */
  uint8_t order_id[8];                   /* bytes 100 to 107 */
  uint8_t price[8];                      /* bytes 108 to 115 */
  uint8_t transact_time[8];              /* bytes 116 to 123 */
  uint8_t sending_time_epoch[8];         /* bytes 124 to 131 */
  uint8_t order_request_id[8];           /* bytes 132 to 139 */
  uint8_t location[5];                   /* bytes 140 to 144 */
  uint8_t security_id[4];                /* bytes 145 to 148 */
  uint8_t order_qty[4];                  /* bytes 149 to 152 */
  uint8_t cum_qty[4];                    /* bytes 153 to 156 */
  uint8_t leaves[4];                     /* bytes 157 to 160 */
  uint8_t min_qty[4];                    /* bytes 161 to 164 */
  uint8_t display_qty[4];                /* bytes 165 to 168 */
  uint8_t expire_date[2];                /* bytes 169 to 170 */
  uint8_t ord_type_optional;             /* byte 171 */
  uint8_t side;                          /* byte 172 */
  uint8_t time_in_force;                 /* byte 173 */
  uint8_t manual_order_indicator;        /* byte 174 */
  uint8_t poss_retrans_flag;             /* byte 175 */
  uint8_t split_msg;                     /* byte 176 */
  uint8_t liquidity_flag;                /* byte 177 */
  uint8_t short_sale_type;               /* byte 178 */
  uint8_t delay_to_time[8];              /* bytes 179 to 186 */
  uint8_t discretion_price[8];           /* bytes 187 to 194 */
  uint8_t priority_indicator;            /* byte 195 */
} ExecutionReportPendingReplace;

/* any Execution Report Pending Replace at all: every byte one the checker chooses */
static void any_execution_report_pending_replace(ExecutionReportPendingReplace *record) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->location[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cum_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = arbitrary(); }
  record->ord_type_optional = arbitrary();
  record->side = arbitrary();
  record->time_in_force = arbitrary();
  record->manual_order_indicator = arbitrary();
  record->poss_retrans_flag = arbitrary();
  record->split_msg = arbitrary();
  record->liquidity_flag = arbitrary();
  record->short_sale_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = arbitrary(); }
  record->priority_indicator = arbitrary();
}

/* Execution Report Pending Replace to the wire: 196 bytes from at, returning where the next byte goes */
static size_t encode_execution_report_pending_replace(const ExecutionReportPendingReplace *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->exec_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->sender_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->party_details_list_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_epoch[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_request_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->location[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cum_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expire_date[i]; }
  wire[at++] = record->ord_type_optional;
  wire[at++] = record->side;
  wire[at++] = record->time_in_force;
  wire[at++] = record->manual_order_indicator;
  wire[at++] = record->poss_retrans_flag;
  wire[at++] = record->split_msg;
  wire[at++] = record->liquidity_flag;
  wire[at++] = record->short_sale_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->delay_to_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->discretion_price[i]; }
  wire[at++] = record->priority_indicator;

  return at;
}

/* Execution Report Pending Replace off the wire: 196 bytes from at, returning where the next byte lies */
static size_t decode_execution_report_pending_replace(ExecutionReportPendingReplace *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->exec_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->sender_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->party_details_list_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_epoch[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_request_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->location[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cum_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expire_date[i] = wire[at++]; }
  record->ord_type_optional = wire[at++];
  record->side = wire[at++];
  record->time_in_force = wire[at++];
  record->manual_order_indicator = wire[at++];
  record->poss_retrans_flag = wire[at++];
  record->split_msg = wire[at++];
  record->liquidity_flag = wire[at++];
  record->short_sale_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->delay_to_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->discretion_price[i] = wire[at++]; }
  record->priority_indicator = wire[at++];

  return at;
}

/* every field of Execution Report Pending Replace lies on the wire at its own offset */
static void lies_execution_report_pending_replace(const ExecutionReportPendingReplace *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 12 + i] == record->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 52 + i] == record->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 72 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 92 + i] == record->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 100 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 108 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 116 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 124 + i] == record->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 132 + i] == record->order_request_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 140 + i] == record->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 145 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 149 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 153 + i] == record->cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 157 + i] == record->leaves[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 161 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 165 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 169 + i] == record->expire_date[i]); }
  assert(wire[at + 171] == record->ord_type_optional);
  assert(wire[at + 172] == record->side);
  assert(wire[at + 173] == record->time_in_force);
  assert(wire[at + 174] == record->manual_order_indicator);
  assert(wire[at + 175] == record->poss_retrans_flag);
  assert(wire[at + 176] == record->split_msg);
  assert(wire[at + 177] == record->liquidity_flag);
  assert(wire[at + 178] == record->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 179 + i] == record->delay_to_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 187 + i] == record->discretion_price[i]); }
  assert(wire[at + 195] == record->priority_indicator);
}

/* what was read of Execution Report Pending Replace is what was written, byte for byte */
static void equal_execution_report_pending_replace(const ExecutionReportPendingReplace *read, const ExecutionReportPendingReplace *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->exec_id[i] == written->exec_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->party_details_list_req_id[i] == written->party_details_list_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_epoch[i] == written->sending_time_epoch[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_request_id[i] == written->order_request_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->location[i] == written->location[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cum_qty[i] == written->cum_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves[i] == written->leaves[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expire_date[i] == written->expire_date[i]); }
  assert(read->ord_type_optional == written->ord_type_optional);
  assert(read->side == written->side);
  assert(read->time_in_force == written->time_in_force);
  assert(read->manual_order_indicator == written->manual_order_indicator);
  assert(read->poss_retrans_flag == written->poss_retrans_flag);
  assert(read->split_msg == written->split_msg);
  assert(read->liquidity_flag == written->liquidity_flag);
  assert(read->short_sale_type == written->short_sale_type);
  for (size_t i = 0; i < 8; i++) { assert(read->delay_to_time[i] == written->delay_to_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->discretion_price[i] == written->discretion_price[i]); }
  assert(read->priority_indicator == written->priority_indicator);
}

/* Execution Report Pending Replace: written and read back, then read and written back */
static void check_execution_report_pending_replace(void) {
  ExecutionReportPendingReplace sent;
  ExecutionReportPendingReplace got;
  uint8_t wire[196];
  uint8_t again[196];

  any_execution_report_pending_replace(&sent);
  assert(encode_execution_report_pending_replace(&sent, wire, 0) == 196);
  lies_execution_report_pending_replace(&sent, wire, 0);
  assert(decode_execution_report_pending_replace(&got, wire, 0) == 196);
  equal_execution_report_pending_replace(&got, &sent);

  for (size_t i = 0; i < 196; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_report_pending_replace(&got, wire, 0) == 196);
  assert(encode_execution_report_pending_replace(&got, again, 0) == 196);
  for (size_t i = 0; i < 196; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_simple_open_framing_header();
  check_message_header();
  check_negotiation_reject();
  check_establishment_ack();
  check_establishment_reject();
  check_sequence();
  check_terminate();
  check_retransmission();
  check_retransmit_reject();
  check_not_applied();
  check_group_size();
  check_business_reject();
  check_execution_report_new();
  check_execution_report_reject();
  check_execution_report_elimination();
  check_calculated_ccy_last_qty();
  check_gross_trade_amt();
  check_contra_gross_trade_amt();
  check_contra_calculated_ccy_last_qty();
  check_volatility();
  check_option_delta();
  check_time_to_expiration();
  check_risk_free_rate();
  check_execution_report_modify();
  check_execution_report_status();
  check_execution_report_cancel();
  check_order_cancel_reject();
  check_order_cancel_replace_reject();
  check_request_for_quote_ack();
  check_maturity_month_year();
  check_leg_option_delta();
  check_execution_report_pending_cancel();
  check_execution_report_pending_replace();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
