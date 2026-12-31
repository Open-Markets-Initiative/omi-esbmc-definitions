// lseg/turquoise/recovery/Turquoise_Recovery_v26_3.c
/*
 * London Stock Exchange Recovery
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

/* ---- Unit Header: 8 bytes ---------------------------------------------------- */

/* Gtp Tcp Unit Header */
typedef struct {
  uint8_t length[2];           /* bytes 0 to 1 */
  uint8_t message_count;       /* byte 2 */
  uint8_t market_data_group;   /* byte 3 */
  uint8_t sequence_number[4];  /* bytes 4 to 7 */
} UnitHeader;

/* any Unit Header at all: every byte one the checker chooses */
static void any_unit_header(UnitHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->length[i] = arbitrary(); }
  record->message_count = arbitrary();
  record->market_data_group = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
}

/* Unit Header to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_unit_header(const UnitHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->length[i]; }
  wire[at++] = record->message_count;
  wire[at++] = record->market_data_group;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }

  return at;
}

/* Unit Header off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_unit_header(UnitHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->length[i] = wire[at++]; }
  record->message_count = wire[at++];
  record->market_data_group = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Unit Header lies on the wire at its own offset */
static void lies_unit_header(const UnitHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->length[i]); }
  assert(wire[at + 2] == record->message_count);
  assert(wire[at + 3] == record->market_data_group);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->sequence_number[i]); }
}

/* what was read of Unit Header is what was written, byte for byte */
static void equal_unit_header(const UnitHeader *read, const UnitHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->length[i] == written->length[i]); }
  assert(read->message_count == written->message_count);
  assert(read->market_data_group == written->market_data_group);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
}

/* Unit Header: written and read back, then read and written back */
static void check_unit_header(void) {
  UnitHeader sent;
  UnitHeader got;
  uint8_t wire[8];
  uint8_t again[8];

  any_unit_header(&sent);
  assert(encode_unit_header(&sent, wire, 0) == 8);
  lies_unit_header(&sent, wire, 0);
  assert(decode_unit_header(&got, wire, 0) == 8);
  equal_unit_header(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_unit_header(&got, wire, 0) == 8);
  assert(encode_unit_header(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 3 bytes ------------------------------------------------- */

/* Gtp Tcp Message Header */
typedef struct {
  uint8_t message_length[2];  /* bytes 0 to 1 */
  uint8_t message_type;       /* byte 2 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
  record->message_type = arbitrary();
}

/* Message Header to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }
  wire[at++] = record->message_type;

  return at;
}

/* Message Header off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }
  record->message_type = wire[at++];

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->message_length[i]); }
  assert(wire[at + 2] == record->message_type);
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
  assert(read->message_type == written->message_type);
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[3];
  uint8_t again[3];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 3);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 3);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 3);
  assert(encode_message_header(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Request Message: 8 bytes ------------------------------------------ */

/* Used by the client to log in to the replay or recovery channel. */
typedef struct {
  uint8_t username[8];  /* bytes 0 to 7 */
} LoginRequestMessage;

/* any Login Request Message at all: every byte one the checker chooses */
static void any_login_request_message(LoginRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->username[i] = arbitrary(); }
}

/* Login Request Message to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_login_request_message(const LoginRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->username[i]; }

  return at;
}

/* Login Request Message off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_login_request_message(LoginRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->username[i] = wire[at++]; }

  return at;
}

/* every field of Login Request Message lies on the wire at its own offset */
static void lies_login_request_message(const LoginRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->username[i]); }
}

/* what was read of Login Request Message is what was written, byte for byte */
static void equal_login_request_message(const LoginRequestMessage *read, const LoginRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->username[i] == written->username[i]); }
}

/* Login Request Message: written and read back, then read and written back */
static void check_login_request_message(void) {
  LoginRequestMessage sent;
  LoginRequestMessage got;
  uint8_t wire[8];
  uint8_t again[8];

  any_login_request_message(&sent);
  assert(encode_login_request_message(&sent, wire, 0) == 8);
  lies_login_request_message(&sent, wire, 0);
  assert(decode_login_request_message(&got, wire, 0) == 8);
  equal_login_request_message(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_login_request_message(&got, wire, 0) == 8);
  assert(encode_login_request_message(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Recovery Request Message: 27 bytes -------------------------------------- */

/* Used by the client to request data on the recovery channel. */
typedef struct {
  uint8_t request_level;            /* byte 0 */
  uint8_t instrument[8];            /* bytes 1 to 8 */
  uint8_t group_id[6];              /* bytes 9 to 14 */
  uint8_t request_order_book_type;  /* byte 15 */
  uint8_t source_venue[2];          /* bytes 16 to 17 */
  uint8_t recovery_type;            /* byte 18 */
  uint8_t sequence_number[4];       /* bytes 19 to 22 */
  uint8_t request_id[4];            /* bytes 23 to 26 */
} RecoveryRequestMessage;

/* any Recovery Request Message at all: every byte one the checker chooses */
static void any_recovery_request_message(RecoveryRequestMessage *record) {
  record->request_level = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->group_id[i] = arbitrary(); }
  record->request_order_book_type = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  record->recovery_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = arbitrary(); }
}

/* Recovery Request Message to the wire: 27 bytes from at, returning where the next byte goes */
static size_t encode_recovery_request_message(const RecoveryRequestMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->request_level;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->group_id[i]; }
  wire[at++] = record->request_order_book_type;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  wire[at++] = record->recovery_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->request_id[i]; }

  return at;
}

/* Recovery Request Message off the wire: 27 bytes from at, returning where the next byte lies */
static size_t decode_recovery_request_message(RecoveryRequestMessage *record, const uint8_t *wire, size_t at) {
  record->request_level = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->group_id[i] = wire[at++]; }
  record->request_order_book_type = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  record->recovery_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = wire[at++]; }

  return at;
}

/* every field of Recovery Request Message lies on the wire at its own offset */
static void lies_recovery_request_message(const RecoveryRequestMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->request_level);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 1 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 9 + i] == record->group_id[i]); }
  assert(wire[at + 15] == record->request_order_book_type);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->source_venue[i]); }
  assert(wire[at + 18] == record->recovery_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 19 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->request_id[i]); }
}

/* what was read of Recovery Request Message is what was written, byte for byte */
static void equal_recovery_request_message(const RecoveryRequestMessage *read, const RecoveryRequestMessage *written) {
  assert(read->request_level == written->request_level);
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->group_id[i] == written->group_id[i]); }
  assert(read->request_order_book_type == written->request_order_book_type);
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  assert(read->recovery_type == written->recovery_type);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->request_id[i] == written->request_id[i]); }
}

/* Recovery Request Message: written and read back, then read and written back */
static void check_recovery_request_message(void) {
  RecoveryRequestMessage sent;
  RecoveryRequestMessage got;
  uint8_t wire[27];
  uint8_t again[27];

  any_recovery_request_message(&sent);
  assert(encode_recovery_request_message(&sent, wire, 0) == 27);
  lies_recovery_request_message(&sent, wire, 0);
  assert(decode_recovery_request_message(&got, wire, 0) == 27);
  equal_recovery_request_message(&got, &sent);

  for (size_t i = 0; i < 27; i++) { wire[i] = arbitrary(); }
  assert(decode_recovery_request_message(&got, wire, 0) == 27);
  assert(encode_recovery_request_message(&got, again, 0) == 27);
  for (size_t i = 0; i < 27; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Response Message: 1 byte ------------------------------------------ */

/* Used by the server to accept or reject a login request to the replay or recovery channel. */
typedef struct {
  uint8_t login_status;  /* byte 0 */
} LoginResponseMessage;

/* any Login Response Message at all: every byte one the checker chooses */
static void any_login_response_message(LoginResponseMessage *record) {
  record->login_status = arbitrary();
}

/* Login Response Message to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_login_response_message(const LoginResponseMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->login_status;

  return at;
}

/* Login Response Message off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_login_response_message(LoginResponseMessage *record, const uint8_t *wire, size_t at) {
  record->login_status = wire[at++];

  return at;
}

/* every field of Login Response Message lies on the wire at its own offset */
static void lies_login_response_message(const LoginResponseMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->login_status);
}

/* what was read of Login Response Message is what was written, byte for byte */
static void equal_login_response_message(const LoginResponseMessage *read, const LoginResponseMessage *written) {
  assert(read->login_status == written->login_status);
}

/* Login Response Message: written and read back, then read and written back */
static void check_login_response_message(void) {
  LoginResponseMessage sent;
  LoginResponseMessage got;
  uint8_t wire[1];
  uint8_t again[1];

  any_login_response_message(&sent);
  assert(encode_login_response_message(&sent, wire, 0) == 1);
  lies_login_response_message(&sent, wire, 0);
  assert(decode_login_response_message(&got, wire, 0) == 1);
  equal_login_response_message(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_login_response_message(&got, wire, 0) == 1);
  assert(encode_login_response_message(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- Recovery Response Message: 13 bytes ------------------------------------- */

/* Used by the server to respond to a snapshot request on the recovery channel. */
typedef struct {
  uint8_t sequence_number[4];  /* bytes 0 to 3 */
  uint8_t count[4];            /* bytes 4 to 7 */
  uint8_t recovery_status;     /* byte 8 */
  uint8_t request_id[4];       /* bytes 9 to 12 */
} RecoveryResponseMessage;

/* any Recovery Response Message at all: every byte one the checker chooses */
static void any_recovery_response_message(RecoveryResponseMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->count[i] = arbitrary(); }
  record->recovery_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = arbitrary(); }
}

/* Recovery Response Message to the wire: 13 bytes from at, returning where the next byte goes */
static size_t encode_recovery_response_message(const RecoveryResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->count[i]; }
  wire[at++] = record->recovery_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->request_id[i]; }

  return at;
}

/* Recovery Response Message off the wire: 13 bytes from at, returning where the next byte lies */
static size_t decode_recovery_response_message(RecoveryResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->count[i] = wire[at++]; }
  record->recovery_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = wire[at++]; }

  return at;
}

/* every field of Recovery Response Message lies on the wire at its own offset */
static void lies_recovery_response_message(const RecoveryResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->count[i]); }
  assert(wire[at + 8] == record->recovery_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 9 + i] == record->request_id[i]); }
}

/* what was read of Recovery Response Message is what was written, byte for byte */
static void equal_recovery_response_message(const RecoveryResponseMessage *read, const RecoveryResponseMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->count[i] == written->count[i]); }
  assert(read->recovery_status == written->recovery_status);
  for (size_t i = 0; i < 4; i++) { assert(read->request_id[i] == written->request_id[i]); }
}

/* Recovery Response Message: written and read back, then read and written back */
static void check_recovery_response_message(void) {
  RecoveryResponseMessage sent;
  RecoveryResponseMessage got;
  uint8_t wire[13];
  uint8_t again[13];

  any_recovery_response_message(&sent);
  assert(encode_recovery_response_message(&sent, wire, 0) == 13);
  lies_recovery_response_message(&sent, wire, 0);
  assert(decode_recovery_response_message(&got, wire, 0) == 13);
  equal_recovery_response_message(&got, &sent);

  for (size_t i = 0; i < 13; i++) { wire[i] = arbitrary(); }
  assert(decode_recovery_response_message(&got, wire, 0) == 13);
  assert(encode_recovery_response_message(&got, again, 0) == 13);
  for (size_t i = 0; i < 13; i++) { assert(again[i] == wire[i]); }
}

