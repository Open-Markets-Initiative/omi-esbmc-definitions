// lseg/ndfmatching/marketdata/NdfMatching_MarketData_v1_6.c
/*
 * London Stock Exchange Market Data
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

/* ---- Sof Header: 6 bytes ----------------------------------------------------- */

/* Simple Open Framing Header */
typedef struct {
  uint8_t message_length[4];  /* bytes 0 to 3 */
  uint8_t encoding_type[2];   /* bytes 4 to 5 */
} SofHeader;

/* any Sof Header at all: every byte one the checker chooses */
static void any_sof_header(SofHeader *record) {
  for (size_t i = 0; i < 4; i++) { record->message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->encoding_type[i] = arbitrary(); }
}

/* Sof Header to the wire: 6 bytes from at, returning where the next byte goes */
static size_t encode_sof_header(const SofHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->message_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->encoding_type[i]; }

  return at;
}

/* Sof Header off the wire: 6 bytes from at, returning where the next byte lies */
static size_t decode_sof_header(SofHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->encoding_type[i] = wire[at++]; }

  return at;
}

/* every field of Sof Header lies on the wire at its own offset */
static void lies_sof_header(const SofHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->encoding_type[i]); }
}

/* what was read of Sof Header is what was written, byte for byte */
static void equal_sof_header(const SofHeader *read, const SofHeader *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->message_length[i] == written->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->encoding_type[i] == written->encoding_type[i]); }
}

