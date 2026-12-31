// lseg/turquoise/replay/Turquoise_Replay_v24_4.c
/*
 * London Stock Exchange Replay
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

/* ---- Replay Request Message: 12 bytes ---------------------------------------- */

/* Used by the client to request a retransmission of messages on the replay channel. */
typedef struct {
  uint8_t first_message[4];  /* bytes 0 to 3 */
  uint8_t count[4];          /* bytes 4 to 7 */
  uint8_t request_id[4];     /* bytes 8 to 11 */
} ReplayRequestMessage;

/* any Replay Request Message at all: every byte one the checker chooses */
static void any_replay_request_message(ReplayRequestMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->first_message[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->count[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = arbitrary(); }
}

/* Replay Request Message to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_replay_request_message(const ReplayRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->first_message[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->count[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->request_id[i]; }

  return at;
}

/* Replay Request Message off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_replay_request_message(ReplayRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->first_message[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->count[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = wire[at++]; }

  return at;
}

/* every field of Replay Request Message lies on the wire at its own offset */
static void lies_replay_request_message(const ReplayRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->first_message[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->count[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->request_id[i]); }
}

/* what was read of Replay Request Message is what was written, byte for byte */
static void equal_replay_request_message(const ReplayRequestMessage *read, const ReplayRequestMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->first_message[i] == written->first_message[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->count[i] == written->count[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->request_id[i] == written->request_id[i]); }
}

/* Replay Request Message: written and read back, then read and written back */
static void check_replay_request_message(void) {
  ReplayRequestMessage sent;
  ReplayRequestMessage got;
  uint8_t wire[12];
  uint8_t again[12];

  any_replay_request_message(&sent);
  assert(encode_replay_request_message(&sent, wire, 0) == 12);
  lies_replay_request_message(&sent, wire, 0);
  assert(decode_replay_request_message(&got, wire, 0) == 12);
  equal_replay_request_message(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_replay_request_message(&got, wire, 0) == 12);
  assert(encode_replay_request_message(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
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

/* ---- Replay Response Message: 13 bytes --------------------------------------- */

/* Used by the server to respond to a retransmission request on the replay channel. */
typedef struct {
  uint8_t first_message[4];  /* bytes 0 to 3 */
  uint8_t count[4];          /* bytes 4 to 7 */
  uint8_t replay_status;     /* byte 8 */
  uint8_t request_id[4];     /* bytes 9 to 12 */
} ReplayResponseMessage;

/* any Replay Response Message at all: every byte one the checker chooses */
static void any_replay_response_message(ReplayResponseMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->first_message[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->count[i] = arbitrary(); }
  record->replay_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = arbitrary(); }
}

/* Replay Response Message to the wire: 13 bytes from at, returning where the next byte goes */
static size_t encode_replay_response_message(const ReplayResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->first_message[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->count[i]; }
  wire[at++] = record->replay_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->request_id[i]; }

  return at;
}

/* Replay Response Message off the wire: 13 bytes from at, returning where the next byte lies */
static size_t decode_replay_response_message(ReplayResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->first_message[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->count[i] = wire[at++]; }
  record->replay_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = wire[at++]; }

  return at;
}

/* every field of Replay Response Message lies on the wire at its own offset */
static void lies_replay_response_message(const ReplayResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->first_message[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->count[i]); }
  assert(wire[at + 8] == record->replay_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 9 + i] == record->request_id[i]); }
}

/* what was read of Replay Response Message is what was written, byte for byte */
static void equal_replay_response_message(const ReplayResponseMessage *read, const ReplayResponseMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->first_message[i] == written->first_message[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->count[i] == written->count[i]); }
  assert(read->replay_status == written->replay_status);
  for (size_t i = 0; i < 4; i++) { assert(read->request_id[i] == written->request_id[i]); }
}

