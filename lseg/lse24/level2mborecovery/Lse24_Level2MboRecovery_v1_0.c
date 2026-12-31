// lseg/lse24/level2mborecovery/Lse24_Level2MboRecovery_v1_0.c
/*
 * London Stock Exchange Level 2 MBO Recovery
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

/* Used by the server to respond to a snapshot request on the Snapshot channel. */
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

/* ---- Instrument Status Message: 27 bytes ------------------------------------- */

/* Used to communicate scheduled and unscheduled session changes. When sent in the recovery channel, used to indicate the current trading status of an instrument. */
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

/* ---- Add Order Mbo Message: 64 bytes ----------------------------------------- */

/* Indicates the first order of a given side of an MBO snapshot. */
typedef struct {
  uint8_t timestamp[8];     /* bytes 0 to 7 */
  uint8_t order_id[8];      /* bytes 8 to 15 */
  uint8_t side;             /* byte 16 */
  uint8_t size[8];          /* bytes 17 to 24 */
  uint8_t instrument[8];    /* bytes 25 to 32 */
  uint8_t price[8];         /* bytes 33 to 40 */
  uint8_t reserved_8[8];    /* bytes 41 to 48 */
  uint8_t source_venue[2];  /* bytes 49 to 50 */
  uint8_t order_book_type;  /* byte 51 */
  uint8_t participant[11];  /* bytes 52 to 62 */
  uint8_t depth;            /* byte 63 */
} AddOrderMboMessage;

/* any Add Order Mbo Message at all: every byte one the checker chooses */
static void any_add_order_mbo_message(AddOrderMboMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 11; i++) { record->participant[i] = arbitrary(); }
  record->depth = arbitrary();
}

/* Add Order Mbo Message to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_add_order_mbo_message(const AddOrderMboMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->participant[i]; }
  wire[at++] = record->depth;

  return at;
}

/* Add Order Mbo Message off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_add_order_mbo_message(AddOrderMboMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 11; i++) { record->participant[i] = wire[at++]; }
  record->depth = wire[at++];

  return at;
}

/* every field of Add Order Mbo Message lies on the wire at its own offset */
static void lies_add_order_mbo_message(const AddOrderMboMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->order_id[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 17 + i] == record->size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 25 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 33 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 41 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 49 + i] == record->source_venue[i]); }
  assert(wire[at + 51] == record->order_book_type);
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 52 + i] == record->participant[i]); }
  assert(wire[at + 63] == record->depth);
}

/* what was read of Add Order Mbo Message is what was written, byte for byte */
static void equal_add_order_mbo_message(const AddOrderMboMessage *read, const AddOrderMboMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->size[i] == written->size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 11; i++) { assert(read->participant[i] == written->participant[i]); }
  assert(read->depth == written->depth);
}

/* Add Order Mbo Message: written and read back, then read and written back */
static void check_add_order_mbo_message(void) {
  AddOrderMboMessage sent;
  AddOrderMboMessage got;
  uint8_t wire[64];
  uint8_t again[64];

  any_add_order_mbo_message(&sent);
  assert(encode_add_order_mbo_message(&sent, wire, 0) == 64);
  lies_add_order_mbo_message(&sent, wire, 0);
  assert(decode_add_order_mbo_message(&got, wire, 0) == 64);
  equal_add_order_mbo_message(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order_mbo_message(&got, wire, 0) == 64);
  assert(encode_add_order_mbo_message(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Order Short Mbo Message: 43 bytes ----------------------------------- */

/* Used to indicate individual orders of an MBO snapshot. */
typedef struct {
  uint8_t order_id[8];      /* bytes 0 to 7 */
  uint8_t size[8];          /* bytes 8 to 15 */
  uint8_t price[8];         /* bytes 16 to 23 */
  uint8_t reserved_8[8];    /* bytes 24 to 31 */
  uint8_t participant[11];  /* bytes 32 to 42 */
} AddOrderShortMboMessage;

/* any Add Order Short Mbo Message at all: every byte one the checker chooses */
static void any_add_order_short_mbo_message(AddOrderShortMboMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->participant[i] = arbitrary(); }
}

/* Add Order Short Mbo Message to the wire: 43 bytes from at, returning where the next byte goes */
static size_t encode_add_order_short_mbo_message(const AddOrderShortMboMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->participant[i]; }

  return at;
}

/* Add Order Short Mbo Message off the wire: 43 bytes from at, returning where the next byte lies */
static size_t decode_add_order_short_mbo_message(AddOrderShortMboMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->participant[i] = wire[at++]; }

  return at;
}