/* ---- Replay And Recovery Complete Message: 5 bytes --------------------------- */

/* Used by the server to indicate the successful completion of servicing a message replay or a recovery request. */
typedef struct {
  uint8_t request_id[4];   /* bytes 0 to 3 */
  uint8_t trading_status;  /* byte 4 */
} ReplayAndRecoveryCompleteMessage;

/* any Replay And Recovery Complete Message at all: every byte one the checker chooses */
static void any_replay_and_recovery_complete_message(ReplayAndRecoveryCompleteMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = arbitrary(); }
  record->trading_status = arbitrary();
}

/* Replay And Recovery Complete Message to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_replay_and_recovery_complete_message(const ReplayAndRecoveryCompleteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->request_id[i]; }
  wire[at++] = record->trading_status;

  return at;
}

/* Replay And Recovery Complete Message off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_replay_and_recovery_complete_message(ReplayAndRecoveryCompleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = wire[at++]; }
  record->trading_status = wire[at++];

  return at;
}

/* every field of Replay And Recovery Complete Message lies on the wire at its own offset */
static void lies_replay_and_recovery_complete_message(const ReplayAndRecoveryCompleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->request_id[i]); }
  assert(wire[at + 4] == record->trading_status);
}

/* what was read of Replay And Recovery Complete Message is what was written, byte for byte */
static void equal_replay_and_recovery_complete_message(const ReplayAndRecoveryCompleteMessage *read, const ReplayAndRecoveryCompleteMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->request_id[i] == written->request_id[i]); }
  assert(read->trading_status == written->trading_status);
}

/* Replay And Recovery Complete Message: written and read back, then read and written back */
static void check_replay_and_recovery_complete_message(void) {
  ReplayAndRecoveryCompleteMessage sent;
  ReplayAndRecoveryCompleteMessage got;
  uint8_t wire[5];
  uint8_t again[5];

  any_replay_and_recovery_complete_message(&sent);
  assert(encode_replay_and_recovery_complete_message(&sent, wire, 0) == 5);
  lies_replay_and_recovery_complete_message(&sent, wire, 0);
  assert(decode_replay_and_recovery_complete_message(&got, wire, 0) == 5);
  equal_replay_and_recovery_complete_message(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_replay_and_recovery_complete_message(&got, wire, 0) == 5);
  assert(encode_replay_and_recovery_complete_message(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Event Message: 11 bytes ------------------------------------------ */

/* Sent to indicate the start and end of the day. */
typedef struct {
  uint8_t timestamp[8];     /* bytes 0 to 7 */
  uint8_t event_code;       /* byte 8 */
  uint8_t source_venue[2];  /* bytes 9 to 10 */
} SystemEventMessage;

/* any System Event Message at all: every byte one the checker chooses */
static void any_system_event_message(SystemEventMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->event_code = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
}

/* System Event Message to the wire: 11 bytes from at, returning where the next byte goes */
static size_t encode_system_event_message(const SystemEventMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->event_code;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }

  return at;
}

/* System Event Message off the wire: 11 bytes from at, returning where the next byte lies */
static size_t decode_system_event_message(SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->event_code = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }

  return at;
}

/* every field of System Event Message lies on the wire at its own offset */
static void lies_system_event_message(const SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->event_code);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 9 + i] == record->source_venue[i]); }
}

/* what was read of System Event Message is what was written, byte for byte */
static void equal_system_event_message(const SystemEventMessage *read, const SystemEventMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->event_code == written->event_code);
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
}

/* System Event Message: written and read back, then read and written back */
static void check_system_event_message(void) {
  SystemEventMessage sent;
  SystemEventMessage got;
  uint8_t wire[11];
  uint8_t again[11];

  any_system_event_message(&sent);
  assert(encode_system_event_message(&sent, wire, 0) == 11);
  lies_system_event_message(&sent, wire, 0);
  assert(decode_system_event_message(&got, wire, 0) == 11);
  equal_system_event_message(&got, &sent);

  for (size_t i = 0; i < 11; i++) { wire[i] = arbitrary(); }
  assert(decode_system_event_message(&got, wire, 0) == 11);
  assert(encode_system_event_message(&got, again, 0) == 11);
  for (size_t i = 0; i < 11; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instrument Directory Extended Message: 310 bytes ------------------------ */

/* Reference data for equity instruments, published on the recovery channel in place of the real time Instrument Directory message */
typedef struct {
  uint8_t timestamp[8];                             /* bytes 0 to 7 */
  uint8_t instrument[8];                            /* bytes 8 to 15 */
  uint8_t isin[12];                                 /* bytes 16 to 27 */
  uint8_t sedol[8];                                 /* bytes 28 to 35 */
  uint8_t allowed_book_types;                       /* byte 36 */
  uint8_t source_venue[2];                          /* bytes 37 to 38 */
  uint8_t venue_instrument_id[11];                  /* bytes 39 to 49 */
  uint8_t segment[6];                               /* bytes 50 to 55 */
  uint8_t currency[3];                              /* bytes 56 to 58 */
  uint8_t tick_id[2];                               /* bytes 59 to 60 */
  uint8_t previous_days_closing_price[8];           /* bytes 61 to 68 */
  uint8_t reserved_8[8];                            /* bytes 69 to 76 */
  uint8_t dynamic_circuit_breaker_tolerances[8];    /* bytes 77 to 84 */
  uint8_t static_circuit_breaker_tolerances[8];     /* bytes 85 to 92 */
  uint8_t first_reserved_1;                         /* byte 93 */
  uint8_t second_reserved_1;                        /* byte 94 */
  uint8_t expiration_date[8];                       /* bytes 95 to 102 */
  uint8_t listing_start_date[8];                    /* bytes 103 to 110 */
  uint8_t listing_end_date[8];                      /* bytes 111 to 118 */
  uint8_t minimum_lot_minimum_execution_size[8];    /* bytes 119 to 126 */
  uint8_t last_price_in_preceding_session[8];       /* bytes 127 to 134 */
  uint8_t last_price_in_preceding_session_date[8];  /* bytes 135 to 142 */
  uint8_t third_reserved_1;                         /* byte 143 */
  uint8_t second_reserved_8[8];                     /* bytes 144 to 151 */
  uint8_t third_reserved_8[8];                      /* bytes 152 to 159 */
  uint8_t ex_marker_code[2];                        /* bytes 160 to 161 */
  uint8_t security_type;                            /* byte 162 */
  uint8_t country_of_register[3];                   /* bytes 163 to 165 */
  uint8_t exchange_market_size[8];                  /* bytes 166 to 173 */
  uint8_t minimum_peak_size_multiplier[8];          /* bytes 174 to 181 */
  uint8_t security_maximum_spread[8];               /* bytes 182 to 189 */
  uint8_t clearing_type;                            /* byte 190 */
  uint8_t strike_price[8];                          /* bytes 191 to 198 */
  uint8_t security_exchange[11];                    /* bytes 199 to 209 */
  uint8_t reserved_12[12];                          /* bytes 210 to 221 */
  uint8_t fourth_reserved_1;                        /* byte 222 */
  uint8_t fourth_reserved_8[8];                     /* bytes 223 to 230 */
  uint8_t fifth_reserved_8[8];                      /* bytes 231 to 238 */
  uint8_t partition_id;                             /* byte 239 */
  uint8_t sixth_reserved_8[8];                      /* bytes 240 to 247 */
  uint8_t seventh_reserved_8[8];                    /* bytes 248 to 255 */
  uint8_t reserved_4[4];                            /* bytes 256 to 259 */
  uint8_t reserved_2[2];                            /* bytes 260 to 261 */
  uint8_t symbol[8];                                /* bytes 262 to 269 */
  uint8_t description[40];                          /* bytes 270 to 309 */
} InstrumentDirectoryExtendedMessage;

/* any Instrument Directory Extended Message at all: every byte one the checker chooses */
static void any_instrument_directory_extended_message(InstrumentDirectoryExtendedMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sedol[i] = arbitrary(); }
  record->allowed_book_types = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->venue_instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tick_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->previous_days_closing_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->dynamic_circuit_breaker_tolerances[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->static_circuit_breaker_tolerances[i] = arbitrary(); }
  record->first_reserved_1 = arbitrary();
  record->second_reserved_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->expiration_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->listing_start_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->listing_end_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->minimum_lot_minimum_execution_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_price_in_preceding_session[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_price_in_preceding_session_date[i] = arbitrary(); }
  record->third_reserved_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ex_marker_code[i] = arbitrary(); }
  record->security_type = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->country_of_register[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->exchange_market_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->minimum_peak_size_multiplier[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->security_maximum_spread[i] = arbitrary(); }
  record->clearing_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->security_exchange[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = arbitrary(); }
  record->fourth_reserved_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->fourth_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fifth_reserved_8[i] = arbitrary(); }
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sixth_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->seventh_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->description[i] = arbitrary(); }
}

/* Instrument Directory Extended Message to the wire: 310 bytes from at, returning where the next byte goes */
static size_t encode_instrument_directory_extended_message(const InstrumentDirectoryExtendedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sedol[i]; }
  wire[at++] = record->allowed_book_types;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->venue_instrument_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->segment[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tick_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->previous_days_closing_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->dynamic_circuit_breaker_tolerances[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->static_circuit_breaker_tolerances[i]; }
  wire[at++] = record->first_reserved_1;
  wire[at++] = record->second_reserved_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expiration_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->listing_start_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->listing_end_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->minimum_lot_minimum_execution_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_price_in_preceding_session[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_price_in_preceding_session_date[i]; }
  wire[at++] = record->third_reserved_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->second_reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->third_reserved_8[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ex_marker_code[i]; }
  wire[at++] = record->security_type;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->country_of_register[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->exchange_market_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->minimum_peak_size_multiplier[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_maximum_spread[i]; }
  wire[at++] = record->clearing_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->security_exchange[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->reserved_12[i]; }
  wire[at++] = record->fourth_reserved_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fourth_reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fifth_reserved_8[i]; }
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sixth_reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->seventh_reserved_8[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->description[i]; }

  return at;
}

/* Instrument Directory Extended Message off the wire: 310 bytes from at, returning where the next byte lies */
static size_t decode_instrument_directory_extended_message(InstrumentDirectoryExtendedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sedol[i] = wire[at++]; }
  record->allowed_book_types = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->venue_instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tick_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->previous_days_closing_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->dynamic_circuit_breaker_tolerances[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->static_circuit_breaker_tolerances[i] = wire[at++]; }
  record->first_reserved_1 = wire[at++];
  record->second_reserved_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->expiration_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->listing_start_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->listing_end_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->minimum_lot_minimum_execution_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_price_in_preceding_session[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_price_in_preceding_session_date[i] = wire[at++]; }
  record->third_reserved_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ex_marker_code[i] = wire[at++]; }
  record->security_type = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->country_of_register[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->exchange_market_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->minimum_peak_size_multiplier[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->security_maximum_spread[i] = wire[at++]; }
  record->clearing_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->security_exchange[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = wire[at++]; }
  record->fourth_reserved_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->fourth_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fifth_reserved_8[i] = wire[at++]; }
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sixth_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->seventh_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->description[i] = wire[at++]; }

  return at;
}