/* Replay Response Message: written and read back, then read and written back */
static void check_replay_response_message(void) {
  ReplayResponseMessage sent;
  ReplayResponseMessage got;
  uint8_t wire[13];
  uint8_t again[13];

  any_replay_response_message(&sent);
  assert(encode_replay_response_message(&sent, wire, 0) == 13);
  lies_replay_response_message(&sent, wire, 0);
  assert(decode_replay_response_message(&got, wire, 0) == 13);
  equal_replay_response_message(&got, &sent);

  for (size_t i = 0; i < 13; i++) { wire[i] = arbitrary(); }
  assert(decode_replay_response_message(&got, wire, 0) == 13);
  assert(encode_replay_response_message(&got, again, 0) == 13);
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

/* ---- Instrument Directory Message: 138 bytes --------------------------------- */

/* Used to disseminate a common and limited set of data for all configured instrument types, except strategy instruments, on the real-time channels */
typedef struct {
  uint8_t timestamp[8];                           /* bytes 0 to 7 */
  uint8_t instrument[8];                          /* bytes 8 to 15 */
  uint8_t isin[12];                               /* bytes 16 to 27 */
  uint8_t allowed_book_types;                     /* byte 28 */
  uint8_t source_venue[2];                        /* bytes 29 to 30 */
  uint8_t venue_instrument_id[11];                /* bytes 31 to 41 */
  uint8_t tick_id[2];                             /* bytes 42 to 43 */
  uint8_t price_band_tolerances[8];               /* bytes 44 to 51 */
  uint8_t dynamic_circuit_breaker_tolerances[8];  /* bytes 52 to 59 */
  uint8_t static_circuit_breaker_tolerances[8];   /* bytes 60 to 67 */
  uint8_t segment[6];                             /* bytes 68 to 73 */
  uint8_t reserved_12[12];                        /* bytes 74 to 85 */
  uint8_t reserved_11[11];                        /* bytes 86 to 96 */
  uint8_t currency[3];                            /* bytes 97 to 99 */
  uint8_t reserved_1;                             /* byte 100 */
  uint8_t reserved_4[4];                          /* bytes 101 to 104 */
  uint8_t average_daily_turnover_adt[8];          /* bytes 105 to 112 */
  uint8_t reserved_8[8];                          /* bytes 113 to 120 */
  uint8_t second_reserved_1;                      /* byte 121 */
  uint8_t second_reserved_8[8];                   /* bytes 122 to 129 */
  uint8_t third_reserved_8[8];                    /* bytes 130 to 137 */
} InstrumentDirectoryMessage;

/* any Instrument Directory Message at all: every byte one the checker chooses */
static void any_instrument_directory_message(InstrumentDirectoryMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  record->allowed_book_types = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->venue_instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tick_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_band_tolerances[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->dynamic_circuit_breaker_tolerances[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->static_circuit_breaker_tolerances[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->reserved_11[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->average_daily_turnover_adt[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  record->second_reserved_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = arbitrary(); }
}

/* Instrument Directory Message to the wire: 138 bytes from at, returning where the next byte goes */
static size_t encode_instrument_directory_message(const InstrumentDirectoryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  wire[at++] = record->allowed_book_types;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->venue_instrument_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tick_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_band_tolerances[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->dynamic_circuit_breaker_tolerances[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->static_circuit_breaker_tolerances[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->segment[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->reserved_12[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->reserved_11[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->average_daily_turnover_adt[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  wire[at++] = record->second_reserved_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->second_reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->third_reserved_8[i]; }

  return at;
}

/* Instrument Directory Message off the wire: 138 bytes from at, returning where the next byte lies */
static size_t decode_instrument_directory_message(InstrumentDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  record->allowed_book_types = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->venue_instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tick_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_band_tolerances[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->dynamic_circuit_breaker_tolerances[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->static_circuit_breaker_tolerances[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->reserved_11[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->average_daily_turnover_adt[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  record->second_reserved_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = wire[at++]; }

  return at;
}

/* every field of Instrument Directory Message lies on the wire at its own offset */
static void lies_instrument_directory_message(const InstrumentDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 16 + i] == record->isin[i]); }
  assert(wire[at + 28] == record->allowed_book_types);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 29 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 31 + i] == record->venue_instrument_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 42 + i] == record->tick_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->price_band_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->dynamic_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->static_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 68 + i] == record->segment[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 74 + i] == record->reserved_12[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 86 + i] == record->reserved_11[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 97 + i] == record->currency[i]); }
  assert(wire[at + 100] == record->reserved_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 101 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 105 + i] == record->average_daily_turnover_adt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 113 + i] == record->reserved_8[i]); }
  assert(wire[at + 121] == record->second_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 122 + i] == record->second_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 130 + i] == record->third_reserved_8[i]); }
}

/* what was read of Instrument Directory Message is what was written, byte for byte */
static void equal_instrument_directory_message(const InstrumentDirectoryMessage *read, const InstrumentDirectoryMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  assert(read->allowed_book_types == written->allowed_book_types);
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->venue_instrument_id[i] == written->venue_instrument_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tick_id[i] == written->tick_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_band_tolerances[i] == written->price_band_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->dynamic_circuit_breaker_tolerances[i] == written->dynamic_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->static_circuit_breaker_tolerances[i] == written->static_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->segment[i] == written->segment[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->reserved_12[i] == written->reserved_12[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->reserved_11[i] == written->reserved_11[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->average_daily_turnover_adt[i] == written->average_daily_turnover_adt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  assert(read->second_reserved_1 == written->second_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(read->second_reserved_8[i] == written->second_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->third_reserved_8[i] == written->third_reserved_8[i]); }
}

/* Instrument Directory Message: written and read back, then read and written back */
static void check_instrument_directory_message(void) {
  InstrumentDirectoryMessage sent;
  InstrumentDirectoryMessage got;
  uint8_t wire[138];
  uint8_t again[138];

  any_instrument_directory_message(&sent);
  assert(encode_instrument_directory_message(&sent, wire, 0) == 138);
  lies_instrument_directory_message(&sent, wire, 0);
  assert(decode_instrument_directory_message(&got, wire, 0) == 138);
  equal_instrument_directory_message(&got, &sent);

  for (size_t i = 0; i < 138; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_directory_message(&got, wire, 0) == 138);
  assert(encode_instrument_directory_message(&got, again, 0) == 138);
  for (size_t i = 0; i < 138; i++) { assert(again[i] == wire[i]); }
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
  uint8_t price[8];             /* bytes 33 to 40 */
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
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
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
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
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
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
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
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 33 + i] == record->price[i]); }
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
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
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

/* ---- Order Modify Message: 77 bytes ------------------------------------------ */

/* Sent to instruct recipients to update an order's price and/or size on the retrospective order book */
typedef struct {
  uint8_t timestamp[8];          /* bytes 0 to 7 */
  uint8_t order_id[8];           /* bytes 8 to 15 */
  uint8_t instrument[8];         /* bytes 16 to 23 */
  uint8_t side;                  /* byte 24 */
  uint8_t order_modify_flags;    /* byte 25 */
  uint8_t order_book_type;       /* byte 26 */
  uint8_t new_quantity[8];       /* bytes 27 to 34 */
  uint8_t new_price[8];          /* bytes 35 to 42 */
  uint8_t reserved_8[8];         /* bytes 43 to 50 */
  uint8_t source_venue[2];       /* bytes 51 to 52 */
  uint8_t previous_price[8];     /* bytes 53 to 60 */
  uint8_t previous_quantity[8];  /* bytes 61 to 68 */
  uint8_t transaction_time[8];   /* bytes 69 to 76 */
} OrderModifyMessage;

/* any Order Modify Message at all: every byte one the checker chooses */
static void any_order_modify_message(OrderModifyMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  record->side = arbitrary();
  record->order_modify_flags = arbitrary();
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->new_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->new_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->previous_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->previous_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
}

/* Order Modify Message to the wire: 77 bytes from at, returning where the next byte goes */
static size_t encode_order_modify_message(const OrderModifyMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  wire[at++] = record->side;
  wire[at++] = record->order_modify_flags;
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->new_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->new_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->previous_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->previous_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }

  return at;
}

/* Order Modify Message off the wire: 77 bytes from at, returning where the next byte lies */
static size_t decode_order_modify_message(OrderModifyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  record->side = wire[at++];
  record->order_modify_flags = wire[at++];
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->new_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->new_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->previous_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->previous_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }

  return at;
}

/* every field of Order Modify Message lies on the wire at its own offset */
static void lies_order_modify_message(const OrderModifyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->instrument[i]); }
  assert(wire[at + 24] == record->side);
  assert(wire[at + 25] == record->order_modify_flags);
  assert(wire[at + 26] == record->order_book_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 27 + i] == record->new_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 35 + i] == record->new_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 43 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 51 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 53 + i] == record->previous_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 61 + i] == record->previous_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 69 + i] == record->transaction_time[i]); }
}