/* Sof Header: written and read back, then read and written back */
static void check_sof_header(void) {
  SofHeader sent;
  SofHeader got;
  uint8_t wire[6];
  uint8_t again[6];

  any_sof_header(&sent);
  assert(encode_sof_header(&sent, wire, 0) == 6);
  lies_sof_header(&sent, wire, 0);
  assert(decode_sof_header(&got, wire, 0) == 6);
  equal_sof_header(&got, &sent);

  for (size_t i = 0; i < 6; i++) { wire[i] = arbitrary(); }
  assert(decode_sof_header(&got, wire, 0) == 6);
  assert(encode_sof_header(&got, again, 0) == 6);
  for (size_t i = 0; i < 6; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sbe Header: 12 bytes ---------------------------------------------------- */

/* Simple Binary Encoding Header */
typedef struct {
  uint8_t block_length[2];         /* bytes 0 to 1 */
  uint8_t template_id[2];          /* bytes 2 to 3 */
  uint8_t schema_id[2];            /* bytes 4 to 5 */
  uint8_t version[2];              /* bytes 6 to 7 */
  uint8_t num_groups[2];           /* bytes 8 to 9 */
  uint8_t num_var_data_fields[2];  /* bytes 10 to 11 */
} SbeHeader;

/* any Sbe Header at all: every byte one the checker chooses */
static void any_sbe_header(SbeHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->num_groups[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->num_var_data_fields[i] = arbitrary(); }
}

/* Sbe Header to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_sbe_header(const SbeHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->template_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->schema_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->num_groups[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->num_var_data_fields[i]; }

  return at;
}

/* Sbe Header off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_sbe_header(SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->num_groups[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->num_var_data_fields[i] = wire[at++]; }

  return at;
}

/* every field of Sbe Header lies on the wire at its own offset */
static void lies_sbe_header(const SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->version[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->num_groups[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->num_var_data_fields[i]); }
}

/* what was read of Sbe Header is what was written, byte for byte */
static void equal_sbe_header(const SbeHeader *read, const SbeHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->template_id[i] == written->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->schema_id[i] == written->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->num_groups[i] == written->num_groups[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->num_var_data_fields[i] == written->num_var_data_fields[i]); }
}

/* Sbe Header: written and read back, then read and written back */
static void check_sbe_header(void) {
  SbeHeader sent;
  SbeHeader got;
  uint8_t wire[12];
  uint8_t again[12];

  any_sbe_header(&sent);
  assert(encode_sbe_header(&sent, wire, 0) == 12);
  lies_sbe_header(&sent, wire, 0);
  assert(decode_sbe_header(&got, wire, 0) == 12);
  equal_sbe_header(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_sbe_header(&got, wire, 0) == 12);
  assert(encode_sbe_header(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Credentials: 41 bytes --------------------------------------------------- */

/* NegotiateMessage */
typedef struct {
  uint8_t user_name[11];     /* bytes 0 to 10 */
  uint8_t password[15];      /* bytes 11 to 25 */
  uint8_t new_password[15];  /* bytes 26 to 40 */
} Credentials;

/* any Credentials at all: every byte one the checker chooses */
static void any_credentials(Credentials *record) {
  for (size_t i = 0; i < 11; i++) { record->user_name[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->password[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->new_password[i] = arbitrary(); }
}

/* Credentials to the wire: 41 bytes from at, returning where the next byte goes */
static size_t encode_credentials(const Credentials *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->user_name[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->password[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->new_password[i]; }

  return at;
}

/* Credentials off the wire: 41 bytes from at, returning where the next byte lies */
static size_t decode_credentials(Credentials *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 11; i++) { record->user_name[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->password[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->new_password[i] = wire[at++]; }

  return at;
}

/* every field of Credentials lies on the wire at its own offset */
static void lies_credentials(const Credentials *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 0 + i] == record->user_name[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 11 + i] == record->password[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 26 + i] == record->new_password[i]); }
}

/* what was read of Credentials is what was written, byte for byte */
static void equal_credentials(const Credentials *read, const Credentials *written) {
  for (size_t i = 0; i < 11; i++) { assert(read->user_name[i] == written->user_name[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->password[i] == written->password[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->new_password[i] == written->new_password[i]); }
}

/* Credentials: written and read back, then read and written back */
static void check_credentials(void) {
  Credentials sent;
  Credentials got;
  uint8_t wire[41];
  uint8_t again[41];

  any_credentials(&sent);
  assert(encode_credentials(&sent, wire, 0) == 41);
  lies_credentials(&sent, wire, 0);
  assert(decode_credentials(&got, wire, 0) == 41);
  equal_credentials(&got, &sent);

  for (size_t i = 0; i < 41; i++) { wire[i] = arbitrary(); }
  assert(decode_credentials(&got, wire, 0) == 41);
  assert(encode_credentials(&got, again, 0) == 41);
  for (size_t i = 0; i < 41; i++) { assert(again[i] == wire[i]); }
}

/* ---- Negotiate Message: 71 bytes --------------------------------------------- */

/* NegotiateMessage */
typedef struct {
  uint8_t message_type;     /* byte 0 */
  uint8_t session_id[20];   /* bytes 1 to 20 */
  uint8_t timestamp[8];     /* bytes 21 to 28 */
  uint8_t flow;             /* byte 29 */
  Credentials credentials;  /* bytes 30 to 70 */
} NegotiateMessage;

/* any Negotiate Message at all: every byte one the checker chooses */
static void any_negotiate_message(NegotiateMessage *record) {
  record->message_type = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->session_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->flow = arbitrary();
  any_credentials(&record->credentials);
}

/* Negotiate Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_negotiate_message(const NegotiateMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_type;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->session_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->flow;
  at = encode_credentials(&record->credentials, wire, at);

  return at;
}

/* Negotiate Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_negotiate_message(NegotiateMessage *record, const uint8_t *wire, size_t at) {
  record->message_type = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->session_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->flow = wire[at++];
  at = decode_credentials(&record->credentials, wire, at);

  return at;
}

/* every field of Negotiate Message lies on the wire at its own offset */
static void lies_negotiate_message(const NegotiateMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_type);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 1 + i] == record->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->timestamp[i]); }
  assert(wire[at + 29] == record->flow);
  lies_credentials(&record->credentials, wire, at + 30);
}

/* what was read of Negotiate Message is what was written, byte for byte */
static void equal_negotiate_message(const NegotiateMessage *read, const NegotiateMessage *written) {
  assert(read->message_type == written->message_type);
  for (size_t i = 0; i < 20; i++) { assert(read->session_id[i] == written->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->flow == written->flow);
  equal_credentials(&read->credentials, &written->credentials);
}

/* Negotiate Message: written and read back, then read and written back */
static void check_negotiate_message(void) {
  NegotiateMessage sent;
  NegotiateMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_negotiate_message(&sent);
  assert(encode_negotiate_message(&sent, wire, 0) == 71);
  lies_negotiate_message(&sent, wire, 0);
  assert(decode_negotiate_message(&got, wire, 0) == 71);
  equal_negotiate_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_negotiate_message(&got, wire, 0) == 71);
  assert(encode_negotiate_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Establish Message: 33 bytes --------------------------------------------- */

/* EstablishMessage */
typedef struct {
  uint8_t message_type;            /* byte 0 */
  uint8_t session_id[20];          /* bytes 1 to 20 */
  uint8_t timestamp[8];            /* bytes 21 to 28 */
  uint8_t keep_alive_interval[4];  /* bytes 29 to 32 */
} EstablishMessage;

/* any Establish Message at all: every byte one the checker chooses */
static void any_establish_message(EstablishMessage *record) {
  record->message_type = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->session_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->keep_alive_interval[i] = arbitrary(); }
}

/* Establish Message to the wire: 33 bytes from at, returning where the next byte goes */
static size_t encode_establish_message(const EstablishMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_type;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->session_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->keep_alive_interval[i]; }

  return at;
}

/* Establish Message off the wire: 33 bytes from at, returning where the next byte lies */
static size_t decode_establish_message(EstablishMessage *record, const uint8_t *wire, size_t at) {
  record->message_type = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->session_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->keep_alive_interval[i] = wire[at++]; }

  return at;
}

/* every field of Establish Message lies on the wire at its own offset */
static void lies_establish_message(const EstablishMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_type);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 1 + i] == record->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->keep_alive_interval[i]); }
}