/* every field of Add Order Short Mbo Message lies on the wire at its own offset */
static void lies_add_order_short_mbo_message(const AddOrderShortMboMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 32 + i] == record->participant[i]); }
}

/* what was read of Add Order Short Mbo Message is what was written, byte for byte */
static void equal_add_order_short_mbo_message(const AddOrderShortMboMessage *read, const AddOrderShortMboMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->size[i] == written->size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->participant[i] == written->participant[i]); }
}

/* Add Order Short Mbo Message: written and read back, then read and written back */
static void check_add_order_short_mbo_message(void) {
  AddOrderShortMboMessage sent;
  AddOrderShortMboMessage got;
  uint8_t wire[43];
  uint8_t again[43];

  any_add_order_short_mbo_message(&sent);
  assert(encode_add_order_short_mbo_message(&sent, wire, 0) == 43);
  lies_add_order_short_mbo_message(&sent, wire, 0);
  assert(decode_add_order_short_mbo_message(&got, wire, 0) == 43);
  equal_add_order_short_mbo_message(&got, &sent);

  for (size_t i = 0; i < 43; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order_short_mbo_message(&got, wire, 0) == 43);
  assert(encode_add_order_short_mbo_message(&got, again, 0) == 43);
  for (size_t i = 0; i < 43; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Book Clear Message: 19 bytes -------------------------------------- */

/* Sent to instruct recipients to remove all orders from the order book for the specified instrument. */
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

/* Sent to indicate trades executed on supported markets. */
typedef struct {
  uint8_t timestamp[8];                /* bytes 0 to 7 */
  uint8_t transaction_time[8];         /* bytes 8 to 15 */
  uint8_t source_venue[2];             /* bytes 16 to 17 */
  uint8_t executed_size[8];            /* bytes 18 to 25 */
  uint8_t instrument[8];               /* bytes 26 to 33 */
  uint8_t price[8];                    /* bytes 34 to 41 */
  uint8_t venue_of_execution;          /* byte 42 */
  uint8_t reserved_7[7];               /* bytes 43 to 49 */
  uint8_t trade_id[8];                 /* bytes 50 to 57 */
  uint8_t trade_type;                  /* byte 58 */
  uint8_t auction_type;                /* byte 59 */
  uint8_t trade_flags;                 /* byte 60 */
  uint8_t hidden_execution_indicator;  /* byte 61 */
  uint8_t trade_qualifier;             /* byte 62 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->executed_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->venue_of_execution = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = arbitrary(); }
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
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->venue_of_execution;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->reserved_7[i]; }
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
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->venue_of_execution = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = wire[at++]; }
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
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->price[i]); }
  assert(wire[at + 42] == record->venue_of_execution);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 43 + i] == record->reserved_7[i]); }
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
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->venue_of_execution == written->venue_of_execution);
  for (size_t i = 0; i < 7; i++) { assert(read->reserved_7[i] == written->reserved_7[i]); }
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

/* ---- Instrument Directory Extended Message: 310 bytes ------------------------ */

/* Used to disseminate reference data information of equity instruments. */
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
  uint8_t reserved_1;                               /* byte 222 */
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
  record->reserved_1 = arbitrary();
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
  wire[at++] = record->reserved_1;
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
  record->reserved_1 = wire[at++];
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
  assert(wire[at + 222] == record->reserved_1);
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
  assert(read->reserved_1 == written->reserved_1);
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

/* ---- Statistics Snapshot Message: 270 bytes ---------------------------------- */

/* A snapshot of an instrument's statistics that is used for recovery. */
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
  check_instrument_status_message();
  check_add_order_mbo_message();
  check_add_order_short_mbo_message();
  check_order_book_clear_message();
  check_trade_message();
  check_instrument_directory_extended_message();
  check_statistics_snapshot_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