/* what was read of Order Modify Message is what was written, byte for byte */
static void equal_order_modify_message(const OrderModifyMessage *read, const OrderModifyMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  assert(read->side == written->side);
  assert(read->order_modify_flags == written->order_modify_flags);
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 8; i++) { assert(read->new_quantity[i] == written->new_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->new_price[i] == written->new_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->previous_price[i] == written->previous_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->previous_quantity[i] == written->previous_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
}

/* Order Modify Message: written and read back, then read and written back */
static void check_order_modify_message(void) {
  OrderModifyMessage sent;
  OrderModifyMessage got;
  uint8_t wire[77];
  uint8_t again[77];

  any_order_modify_message(&sent);
  assert(encode_order_modify_message(&sent, wire, 0) == 77);
  lies_order_modify_message(&sent, wire, 0);
  assert(decode_order_modify_message(&got, wire, 0) == 77);
  equal_order_modify_message(&got, &sent);

  for (size_t i = 0; i < 77; i++) { wire[i] = arbitrary(); }
  assert(decode_order_modify_message(&got, wire, 0) == 77);
  assert(encode_order_modify_message(&got, again, 0) == 77);
  for (size_t i = 0; i < 77; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Delete Message: 52 bytes ------------------------------------------ */

/* Sent to instruct recipients to delete an order from the retrospective order book */
typedef struct {
  uint8_t timestamp[8];          /* bytes 0 to 7 */
  uint8_t order_id[8];           /* bytes 8 to 15 */
  uint8_t instrument[8];         /* bytes 16 to 23 */
  uint8_t side;                  /* byte 24 */
  uint8_t order_book_type;       /* byte 25 */
  uint8_t source_venue[2];       /* bytes 26 to 27 */
  uint8_t previous_price[8];     /* bytes 28 to 35 */
  uint8_t previous_quantity[8];  /* bytes 36 to 43 */
  uint8_t transaction_time[8];   /* bytes 44 to 51 */
} OrderDeleteMessage;

/* any Order Delete Message at all: every byte one the checker chooses */
static void any_order_delete_message(OrderDeleteMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  record->side = arbitrary();
  record->order_book_type = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->previous_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->previous_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
}

/* Order Delete Message to the wire: 52 bytes from at, returning where the next byte goes */
static size_t encode_order_delete_message(const OrderDeleteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  wire[at++] = record->side;
  wire[at++] = record->order_book_type;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->previous_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->previous_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }

  return at;
}

/* Order Delete Message off the wire: 52 bytes from at, returning where the next byte lies */
static size_t decode_order_delete_message(OrderDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  record->side = wire[at++];
  record->order_book_type = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->previous_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->previous_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }

  return at;
}

/* every field of Order Delete Message lies on the wire at its own offset */
static void lies_order_delete_message(const OrderDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->instrument[i]); }
  assert(wire[at + 24] == record->side);
  assert(wire[at + 25] == record->order_book_type);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 26 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->previous_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->previous_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->transaction_time[i]); }
}

/* what was read of Order Delete Message is what was written, byte for byte */
static void equal_order_delete_message(const OrderDeleteMessage *read, const OrderDeleteMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  assert(read->side == written->side);
  assert(read->order_book_type == written->order_book_type);
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->previous_price[i] == written->previous_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->previous_quantity[i] == written->previous_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
}

/* Order Delete Message: written and read back, then read and written back */
static void check_order_delete_message(void) {
  OrderDeleteMessage sent;
  OrderDeleteMessage got;
  uint8_t wire[52];
  uint8_t again[52];

  any_order_delete_message(&sent);
  assert(encode_order_delete_message(&sent, wire, 0) == 52);
  lies_order_delete_message(&sent, wire, 0);
  assert(decode_order_delete_message(&got, wire, 0) == 52);
  equal_order_delete_message(&got, &sent);

  for (size_t i = 0; i < 52; i++) { wire[i] = arbitrary(); }
  assert(decode_order_delete_message(&got, wire, 0) == 52);
  assert(encode_order_delete_message(&got, again, 0) == 52);
  for (size_t i = 0; i < 52; i++) { assert(again[i] == wire[i]); }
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
  uint8_t timestamp[8];                /* bytes 0 to 7 */
  uint8_t transaction_time[8];         /* bytes 8 to 15 */
  uint8_t source_venue[2];             /* bytes 16 to 17 */
  uint8_t executed_size[8];            /* bytes 18 to 25 */
  uint8_t instrument[8];               /* bytes 26 to 33 */
  uint8_t price[8];                    /* bytes 34 to 41 */
  uint8_t reserved_8[8];               /* bytes 42 to 49 */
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
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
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
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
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
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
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
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->reserved_8[i]); }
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
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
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
  uint8_t price[8];             /* bytes 34 to 41 */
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
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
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
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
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
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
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
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->price[i]); }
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
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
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

/* ---- Statistics Message: 74 bytes -------------------------------------------- */

/* Contains a set of statistics that are updated frequently, usually as a result of executions */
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
} StatisticsMessage;

/* any Statistics Message at all: every byte one the checker chooses */
static void any_statistics_message(StatisticsMessage *record) {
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
}

/* Statistics Message to the wire: 74 bytes from at, returning where the next byte goes */
static size_t encode_statistics_message(const StatisticsMessage *record, uint8_t *wire, size_t at) {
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

  return at;
}

/* Statistics Message off the wire: 74 bytes from at, returning where the next byte lies */
static size_t decode_statistics_message(StatisticsMessage *record, const uint8_t *wire, size_t at) {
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

  return at;
}

/* every field of Statistics Message lies on the wire at its own offset */
static void lies_statistics_message(const StatisticsMessage *record, const uint8_t *wire, size_t at) {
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
}

/* what was read of Statistics Message is what was written, byte for byte */
static void equal_statistics_message(const StatisticsMessage *read, const StatisticsMessage *written) {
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
}

/* Statistics Message: written and read back, then read and written back */
static void check_statistics_message(void) {
  StatisticsMessage sent;
  StatisticsMessage got;
  uint8_t wire[74];
  uint8_t again[74];

  any_statistics_message(&sent);
  assert(encode_statistics_message(&sent, wire, 0) == 74);
  lies_statistics_message(&sent, wire, 0);
  assert(decode_statistics_message(&got, wire, 0) == 74);
  equal_statistics_message(&got, &sent);

  for (size_t i = 0; i < 74; i++) { wire[i] = arbitrary(); }
  assert(decode_statistics_message(&got, wire, 0) == 74);
  assert(encode_statistics_message(&got, again, 0) == 74);
  for (size_t i = 0; i < 74; i++) { assert(again[i] == wire[i]); }
}