/* what was read of Establish Message is what was written, byte for byte */
static void equal_establish_message(const EstablishMessage *read, const EstablishMessage *written) {
  assert(read->message_type == written->message_type);
  for (size_t i = 0; i < 20; i++) { assert(read->session_id[i] == written->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->keep_alive_interval[i] == written->keep_alive_interval[i]); }
}

/* Establish Message: written and read back, then read and written back */
static void check_establish_message(void) {
  EstablishMessage sent;
  EstablishMessage got;
  uint8_t wire[33];
  uint8_t again[33];

  any_establish_message(&sent);
  assert(encode_establish_message(&sent, wire, 0) == 33);
  lies_establish_message(&sent, wire, 0);
  assert(decode_establish_message(&got, wire, 0) == 33);
  equal_establish_message(&got, &sent);

  for (size_t i = 0; i < 33; i++) { wire[i] = arbitrary(); }
  assert(decode_establish_message(&got, wire, 0) == 33);
  assert(encode_establish_message(&got, again, 0) == 33);
  for (size_t i = 0; i < 33; i++) { assert(again[i] == wire[i]); }
}

/* ---- Heartbeat Message: 1 byte ----------------------------------------------- */

/* HeartbeatMessage */
typedef struct {
  uint8_t message_type;  /* byte 0 */
} HeartbeatMessage;

/* any Heartbeat Message at all: every byte one the checker chooses */
static void any_heartbeat_message(HeartbeatMessage *record) {
  record->message_type = arbitrary();
}

/* Heartbeat Message to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_heartbeat_message(const HeartbeatMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_type;

  return at;
}

/* Heartbeat Message off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_heartbeat_message(HeartbeatMessage *record, const uint8_t *wire, size_t at) {
  record->message_type = wire[at++];

  return at;
}

/* every field of Heartbeat Message lies on the wire at its own offset */
static void lies_heartbeat_message(const HeartbeatMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_type);
}

/* what was read of Heartbeat Message is what was written, byte for byte */
static void equal_heartbeat_message(const HeartbeatMessage *read, const HeartbeatMessage *written) {
  assert(read->message_type == written->message_type);
}