/* every field of Instrument Directory Extended Message lies on the wire at its own offset */
static void lies_instrument_directory_extended_message(const InstrumentDirectoryExtendedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 16 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->sedol[i]); }
  assert(wire[at + 36] == record->allowed_book_types);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 37 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 39 + i] == record->venue_instrument_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 50 + i] == record->segment[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 56 + i] == record->currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 59 + i] == record->tick_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 61 + i] == record->previous_days_closing_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 69 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 77 + i] == record->dynamic_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 85 + i] == record->static_circuit_breaker_tolerances[i]); }
  assert(wire[at + 93] == record->first_reserved_1);
  assert(wire[at + 94] == record->second_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 95 + i] == record->expiration_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 103 + i] == record->listing_start_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 111 + i] == record->listing_end_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 119 + i] == record->minimum_lot_minimum_execution_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 127 + i] == record->last_price_in_preceding_session[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 135 + i] == record->last_price_in_preceding_session_date[i]); }
  assert(wire[at + 143] == record->third_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 144 + i] == record->second_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 152 + i] == record->third_reserved_8[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 160 + i] == record->ex_marker_code[i]); }
  assert(wire[at + 162] == record->security_type);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 163 + i] == record->country_of_register[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 166 + i] == record->exchange_market_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 174 + i] == record->minimum_peak_size_multiplier[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 182 + i] == record->security_maximum_spread[i]); }
  assert(wire[at + 190] == record->clearing_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 191 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 199 + i] == record->security_exchange[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 210 + i] == record->reserved_12[i]); }
  assert(wire[at + 222] == record->fourth_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 223 + i] == record->fourth_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 231 + i] == record->fifth_reserved_8[i]); }
  assert(wire[at + 239] == record->partition_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 240 + i] == record->sixth_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 248 + i] == record->seventh_reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 256 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 260 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 262 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 270 + i] == record->description[i]); }
}

/* what was read of Instrument Directory Extended Message is what was written, byte for byte */
static void equal_instrument_directory_extended_message(const InstrumentDirectoryExtendedMessage *read, const InstrumentDirectoryExtendedMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sedol[i] == written->sedol[i]); }
  assert(read->allowed_book_types == written->allowed_book_types);
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->venue_instrument_id[i] == written->venue_instrument_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->segment[i] == written->segment[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tick_id[i] == written->tick_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->previous_days_closing_price[i] == written->previous_days_closing_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->dynamic_circuit_breaker_tolerances[i] == written->dynamic_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->static_circuit_breaker_tolerances[i] == written->static_circuit_breaker_tolerances[i]); }
  assert(read->first_reserved_1 == written->first_reserved_1);
  assert(read->second_reserved_1 == written->second_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(read->expiration_date[i] == written->expiration_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->listing_start_date[i] == written->listing_start_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->listing_end_date[i] == written->listing_end_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->minimum_lot_minimum_execution_size[i] == written->minimum_lot_minimum_execution_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_price_in_preceding_session[i] == written->last_price_in_preceding_session[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_price_in_preceding_session_date[i] == written->last_price_in_preceding_session_date[i]); }
  assert(read->third_reserved_1 == written->third_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(read->second_reserved_8[i] == written->second_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->third_reserved_8[i] == written->third_reserved_8[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ex_marker_code[i] == written->ex_marker_code[i]); }
  assert(read->security_type == written->security_type);
  for (size_t i = 0; i < 3; i++) { assert(read->country_of_register[i] == written->country_of_register[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->exchange_market_size[i] == written->exchange_market_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->minimum_peak_size_multiplier[i] == written->minimum_peak_size_multiplier[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->security_maximum_spread[i] == written->security_maximum_spread[i]); }
  assert(read->clearing_type == written->clearing_type);
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->security_exchange[i] == written->security_exchange[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->reserved_12[i] == written->reserved_12[i]); }
  assert(read->fourth_reserved_1 == written->fourth_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(read->fourth_reserved_8[i] == written->fourth_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fifth_reserved_8[i] == written->fifth_reserved_8[i]); }
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sixth_reserved_8[i] == written->sixth_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->seventh_reserved_8[i] == written->seventh_reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->description[i] == written->description[i]); }
}

/* Instrument Directory Extended Message: written and read back, then read and written back */
static void check_instrument_directory_extended_message(void) {
  InstrumentDirectoryExtendedMessage sent;
  InstrumentDirectoryExtendedMessage got;
  uint8_t wire[310];
  uint8_t again[310];

  any_instrument_directory_extended_message(&sent);
  assert(encode_instrument_directory_extended_message(&sent, wire, 0) == 310);
  lies_instrument_directory_extended_message(&sent, wire, 0);
  assert(decode_instrument_directory_extended_message(&got, wire, 0) == 310);
  equal_instrument_directory_extended_message(&got, &sent);

  for (size_t i = 0; i < 310; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_directory_extended_message(&got, wire, 0) == 310);
  assert(encode_instrument_directory_extended_message(&got, again, 0) == 310);
  for (size_t i = 0; i < 310; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instrument Status Message: 27 bytes ------------------------------------- */

/* Used to communicate scheduled and unscheduled session changes */
typedef struct {
  uint8_t timestamp[8];           /* bytes 0 to 7 */
  uint8_t instrument[8];          /* bytes 8 to 15 */
  uint8_t source_venue[2];        /* bytes 16 to 17 */
  uint8_t trading_status;         /* byte 18 */
  uint8_t session_change_reason;  /* byte 19 */
  uint8_t new_end_time[6];        /* bytes 20 to 25 */
  uint8_t order_book_type;        /* byte 26 */
} InstrumentStatusMessage;

/* any Instrument Status Message at all: every byte one the checker chooses */
static void any_instrument_status_message(InstrumentStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  record->trading_status = arbitrary();
  record->session_change_reason = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->new_end_time[i] = arbitrary(); }
  record->order_book_type = arbitrary();
}

/* Instrument Status Message to the wire: 27 bytes from at, returning where the next byte goes */
static size_t encode_instrument_status_message(const InstrumentStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  wire[at++] = record->trading_status;
  wire[at++] = record->session_change_reason;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->new_end_time[i]; }
  wire[at++] = record->order_book_type;

  return at;
}

/* Instrument Status Message off the wire: 27 bytes from at, returning where the next byte lies */
static size_t decode_instrument_status_message(InstrumentStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  record->trading_status = wire[at++];
  record->session_change_reason = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->new_end_time[i] = wire[at++]; }
  record->order_book_type = wire[at++];

  return at;
}

/* every field of Instrument Status Message lies on the wire at its own offset */
static void lies_instrument_status_message(const InstrumentStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->source_venue[i]); }
  assert(wire[at + 18] == record->trading_status);
  assert(wire[at + 19] == record->session_change_reason);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 20 + i] == record->new_end_time[i]); }
  assert(wire[at + 26] == record->order_book_type);
}

/* what was read of Instrument Status Message is what was written, byte for byte */
static void equal_instrument_status_message(const InstrumentStatusMessage *read, const InstrumentStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  assert(read->trading_status == written->trading_status);
  assert(read->session_change_reason == written->session_change_reason);
  for (size_t i = 0; i < 6; i++) { assert(read->new_end_time[i] == written->new_end_time[i]); }
  assert(read->order_book_type == written->order_book_type);
}

/* Instrument Status Message: written and read back, then read and written back */
static void check_instrument_status_message(void) {
  InstrumentStatusMessage sent;
  InstrumentStatusMessage got;
  uint8_t wire[27];
  uint8_t again[27];

  any_instrument_status_message(&sent);
  assert(encode_instrument_status_message(&sent, wire, 0) == 27);
  lies_instrument_status_message(&sent, wire, 0);
  assert(decode_instrument_status_message(&got, wire, 0) == 27);
  equal_instrument_status_message(&got, &sent);

  for (size_t i = 0; i < 27; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_status_message(&got, wire, 0) == 27);
  assert(encode_instrument_status_message(&got, again, 0) == 27);
  for (size_t i = 0; i < 27; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Order Incremental Message: 74 bytes --------------------------------- */

/* Sent to instruct recipients to add a new displayable order to the retrospective order book */
typedef struct {
  uint8_t timestamp[8];         /* bytes 0 to 7 */
  uint8_t order_id[8];          /* bytes 8 to 15 */
  uint8_t side;                 /* byte 16 */
  uint8_t size[8];              /* bytes 17 to 24 */
  uint8_t instrument[8];        /* bytes 25 to 32 */
  uint8_t price_price_8[8];     /* bytes 33 to 40 */
  uint8_t transaction_time[8];  /* bytes 41 to 48 */
  uint8_t source_venue[2];      /* bytes 49 to 50 */
  uint8_t order_book_type;      /* byte 51 */
  uint8_t participant[11];      /* bytes 52 to 62 */
  uint8_t order_type;           /* byte 63 */
  uint8_t rfq_id[10];           /* bytes 64 to 73 */
} AddOrderIncrementalMessage;

/* any Add Order Incremental Message at all: every byte one the checker chooses */
static void any_add_order_incremental_message(AddOrderIncrementalMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_price_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 11; i++) { record->participant[i] = arbitrary(); }
  record->order_type = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = arbitrary(); }
}

/* Add Order Incremental Message to the wire: 74 bytes from at, returning where the next byte goes */
static size_t encode_add_order_incremental_message(const AddOrderIncrementalMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_price_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->participant[i]; }
  wire[at++] = record->order_type;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->rfq_id[i]; }

  return at;
}

/* Add Order Incremental Message off the wire: 74 bytes from at, returning where the next byte lies */
static size_t decode_add_order_incremental_message(AddOrderIncrementalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_price_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 11; i++) { record->participant[i] = wire[at++]; }
  record->order_type = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = wire[at++]; }

  return at;
}

/* every field of Add Order Incremental Message lies on the wire at its own offset */
static void lies_add_order_incremental_message(const AddOrderIncrementalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->order_id[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 17 + i] == record->size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 25 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 33 + i] == record->price_price_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 41 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 49 + i] == record->source_venue[i]); }
  assert(wire[at + 51] == record->order_book_type);
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 52 + i] == record->participant[i]); }
  assert(wire[at + 63] == record->order_type);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 64 + i] == record->rfq_id[i]); }
}

/* what was read of Add Order Incremental Message is what was written, byte for byte */
static void equal_add_order_incremental_message(const AddOrderIncrementalMessage *read, const AddOrderIncrementalMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->size[i] == written->size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_price_8[i] == written->price_price_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 11; i++) { assert(read->participant[i] == written->participant[i]); }
  assert(read->order_type == written->order_type);
  for (size_t i = 0; i < 10; i++) { assert(read->rfq_id[i] == written->rfq_id[i]); }
}