/* ---- Statistics Update Message: 47 bytes ------------------------------------- */

/* Contains a set of statistics that are not updated frequently */
typedef struct {
  uint8_t timestamp[8];                     /* bytes 0 to 7 */
  uint8_t instrument[8];                    /* bytes 8 to 15 */
  uint8_t source_venue[2];                  /* bytes 16 to 17 */
  uint8_t statistic_type[2];                /* bytes 18 to 19 */
  uint8_t statistic_price[8];               /* bytes 20 to 27 */
  uint8_t statistic_size[8];                /* bytes 28 to 35 */
  uint8_t auction_type;                     /* byte 36 */
  uint8_t imbalance_quantity[8];            /* bytes 37 to 44 */
  uint8_t auction_info;                     /* byte 45 */
  uint8_t opening_closing_price_indicator;  /* byte 46 */
} StatisticsUpdateMessage;

/* any Statistics Update Message at all: every byte one the checker chooses */
static void any_statistics_update_message(StatisticsUpdateMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->statistic_type[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->statistic_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->statistic_size[i] = arbitrary(); }
  record->auction_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->imbalance_quantity[i] = arbitrary(); }
  record->auction_info = arbitrary();
  record->opening_closing_price_indicator = arbitrary();
}

/* Statistics Update Message to the wire: 47 bytes from at, returning where the next byte goes */
static size_t encode_statistics_update_message(const StatisticsUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->statistic_type[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->statistic_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->statistic_size[i]; }
  wire[at++] = record->auction_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->imbalance_quantity[i]; }
  wire[at++] = record->auction_info;
  wire[at++] = record->opening_closing_price_indicator;

  return at;
}

/* Statistics Update Message off the wire: 47 bytes from at, returning where the next byte lies */
static size_t decode_statistics_update_message(StatisticsUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->statistic_type[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->statistic_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->statistic_size[i] = wire[at++]; }
  record->auction_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->imbalance_quantity[i] = wire[at++]; }
  record->auction_info = wire[at++];
  record->opening_closing_price_indicator = wire[at++];

  return at;
}

/* every field of Statistics Update Message lies on the wire at its own offset */
static void lies_statistics_update_message(const StatisticsUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->statistic_type[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->statistic_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->statistic_size[i]); }
  assert(wire[at + 36] == record->auction_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 37 + i] == record->imbalance_quantity[i]); }
  assert(wire[at + 45] == record->auction_info);
  assert(wire[at + 46] == record->opening_closing_price_indicator);
}

/* what was read of Statistics Update Message is what was written, byte for byte */
static void equal_statistics_update_message(const StatisticsUpdateMessage *read, const StatisticsUpdateMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->statistic_type[i] == written->statistic_type[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->statistic_price[i] == written->statistic_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->statistic_size[i] == written->statistic_size[i]); }
  assert(read->auction_type == written->auction_type);
  for (size_t i = 0; i < 8; i++) { assert(read->imbalance_quantity[i] == written->imbalance_quantity[i]); }
  assert(read->auction_info == written->auction_info);
  assert(read->opening_closing_price_indicator == written->opening_closing_price_indicator);
}