/* Heartbeat Message: written and read back, then read and written back */
static void check_heartbeat_message(void) {
  HeartbeatMessage sent;
  HeartbeatMessage got;
  uint8_t wire[1];
  uint8_t again[1];

  any_heartbeat_message(&sent);
  assert(encode_heartbeat_message(&sent, wire, 0) == 1);
  lies_heartbeat_message(&sent, wire, 0);
  assert(decode_heartbeat_message(&got, wire, 0) == 1);
  equal_heartbeat_message(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_heartbeat_message(&got, wire, 0) == 1);
  assert(encode_heartbeat_message(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- Classification: 2 bytes ------------------------------------------------- */

/* TopicMessage */
typedef struct {
  uint8_t md_partition_id;  /* byte 0 */
  uint8_t md_instance_id;   /* byte 1 */
} Classification;

/* any Classification at all: every byte one the checker chooses */
static void any_classification(Classification *record) {
  record->md_partition_id = arbitrary();
  record->md_instance_id = arbitrary();
}

/* Classification to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_classification(const Classification *record, uint8_t *wire, size_t at) {
  wire[at++] = record->md_partition_id;
  wire[at++] = record->md_instance_id;

  return at;
}

/* Classification off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_classification(Classification *record, const uint8_t *wire, size_t at) {
  record->md_partition_id = wire[at++];
  record->md_instance_id = wire[at++];

  return at;
}

/* every field of Classification lies on the wire at its own offset */
static void lies_classification(const Classification *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->md_partition_id);
  assert(wire[at + 1] == record->md_instance_id);
}

/* what was read of Classification is what was written, byte for byte */
static void equal_classification(const Classification *read, const Classification *written) {
  assert(read->md_partition_id == written->md_partition_id);
  assert(read->md_instance_id == written->md_instance_id);
}

/* Classification: written and read back, then read and written back */
static void check_classification(void) {
  Classification sent;
  Classification got;
  uint8_t wire[2];
  uint8_t again[2];

  any_classification(&sent);
  assert(encode_classification(&sent, wire, 0) == 2);
  lies_classification(&sent, wire, 0);
  assert(decode_classification(&got, wire, 0) == 2);
  equal_classification(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_classification(&got, wire, 0) == 2);
  assert(encode_classification(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Topic Message: 24 bytes ------------------------------------------------- */

/* TopicMessage */
typedef struct {
  uint8_t message_type;           /* byte 0 */
  uint8_t session_id[20];         /* bytes 1 to 20 */
  uint8_t flow;                   /* byte 21 */
  Classification classification;  /* bytes 22 to 23 */
} TopicMessage;

/* any Topic Message at all: every byte one the checker chooses */
static void any_topic_message(TopicMessage *record) {
  record->message_type = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->session_id[i] = arbitrary(); }
  record->flow = arbitrary();
  any_classification(&record->classification);
}

/* Topic Message to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_topic_message(const TopicMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_type;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->session_id[i]; }
  wire[at++] = record->flow;
  at = encode_classification(&record->classification, wire, at);

  return at;
}

/* Topic Message off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_topic_message(TopicMessage *record, const uint8_t *wire, size_t at) {
  record->message_type = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->session_id[i] = wire[at++]; }
  record->flow = wire[at++];
  at = decode_classification(&record->classification, wire, at);

  return at;
}

/* every field of Topic Message lies on the wire at its own offset */
static void lies_topic_message(const TopicMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_type);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 1 + i] == record->session_id[i]); }
  assert(wire[at + 21] == record->flow);
  lies_classification(&record->classification, wire, at + 22);
}

/* what was read of Topic Message is what was written, byte for byte */
static void equal_topic_message(const TopicMessage *read, const TopicMessage *written) {
  assert(read->message_type == written->message_type);
  for (size_t i = 0; i < 20; i++) { assert(read->session_id[i] == written->session_id[i]); }
  assert(read->flow == written->flow);
  equal_classification(&read->classification, &written->classification);
}

/* Topic Message: written and read back, then read and written back */
static void check_topic_message(void) {
  TopicMessage sent;
  TopicMessage got;
  uint8_t wire[24];
  uint8_t again[24];

  any_topic_message(&sent);
  assert(encode_topic_message(&sent, wire, 0) == 24);
  lies_topic_message(&sent, wire, 0);
  assert(decode_topic_message(&got, wire, 0) == 24);
  equal_topic_message(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_topic_message(&got, wire, 0) == 24);
  assert(encode_topic_message(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Context Message: 29 bytes ----------------------------------------------- */

/* ContextMessage */
typedef struct {
  uint8_t message_type;    /* byte 0 */
  uint8_t session_id[20];  /* bytes 1 to 20 */
  uint8_t next_seq_no[8];  /* bytes 21 to 28 */
} ContextMessage;

/* any Context Message at all: every byte one the checker chooses */
static void any_context_message(ContextMessage *record) {
  record->message_type = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->session_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->next_seq_no[i] = arbitrary(); }
}

/* Context Message to the wire: 29 bytes from at, returning where the next byte goes */
static size_t encode_context_message(const ContextMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_type;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->session_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->next_seq_no[i]; }

  return at;
}

/* Context Message off the wire: 29 bytes from at, returning where the next byte lies */
static size_t decode_context_message(ContextMessage *record, const uint8_t *wire, size_t at) {
  record->message_type = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->session_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->next_seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Context Message lies on the wire at its own offset */
static void lies_context_message(const ContextMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_type);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 1 + i] == record->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->next_seq_no[i]); }
}