/* Add Order Incremental Message: written and read back, then read and written back */
static void check_add_order_incremental_message(void) {
  AddOrderIncrementalMessage sent;
  AddOrderIncrementalMessage got;
  uint8_t wire[74];
  uint8_t again[74];

  any_add_order_incremental_message(&sent);
  assert(encode_add_order_incremental_message(&sent, wire, 0) == 74);
  lies_add_order_incremental_message(&sent, wire, 0);
  assert(decode_add_order_incremental_message(&got, wire, 0) == 74);
  equal_add_order_incremental_message(&got, &sent);

  for (size_t i = 0; i < 74; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order_incremental_message(&got, wire, 0) == 74);
  assert(encode_add_order_incremental_message(&got, again, 0) == 74);
  for (size_t i = 0; i < 74; i++) { assert(again[i] == wire[i]); }
}

/* ---- Top Of Book Message: 84 bytes ------------------------------------------- */

/* Used to update the level 1 service following any change to the consolidated Best Bid and Offer */
typedef struct {
  uint8_t timestamp[8];          /* bytes 0 to 7 */
  uint8_t instrument[8];         /* bytes 8 to 15 */
  uint8_t source_venue[2];       /* bytes 16 to 17 */
  uint8_t bid_market_size[8];    /* bytes 18 to 25 */
  uint8_t bid_limit_price[8];    /* bytes 26 to 33 */
  uint8_t reserved_8[8];         /* bytes 34 to 41 */
  uint8_t bid_limit_size[8];     /* bytes 42 to 49 */
  uint8_t offer_market_size[8];  /* bytes 50 to 57 */
  uint8_t offer_limit_price[8];  /* bytes 58 to 65 */
  uint8_t second_reserved_8[8];  /* bytes 66 to 73 */
  uint8_t offer_limit_size[8];   /* bytes 74 to 81 */
  uint8_t order_book_type;       /* byte 82 */
  uint8_t top_of_book_flags;     /* byte 83 */
} TopOfBookMessage;

/* any Top Of Book Message at all: every byte one the checker chooses */
static void any_top_of_book_message(TopOfBookMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_market_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_limit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_limit_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->offer_market_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->offer_limit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->offer_limit_size[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  record->top_of_book_flags = arbitrary();
}

/* Top Of Book Message to the wire: 84 bytes from at, returning where the next byte goes */
static size_t encode_top_of_book_message(const TopOfBookMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_market_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_limit_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_limit_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->offer_market_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->offer_limit_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->second_reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->offer_limit_size[i]; }
  wire[at++] = record->order_book_type;
  wire[at++] = record->top_of_book_flags;

  return at;
}

/* Top Of Book Message off the wire: 84 bytes from at, returning where the next byte lies */
static size_t decode_top_of_book_message(TopOfBookMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_market_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_limit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_limit_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->offer_market_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->offer_limit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->offer_limit_size[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  record->top_of_book_flags = wire[at++];

  return at;
}

/* every field of Top Of Book Message lies on the wire at its own offset */
static void lies_top_of_book_message(const TopOfBookMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->bid_market_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->bid_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->bid_limit_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 50 + i] == record->offer_market_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 58 + i] == record->offer_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 66 + i] == record->second_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 74 + i] == record->offer_limit_size[i]); }
  assert(wire[at + 82] == record->order_book_type);
  assert(wire[at + 83] == record->top_of_book_flags);
}

/* what was read of Top Of Book Message is what was written, byte for byte */
static void equal_top_of_book_message(const TopOfBookMessage *read, const TopOfBookMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_market_size[i] == written->bid_market_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_limit_price[i] == written->bid_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_limit_size[i] == written->bid_limit_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->offer_market_size[i] == written->offer_market_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->offer_limit_price[i] == written->offer_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->second_reserved_8[i] == written->second_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->offer_limit_size[i] == written->offer_limit_size[i]); }
  assert(read->order_book_type == written->order_book_type);
  assert(read->top_of_book_flags == written->top_of_book_flags);
}

/* Top Of Book Message: written and read back, then read and written back */
static void check_top_of_book_message(void) {
  TopOfBookMessage sent;
  TopOfBookMessage got;
  uint8_t wire[84];
  uint8_t again[84];

  any_top_of_book_message(&sent);
  assert(encode_top_of_book_message(&sent, wire, 0) == 84);
  lies_top_of_book_message(&sent, wire, 0);
  assert(decode_top_of_book_message(&got, wire, 0) == 84);
  equal_top_of_book_message(&got, &sent);

  for (size_t i = 0; i < 84; i++) { wire[i] = arbitrary(); }
  assert(decode_top_of_book_message(&got, wire, 0) == 84);
  assert(encode_top_of_book_message(&got, again, 0) == 84);
  for (size_t i = 0; i < 84; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Book Clear Message: 19 bytes -------------------------------------- */

/* Sent to instruct recipients to remove all orders from the order book for the specified instrument */
typedef struct {
  uint8_t timestamp[8];     /* bytes 0 to 7 */
  uint8_t source_venue[2];  /* bytes 8 to 9 */
  uint8_t instrument[8];    /* bytes 10 to 17 */
  uint8_t order_book_type;  /* byte 18 */
} OrderBookClearMessage;

/* any Order Book Clear Message at all: every byte one the checker chooses */
static void any_order_book_clear_message(OrderBookClearMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  record->order_book_type = arbitrary();
}

/* Order Book Clear Message to the wire: 19 bytes from at, returning where the next byte goes */
static size_t encode_order_book_clear_message(const OrderBookClearMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  wire[at++] = record->order_book_type;

  return at;
}

/* Order Book Clear Message off the wire: 19 bytes from at, returning where the next byte lies */
static size_t decode_order_book_clear_message(OrderBookClearMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  record->order_book_type = wire[at++];

  return at;
}

/* every field of Order Book Clear Message lies on the wire at its own offset */
static void lies_order_book_clear_message(const OrderBookClearMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->instrument[i]); }
  assert(wire[at + 18] == record->order_book_type);
}

/* what was read of Order Book Clear Message is what was written, byte for byte */
static void equal_order_book_clear_message(const OrderBookClearMessage *read, const OrderBookClearMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  assert(read->order_book_type == written->order_book_type);
}

/* Order Book Clear Message: written and read back, then read and written back */
static void check_order_book_clear_message(void) {
  OrderBookClearMessage sent;
  OrderBookClearMessage got;
  uint8_t wire[19];
  uint8_t again[19];

  any_order_book_clear_message(&sent);
  assert(encode_order_book_clear_message(&sent, wire, 0) == 19);
  lies_order_book_clear_message(&sent, wire, 0);
  assert(decode_order_book_clear_message(&got, wire, 0) == 19);
  equal_order_book_clear_message(&got, &sent);

  for (size_t i = 0; i < 19; i++) { wire[i] = arbitrary(); }
  assert(decode_order_book_clear_message(&got, wire, 0) == 19);
  assert(encode_order_book_clear_message(&got, again, 0) == 19);
  for (size_t i = 0; i < 19; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 63 bytes ------------------------------------------------- */

/* Sent to indicate trades executed on supported markets */
typedef struct {
  uint8_t timestamp[8];                 /* bytes 0 to 7 */
  uint8_t transaction_time[8];          /* bytes 8 to 15 */
  uint8_t source_venue[2];              /* bytes 16 to 17 */
  uint8_t executed_size[8];             /* bytes 18 to 25 */
  uint8_t instrument[8];                /* bytes 26 to 33 */
  uint8_t price_price_8[8];             /* bytes 34 to 41 */
  uint8_t venue_of_execution_u_int_81;  /* byte 42 */
  uint8_t reserved_1;                   /* byte 43 */
  uint8_t reserved_2[2];                /* bytes 44 to 45 */
  uint8_t reserved_4[4];                /* bytes 46 to 49 */
  uint8_t trade_id[8];                  /* bytes 50 to 57 */
  uint8_t trade_type;                   /* byte 58 */
  uint8_t auction_type;                 /* byte 59 */
  uint8_t trade_flags;                  /* byte 60 */
  uint8_t hidden_execution_indicator;   /* byte 61 */
  uint8_t trade_qualifier;              /* byte 62 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->executed_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_price_8[i] = arbitrary(); }
  record->venue_of_execution_u_int_81 = arbitrary();
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  record->trade_type = arbitrary();
  record->auction_type = arbitrary();
  record->trade_flags = arbitrary();
  record->hidden_execution_indicator = arbitrary();
  record->trade_qualifier = arbitrary();
}

/* Trade Message to the wire: 63 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->executed_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_price_8[i]; }
  wire[at++] = record->venue_of_execution_u_int_81;
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  wire[at++] = record->trade_type;
  wire[at++] = record->auction_type;
  wire[at++] = record->trade_flags;
  wire[at++] = record->hidden_execution_indicator;
  wire[at++] = record->trade_qualifier;

  return at;
}

/* Trade Message off the wire: 63 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->executed_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_price_8[i] = wire[at++]; }
  record->venue_of_execution_u_int_81 = wire[at++];
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  record->trade_type = wire[at++];
  record->auction_type = wire[at++];
  record->trade_flags = wire[at++];
  record->hidden_execution_indicator = wire[at++];
  record->trade_qualifier = wire[at++];

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->executed_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->price_price_8[i]); }
  assert(wire[at + 42] == record->venue_of_execution_u_int_81);
  assert(wire[at + 43] == record->reserved_1);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 44 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 46 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 50 + i] == record->trade_id[i]); }
  assert(wire[at + 58] == record->trade_type);
  assert(wire[at + 59] == record->auction_type);
  assert(wire[at + 60] == record->trade_flags);
  assert(wire[at + 61] == record->hidden_execution_indicator);
  assert(wire[at + 62] == record->trade_qualifier);
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->executed_size[i] == written->executed_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_price_8[i] == written->price_price_8[i]); }
  assert(read->venue_of_execution_u_int_81 == written->venue_of_execution_u_int_81);
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  assert(read->trade_type == written->trade_type);
  assert(read->auction_type == written->auction_type);
  assert(read->trade_flags == written->trade_flags);
  assert(read->hidden_execution_indicator == written->hidden_execution_indicator);
  assert(read->trade_qualifier == written->trade_qualifier);
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[63];
  uint8_t again[63];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 63);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 63);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 63; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 63);
  assert(encode_trade_message(&got, again, 0) == 63);
  for (size_t i = 0; i < 63; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Cross Message: 80 bytes ------------------------------------------- */

/* Sent to indicate a cross trade execution */
typedef struct {
  uint8_t timestamp[8];         /* bytes 0 to 7 */
  uint8_t transaction_time[8];  /* bytes 8 to 15 */
  uint8_t source_venue[2];      /* bytes 16 to 17 */
  uint8_t executed_size[8];     /* bytes 18 to 25 */
  uint8_t instrument[8];        /* bytes 26 to 33 */
  uint8_t price_price_8[8];     /* bytes 34 to 41 */
  uint8_t reserved_8[8];        /* bytes 42 to 49 */
  uint8_t trade_id[8];          /* bytes 50 to 57 */
  uint8_t cross_id[20];         /* bytes 58 to 77 */
  uint8_t cross_type;           /* byte 78 */
  uint8_t trade_flags;          /* byte 79 */
} TradeCrossMessage;

/* any Trade Cross Message at all: every byte one the checker chooses */
static void any_trade_cross_message(TradeCrossMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->executed_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_price_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cross_id[i] = arbitrary(); }
  record->cross_type = arbitrary();
  record->trade_flags = arbitrary();
}

/* Trade Cross Message to the wire: 80 bytes from at, returning where the next byte goes */
static size_t encode_trade_cross_message(const TradeCrossMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->executed_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_price_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cross_id[i]; }
  wire[at++] = record->cross_type;
  wire[at++] = record->trade_flags;

  return at;
}

/* Trade Cross Message off the wire: 80 bytes from at, returning where the next byte lies */
static size_t decode_trade_cross_message(TradeCrossMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->executed_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_price_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cross_id[i] = wire[at++]; }
  record->cross_type = wire[at++];
  record->trade_flags = wire[at++];

  return at;
}