/* Statistics Update Message: written and read back, then read and written back */
static void check_statistics_update_message(void) {
  StatisticsUpdateMessage sent;
  StatisticsUpdateMessage got;
  uint8_t wire[47];
  uint8_t again[47];

  any_statistics_update_message(&sent);
  assert(encode_statistics_update_message(&sent, wire, 0) == 47);
  lies_statistics_update_message(&sent, wire, 0);
  assert(decode_statistics_update_message(&got, wire, 0) == 47);
  equal_statistics_update_message(&got, &sent);

  for (size_t i = 0; i < 47; i++) { wire[i] = arbitrary(); }
  assert(decode_statistics_update_message(&got, wire, 0) == 47);
  assert(encode_statistics_update_message(&got, again, 0) == 47);
  for (size_t i = 0; i < 47; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mifid Ii Trade Message: 283 bytes --------------------------------------- */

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
  uint8_t trading_date_and_time[27];               /* bytes 112 to 138 */
  uint8_t instrument_identification_code_type[4];  /* bytes 139 to 142 */
  uint8_t instrument_identification_code[12];      /* bytes 143 to 154 */
  uint8_t price_notation[4];                       /* bytes 155 to 158 */
  uint8_t price_major_currency[3];                 /* bytes 159 to 161 */
  uint8_t notional_amount[20];                     /* bytes 162 to 181 */
  uint8_t notional_currency[3];                    /* bytes 182 to 184 */
  uint8_t venue_of_execution[4];                   /* bytes 185 to 188 */
  uint8_t publication_date_and_time[27];           /* bytes 189 to 215 */
  uint8_t pt_ref_price_waiver_flag[4];             /* bytes 216 to 219 */
  uint8_t reserved_4[4];                           /* bytes 220 to 223 */
  uint8_t market_closing_price_flag[4];            /* bytes 224 to 227 */
  uint8_t pt_algo_trade[4];                        /* bytes 228 to 231 */
  uint8_t pt_cancellation_flag[4];                 /* bytes 232 to 235 */
  uint8_t pt_amendment_flag[4];                    /* bytes 236 to 239 */
  uint8_t reserved_1;                              /* byte 240 */
  uint8_t reserved_3[3];                           /* bytes 241 to 243 */
  uint8_t reserved_20[20];                         /* bytes 244 to 263 */
  uint8_t second_reserved_4[4];                    /* bytes 264 to 267 */
  uint8_t trade_qualifier;                         /* byte 268 */
  uint8_t market_mechanism;                        /* byte 269 */
  uint8_t trading_mode;                            /* byte 270 */
  uint8_t transaction_category;                    /* byte 271 */
  uint8_t negotiation_indicator;                   /* byte 272 */
  uint8_t agency_cross_indicator;                  /* byte 273 */
  uint8_t modification_indicator;                  /* byte 274 */
  uint8_t reference_price_indicator;               /* byte 275 */
  uint8_t special_dividend_indicator;              /* byte 276 */
  uint8_t off_book_automated_indicator;            /* byte 277 */
  uint8_t price_formation_indicator;               /* byte 278 */
  uint8_t algorithmic_indicator;                   /* byte 279 */
  uint8_t post_trade_deferral_reason;              /* byte 280 */
  uint8_t deferral_enrichment_type;                /* byte 281 */
  uint8_t duplicative_indicator;                   /* byte 282 */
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
  for (size_t i = 0; i < 27; i++) { record->trading_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_identification_code_type[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->price_major_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution[i] = arbitrary(); }
  for (size_t i = 0; i < 27; i++) { record->publication_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_ref_price_waiver_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_closing_price_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_algo_trade[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_cancellation_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_amendment_flag[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->reserved_20[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->second_reserved_4[i] = arbitrary(); }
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

/* Mifid Ii Trade Message to the wire: 283 bytes from at, returning where the next byte goes */
static size_t encode_mifid_ii_trade_message(const MifidIiTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 52; i++) { wire[at++] = record->transaction_identification_code[i]; }
  wire[at++] = record->trade_type;
  wire[at++] = record->auction_type;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mi_fid_price[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mi_fid_quantity[i]; }
  for (size_t i = 0; i < 27; i++) { wire[at++] = record->trading_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_identification_code_type[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->instrument_identification_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_notation[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->price_major_currency[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->notional_amount[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->notional_currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->venue_of_execution[i]; }
  for (size_t i = 0; i < 27; i++) { wire[at++] = record->publication_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_ref_price_waiver_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_closing_price_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_algo_trade[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_cancellation_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_amendment_flag[i]; }
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->reserved_3[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->reserved_20[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->second_reserved_4[i]; }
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

/* Mifid Ii Trade Message off the wire: 283 bytes from at, returning where the next byte lies */
static size_t decode_mifid_ii_trade_message(MifidIiTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = wire[at++]; }
  record->trade_type = wire[at++];
  record->auction_type = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->mi_fid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->mi_fid_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 27; i++) { record->trading_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_identification_code_type[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->price_major_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution[i] = wire[at++]; }
  for (size_t i = 0; i < 27; i++) { record->publication_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_ref_price_waiver_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_closing_price_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_algo_trade[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_cancellation_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_amendment_flag[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->reserved_20[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->second_reserved_4[i] = wire[at++]; }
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
  for (size_t i = 0; i < 27; i++) { assert(wire[at + 112 + i] == record->trading_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 139 + i] == record->instrument_identification_code_type[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 143 + i] == record->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 155 + i] == record->price_notation[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 159 + i] == record->price_major_currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 162 + i] == record->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 182 + i] == record->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 185 + i] == record->venue_of_execution[i]); }
  for (size_t i = 0; i < 27; i++) { assert(wire[at + 189 + i] == record->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 216 + i] == record->pt_ref_price_waiver_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 220 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 224 + i] == record->market_closing_price_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 228 + i] == record->pt_algo_trade[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 232 + i] == record->pt_cancellation_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 236 + i] == record->pt_amendment_flag[i]); }
  assert(wire[at + 240] == record->reserved_1);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 241 + i] == record->reserved_3[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 244 + i] == record->reserved_20[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 264 + i] == record->second_reserved_4[i]); }
  assert(wire[at + 268] == record->trade_qualifier);
  assert(wire[at + 269] == record->market_mechanism);
  assert(wire[at + 270] == record->trading_mode);
  assert(wire[at + 271] == record->transaction_category);
  assert(wire[at + 272] == record->negotiation_indicator);
  assert(wire[at + 273] == record->agency_cross_indicator);
  assert(wire[at + 274] == record->modification_indicator);
  assert(wire[at + 275] == record->reference_price_indicator);
  assert(wire[at + 276] == record->special_dividend_indicator);
  assert(wire[at + 277] == record->off_book_automated_indicator);
  assert(wire[at + 278] == record->price_formation_indicator);
  assert(wire[at + 279] == record->algorithmic_indicator);
  assert(wire[at + 280] == record->post_trade_deferral_reason);
  assert(wire[at + 281] == record->deferral_enrichment_type);
  assert(wire[at + 282] == record->duplicative_indicator);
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
  for (size_t i = 0; i < 27; i++) { assert(read->trading_date_and_time[i] == written->trading_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_identification_code_type[i] == written->instrument_identification_code_type[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->instrument_identification_code[i] == written->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_notation[i] == written->price_notation[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->price_major_currency[i] == written->price_major_currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->notional_amount[i] == written->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->notional_currency[i] == written->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->venue_of_execution[i] == written->venue_of_execution[i]); }
  for (size_t i = 0; i < 27; i++) { assert(read->publication_date_and_time[i] == written->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_ref_price_waiver_flag[i] == written->pt_ref_price_waiver_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_closing_price_flag[i] == written->market_closing_price_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_algo_trade[i] == written->pt_algo_trade[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_cancellation_flag[i] == written->pt_cancellation_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_amendment_flag[i] == written->pt_amendment_flag[i]); }
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 3; i++) { assert(read->reserved_3[i] == written->reserved_3[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->reserved_20[i] == written->reserved_20[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->second_reserved_4[i] == written->second_reserved_4[i]); }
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
  uint8_t wire[283];
  uint8_t again[283];

  any_mifid_ii_trade_message(&sent);
  assert(encode_mifid_ii_trade_message(&sent, wire, 0) == 283);
  lies_mifid_ii_trade_message(&sent, wire, 0);
  assert(decode_mifid_ii_trade_message(&got, wire, 0) == 283);
  equal_mifid_ii_trade_message(&got, &sent);

  for (size_t i = 0; i < 283; i++) { wire[i] = arbitrary(); }
  assert(decode_mifid_ii_trade_message(&got, wire, 0) == 283);
  assert(encode_mifid_ii_trade_message(&got, again, 0) == 283);
  for (size_t i = 0; i < 283; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mi Fid Ii Trade Cross Message: 301 bytes -------------------------------- */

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
  uint8_t trading_date_and_time[27];               /* bytes 131 to 157 */
  uint8_t instrument_identification_code_type[4];  /* bytes 158 to 161 */
  uint8_t instrument_identification_code[12];      /* bytes 162 to 173 */
  uint8_t price_notation[4];                       /* bytes 174 to 177 */
  uint8_t price_major_currency[3];                 /* bytes 178 to 180 */
  uint8_t notional_amount[20];                     /* bytes 181 to 200 */
  uint8_t notional_currency[3];                    /* bytes 201 to 203 */
  uint8_t venue_of_execution[4];                   /* bytes 204 to 207 */
  uint8_t publication_date_and_time[27];           /* bytes 208 to 234 */
  uint8_t reserved_4[4];                           /* bytes 235 to 238 */
  uint8_t nt_pre_trade_waiver_flag[4];             /* bytes 239 to 242 */
  uint8_t pt_algo_trade[4];                        /* bytes 243 to 246 */
  uint8_t second_reserved_4[4];                    /* bytes 247 to 250 */
  uint8_t pt_cancellation_flag[4];                 /* bytes 251 to 254 */
  uint8_t pt_amendment_flag[4];                    /* bytes 255 to 258 */
  uint8_t reserved_1;                              /* byte 259 */
  uint8_t reserved_3[3];                           /* bytes 260 to 262 */
  uint8_t reserved_20[20];                         /* bytes 263 to 282 */
  uint8_t third_reserved_4[4];                     /* bytes 283 to 286 */
  uint8_t market_mechanism;                        /* byte 287 */
  uint8_t trading_mode;                            /* byte 288 */
  uint8_t transaction_category;                    /* byte 289 */
  uint8_t negotiation_indicator;                   /* byte 290 */
  uint8_t agency_cross_indicator;                  /* byte 291 */
  uint8_t modification_indicator;                  /* byte 292 */
  uint8_t reference_price_indicator;               /* byte 293 */
  uint8_t special_dividend_indicator;              /* byte 294 */
  uint8_t off_book_automated_indicator;            /* byte 295 */
  uint8_t price_formation_indicator;               /* byte 296 */
  uint8_t algorithmic_indicator;                   /* byte 297 */
  uint8_t post_trade_deferral_reason;              /* byte 298 */
  uint8_t deferral_enrichment_type;                /* byte 299 */
  uint8_t duplicative_indicator;                   /* byte 300 */
} MiFidIiTradeCrossMessage;

/* any Mi Fid Ii Trade Cross Message at all: every byte one the checker chooses */
static void any_mi_fid_ii_trade_cross_message(MiFidIiTradeCrossMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cross_id[i] = arbitrary(); }
  record->cross_type = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->mi_fid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->mi_fid_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 27; i++) { record->trading_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_identification_code_type[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->price_major_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution[i] = arbitrary(); }
  for (size_t i = 0; i < 27; i++) { record->publication_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->nt_pre_trade_waiver_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_algo_trade[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->second_reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_cancellation_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_amendment_flag[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->reserved_20[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->third_reserved_4[i] = arbitrary(); }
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

/* Mi Fid Ii Trade Cross Message to the wire: 301 bytes from at, returning where the next byte goes */
static size_t encode_mi_fid_ii_trade_cross_message(const MiFidIiTradeCrossMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 52; i++) { wire[at++] = record->transaction_identification_code[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cross_id[i]; }
  wire[at++] = record->cross_type;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mi_fid_price[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mi_fid_quantity[i]; }
  for (size_t i = 0; i < 27; i++) { wire[at++] = record->trading_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_identification_code_type[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->instrument_identification_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_notation[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->price_major_currency[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->notional_amount[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->notional_currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->venue_of_execution[i]; }
  for (size_t i = 0; i < 27; i++) { wire[at++] = record->publication_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nt_pre_trade_waiver_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_algo_trade[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->second_reserved_4[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_cancellation_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_amendment_flag[i]; }
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->reserved_3[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->reserved_20[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->third_reserved_4[i]; }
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

/* Mi Fid Ii Trade Cross Message off the wire: 301 bytes from at, returning where the next byte lies */
static size_t decode_mi_fid_ii_trade_cross_message(MiFidIiTradeCrossMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cross_id[i] = wire[at++]; }
  record->cross_type = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->mi_fid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->mi_fid_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 27; i++) { record->trading_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_identification_code_type[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->price_major_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution[i] = wire[at++]; }
  for (size_t i = 0; i < 27; i++) { record->publication_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->nt_pre_trade_waiver_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_algo_trade[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->second_reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_cancellation_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_amendment_flag[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->reserved_20[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->third_reserved_4[i] = wire[at++]; }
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

/* every field of Mi Fid Ii Trade Cross Message lies on the wire at its own offset */
static void lies_mi_fid_ii_trade_cross_message(const MiFidIiTradeCrossMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 52; i++) { assert(wire[at + 18 + i] == record->transaction_identification_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 70 + i] == record->cross_id[i]); }
  assert(wire[at + 90] == record->cross_type);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 91 + i] == record->mi_fid_price[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 111 + i] == record->mi_fid_quantity[i]); }
  for (size_t i = 0; i < 27; i++) { assert(wire[at + 131 + i] == record->trading_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 158 + i] == record->instrument_identification_code_type[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 162 + i] == record->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 174 + i] == record->price_notation[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 178 + i] == record->price_major_currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 181 + i] == record->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 201 + i] == record->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 204 + i] == record->venue_of_execution[i]); }
  for (size_t i = 0; i < 27; i++) { assert(wire[at + 208 + i] == record->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 235 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 239 + i] == record->nt_pre_trade_waiver_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 243 + i] == record->pt_algo_trade[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 247 + i] == record->second_reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 251 + i] == record->pt_cancellation_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 255 + i] == record->pt_amendment_flag[i]); }
  assert(wire[at + 259] == record->reserved_1);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 260 + i] == record->reserved_3[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 263 + i] == record->reserved_20[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 283 + i] == record->third_reserved_4[i]); }
  assert(wire[at + 287] == record->market_mechanism);
  assert(wire[at + 288] == record->trading_mode);
  assert(wire[at + 289] == record->transaction_category);
  assert(wire[at + 290] == record->negotiation_indicator);
  assert(wire[at + 291] == record->agency_cross_indicator);
  assert(wire[at + 292] == record->modification_indicator);
  assert(wire[at + 293] == record->reference_price_indicator);
  assert(wire[at + 294] == record->special_dividend_indicator);
  assert(wire[at + 295] == record->off_book_automated_indicator);
  assert(wire[at + 296] == record->price_formation_indicator);
  assert(wire[at + 297] == record->algorithmic_indicator);
  assert(wire[at + 298] == record->post_trade_deferral_reason);
  assert(wire[at + 299] == record->deferral_enrichment_type);
  assert(wire[at + 300] == record->duplicative_indicator);
}

/* what was read of Mi Fid Ii Trade Cross Message is what was written, byte for byte */
static void equal_mi_fid_ii_trade_cross_message(const MiFidIiTradeCrossMessage *read, const MiFidIiTradeCrossMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 52; i++) { assert(read->transaction_identification_code[i] == written->transaction_identification_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cross_id[i] == written->cross_id[i]); }
  assert(read->cross_type == written->cross_type);
  for (size_t i = 0; i < 20; i++) { assert(read->mi_fid_price[i] == written->mi_fid_price[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->mi_fid_quantity[i] == written->mi_fid_quantity[i]); }
  for (size_t i = 0; i < 27; i++) { assert(read->trading_date_and_time[i] == written->trading_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_identification_code_type[i] == written->instrument_identification_code_type[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->instrument_identification_code[i] == written->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_notation[i] == written->price_notation[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->price_major_currency[i] == written->price_major_currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->notional_amount[i] == written->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->notional_currency[i] == written->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->venue_of_execution[i] == written->venue_of_execution[i]); }
  for (size_t i = 0; i < 27; i++) { assert(read->publication_date_and_time[i] == written->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->nt_pre_trade_waiver_flag[i] == written->nt_pre_trade_waiver_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_algo_trade[i] == written->pt_algo_trade[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->second_reserved_4[i] == written->second_reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_cancellation_flag[i] == written->pt_cancellation_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_amendment_flag[i] == written->pt_amendment_flag[i]); }
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 3; i++) { assert(read->reserved_3[i] == written->reserved_3[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->reserved_20[i] == written->reserved_20[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->third_reserved_4[i] == written->third_reserved_4[i]); }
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

/* Mi Fid Ii Trade Cross Message: written and read back, then read and written back */
static void check_mi_fid_ii_trade_cross_message(void) {
  MiFidIiTradeCrossMessage sent;
  MiFidIiTradeCrossMessage got;
  uint8_t wire[301];
  uint8_t again[301];

  any_mi_fid_ii_trade_cross_message(&sent);
  assert(encode_mi_fid_ii_trade_cross_message(&sent, wire, 0) == 301);
  lies_mi_fid_ii_trade_cross_message(&sent, wire, 0);
  assert(decode_mi_fid_ii_trade_cross_message(&got, wire, 0) == 301);
  equal_mi_fid_ii_trade_cross_message(&got, &sent);

  for (size_t i = 0; i < 301; i++) { wire[i] = arbitrary(); }
  assert(decode_mi_fid_ii_trade_cross_message(&got, wire, 0) == 301);
  assert(encode_mi_fid_ii_trade_cross_message(&got, again, 0) == 301);
  for (size_t i = 0; i < 301; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Summary Message: 91 bytes ----------------------------------------- */

/* Trade Summary message is used to disseminate results of multi and single fill trade events */
typedef struct {
  uint8_t timestamp[8];                       /* bytes 0 to 7 */
  uint8_t instrument[8];                      /* bytes 8 to 15 */
  uint8_t source_venue[2];                    /* bytes 16 to 17 */
  uint8_t transaction_time[8];                /* bytes 18 to 25 */
  uint8_t far_price[8];                       /* bytes 26 to 33 */
  uint8_t total_executed_quantity[8];         /* bytes 34 to 41 */
  uint8_t total_hidden_executed_quantity[8];  /* bytes 42 to 49 */
  uint8_t deleted_order_quantity[8];          /* bytes 50 to 57 */
  uint8_t side;                               /* byte 58 */
  uint8_t best_bid_size[8];                   /* bytes 59 to 66 */
  uint8_t best_bid_price[8];                  /* bytes 67 to 74 */
  uint8_t best_offer_size[8];                 /* bytes 75 to 82 */
  uint8_t best_offer_price[8];                /* bytes 83 to 90 */
} TradeSummaryMessage;

/* any Trade Summary Message at all: every byte one the checker chooses */
static void any_trade_summary_message(TradeSummaryMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->far_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->total_executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->total_hidden_executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->deleted_order_quantity[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->best_bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_offer_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->best_offer_price[i] = arbitrary(); }
}

/* Trade Summary Message to the wire: 91 bytes from at, returning where the next byte goes */
static size_t encode_trade_summary_message(const TradeSummaryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transaction_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->far_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->total_executed_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->total_hidden_executed_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->deleted_order_quantity[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_bid_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_bid_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_offer_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->best_offer_price[i]; }

  return at;
}

/* Trade Summary Message off the wire: 91 bytes from at, returning where the next byte lies */
static size_t decode_trade_summary_message(TradeSummaryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transaction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->far_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->total_executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->total_hidden_executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->deleted_order_quantity[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->best_bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_offer_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->best_offer_price[i] = wire[at++]; }

  return at;
}

/* every field of Trade Summary Message lies on the wire at its own offset */
static void lies_trade_summary_message(const TradeSummaryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->transaction_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->far_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->total_executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->total_hidden_executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 50 + i] == record->deleted_order_quantity[i]); }
  assert(wire[at + 58] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 59 + i] == record->best_bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 67 + i] == record->best_bid_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 75 + i] == record->best_offer_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 83 + i] == record->best_offer_price[i]); }
}

/* what was read of Trade Summary Message is what was written, byte for byte */
static void equal_trade_summary_message(const TradeSummaryMessage *read, const TradeSummaryMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transaction_time[i] == written->transaction_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->far_price[i] == written->far_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->total_executed_quantity[i] == written->total_executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->total_hidden_executed_quantity[i] == written->total_hidden_executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->deleted_order_quantity[i] == written->deleted_order_quantity[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->best_bid_size[i] == written->best_bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_bid_price[i] == written->best_bid_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_offer_size[i] == written->best_offer_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->best_offer_price[i] == written->best_offer_price[i]); }
}

/* Trade Summary Message: written and read back, then read and written back */
static void check_trade_summary_message(void) {
  TradeSummaryMessage sent;
  TradeSummaryMessage got;
  uint8_t wire[91];
  uint8_t again[91];

  any_trade_summary_message(&sent);
  assert(encode_trade_summary_message(&sent, wire, 0) == 91);
  lies_trade_summary_message(&sent, wire, 0);
  assert(decode_trade_summary_message(&got, wire, 0) == 91);
  equal_trade_summary_message(&got, &sent);

  for (size_t i = 0; i < 91; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_summary_message(&got, wire, 0) == 91);
  assert(encode_trade_summary_message(&got, again, 0) == 91);
  for (size_t i = 0; i < 91; i++) { assert(again[i] == wire[i]); }
}

/* ---- Analytics Message: 106 bytes -------------------------------------------- */

/* Used to disseminate additional statistics including order book activity statistics */
typedef struct {
  uint8_t timestamp[8];                        /* bytes 0 to 7 */
  uint8_t instrument[8];                       /* bytes 8 to 15 */
  uint8_t source_venue[2];                     /* bytes 16 to 17 */
  uint8_t start_time[8];                       /* bytes 18 to 25 */
  uint8_t end_time[8];                         /* bytes 26 to 33 */
  uint8_t buy_order_count[4];                  /* bytes 34 to 37 */
  uint8_t sell_order_count[4];                 /* bytes 38 to 41 */
  uint8_t buy_order_size[8];                   /* bytes 42 to 49 */
  uint8_t sell_order_size[8];                  /* bytes 50 to 57 */
  uint8_t buy_order_cancellations[4];          /* bytes 58 to 61 */
  uint8_t sell_order_cancellations[4];         /* bytes 62 to 65 */
  uint8_t buy_limit_order_cancellations[4];    /* bytes 66 to 69 */
  uint8_t buy_market_order_cancellations[4];   /* bytes 70 to 73 */
  uint8_t sell_limit_order_cancellations[4];   /* bytes 74 to 77 */
  uint8_t sell_market_order_cancellations[4];  /* bytes 78 to 81 */
  uint8_t bid_ask_spread[8];                   /* bytes 82 to 89 */
  uint8_t vwap_buy[8];                         /* bytes 90 to 97 */
  uint8_t vwap_sell[8];                        /* bytes 98 to 105 */
} AnalyticsMessage;

/* any Analytics Message at all: every byte one the checker chooses */
static void any_analytics_message(AnalyticsMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->start_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->end_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->buy_order_count[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sell_order_count[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->buy_order_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sell_order_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->buy_order_cancellations[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sell_order_cancellations[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->buy_limit_order_cancellations[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->buy_market_order_cancellations[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sell_limit_order_cancellations[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sell_market_order_cancellations[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_ask_spread[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->vwap_buy[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->vwap_sell[i] = arbitrary(); }
}

/* Analytics Message to the wire: 106 bytes from at, returning where the next byte goes */
static size_t encode_analytics_message(const AnalyticsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->start_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->end_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->buy_order_count[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sell_order_count[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->buy_order_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sell_order_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->buy_order_cancellations[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sell_order_cancellations[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->buy_limit_order_cancellations[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->buy_market_order_cancellations[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sell_limit_order_cancellations[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sell_market_order_cancellations[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_ask_spread[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->vwap_buy[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->vwap_sell[i]; }

  return at;
}

/* Analytics Message off the wire: 106 bytes from at, returning where the next byte lies */
static size_t decode_analytics_message(AnalyticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->start_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->end_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->buy_order_count[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sell_order_count[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->buy_order_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sell_order_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->buy_order_cancellations[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sell_order_cancellations[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->buy_limit_order_cancellations[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->buy_market_order_cancellations[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sell_limit_order_cancellations[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sell_market_order_cancellations[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_ask_spread[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->vwap_buy[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->vwap_sell[i] = wire[at++]; }

  return at;
}

/* every field of Analytics Message lies on the wire at its own offset */
static void lies_analytics_message(const AnalyticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->start_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->end_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->buy_order_count[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 38 + i] == record->sell_order_count[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->buy_order_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 50 + i] == record->sell_order_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 58 + i] == record->buy_order_cancellations[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 62 + i] == record->sell_order_cancellations[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 66 + i] == record->buy_limit_order_cancellations[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 70 + i] == record->buy_market_order_cancellations[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 74 + i] == record->sell_limit_order_cancellations[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 78 + i] == record->sell_market_order_cancellations[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 82 + i] == record->bid_ask_spread[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 90 + i] == record->vwap_buy[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 98 + i] == record->vwap_sell[i]); }
}

/* what was read of Analytics Message is what was written, byte for byte */
static void equal_analytics_message(const AnalyticsMessage *read, const AnalyticsMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->start_time[i] == written->start_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->end_time[i] == written->end_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->buy_order_count[i] == written->buy_order_count[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sell_order_count[i] == written->sell_order_count[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->buy_order_size[i] == written->buy_order_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sell_order_size[i] == written->sell_order_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->buy_order_cancellations[i] == written->buy_order_cancellations[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sell_order_cancellations[i] == written->sell_order_cancellations[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->buy_limit_order_cancellations[i] == written->buy_limit_order_cancellations[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->buy_market_order_cancellations[i] == written->buy_market_order_cancellations[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sell_limit_order_cancellations[i] == written->sell_limit_order_cancellations[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sell_market_order_cancellations[i] == written->sell_market_order_cancellations[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_ask_spread[i] == written->bid_ask_spread[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->vwap_buy[i] == written->vwap_buy[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->vwap_sell[i] == written->vwap_sell[i]); }
}

/* Analytics Message: written and read back, then read and written back */
static void check_analytics_message(void) {
  AnalyticsMessage sent;
  AnalyticsMessage got;
  uint8_t wire[106];
  uint8_t again[106];

  any_analytics_message(&sent);
  assert(encode_analytics_message(&sent, wire, 0) == 106);
  lies_analytics_message(&sent, wire, 0);
  assert(decode_analytics_message(&got, wire, 0) == 106);
  equal_analytics_message(&got, &sent);

  for (size_t i = 0; i < 106; i++) { wire[i] = arbitrary(); }
  assert(decode_analytics_message(&got, wire, 0) == 106);
  assert(encode_analytics_message(&got, again, 0) == 106);
  for (size_t i = 0; i < 106; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_unit_header();
  check_message_header();
  check_login_request_message();
  check_replay_request_message();
  check_login_response_message();
  check_replay_response_message();
  check_replay_and_recovery_complete_message();
  check_system_event_message();
  check_instrument_directory_message();
  check_instrument_status_message();
  check_add_order_incremental_message();
  check_order_modify_message();
  check_order_delete_message();
  check_top_of_book_message();
  check_order_book_clear_message();
  check_trade_message();
  check_trade_cross_message();
  check_statistics_message();
  check_statistics_update_message();
  check_mifid_ii_trade_message();
  check_mi_fid_ii_trade_cross_message();
  check_trade_summary_message();
  check_analytics_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