/* what was read of Context Message is what was written, byte for byte */
static void equal_context_message(const ContextMessage *read, const ContextMessage *written) {
  assert(read->message_type == written->message_type);
  for (size_t i = 0; i < 20; i++) { assert(read->session_id[i] == written->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->next_seq_no[i] == written->next_seq_no[i]); }
}

/* Context Message: written and read back, then read and written back */
static void check_context_message(void) {
  ContextMessage sent;
  ContextMessage got;
  uint8_t wire[29];
  uint8_t again[29];

  any_context_message(&sent);
  assert(encode_context_message(&sent, wire, 0) == 29);
  lies_context_message(&sent, wire, 0);
  assert(decode_context_message(&got, wire, 0) == 29);
  equal_context_message(&got, &sent);

  for (size_t i = 0; i < 29; i++) { wire[i] = arbitrary(); }
  assert(decode_context_message(&got, wire, 0) == 29);
  assert(encode_context_message(&got, again, 0) == 29);
  for (size_t i = 0; i < 29; i++) { assert(again[i] == wire[i]); }
}

/* ---- Finished Sending Message: 29 bytes -------------------------------------- */

/* FinishedSendingMessage */
typedef struct {
  uint8_t message_type;    /* byte 0 */
  uint8_t session_id[20];  /* bytes 1 to 20 */
  uint8_t last_seq_no[8];  /* bytes 21 to 28 */
} FinishedSendingMessage;

/* any Finished Sending Message at all: every byte one the checker chooses */
static void any_finished_sending_message(FinishedSendingMessage *record) {
  record->message_type = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->session_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_seq_no[i] = arbitrary(); }
}

/* Finished Sending Message to the wire: 29 bytes from at, returning where the next byte goes */
static size_t encode_finished_sending_message(const FinishedSendingMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_type;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->session_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_seq_no[i]; }

  return at;
}

/* Finished Sending Message off the wire: 29 bytes from at, returning where the next byte lies */
static size_t decode_finished_sending_message(FinishedSendingMessage *record, const uint8_t *wire, size_t at) {
  record->message_type = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->session_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Finished Sending Message lies on the wire at its own offset */
static void lies_finished_sending_message(const FinishedSendingMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_type);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 1 + i] == record->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->last_seq_no[i]); }
}

/* what was read of Finished Sending Message is what was written, byte for byte */
static void equal_finished_sending_message(const FinishedSendingMessage *read, const FinishedSendingMessage *written) {
  assert(read->message_type == written->message_type);
  for (size_t i = 0; i < 20; i++) { assert(read->session_id[i] == written->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_seq_no[i] == written->last_seq_no[i]); }
}