/* every field of Trade Cross Message lies on the wire at its own offset */
static void lies_trade_cross_message(const TradeCrossMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->executed_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->price_price_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 50 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 58 + i] == record->cross_id[i]); }
  assert(wire[at + 78] == record->cross_type);
  assert(wire[at + 79] == record->trade_flags);
}

/* what was read of Trade Cross Message is what was written, byte for byte */
static void equal_trade_cross_message(const TradeCrossMessage *read, const TradeCrossMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->executed_size[i] == written->executed_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_price_8[i] == written->price_price_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cross_id[i] == written->cross_id[i]); }
  assert(read->cross_type == written->cross_type);
  assert(read->trade_flags == written->trade_flags);
}

/* Trade Cross Message: written and read back, then read and written back */
static void check_trade_cross_message(void) {
  TradeCrossMessage sent;
  TradeCrossMessage got;
  uint8_t wire[80];
  uint8_t again[80];

  any_trade_cross_message(&sent);
  assert(encode_trade_cross_message(&sent, wire, 0) == 80);
  lies_trade_cross_message(&sent, wire, 0);
  assert(decode_trade_cross_message(&got, wire, 0) == 80);
  equal_trade_cross_message(&got, &sent);

  for (size_t i = 0; i < 80; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_cross_message(&got, wire, 0) == 80);
  assert(encode_trade_cross_message(&got, again, 0) == 80);
  for (size_t i = 0; i < 80; i++) { assert(again[i] == wire[i]); }
}

/* ---- Statistics Snapshot Message: 270 bytes ---------------------------------- */

/* A snapshot of an instrument's statistics that is used for recovery */
typedef struct {
  uint8_t timestamp[8];                      /* bytes 0 to 7 */
  uint8_t instrument[8];                     /* bytes 8 to 15 */
  uint8_t source_venue[2];                   /* bytes 16 to 17 */
  uint8_t volume[8];                         /* bytes 18 to 25 */
  uint8_t volume_on_book_only[8];            /* bytes 26 to 33 */
  uint8_t vwap[8];                           /* bytes 34 to 41 */
  uint8_t vwap_on_book_only[8];              /* bytes 42 to 49 */
  uint8_t number_of_trades[4];               /* bytes 50 to 53 */
  uint8_t number_of_trades_on_book_only[4];  /* bytes 54 to 57 */
  uint8_t turnover[8];                       /* bytes 58 to 65 */
  uint8_t turnover_on_book_only[8];          /* bytes 66 to 73 */
  uint8_t official_opening_price[8];         /* bytes 74 to 81 */
  uint8_t official_closing_price[8];         /* bytes 82 to 89 */
  uint8_t trade_high_on_book_only[8];        /* bytes 90 to 97 */
  uint8_t trade_low_on_book_only[8];         /* bytes 98 to 105 */
  uint8_t trade_high[8];                     /* bytes 106 to 113 */
  uint8_t trade_low[8];                      /* bytes 114 to 121 */
  uint8_t fifty_two_week_trade_high[8];      /* bytes 122 to 129 */
  uint8_t fifty_two_week_trade_low[8];       /* bytes 130 to 137 */
  uint8_t opening_price_indicator;           /* byte 138 */
  uint8_t closing_price_indicator;           /* byte 139 */
  uint8_t iau_price[8];                      /* bytes 140 to 147 */
  uint8_t iau_paired_size[8];                /* bytes 148 to 155 */
  uint8_t imbalance_quantity[8];             /* bytes 156 to 163 */
  uint8_t imbalance_direction;               /* byte 164 */
  uint8_t best_closing_bid_price[8];         /* bytes 165 to 172 */
  uint8_t best_closing_ask_price[8];         /* bytes 173 to 180 */
  uint8_t best_closing_bid_size[8];          /* bytes 181 to 188 */
  uint8_t best_closing_ask_size[8];          /* bytes 189 to 196 */
  uint8_t reserved_8[8];                     /* bytes 197 to 204 */
  uint8_t second_reserved_8[8];              /* bytes 205 to 212 */
  uint8_t third_reserved_8[8];               /* bytes 213 to 220 */
  uint8_t fourth_reserved_8[8];              /* bytes 221 to 228 */
  uint8_t auction_type;                      /* byte 229 */
  uint8_t last_trade_price[8];               /* bytes 230 to 237 */
  uint8_t last_trade_quantity[8];            /* bytes 238 to 245 */
  uint8_t last_trade_time[8];                /* bytes 246 to 253 */
  uint8_t static_reference_price[8];         /* bytes 254 to 261 */
  uint8_t dynamic_reference_price[8];        /* bytes 262 to 269 */
} StatisticsSnapshotMessage;