/* Finished Sending Message: written and read back, then read and written back */
static void check_finished_sending_message(void) {
  FinishedSendingMessage sent;
  FinishedSendingMessage got;
  uint8_t wire[29];
  uint8_t again[29];

  any_finished_sending_message(&sent);
  assert(encode_finished_sending_message(&sent, wire, 0) == 29);
  lies_finished_sending_message(&sent, wire, 0);
  assert(decode_finished_sending_message(&got, wire, 0) == 29);
  equal_finished_sending_message(&got, &sent);

  for (size_t i = 0; i < 29; i++) { wire[i] = arbitrary(); }
  assert(decode_finished_sending_message(&got, wire, 0) == 29);
  assert(encode_finished_sending_message(&got, again, 0) == 29);
  for (size_t i = 0; i < 29; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Definition Request Message: 10 bytes --------------------------- */

/* SecurityDefinitionRequestMessage */
typedef struct {
  uint8_t security_req_id[8];                                                /* bytes 0 to 7 */
  uint8_t subscription_request_type_subscription_request_type_enum_sec_def;  /* byte 8 */
  uint8_t security_request_type;                                             /* byte 9 */
} SecurityDefinitionRequestMessage;

/* any Security Definition Request Message at all: every byte one the checker chooses */
static void any_security_definition_request_message(SecurityDefinitionRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_req_id[i] = arbitrary(); }
  record->subscription_request_type_subscription_request_type_enum_sec_def = arbitrary();
  record->security_request_type = arbitrary();
}

/* Security Definition Request Message to the wire: 10 bytes from at, returning where the next byte goes */
static size_t encode_security_definition_request_message(const SecurityDefinitionRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_req_id[i]; }
  wire[at++] = record->subscription_request_type_subscription_request_type_enum_sec_def;
  wire[at++] = record->security_request_type;

  return at;
}

/* Security Definition Request Message off the wire: 10 bytes from at, returning where the next byte lies */
static size_t decode_security_definition_request_message(SecurityDefinitionRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_req_id[i] = wire[at++]; }
  record->subscription_request_type_subscription_request_type_enum_sec_def = wire[at++];
  record->security_request_type = wire[at++];

  return at;
}

/* every field of Security Definition Request Message lies on the wire at its own offset */
static void lies_security_definition_request_message(const SecurityDefinitionRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_req_id[i]); }
  assert(wire[at + 8] == record->subscription_request_type_subscription_request_type_enum_sec_def);
  assert(wire[at + 9] == record->security_request_type);
}

/* what was read of Security Definition Request Message is what was written, byte for byte */
static void equal_security_definition_request_message(const SecurityDefinitionRequestMessage *read, const SecurityDefinitionRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_req_id[i] == written->security_req_id[i]); }
  assert(read->subscription_request_type_subscription_request_type_enum_sec_def == written->subscription_request_type_subscription_request_type_enum_sec_def);
  assert(read->security_request_type == written->security_request_type);
}

/* Security Definition Request Message: written and read back, then read and written back */
static void check_security_definition_request_message(void) {
  SecurityDefinitionRequestMessage sent;
  SecurityDefinitionRequestMessage got;
  uint8_t wire[10];
  uint8_t again[10];

  any_security_definition_request_message(&sent);
  assert(encode_security_definition_request_message(&sent, wire, 0) == 10);
  lies_security_definition_request_message(&sent, wire, 0);
  assert(decode_security_definition_request_message(&got, wire, 0) == 10);
  equal_security_definition_request_message(&got, &sent);

  for (size_t i = 0; i < 10; i++) { wire[i] = arbitrary(); }
  assert(decode_security_definition_request_message(&got, wire, 0) == 10);
  assert(encode_security_definition_request_message(&got, again, 0) == 10);
  for (size_t i = 0; i < 10; i++) { assert(again[i] == wire[i]); }
}

/* ---- Group Size Encoding: 8 bytes -------------------------------------------- */

/* groupSizeEncoding */
typedef struct {
  uint8_t block_length[2];         /* bytes 0 to 1 */
  uint8_t num_in_group[2];         /* bytes 2 to 3 */
  uint8_t num_groups[2];           /* bytes 4 to 5 */
  uint8_t num_var_data_fields[2];  /* bytes 6 to 7 */
} GroupSizeEncoding;

/* any Group Size Encoding at all: every byte one the checker chooses */
static void any_group_size_encoding(GroupSizeEncoding *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->num_in_group[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->num_groups[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->num_var_data_fields[i] = arbitrary(); }
}

/* Group Size Encoding to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_group_size_encoding(const GroupSizeEncoding *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->num_in_group[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->num_groups[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->num_var_data_fields[i]; }

  return at;
}

/* Group Size Encoding off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_group_size_encoding(GroupSizeEncoding *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->num_in_group[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->num_groups[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->num_var_data_fields[i] = wire[at++]; }

  return at;
}

/* every field of Group Size Encoding lies on the wire at its own offset */
static void lies_group_size_encoding(const GroupSizeEncoding *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->num_in_group[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->num_groups[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->num_var_data_fields[i]); }
}

/* what was read of Group Size Encoding is what was written, byte for byte */
static void equal_group_size_encoding(const GroupSizeEncoding *read, const GroupSizeEncoding *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->num_in_group[i] == written->num_in_group[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->num_groups[i] == written->num_groups[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->num_var_data_fields[i] == written->num_var_data_fields[i]); }
}

/* Group Size Encoding: written and read back, then read and written back */
static void check_group_size_encoding(void) {
  GroupSizeEncoding sent;
  GroupSizeEncoding got;
  uint8_t wire[8];
  uint8_t again[8];

  any_group_size_encoding(&sent);
  assert(encode_group_size_encoding(&sent, wire, 0) == 8);
  lies_group_size_encoding(&sent, wire, 0);
  assert(decode_group_size_encoding(&got, wire, 0) == 8);
  equal_group_size_encoding(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_group_size_encoding(&got, wire, 0) == 8);
  assert(encode_group_size_encoding(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Status Message: 37 bytes --------------------------------------- */

/* SecurityStatusMessage */
typedef struct {
  uint8_t transact_time[8];            /* bytes 0 to 7 */
  uint8_t appl_id[8];                  /* bytes 8 to 15 */
  uint8_t appl_seq_no[8];              /* bytes 16 to 23 */
  uint8_t security_id[10];             /* bytes 24 to 33 */
  uint8_t md_security_trading_status;  /* byte 34 */
  uint8_t md_sub_book_type;            /* byte 35 */
  uint8_t md_halt_reason;              /* byte 36 */
} SecurityStatusMessage;

/* any Security Status Message at all: every byte one the checker chooses */
static void any_security_status_message(SecurityStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->appl_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->appl_seq_no[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->security_id[i] = arbitrary(); }
  record->md_security_trading_status = arbitrary();
  record->md_sub_book_type = arbitrary();
  record->md_halt_reason = arbitrary();
}

/* Security Status Message to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_security_status_message(const SecurityStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->appl_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->appl_seq_no[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->md_security_trading_status;
  wire[at++] = record->md_sub_book_type;
  wire[at++] = record->md_halt_reason;

  return at;
}

/* Security Status Message off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_security_status_message(SecurityStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->appl_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->appl_seq_no[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->security_id[i] = wire[at++]; }
  record->md_security_trading_status = wire[at++];
  record->md_sub_book_type = wire[at++];
  record->md_halt_reason = wire[at++];

  return at;
}

/* every field of Security Status Message lies on the wire at its own offset */
static void lies_security_status_message(const SecurityStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->appl_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->appl_seq_no[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 24 + i] == record->security_id[i]); }
  assert(wire[at + 34] == record->md_security_trading_status);
  assert(wire[at + 35] == record->md_sub_book_type);
  assert(wire[at + 36] == record->md_halt_reason);
}

/* what was read of Security Status Message is what was written, byte for byte */
static void equal_security_status_message(const SecurityStatusMessage *read, const SecurityStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->appl_id[i] == written->appl_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->appl_seq_no[i] == written->appl_seq_no[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->md_security_trading_status == written->md_security_trading_status);
  assert(read->md_sub_book_type == written->md_sub_book_type);
  assert(read->md_halt_reason == written->md_halt_reason);
}

/* Security Status Message: written and read back, then read and written back */
static void check_security_status_message(void) {
  SecurityStatusMessage sent;
  SecurityStatusMessage got;
  uint8_t wire[37];
  uint8_t again[37];

  any_security_status_message(&sent);
  assert(encode_security_status_message(&sent, wire, 0) == 37);
  lies_security_status_message(&sent, wire, 0);
  assert(decode_security_status_message(&got, wire, 0) == 37);
  equal_security_status_message(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_security_status_message(&got, wire, 0) == 37);
  assert(encode_security_status_message(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_sof_header();
  check_sbe_header();
  check_credentials();
  check_negotiate_message();
  check_establish_message();
  check_heartbeat_message();
  check_classification();
  check_topic_message();
  check_context_message();
  check_finished_sending_message();
  check_security_definition_request_message();
  check_group_size_encoding();
  check_security_status_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