/* any Statistics Snapshot Message at all: every byte one the checker chooses */
static void any_statistics_snapshot_message(StatisticsSnapshotMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->volume[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->volume_on_book_only[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->vwap[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->vwap_on_book_only[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->number_of_trades[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->number_of_trades_on_book_only[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->turnover[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->turnover_on_book_only[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->official_opening_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->official_closing_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_high_on_book_only[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_low_on_book_only[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_high[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_low[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fifty_two_week_trade_high[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fifty_two_week_trade_low[i] = arbitrary(); }
  record->opening_price_indicator = arbitrary();
  record->closing_price_indicator = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->iau_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->iau_paired_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->imbalance_quantity[i] = arbitrary(); }
  record->imbalance_direction = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->best_closing_bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_closing_ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_closing_bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_closing_ask_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fourth_reserved_8[i] = arbitrary(); }
  record->auction_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->last_trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_trade_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_trade_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->static_reference_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->dynamic_reference_price[i] = arbitrary(); }
}

/* Statistics Snapshot Message to the wire: 270 bytes from at, returning where the next byte goes */
static size_t encode_statistics_snapshot_message(const StatisticsSnapshotMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->volume[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->volume_on_book_only[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->vwap[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->vwap_on_book_only[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->number_of_trades[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->number_of_trades_on_book_only[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->turnover[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->turnover_on_book_only[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->official_opening_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->official_closing_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_high_on_book_only[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_low_on_book_only[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_high[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_low[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fifty_two_week_trade_high[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fifty_two_week_trade_low[i]; }
  wire[at++] = record->opening_price_indicator;
  wire[at++] = record->closing_price_indicator;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->iau_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->iau_paired_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->imbalance_quantity[i]; }
  wire[at++] = record->imbalance_direction;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_closing_bid_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_closing_ask_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_closing_bid_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_closing_ask_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->second_reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->third_reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fourth_reserved_8[i]; }
  wire[at++] = record->auction_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_trade_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_trade_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_trade_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->static_reference_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->dynamic_reference_price[i]; }

  return at;
}

/* Statistics Snapshot Message off the wire: 270 bytes from at, returning where the next byte lies */
static size_t decode_statistics_snapshot_message(StatisticsSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->volume[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->volume_on_book_only[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->vwap[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->vwap_on_book_only[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->number_of_trades[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->number_of_trades_on_book_only[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->turnover[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->turnover_on_book_only[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->official_opening_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->official_closing_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_high_on_book_only[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_low_on_book_only[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_high[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_low[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fifty_two_week_trade_high[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fifty_two_week_trade_low[i] = wire[at++]; }
  record->opening_price_indicator = wire[at++];
  record->closing_price_indicator = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->iau_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->iau_paired_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->imbalance_quantity[i] = wire[at++]; }
  record->imbalance_direction = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->best_closing_bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_closing_ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_closing_bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_closing_ask_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fourth_reserved_8[i] = wire[at++]; }
  record->auction_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->last_trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_trade_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_trade_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->static_reference_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->dynamic_reference_price[i] = wire[at++]; }

  return at;
}

/* every field of Statistics Snapshot Message lies on the wire at its own offset */
static void lies_statistics_snapshot_message(const StatisticsSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->volume_on_book_only[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->vwap[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->vwap_on_book_only[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 50 + i] == record->number_of_trades[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 54 + i] == record->number_of_trades_on_book_only[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 58 + i] == record->turnover[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 66 + i] == record->turnover_on_book_only[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 74 + i] == record->official_opening_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 82 + i] == record->official_closing_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 90 + i] == record->trade_high_on_book_only[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 98 + i] == record->trade_low_on_book_only[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 106 + i] == record->trade_high[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 114 + i] == record->trade_low[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 122 + i] == record->fifty_two_week_trade_high[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 130 + i] == record->fifty_two_week_trade_low[i]); }
  assert(wire[at + 138] == record->opening_price_indicator);
  assert(wire[at + 139] == record->closing_price_indicator);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 140 + i] == record->iau_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 148 + i] == record->iau_paired_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 156 + i] == record->imbalance_quantity[i]); }
  assert(wire[at + 164] == record->imbalance_direction);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 165 + i] == record->best_closing_bid_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 173 + i] == record->best_closing_ask_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 181 + i] == record->best_closing_bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 189 + i] == record->best_closing_ask_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 197 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 205 + i] == record->second_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 213 + i] == record->third_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 221 + i] == record->fourth_reserved_8[i]); }
  assert(wire[at + 229] == record->auction_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 230 + i] == record->last_trade_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 238 + i] == record->last_trade_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 246 + i] == record->last_trade_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 254 + i] == record->static_reference_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 262 + i] == record->dynamic_reference_price[i]); }
}

/* what was read of Statistics Snapshot Message is what was written, byte for byte */
static void equal_statistics_snapshot_message(const StatisticsSnapshotMessage *read, const StatisticsSnapshotMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->volume[i] == written->volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->volume_on_book_only[i] == written->volume_on_book_only[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->vwap[i] == written->vwap[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->vwap_on_book_only[i] == written->vwap_on_book_only[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->number_of_trades[i] == written->number_of_trades[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->number_of_trades_on_book_only[i] == written->number_of_trades_on_book_only[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->turnover[i] == written->turnover[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->turnover_on_book_only[i] == written->turnover_on_book_only[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->official_opening_price[i] == written->official_opening_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->official_closing_price[i] == written->official_closing_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_high_on_book_only[i] == written->trade_high_on_book_only[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_low_on_book_only[i] == written->trade_low_on_book_only[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_high[i] == written->trade_high[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_low[i] == written->trade_low[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fifty_two_week_trade_high[i] == written->fifty_two_week_trade_high[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fifty_two_week_trade_low[i] == written->fifty_two_week_trade_low[i]); }
  assert(read->opening_price_indicator == written->opening_price_indicator);
  assert(read->closing_price_indicator == written->closing_price_indicator);
  for (size_t i = 0; i < 8; i++) { assert(read->iau_price[i] == written->iau_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->iau_paired_size[i] == written->iau_paired_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->imbalance_quantity[i] == written->imbalance_quantity[i]); }
  assert(read->imbalance_direction == written->imbalance_direction);
  for (size_t i = 0; i < 8; i++) { assert(read->best_closing_bid_price[i] == written->best_closing_bid_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_closing_ask_price[i] == written->best_closing_ask_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_closing_bid_size[i] == written->best_closing_bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_closing_ask_size[i] == written->best_closing_ask_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->second_reserved_8[i] == written->second_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->third_reserved_8[i] == written->third_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fourth_reserved_8[i] == written->fourth_reserved_8[i]); }
  assert(read->auction_type == written->auction_type);
  for (size_t i = 0; i < 8; i++) { assert(read->last_trade_price[i] == written->last_trade_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_trade_quantity[i] == written->last_trade_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_trade_time[i] == written->last_trade_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->static_reference_price[i] == written->static_reference_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->dynamic_reference_price[i] == written->dynamic_reference_price[i]); }
}

/* Statistics Snapshot Message: written and read back, then read and written back */
static void check_statistics_snapshot_message(void) {
  StatisticsSnapshotMessage sent;
  StatisticsSnapshotMessage got;
  uint8_t wire[270];
  uint8_t again[270];

  any_statistics_snapshot_message(&sent);
  assert(encode_statistics_snapshot_message(&sent, wire, 0) == 270);
  lies_statistics_snapshot_message(&sent, wire, 0);
  assert(decode_statistics_snapshot_message(&got, wire, 0) == 270);
  equal_statistics_snapshot_message(&got, &sent);

  for (size_t i = 0; i < 270; i++) { wire[i] = arbitrary(); }
  assert(decode_statistics_snapshot_message(&got, wire, 0) == 270);
  assert(encode_statistics_snapshot_message(&got, again, 0) == 270);
  for (size_t i = 0; i < 270; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mifid Ii Trade Message: 289 bytes --------------------------------------- */

/* Sent to represent different types of MiFID compliant trades published by markets */
typedef struct {
  uint8_t timestamp[8];                            /* bytes 0 to 7 */
  uint8_t source_venue[2];                         /* bytes 8 to 9 */
  uint8_t instrument[8];                           /* bytes 10 to 17 */
  uint8_t transaction_identification_code[52];     /* bytes 18 to 69 */
  uint8_t trade_type;                              /* byte 70 */
  uint8_t auction_type;                            /* byte 71 */
  uint8_t mi_fid_price[20];                        /* bytes 72 to 91 */
  uint8_t mi_fid_quantity[20];                     /* bytes 92 to 111 */
  uint8_t trading_date_and_time[30];               /* bytes 112 to 141 */
  uint8_t instrument_identification_code_type[4];  /* bytes 142 to 145 */
  uint8_t instrument_identification_code[12];      /* bytes 146 to 157 */
  uint8_t price_notation[4];                       /* bytes 158 to 161 */
  uint8_t price_major_currency[3];                 /* bytes 162 to 164 */
  uint8_t notional_amount[20];                     /* bytes 165 to 184 */
  uint8_t notional_currency[3];                    /* bytes 185 to 187 */
  uint8_t venue_of_execution_alpha_4[4];           /* bytes 188 to 191 */
  uint8_t publication_date_and_time[30];           /* bytes 192 to 221 */
  uint8_t pt_ref_price_waiver_flag[4];             /* bytes 222 to 225 */
  uint8_t trading_system[4];                       /* bytes 226 to 229 */
  uint8_t market_closing_price_flag[4];            /* bytes 230 to 233 */
  uint8_t pt_algo_trade[4];                        /* bytes 234 to 237 */
  uint8_t pt_cancellation_flag[4];                 /* bytes 238 to 241 */
  uint8_t pt_amendment_flag[4];                    /* bytes 242 to 245 */
  uint8_t reserved_1;                              /* byte 246 */
  uint8_t reserved_3[3];                           /* bytes 247 to 249 */
  uint8_t reserved_20[20];                         /* bytes 250 to 269 */
  uint8_t reserved_4[4];                           /* bytes 270 to 273 */
  uint8_t trade_qualifier;                         /* byte 274 */
  uint8_t market_mechanism;                        /* byte 275 */
  uint8_t trading_mode;                            /* byte 276 */
  uint8_t transaction_category;                    /* byte 277 */
  uint8_t negotiation_indicator;                   /* byte 278 */
  uint8_t agency_cross_indicator;                  /* byte 279 */
  uint8_t modification_indicator;                  /* byte 280 */
  uint8_t reference_price_indicator;               /* byte 281 */
  uint8_t special_dividend_indicator;              /* byte 282 */
  uint8_t off_book_automated_indicator;            /* byte 283 */
  uint8_t price_formation_indicator;               /* byte 284 */
  uint8_t algorithmic_indicator;                   /* byte 285 */
  uint8_t post_trade_deferral_reason;              /* byte 286 */
  uint8_t deferral_enrichment_type;                /* byte 287 */
  uint8_t duplicative_indicator;                   /* byte 288 */
} MifidIiTradeMessage;

/* any Mifid Ii Trade Message at all: every byte one the checker chooses */
static void any_mifid_ii_trade_message(MifidIiTradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = arbitrary(); }
  record->trade_type = arbitrary();
  record->auction_type = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->mi_fid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->mi_fid_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->trading_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_identification_code_type[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->price_major_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution_alpha_4[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->publication_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_ref_price_waiver_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trading_system[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_closing_price_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_algo_trade[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_cancellation_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_amendment_flag[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->reserved_20[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  record->trade_qualifier = arbitrary();
  record->market_mechanism = arbitrary();
  record->trading_mode = arbitrary();
  record->transaction_category = arbitrary();
  record->negotiation_indicator = arbitrary();
  record->agency_cross_indicator = arbitrary();
  record->modification_indicator = arbitrary();
  record->reference_price_indicator = arbitrary();
  record->special_dividend_indicator = arbitrary();
  record->off_book_automated_indicator = arbitrary();
  record->price_formation_indicator = arbitrary();
  record->algorithmic_indicator = arbitrary();
  record->post_trade_deferral_reason = arbitrary();
  record->deferral_enrichment_type = arbitrary();
  record->duplicative_indicator = arbitrary();
}

/* Mifid Ii Trade Message to the wire: 289 bytes from at, returning where the next byte goes */
static size_t encode_mifid_ii_trade_message(const MifidIiTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 52; i++) { wire[at++] = record->transaction_identification_code[i]; }
  wire[at++] = record->trade_type;
  wire[at++] = record->auction_type;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mi_fid_price[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mi_fid_quantity[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->trading_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_identification_code_type[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->instrument_identification_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_notation[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->price_major_currency[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->notional_amount[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->notional_currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->venue_of_execution_alpha_4[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->publication_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_ref_price_waiver_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_system[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_closing_price_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_algo_trade[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_cancellation_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_amendment_flag[i]; }
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->reserved_3[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->reserved_20[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  wire[at++] = record->trade_qualifier;
  wire[at++] = record->market_mechanism;
  wire[at++] = record->trading_mode;
  wire[at++] = record->transaction_category;
  wire[at++] = record->negotiation_indicator;
  wire[at++] = record->agency_cross_indicator;
  wire[at++] = record->modification_indicator;
  wire[at++] = record->reference_price_indicator;
  wire[at++] = record->special_dividend_indicator;
  wire[at++] = record->off_book_automated_indicator;
  wire[at++] = record->price_formation_indicator;
  wire[at++] = record->algorithmic_indicator;
  wire[at++] = record->post_trade_deferral_reason;
  wire[at++] = record->deferral_enrichment_type;
  wire[at++] = record->duplicative_indicator;

  return at;
}

/* Mifid Ii Trade Message off the wire: 289 bytes from at, returning where the next byte lies */
static size_t decode_mifid_ii_trade_message(MifidIiTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = wire[at++]; }
  record->trade_type = wire[at++];
  record->auction_type = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->mi_fid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->mi_fid_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->trading_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_identification_code_type[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->price_major_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution_alpha_4[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->publication_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_ref_price_waiver_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trading_system[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_closing_price_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_algo_trade[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_cancellation_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_amendment_flag[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->reserved_20[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  record->trade_qualifier = wire[at++];
  record->market_mechanism = wire[at++];
  record->trading_mode = wire[at++];
  record->transaction_category = wire[at++];
  record->negotiation_indicator = wire[at++];
  record->agency_cross_indicator = wire[at++];
  record->modification_indicator = wire[at++];
  record->reference_price_indicator = wire[at++];
  record->special_dividend_indicator = wire[at++];
  record->off_book_automated_indicator = wire[at++];
  record->price_formation_indicator = wire[at++];
  record->algorithmic_indicator = wire[at++];
  record->post_trade_deferral_reason = wire[at++];
  record->deferral_enrichment_type = wire[at++];
  record->duplicative_indicator = wire[at++];

  return at;
}

/* every field of Mifid Ii Trade Message lies on the wire at its own offset */
static void lies_mifid_ii_trade_message(const MifidIiTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 52; i++) { assert(wire[at + 18 + i] == record->transaction_identification_code[i]); }
  assert(wire[at + 70] == record->trade_type);
  assert(wire[at + 71] == record->auction_type);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 72 + i] == record->mi_fid_price[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 92 + i] == record->mi_fid_quantity[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 112 + i] == record->trading_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 142 + i] == record->instrument_identification_code_type[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 146 + i] == record->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 158 + i] == record->price_notation[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 162 + i] == record->price_major_currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 165 + i] == record->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 185 + i] == record->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 188 + i] == record->venue_of_execution_alpha_4[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 192 + i] == record->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 222 + i] == record->pt_ref_price_waiver_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 226 + i] == record->trading_system[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 230 + i] == record->market_closing_price_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 234 + i] == record->pt_algo_trade[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 238 + i] == record->pt_cancellation_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 242 + i] == record->pt_amendment_flag[i]); }
  assert(wire[at + 246] == record->reserved_1);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 247 + i] == record->reserved_3[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 250 + i] == record->reserved_20[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 270 + i] == record->reserved_4[i]); }
  assert(wire[at + 274] == record->trade_qualifier);
  assert(wire[at + 275] == record->market_mechanism);
  assert(wire[at + 276] == record->trading_mode);
  assert(wire[at + 277] == record->transaction_category);
  assert(wire[at + 278] == record->negotiation_indicator);
  assert(wire[at + 279] == record->agency_cross_indicator);
  assert(wire[at + 280] == record->modification_indicator);
  assert(wire[at + 281] == record->reference_price_indicator);
  assert(wire[at + 282] == record->special_dividend_indicator);
  assert(wire[at + 283] == record->off_book_automated_indicator);
  assert(wire[at + 284] == record->price_formation_indicator);
  assert(wire[at + 285] == record->algorithmic_indicator);
  assert(wire[at + 286] == record->post_trade_deferral_reason);
  assert(wire[at + 287] == record->deferral_enrichment_type);
  assert(wire[at + 288] == record->duplicative_indicator);
}

/* what was read of Mifid Ii Trade Message is what was written, byte for byte */
static void equal_mifid_ii_trade_message(const MifidIiTradeMessage *read, const MifidIiTradeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 52; i++) { assert(read->transaction_identification_code[i] == written->transaction_identification_code[i]); }
  assert(read->trade_type == written->trade_type);
  assert(read->auction_type == written->auction_type);
  for (size_t i = 0; i < 20; i++) { assert(read->mi_fid_price[i] == written->mi_fid_price[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->mi_fid_quantity[i] == written->mi_fid_quantity[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->trading_date_and_time[i] == written->trading_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_identification_code_type[i] == written->instrument_identification_code_type[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->instrument_identification_code[i] == written->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_notation[i] == written->price_notation[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->price_major_currency[i] == written->price_major_currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->notional_amount[i] == written->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->notional_currency[i] == written->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->venue_of_execution_alpha_4[i] == written->venue_of_execution_alpha_4[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->publication_date_and_time[i] == written->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_ref_price_waiver_flag[i] == written->pt_ref_price_waiver_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trading_system[i] == written->trading_system[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_closing_price_flag[i] == written->market_closing_price_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_algo_trade[i] == written->pt_algo_trade[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_cancellation_flag[i] == written->pt_cancellation_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_amendment_flag[i] == written->pt_amendment_flag[i]); }
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 3; i++) { assert(read->reserved_3[i] == written->reserved_3[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->reserved_20[i] == written->reserved_20[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  assert(read->trade_qualifier == written->trade_qualifier);
  assert(read->market_mechanism == written->market_mechanism);
  assert(read->trading_mode == written->trading_mode);
  assert(read->transaction_category == written->transaction_category);
  assert(read->negotiation_indicator == written->negotiation_indicator);
  assert(read->agency_cross_indicator == written->agency_cross_indicator);
  assert(read->modification_indicator == written->modification_indicator);
  assert(read->reference_price_indicator == written->reference_price_indicator);
  assert(read->special_dividend_indicator == written->special_dividend_indicator);
  assert(read->off_book_automated_indicator == written->off_book_automated_indicator);
  assert(read->price_formation_indicator == written->price_formation_indicator);
  assert(read->algorithmic_indicator == written->algorithmic_indicator);
  assert(read->post_trade_deferral_reason == written->post_trade_deferral_reason);
  assert(read->deferral_enrichment_type == written->deferral_enrichment_type);
  assert(read->duplicative_indicator == written->duplicative_indicator);
}

/* Mifid Ii Trade Message: written and read back, then read and written back */
static void check_mifid_ii_trade_message(void) {
  MifidIiTradeMessage sent;
  MifidIiTradeMessage got;
  uint8_t wire[289];
  uint8_t again[289];

  any_mifid_ii_trade_message(&sent);
  assert(encode_mifid_ii_trade_message(&sent, wire, 0) == 289);
  lies_mifid_ii_trade_message(&sent, wire, 0);
  assert(decode_mifid_ii_trade_message(&got, wire, 0) == 289);
  equal_mifid_ii_trade_message(&got, &sent);

  for (size_t i = 0; i < 289; i++) { wire[i] = arbitrary(); }
  assert(decode_mifid_ii_trade_message(&got, wire, 0) == 289);
  assert(encode_mifid_ii_trade_message(&got, again, 0) == 289);
  for (size_t i = 0; i < 289; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mifid Ii Trade Cross Message: 307 bytes --------------------------------- */

/* Sent to indicate a MiFID compliant cross trade */
typedef struct {
  uint8_t timestamp[8];                            /* bytes 0 to 7 */
  uint8_t source_venue[2];                         /* bytes 8 to 9 */
  uint8_t instrument[8];                           /* bytes 10 to 17 */
  uint8_t transaction_identification_code[52];     /* bytes 18 to 69 */
  uint8_t cross_id[20];                            /* bytes 70 to 89 */
  uint8_t cross_type;                              /* byte 90 */
  uint8_t mi_fid_price[20];                        /* bytes 91 to 110 */
  uint8_t mi_fid_quantity[20];                     /* bytes 111 to 130 */
  uint8_t trading_date_and_time[30];               /* bytes 131 to 160 */
  uint8_t instrument_identification_code_type[4];  /* bytes 161 to 164 */
  uint8_t instrument_identification_code[12];      /* bytes 165 to 176 */
  uint8_t price_notation[4];                       /* bytes 177 to 180 */
  uint8_t price_major_currency[3];                 /* bytes 181 to 183 */
  uint8_t notional_amount[20];                     /* bytes 184 to 203 */
  uint8_t notional_currency[3];                    /* bytes 204 to 206 */
  uint8_t venue_of_execution_alpha_4[4];           /* bytes 207 to 210 */
  uint8_t publication_date_and_time[30];           /* bytes 211 to 240 */
  uint8_t reserved_4[4];                           /* bytes 241 to 244 */
  uint8_t nt_pre_trade_waiver_flag[4];             /* bytes 245 to 248 */
  uint8_t pt_algo_trade[4];                        /* bytes 249 to 252 */
  uint8_t second_reserved_4[4];                    /* bytes 253 to 256 */
  uint8_t pt_cancellation_flag[4];                 /* bytes 257 to 260 */
  uint8_t pt_amendment_flag[4];                    /* bytes 261 to 264 */
  uint8_t reserved_1;                              /* byte 265 */
  uint8_t reserved_3[3];                           /* bytes 266 to 268 */
  uint8_t reserved_20[20];                         /* bytes 269 to 288 */
  uint8_t trading_system[4];                       /* bytes 289 to 292 */
  uint8_t market_mechanism;                        /* byte 293 */
  uint8_t trading_mode;                            /* byte 294 */
  uint8_t transaction_category;                    /* byte 295 */
  uint8_t negotiation_indicator;                   /* byte 296 */
  uint8_t agency_cross_indicator;                  /* byte 297 */
  uint8_t modification_indicator;                  /* byte 298 */
  uint8_t reference_price_indicator;               /* byte 299 */
  uint8_t special_dividend_indicator;              /* byte 300 */
  uint8_t off_book_automated_indicator;            /* byte 301 */
  uint8_t price_formation_indicator;               /* byte 302 */
  uint8_t algorithmic_indicator;                   /* byte 303 */
  uint8_t post_trade_deferral_reason;              /* byte 304 */
  uint8_t deferral_enrichment_type;                /* byte 305 */
  uint8_t duplicative_indicator;                   /* byte 306 */
} MifidIiTradeCrossMessage;

/* any Mifid Ii Trade Cross Message at all: every byte one the checker chooses */
static void any_mifid_ii_trade_cross_message(MifidIiTradeCrossMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cross_id[i] = arbitrary(); }
  record->cross_type = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->mi_fid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->mi_fid_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->trading_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_identification_code_type[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->price_major_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution_alpha_4[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->publication_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->nt_pre_trade_waiver_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_algo_trade[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->second_reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_cancellation_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_amendment_flag[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->reserved_20[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trading_system[i] = arbitrary(); }
  record->market_mechanism = arbitrary();
  record->trading_mode = arbitrary();
  record->transaction_category = arbitrary();
  record->negotiation_indicator = arbitrary();
  record->agency_cross_indicator = arbitrary();
  record->modification_indicator = arbitrary();
  record->reference_price_indicator = arbitrary();
  record->special_dividend_indicator = arbitrary();
  record->off_book_automated_indicator = arbitrary();
  record->price_formation_indicator = arbitrary();
  record->algorithmic_indicator = arbitrary();
  record->post_trade_deferral_reason = arbitrary();
  record->deferral_enrichment_type = arbitrary();
  record->duplicative_indicator = arbitrary();
}

/* Mifid Ii Trade Cross Message to the wire: 307 bytes from at, returning where the next byte goes */
static size_t encode_mifid_ii_trade_cross_message(const MifidIiTradeCrossMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 52; i++) { wire[at++] = record->transaction_identification_code[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cross_id[i]; }
  wire[at++] = record->cross_type;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mi_fid_price[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mi_fid_quantity[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->trading_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_identification_code_type[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->instrument_identification_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_notation[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->price_major_currency[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->notional_amount[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->notional_currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->venue_of_execution_alpha_4[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->publication_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nt_pre_trade_waiver_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_algo_trade[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->second_reserved_4[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_cancellation_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_amendment_flag[i]; }
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->reserved_3[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->reserved_20[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_system[i]; }
  wire[at++] = record->market_mechanism;
  wire[at++] = record->trading_mode;
  wire[at++] = record->transaction_category;
  wire[at++] = record->negotiation_indicator;
  wire[at++] = record->agency_cross_indicator;
  wire[at++] = record->modification_indicator;
  wire[at++] = record->reference_price_indicator;
  wire[at++] = record->special_dividend_indicator;
  wire[at++] = record->off_book_automated_indicator;
  wire[at++] = record->price_formation_indicator;
  wire[at++] = record->algorithmic_indicator;
  wire[at++] = record->post_trade_deferral_reason;
  wire[at++] = record->deferral_enrichment_type;
  wire[at++] = record->duplicative_indicator;

  return at;
}

/* Mifid Ii Trade Cross Message off the wire: 307 bytes from at, returning where the next byte lies */
static size_t decode_mifid_ii_trade_cross_message(MifidIiTradeCrossMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cross_id[i] = wire[at++]; }
  record->cross_type = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->mi_fid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->mi_fid_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->trading_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_identification_code_type[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->price_major_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution_alpha_4[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->publication_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->nt_pre_trade_waiver_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_algo_trade[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->second_reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_cancellation_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_amendment_flag[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->reserved_20[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trading_system[i] = wire[at++]; }
  record->market_mechanism = wire[at++];
  record->trading_mode = wire[at++];
  record->transaction_category = wire[at++];
  record->negotiation_indicator = wire[at++];
  record->agency_cross_indicator = wire[at++];
  record->modification_indicator = wire[at++];
  record->reference_price_indicator = wire[at++];
  record->special_dividend_indicator = wire[at++];
  record->off_book_automated_indicator = wire[at++];
  record->price_formation_indicator = wire[at++];
  record->algorithmic_indicator = wire[at++];
  record->post_trade_deferral_reason = wire[at++];
  record->deferral_enrichment_type = wire[at++];
  record->duplicative_indicator = wire[at++];

  return at;
}

/* every field of Mifid Ii Trade Cross Message lies on the wire at its own offset */
static void lies_mifid_ii_trade_cross_message(const MifidIiTradeCrossMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 52; i++) { assert(wire[at + 18 + i] == record->transaction_identification_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 70 + i] == record->cross_id[i]); }
  assert(wire[at + 90] == record->cross_type);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 91 + i] == record->mi_fid_price[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 111 + i] == record->mi_fid_quantity[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 131 + i] == record->trading_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 161 + i] == record->instrument_identification_code_type[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 165 + i] == record->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 177 + i] == record->price_notation[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 181 + i] == record->price_major_currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 184 + i] == record->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 204 + i] == record->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 207 + i] == record->venue_of_execution_alpha_4[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 211 + i] == record->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 241 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 245 + i] == record->nt_pre_trade_waiver_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 249 + i] == record->pt_algo_trade[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 253 + i] == record->second_reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 257 + i] == record->pt_cancellation_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 261 + i] == record->pt_amendment_flag[i]); }
  assert(wire[at + 265] == record->reserved_1);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 266 + i] == record->reserved_3[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 269 + i] == record->reserved_20[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 289 + i] == record->trading_system[i]); }
  assert(wire[at + 293] == record->market_mechanism);
  assert(wire[at + 294] == record->trading_mode);
  assert(wire[at + 295] == record->transaction_category);
  assert(wire[at + 296] == record->negotiation_indicator);
  assert(wire[at + 297] == record->agency_cross_indicator);
  assert(wire[at + 298] == record->modification_indicator);
  assert(wire[at + 299] == record->reference_price_indicator);
  assert(wire[at + 300] == record->special_dividend_indicator);
  assert(wire[at + 301] == record->off_book_automated_indicator);
  assert(wire[at + 302] == record->price_formation_indicator);
  assert(wire[at + 303] == record->algorithmic_indicator);
  assert(wire[at + 304] == record->post_trade_deferral_reason);
  assert(wire[at + 305] == record->deferral_enrichment_type);
  assert(wire[at + 306] == record->duplicative_indicator);
}

/* what was read of Mifid Ii Trade Cross Message is what was written, byte for byte */
static void equal_mifid_ii_trade_cross_message(const MifidIiTradeCrossMessage *read, const MifidIiTradeCrossMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 52; i++) { assert(read->transaction_identification_code[i] == written->transaction_identification_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cross_id[i] == written->cross_id[i]); }
  assert(read->cross_type == written->cross_type);
  for (size_t i = 0; i < 20; i++) { assert(read->mi_fid_price[i] == written->mi_fid_price[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->mi_fid_quantity[i] == written->mi_fid_quantity[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->trading_date_and_time[i] == written->trading_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_identification_code_type[i] == written->instrument_identification_code_type[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->instrument_identification_code[i] == written->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_notation[i] == written->price_notation[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->price_major_currency[i] == written->price_major_currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->notional_amount[i] == written->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->notional_currency[i] == written->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->venue_of_execution_alpha_4[i] == written->venue_of_execution_alpha_4[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->publication_date_and_time[i] == written->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->nt_pre_trade_waiver_flag[i] == written->nt_pre_trade_waiver_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_algo_trade[i] == written->pt_algo_trade[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->second_reserved_4[i] == written->second_reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_cancellation_flag[i] == written->pt_cancellation_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_amendment_flag[i] == written->pt_amendment_flag[i]); }
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 3; i++) { assert(read->reserved_3[i] == written->reserved_3[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->reserved_20[i] == written->reserved_20[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trading_system[i] == written->trading_system[i]); }
  assert(read->market_mechanism == written->market_mechanism);
  assert(read->trading_mode == written->trading_mode);
  assert(read->transaction_category == written->transaction_category);
  assert(read->negotiation_indicator == written->negotiation_indicator);
  assert(read->agency_cross_indicator == written->agency_cross_indicator);
  assert(read->modification_indicator == written->modification_indicator);
  assert(read->reference_price_indicator == written->reference_price_indicator);
  assert(read->special_dividend_indicator == written->special_dividend_indicator);
  assert(read->off_book_automated_indicator == written->off_book_automated_indicator);
  assert(read->price_formation_indicator == written->price_formation_indicator);
  assert(read->algorithmic_indicator == written->algorithmic_indicator);
  assert(read->post_trade_deferral_reason == written->post_trade_deferral_reason);
  assert(read->deferral_enrichment_type == written->deferral_enrichment_type);
  assert(read->duplicative_indicator == written->duplicative_indicator);
}

/* Mifid Ii Trade Cross Message: written and read back, then read and written back */
static void check_mifid_ii_trade_cross_message(void) {
  MifidIiTradeCrossMessage sent;
  MifidIiTradeCrossMessage got;
  uint8_t wire[307];
  uint8_t again[307];

  any_mifid_ii_trade_cross_message(&sent);
  assert(encode_mifid_ii_trade_cross_message(&sent, wire, 0) == 307);
  lies_mifid_ii_trade_cross_message(&sent, wire, 0);
  assert(decode_mifid_ii_trade_cross_message(&got, wire, 0) == 307);
  equal_mifid_ii_trade_cross_message(&got, &sent);

  for (size_t i = 0; i < 307; i++) { wire[i] = arbitrary(); }
  assert(decode_mifid_ii_trade_cross_message(&got, wire, 0) == 307);
  assert(encode_mifid_ii_trade_cross_message(&got, again, 0) == 307);
  for (size_t i = 0; i < 307; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mifid Ii Order Book Update Message: 175 bytes --------------------------- */

/* Aggregated order book price level update published on the MiFID II Pre Trade service */
typedef struct {
  uint8_t timestamp[8];                            /* bytes 0 to 7 */
  uint8_t instrument[8];                           /* bytes 8 to 15 */
  uint8_t source_venue[2];                         /* bytes 16 to 17 */
  uint8_t level_identifier;                        /* byte 18 */
  uint8_t update_date_and_time[30];                /* bytes 19 to 48 */
  uint8_t instrument_identification_code[12];      /* bytes 49 to 60 */
  uint8_t order_book_side[4];                      /* bytes 61 to 64 */
  uint8_t price_mi_fid_decimal_20[20];             /* bytes 65 to 84 */
  uint8_t price_currency[3];                       /* bytes 85 to 87 */
  uint8_t price_notation[4];                       /* bytes 88 to 91 */
  uint8_t quantity[20];                            /* bytes 92 to 111 */
  uint8_t aggregated_no_of_orders_and_quotes[20];  /* bytes 112 to 131 */
  uint8_t venue[4];                                /* bytes 132 to 135 */
  uint8_t trading_system[4];                       /* bytes 136 to 139 */
  uint8_t trading_system_phase[4];                 /* bytes 140 to 143 */
  uint8_t publication_date_and_time[30];           /* bytes 144 to 173 */
  uint8_t order_book_update;                       /* byte 174 */
} MifidIiOrderBookUpdateMessage;

/* any Mifid Ii Order Book Update Message at all: every byte one the checker chooses */
static void any_mifid_ii_order_book_update_message(MifidIiOrderBookUpdateMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  record->level_identifier = arbitrary();
  for (size_t i = 0; i < 30; i++) { record->update_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_side[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->price_mi_fid_decimal_20[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->price_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->aggregated_no_of_orders_and_quotes[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->venue[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trading_system[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trading_system_phase[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->publication_date_and_time[i] = arbitrary(); }
  record->order_book_update = arbitrary();
}

/* Mifid Ii Order Book Update Message to the wire: 175 bytes from at, returning where the next byte goes */
static size_t encode_mifid_ii_order_book_update_message(const MifidIiOrderBookUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  wire[at++] = record->level_identifier;
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->update_date_and_time[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->instrument_identification_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_side[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->price_mi_fid_decimal_20[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->price_currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_notation[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->aggregated_no_of_orders_and_quotes[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->venue[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_system[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_system_phase[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->publication_date_and_time[i]; }
  wire[at++] = record->order_book_update;

  return at;
}

/* Mifid Ii Order Book Update Message off the wire: 175 bytes from at, returning where the next byte lies */
static size_t decode_mifid_ii_order_book_update_message(MifidIiOrderBookUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  record->level_identifier = wire[at++];
  for (size_t i = 0; i < 30; i++) { record->update_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_side[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->price_mi_fid_decimal_20[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->price_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->aggregated_no_of_orders_and_quotes[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->venue[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trading_system[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trading_system_phase[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->publication_date_and_time[i] = wire[at++]; }
  record->order_book_update = wire[at++];

  return at;
}

/* every field of Mifid Ii Order Book Update Message lies on the wire at its own offset */
static void lies_mifid_ii_order_book_update_message(const MifidIiOrderBookUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->source_venue[i]); }
  assert(wire[at + 18] == record->level_identifier);
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 19 + i] == record->update_date_and_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 49 + i] == record->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 61 + i] == record->order_book_side[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 65 + i] == record->price_mi_fid_decimal_20[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 85 + i] == record->price_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 88 + i] == record->price_notation[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 92 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 112 + i] == record->aggregated_no_of_orders_and_quotes[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 132 + i] == record->venue[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 136 + i] == record->trading_system[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 140 + i] == record->trading_system_phase[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 144 + i] == record->publication_date_and_time[i]); }
  assert(wire[at + 174] == record->order_book_update);
}

/* what was read of Mifid Ii Order Book Update Message is what was written, byte for byte */
static void equal_mifid_ii_order_book_update_message(const MifidIiOrderBookUpdateMessage *read, const MifidIiOrderBookUpdateMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  assert(read->level_identifier == written->level_identifier);
  for (size_t i = 0; i < 30; i++) { assert(read->update_date_and_time[i] == written->update_date_and_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->instrument_identification_code[i] == written->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_side[i] == written->order_book_side[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->price_mi_fid_decimal_20[i] == written->price_mi_fid_decimal_20[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->price_currency[i] == written->price_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_notation[i] == written->price_notation[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->aggregated_no_of_orders_and_quotes[i] == written->aggregated_no_of_orders_and_quotes[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->venue[i] == written->venue[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trading_system[i] == written->trading_system[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trading_system_phase[i] == written->trading_system_phase[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->publication_date_and_time[i] == written->publication_date_and_time[i]); }
  assert(read->order_book_update == written->order_book_update);
}

/* Mifid Ii Order Book Update Message: written and read back, then read and written back */
static void check_mifid_ii_order_book_update_message(void) {
  MifidIiOrderBookUpdateMessage sent;
  MifidIiOrderBookUpdateMessage got;
  uint8_t wire[175];
  uint8_t again[175];

  any_mifid_ii_order_book_update_message(&sent);
  assert(encode_mifid_ii_order_book_update_message(&sent, wire, 0) == 175);
  lies_mifid_ii_order_book_update_message(&sent, wire, 0);
  assert(decode_mifid_ii_order_book_update_message(&got, wire, 0) == 175);
  equal_mifid_ii_order_book_update_message(&got, &sent);

  for (size_t i = 0; i < 175; i++) { wire[i] = arbitrary(); }
  assert(decode_mifid_ii_order_book_update_message(&got, wire, 0) == 175);
  assert(encode_mifid_ii_order_book_update_message(&got, again, 0) == 175);
  for (size_t i = 0; i < 175; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_unit_header();
  check_message_header();
  check_login_request_message();
  check_recovery_request_message();
  check_login_response_message();
  check_recovery_response_message();
  check_replay_and_recovery_complete_message();
  check_system_event_message();
  check_instrument_directory_extended_message();
  check_instrument_status_message();
  check_add_order_incremental_message();
  check_top_of_book_message();
  check_order_book_clear_message();
  check_trade_message();
  check_trade_cross_message();
  check_statistics_snapshot_message();
  check_mifid_ii_trade_message();
  check_mifid_ii_trade_cross_message();
  check_mifid_ii_order_book_update_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
