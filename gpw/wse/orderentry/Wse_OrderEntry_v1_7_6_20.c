// gpw/wse/orderentry/Wse_OrderEntry_v1_7_6_20.c
/*
 * Giełda Papierów Wartościowych w Warszawie Warsaw Stock Exchange Native Order Gateway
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

/* ---- Message Header: 24 bytes ------------------------------------------------ */

/* Every order gateway message opens with the same 24 byte header */
typedef struct {
  uint8_t message_length[2];    /* bytes 0 to 1 */
  uint8_t message_type[2];      /* bytes 2 to 3 */
  uint8_t sequence_number[4];   /* bytes 4 to 7 */
  uint8_t timestamp[8];         /* bytes 8 to 15 */
  uint8_t source_timestamp[8];  /* bytes 16 to 23 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_type[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->source_timestamp[i] = arbitrary(); }
}

/* Message Header to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_type[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->source_timestamp[i]; }

  return at;
}

/* Message Header off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_type[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->source_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->message_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->source_timestamp[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_type[i] == written->message_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->source_timestamp[i] == written->source_timestamp[i]); }
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[24];
  uint8_t again[24];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 24);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 24);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 24);
  assert(encode_message_header(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login: 20 bytes --------------------------------------------------------- */

/* The login message authenticates a user establishing a connection to the trading port service. The login message must be the first message sent by the client application to request the initiation of a trading port session */
typedef struct {
  uint8_t version[2];                /* bytes 0 to 1 */
  uint8_t token[8];                  /* bytes 2 to 9 */
  uint8_t connection_id[2];          /* bytes 10 to 11 */
  uint8_t next_expected_seq_num[4];  /* bytes 12 to 15 */
  uint8_t last_sent_seq_num[4];      /* bytes 16 to 19 */
} Login;

/* any Login at all: every byte one the checker chooses */
static void any_login(Login *record) {
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->token[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->connection_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->next_expected_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_sent_seq_num[i] = arbitrary(); }
}

/* Login to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_login(const Login *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->token[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->connection_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->next_expected_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_sent_seq_num[i]; }

  return at;
}

/* Login off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_login(Login *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->token[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->connection_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->next_expected_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_sent_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of Login lies on the wire at its own offset */
static void lies_login(const Login *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->version[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->token[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->connection_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->next_expected_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->last_sent_seq_num[i]); }
}

/* what was read of Login is what was written, byte for byte */
static void equal_login(const Login *read, const Login *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->token[i] == written->token[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->connection_id[i] == written->connection_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->next_expected_seq_num[i] == written->next_expected_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_sent_seq_num[i] == written->last_sent_seq_num[i]); }
}

/* Login: written and read back, then read and written back */
static void check_login(void) {
  Login sent;
  Login got;
  uint8_t wire[20];
  uint8_t again[20];

  any_login(&sent);
  assert(encode_login(&sent, wire, 0) == 20);
  lies_login(&sent, wire, 0);
  assert(decode_login(&got, wire, 0) == 20);
  equal_login(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_login(&got, wire, 0) == 20);
  assert(encode_login(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Response: 11 bytes ------------------------------------------------ */

/* The login response message. The result field describes the login status, indicating whether the login was successful or not (i.e. successful login) */
typedef struct {
  uint8_t login_result;              /* byte 0 */
  uint8_t next_expected_seq_num[4];  /* bytes 1 to 4 */
  uint8_t last_replay_seq_num[4];    /* bytes 5 to 8 */
  uint8_t session_id[2];             /* bytes 9 to 10 */
} LoginResponse;

/* any Login Response at all: every byte one the checker chooses */
static void any_login_response(LoginResponse *record) {
  record->login_result = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->next_expected_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_replay_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->session_id[i] = arbitrary(); }
}

/* Login Response to the wire: 11 bytes from at, returning where the next byte goes */
static size_t encode_login_response(const LoginResponse *record, uint8_t *wire, size_t at) {
  wire[at++] = record->login_result;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->next_expected_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_replay_seq_num[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->session_id[i]; }

  return at;
}

/* Login Response off the wire: 11 bytes from at, returning where the next byte lies */
static size_t decode_login_response(LoginResponse *record, const uint8_t *wire, size_t at) {
  record->login_result = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->next_expected_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_replay_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->session_id[i] = wire[at++]; }

  return at;
}

/* every field of Login Response lies on the wire at its own offset */
static void lies_login_response(const LoginResponse *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->login_result);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->next_expected_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->last_replay_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 9 + i] == record->session_id[i]); }
}

/* what was read of Login Response is what was written, byte for byte */
static void equal_login_response(const LoginResponse *read, const LoginResponse *written) {
  assert(read->login_result == written->login_result);
  for (size_t i = 0; i < 4; i++) { assert(read->next_expected_seq_num[i] == written->next_expected_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_replay_seq_num[i] == written->last_replay_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->session_id[i] == written->session_id[i]); }
}

/* Login Response: written and read back, then read and written back */
static void check_login_response(void) {
  LoginResponse sent;
  LoginResponse got;
  uint8_t wire[11];
  uint8_t again[11];

  any_login_response(&sent);
  assert(encode_login_response(&sent, wire, 0) == 11);
  lies_login_response(&sent, wire, 0);
  assert(decode_login_response(&got, wire, 0) == 11);
  equal_login_response(&got, &sent);

  for (size_t i = 0; i < 11; i++) { wire[i] = arbitrary(); }
  assert(decode_login_response(&got, wire, 0) == 11);
  assert(encode_login_response(&got, again, 0) == 11);
  for (size_t i = 0; i < 11; i++) { assert(again[i] == wire[i]); }
}

/* ---- Connection Close: 1 byte ------------------------------------------------ */

/* The ConnectionClose message confirms the termination of a session through the trading port service */
typedef struct {
  uint8_t connection_close_reason;  /* byte 0 */
} ConnectionClose;

/* any Connection Close at all: every byte one the checker chooses */
static void any_connection_close(ConnectionClose *record) {
  record->connection_close_reason = arbitrary();
}

/* Connection Close to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_connection_close(const ConnectionClose *record, uint8_t *wire, size_t at) {
  wire[at++] = record->connection_close_reason;

  return at;
}

/* Connection Close off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_connection_close(ConnectionClose *record, const uint8_t *wire, size_t at) {
  record->connection_close_reason = wire[at++];

  return at;
}

/* every field of Connection Close lies on the wire at its own offset */
static void lies_connection_close(const ConnectionClose *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->connection_close_reason);
}

/* what was read of Connection Close is what was written, byte for byte */
static void equal_connection_close(const ConnectionClose *read, const ConnectionClose *written) {
  assert(read->connection_close_reason == written->connection_close_reason);
}

/* Connection Close: written and read back, then read and written back */
static void check_connection_close(void) {
  ConnectionClose sent;
  ConnectionClose got;
  uint8_t wire[1];
  uint8_t again[1];

  any_connection_close(&sent);
  assert(encode_connection_close(&sent, wire, 0) == 1);
  lies_connection_close(&sent, wire, 0);
  assert(decode_connection_close(&got, wire, 0) == 1);
  equal_connection_close(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_connection_close(&got, wire, 0) == 1);
  assert(encode_connection_close(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- Reject: 5 bytes --------------------------------------------------------- */

/* The reject message is sent by the trading port service when receiving an erroneous message that cannot be further processed */
typedef struct {
  uint8_t ref_seq_num[4];  /* bytes 0 to 3 */
  uint8_t reject_reason;   /* byte 4 */
} Reject;

/* any Reject at all: every byte one the checker chooses */
static void any_reject(Reject *record) {
  for (size_t i = 0; i < 4; i++) { record->ref_seq_num[i] = arbitrary(); }
  record->reject_reason = arbitrary();
}

/* Reject to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_reject(const Reject *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ref_seq_num[i]; }
  wire[at++] = record->reject_reason;

  return at;
}

/* Reject off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_reject(Reject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->ref_seq_num[i] = wire[at++]; }
  record->reject_reason = wire[at++];

  return at;
}

/* every field of Reject lies on the wire at its own offset */
static void lies_reject(const Reject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->ref_seq_num[i]); }
  assert(wire[at + 4] == record->reject_reason);
}

/* what was read of Reject is what was written, byte for byte */
static void equal_reject(const Reject *read, const Reject *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->ref_seq_num[i] == written->ref_seq_num[i]); }
  assert(read->reject_reason == written->reject_reason);
}

/* Reject: written and read back, then read and written back */
static void check_reject(void) {
  Reject sent;
  Reject got;
  uint8_t wire[5];
  uint8_t again[5];

  any_reject(&sent);
  assert(encode_reject(&sent, wire, 0) == 5);
  lies_reject(&sent, wire, 0);
  assert(decode_reject(&got, wire, 0) == 5);
  equal_reject(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_reject(&got, wire, 0) == 5);
  assert(encode_reject(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Test: 8 bytes ----------------------------------------------------------- */

/* The internal message for a test purpose */
typedef struct {
  uint8_t target_timestamp[8];  /* bytes 0 to 7 */
} Test;

/* any Test at all: every byte one the checker chooses */
static void any_test(Test *record) {
  for (size_t i = 0; i < 8; i++) { record->target_timestamp[i] = arbitrary(); }
}

/* Test to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_test(const Test *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->target_timestamp[i]; }

  return at;
}

/* Test off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_test(Test *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->target_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Test lies on the wire at its own offset */
static void lies_test(const Test *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->target_timestamp[i]); }
}

/* what was read of Test is what was written, byte for byte */
static void equal_test(const Test *read, const Test *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->target_timestamp[i] == written->target_timestamp[i]); }
}

/* Test: written and read back, then read and written back */
static void check_test(void) {
  Test sent;
  Test got;
  uint8_t wire[8];
  uint8_t again[8];

  any_test(&sent);
  assert(encode_test(&sent, wire, 0) == 8);
  lies_test(&sent, wire, 0);
  assert(decode_test(&got, wire, 0) == 8);
  equal_test(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_test(&got, wire, 0) == 8);
  assert(encode_test(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Test Event: 201 bytes --------------------------------------------------- */

/* Test event */
typedef struct {
  uint8_t scenario_name[200];  /* bytes 0 to 199 */
  uint8_t event_type;          /* byte 200 */
} TestEvent;

/* any Test Event at all: every byte one the checker chooses */
static void any_test_event(TestEvent *record) {
  for (size_t i = 0; i < 200; i++) { record->scenario_name[i] = arbitrary(); }
  record->event_type = arbitrary();
}

/* Test Event to the wire: 201 bytes from at, returning where the next byte goes */
static size_t encode_test_event(const TestEvent *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 200; i++) { wire[at++] = record->scenario_name[i]; }
  wire[at++] = record->event_type;

  return at;
}

/* Test Event off the wire: 201 bytes from at, returning where the next byte lies */
static size_t decode_test_event(TestEvent *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 200; i++) { record->scenario_name[i] = wire[at++]; }
  record->event_type = wire[at++];

  return at;
}

/* every field of Test Event lies on the wire at its own offset */
static void lies_test_event(const TestEvent *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 200; i++) { assert(wire[at + 0 + i] == record->scenario_name[i]); }
  assert(wire[at + 200] == record->event_type);
}

/* what was read of Test Event is what was written, byte for byte */
static void equal_test_event(const TestEvent *read, const TestEvent *written) {
  for (size_t i = 0; i < 200; i++) { assert(read->scenario_name[i] == written->scenario_name[i]); }
  assert(read->event_type == written->event_type);
}

/* Test Event: written and read back, then read and written back */
static void check_test_event(void) {
  TestEvent sent;
  TestEvent got;
  uint8_t wire[201];
  uint8_t again[201];

  any_test_event(&sent);
  assert(encode_test_event(&sent, wire, 0) == 201);
  lies_test_event(&sent, wire, 0);
  assert(decode_test_event(&got, wire, 0) == 201);
  equal_test_event(&got, &sent);

  for (size_t i = 0; i < 201; i++) { wire[i] = arbitrary(); }
  assert(decode_test_event(&got, wire, 0) == 201);
  assert(encode_test_event(&got, again, 0) == 201);
  for (size_t i = 0; i < 201; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trading Session Status: 9 bytes ----------------------------------------- */

/* The Trading Session Status provides information on the status of a trading session */
typedef struct {
  uint8_t market_id[4];           /* bytes 0 to 3 */
  uint8_t date[4];                /* bytes 4 to 7 */
  uint8_t trading_session_event;  /* byte 8 */
} TradingSessionStatus;

/* any Trading Session Status at all: every byte one the checker chooses */
static void any_trading_session_status(TradingSessionStatus *record) {
  for (size_t i = 0; i < 4; i++) { record->market_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->date[i] = arbitrary(); }
  record->trading_session_event = arbitrary();
}

/* Trading Session Status to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_trading_session_status(const TradingSessionStatus *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->date[i]; }
  wire[at++] = record->trading_session_event;

  return at;
}

/* Trading Session Status off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_trading_session_status(TradingSessionStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->market_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->date[i] = wire[at++]; }
  record->trading_session_event = wire[at++];

  return at;
}

/* every field of Trading Session Status lies on the wire at its own offset */
static void lies_trading_session_status(const TradingSessionStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->market_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->date[i]); }
  assert(wire[at + 8] == record->trading_session_event);
}

/* what was read of Trading Session Status is what was written, byte for byte */
static void equal_trading_session_status(const TradingSessionStatus *read, const TradingSessionStatus *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->market_id[i] == written->market_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->date[i] == written->date[i]); }
  assert(read->trading_session_event == written->trading_session_event);
}

/* Trading Session Status: written and read back, then read and written back */
static void check_trading_session_status(void) {
  TradingSessionStatus sent;
  TradingSessionStatus got;
  uint8_t wire[9];
  uint8_t again[9];

  any_trading_session_status(&sent);
  assert(encode_trading_session_status(&sent, wire, 0) == 9);
  lies_trading_session_status(&sent, wire, 0);
  assert(decode_trading_session_status(&got, wire, 0) == 9);
  equal_trading_session_status(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_trading_session_status(&got, wire, 0) == 9);
  assert(encode_trading_session_status(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Client: 5 bytes --------------------------------------------------------- */

/* MifidField */
typedef struct {
  uint8_t short_code[4];  /* bytes 0 to 3 */
  uint8_t qualifier;      /* byte 4 */
} Client;

/* any Client at all: every byte one the checker chooses */
static void any_client(Client *record) {
  for (size_t i = 0; i < 4; i++) { record->short_code[i] = arbitrary(); }
  record->qualifier = arbitrary();
}

/* Client to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_client(const Client *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code[i]; }
  wire[at++] = record->qualifier;

  return at;
}

/* Client off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_client(Client *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->short_code[i] = wire[at++]; }
  record->qualifier = wire[at++];

  return at;
}

/* every field of Client lies on the wire at its own offset */
static void lies_client(const Client *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->short_code[i]); }
  assert(wire[at + 4] == record->qualifier);
}

/* what was read of Client is what was written, byte for byte */
static void equal_client(const Client *read, const Client *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->short_code[i] == written->short_code[i]); }
  assert(read->qualifier == written->qualifier);
}

/* Client: written and read back, then read and written back */
static void check_client(void) {
  Client sent;
  Client got;
  uint8_t wire[5];
  uint8_t again[5];

  any_client(&sent);
  assert(encode_client(&sent, wire, 0) == 5);
  lies_client(&sent, wire, 0);
  assert(decode_client(&got, wire, 0) == 5);
  equal_client(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_client(&got, wire, 0) == 5);
  assert(encode_client(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Executing Trader: 5 bytes ----------------------------------------------- */

/* MifidField */
typedef struct {
  uint8_t short_code[4];  /* bytes 0 to 3 */
  uint8_t qualifier;      /* byte 4 */
} ExecutingTrader;

/* any Executing Trader at all: every byte one the checker chooses */
static void any_executing_trader(ExecutingTrader *record) {
  for (size_t i = 0; i < 4; i++) { record->short_code[i] = arbitrary(); }
  record->qualifier = arbitrary();
}

/* Executing Trader to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_executing_trader(const ExecutingTrader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code[i]; }
  wire[at++] = record->qualifier;

  return at;
}

/* Executing Trader off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_executing_trader(ExecutingTrader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->short_code[i] = wire[at++]; }
  record->qualifier = wire[at++];

  return at;
}

/* every field of Executing Trader lies on the wire at its own offset */
static void lies_executing_trader(const ExecutingTrader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->short_code[i]); }
  assert(wire[at + 4] == record->qualifier);
}

/* what was read of Executing Trader is what was written, byte for byte */
static void equal_executing_trader(const ExecutingTrader *read, const ExecutingTrader *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->short_code[i] == written->short_code[i]); }
  assert(read->qualifier == written->qualifier);
}

/* Executing Trader: written and read back, then read and written back */
static void check_executing_trader(void) {
  ExecutingTrader sent;
  ExecutingTrader got;
  uint8_t wire[5];
  uint8_t again[5];

  any_executing_trader(&sent);
  assert(encode_executing_trader(&sent, wire, 0) == 5);
  lies_executing_trader(&sent, wire, 0);
  assert(decode_executing_trader(&got, wire, 0) == 5);
  equal_executing_trader(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_executing_trader(&got, wire, 0) == 5);
  assert(encode_executing_trader(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Investment Decision Maker: 5 bytes -------------------------------------- */

/* MifidField */
typedef struct {
  uint8_t short_code[4];  /* bytes 0 to 3 */
  uint8_t qualifier;      /* byte 4 */
} InvestmentDecisionMaker;

/* any Investment Decision Maker at all: every byte one the checker chooses */
static void any_investment_decision_maker(InvestmentDecisionMaker *record) {
  for (size_t i = 0; i < 4; i++) { record->short_code[i] = arbitrary(); }
  record->qualifier = arbitrary();
}

/* Investment Decision Maker to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_investment_decision_maker(const InvestmentDecisionMaker *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code[i]; }
  wire[at++] = record->qualifier;

  return at;
}

/* Investment Decision Maker off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_investment_decision_maker(InvestmentDecisionMaker *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->short_code[i] = wire[at++]; }
  record->qualifier = wire[at++];

  return at;
}

/* every field of Investment Decision Maker lies on the wire at its own offset */
static void lies_investment_decision_maker(const InvestmentDecisionMaker *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->short_code[i]); }
  assert(wire[at + 4] == record->qualifier);
}

/* what was read of Investment Decision Maker is what was written, byte for byte */
static void equal_investment_decision_maker(const InvestmentDecisionMaker *read, const InvestmentDecisionMaker *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->short_code[i] == written->short_code[i]); }
  assert(read->qualifier == written->qualifier);
}

/* Investment Decision Maker: written and read back, then read and written back */
static void check_investment_decision_maker(void) {
  InvestmentDecisionMaker sent;
  InvestmentDecisionMaker got;
  uint8_t wire[5];
  uint8_t again[5];

  any_investment_decision_maker(&sent);
  assert(encode_investment_decision_maker(&sent, wire, 0) == 5);
  lies_investment_decision_maker(&sent, wire, 0);
  assert(decode_investment_decision_maker(&got, wire, 0) == 5);
  equal_investment_decision_maker(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_investment_decision_maker(&got, wire, 0) == 5);
  assert(encode_investment_decision_maker(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mifid Fields: 15 bytes -------------------------------------------------- */

/* MifidFields */
typedef struct {
  Client client;                                      /* bytes 0 to 4 */
  ExecutingTrader executing_trader;                   /* bytes 5 to 9 */
  InvestmentDecisionMaker investment_decision_maker;  /* bytes 10 to 14 */
} MifidFields;

/* any Mifid Fields at all: every byte one the checker chooses */
static void any_mifid_fields(MifidFields *record) {
  any_client(&record->client);
  any_executing_trader(&record->executing_trader);
  any_investment_decision_maker(&record->investment_decision_maker);
}

/* Mifid Fields to the wire: 15 bytes from at, returning where the next byte goes */
static size_t encode_mifid_fields(const MifidFields *record, uint8_t *wire, size_t at) {
  at = encode_client(&record->client, wire, at);
  at = encode_executing_trader(&record->executing_trader, wire, at);
  at = encode_investment_decision_maker(&record->investment_decision_maker, wire, at);

  return at;
}

/* Mifid Fields off the wire: 15 bytes from at, returning where the next byte lies */
static size_t decode_mifid_fields(MifidFields *record, const uint8_t *wire, size_t at) {
  at = decode_client(&record->client, wire, at);
  at = decode_executing_trader(&record->executing_trader, wire, at);
  at = decode_investment_decision_maker(&record->investment_decision_maker, wire, at);

  return at;
}

/* every field of Mifid Fields lies on the wire at its own offset */
static void lies_mifid_fields(const MifidFields *record, const uint8_t *wire, size_t at) {
  lies_client(&record->client, wire, at + 0);
  lies_executing_trader(&record->executing_trader, wire, at + 5);
  lies_investment_decision_maker(&record->investment_decision_maker, wire, at + 10);
}

/* what was read of Mifid Fields is what was written, byte for byte */
static void equal_mifid_fields(const MifidFields *read, const MifidFields *written) {
  equal_client(&read->client, &written->client);
  equal_executing_trader(&read->executing_trader, &written->executing_trader);
  equal_investment_decision_maker(&read->investment_decision_maker, &written->investment_decision_maker);
}

/* Mifid Fields: written and read back, then read and written back */
static void check_mifid_fields(void) {
  MifidFields sent;
  MifidFields got;
  uint8_t wire[15];
  uint8_t again[15];

  any_mifid_fields(&sent);
  assert(encode_mifid_fields(&sent, wire, 0) == 15);
  lies_mifid_fields(&sent, wire, 0);
  assert(decode_mifid_fields(&got, wire, 0) == 15);
  equal_mifid_fields(&got, &sent);

  for (size_t i = 0; i < 15; i++) { wire[i] = arbitrary(); }
  assert(decode_mifid_fields(&got, wire, 0) == 15);
  assert(encode_mifid_fields(&got, again, 0) == 15);
  for (size_t i = 0; i < 15; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Add: 151 bytes ---------------------------------------------------- */

/* Message used to add new orders to the system */
typedef struct {
  uint8_t stp_id;                               /* byte 0 */
  uint8_t instrument_id[4];                     /* bytes 1 to 4 */
  uint8_t order_type;                           /* byte 5 */
  uint8_t time_in_force;                        /* byte 6 */
  uint8_t side;                                 /* byte 7 */
  uint8_t price[8];                             /* bytes 8 to 15 */
  uint8_t trigger_price[8];                     /* bytes 16 to 23 */
  uint8_t quantity[8];                          /* bytes 24 to 31 */
  uint8_t display_qty[8];                       /* bytes 32 to 39 */
  uint8_t capacity;                             /* byte 40 */
  uint8_t account[16];                          /* bytes 41 to 56 */
  uint8_t account_type;                         /* byte 57 */
  uint8_t flags;                                /* byte 58 */
  MifidFields mifid_fields;                     /* bytes 59 to 73 */
  uint8_t expire[8];                            /* bytes 74 to 81 */
  uint8_t memo[18];                             /* bytes 82 to 99 */
  uint8_t client_order_id[20];                  /* bytes 100 to 119 */
  uint8_t clearing_member_code[20];             /* bytes 120 to 139 */
  uint8_t clearing_member_clearing_identifier;  /* byte 140 */
  uint8_t exec_inst;                            /* byte 141 */
  uint8_t fee_structure_id;                     /* byte 142 */
  uint8_t interested_party[8];                  /* bytes 143 to 150 */
} OrderAdd;

/* any Order Add at all: every byte one the checker chooses */
static void any_order_add(OrderAdd *record) {
  record->stp_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  record->order_type = arbitrary();
  record->time_in_force = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trigger_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->display_qty[i] = arbitrary(); }
  record->capacity = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->account[i] = arbitrary(); }
  record->account_type = arbitrary();
  record->flags = arbitrary();
  any_mifid_fields(&record->mifid_fields);
  for (size_t i = 0; i < 8; i++) { record->expire[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->memo[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->clearing_member_code[i] = arbitrary(); }
  record->clearing_member_clearing_identifier = arbitrary();
  record->exec_inst = arbitrary();
  record->fee_structure_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->interested_party[i] = arbitrary(); }
}

/* Order Add to the wire: 151 bytes from at, returning where the next byte goes */
static size_t encode_order_add(const OrderAdd *record, uint8_t *wire, size_t at) {
  wire[at++] = record->stp_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->order_type;
  wire[at++] = record->time_in_force;
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trigger_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->display_qty[i]; }
  wire[at++] = record->capacity;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->account[i]; }
  wire[at++] = record->account_type;
  wire[at++] = record->flags;
  at = encode_mifid_fields(&record->mifid_fields, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expire[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->memo[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->clearing_member_code[i]; }
  wire[at++] = record->clearing_member_clearing_identifier;
  wire[at++] = record->exec_inst;
  wire[at++] = record->fee_structure_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->interested_party[i]; }

  return at;
}

/* Order Add off the wire: 151 bytes from at, returning where the next byte lies */
static size_t decode_order_add(OrderAdd *record, const uint8_t *wire, size_t at) {
  record->stp_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  record->order_type = wire[at++];
  record->time_in_force = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trigger_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->display_qty[i] = wire[at++]; }
  record->capacity = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->account[i] = wire[at++]; }
  record->account_type = wire[at++];
  record->flags = wire[at++];
  at = decode_mifid_fields(&record->mifid_fields, wire, at);
  for (size_t i = 0; i < 8; i++) { record->expire[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->memo[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->clearing_member_code[i] = wire[at++]; }
  record->clearing_member_clearing_identifier = wire[at++];
  record->exec_inst = wire[at++];
  record->fee_structure_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->interested_party[i] = wire[at++]; }

  return at;
}

/* every field of Order Add lies on the wire at its own offset */
static void lies_order_add(const OrderAdd *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->stp_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->instrument_id[i]); }
  assert(wire[at + 5] == record->order_type);
  assert(wire[at + 6] == record->time_in_force);
  assert(wire[at + 7] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->trigger_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->display_qty[i]); }
  assert(wire[at + 40] == record->capacity);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 41 + i] == record->account[i]); }
  assert(wire[at + 57] == record->account_type);
  assert(wire[at + 58] == record->flags);
  lies_mifid_fields(&record->mifid_fields, wire, at + 59);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 74 + i] == record->expire[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 82 + i] == record->memo[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 100 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 120 + i] == record->clearing_member_code[i]); }
  assert(wire[at + 140] == record->clearing_member_clearing_identifier);
  assert(wire[at + 141] == record->exec_inst);
  assert(wire[at + 142] == record->fee_structure_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 143 + i] == record->interested_party[i]); }
}

/* what was read of Order Add is what was written, byte for byte */
static void equal_order_add(const OrderAdd *read, const OrderAdd *written) {
  assert(read->stp_id == written->stp_id);
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->order_type == written->order_type);
  assert(read->time_in_force == written->time_in_force);
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trigger_price[i] == written->trigger_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  assert(read->capacity == written->capacity);
  for (size_t i = 0; i < 16; i++) { assert(read->account[i] == written->account[i]); }
  assert(read->account_type == written->account_type);
  assert(read->flags == written->flags);
  equal_mifid_fields(&read->mifid_fields, &written->mifid_fields);
  for (size_t i = 0; i < 8; i++) { assert(read->expire[i] == written->expire[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->memo[i] == written->memo[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->clearing_member_code[i] == written->clearing_member_code[i]); }
  assert(read->clearing_member_clearing_identifier == written->clearing_member_clearing_identifier);
  assert(read->exec_inst == written->exec_inst);
  assert(read->fee_structure_id == written->fee_structure_id);
  for (size_t i = 0; i < 8; i++) { assert(read->interested_party[i] == written->interested_party[i]); }
}

/* Order Add: written and read back, then read and written back */
static void check_order_add(void) {
  OrderAdd sent;
  OrderAdd got;
  uint8_t wire[151];
  uint8_t again[151];

  any_order_add(&sent);
  assert(encode_order_add(&sent, wire, 0) == 151);
  lies_order_add(&sent, wire, 0);
  assert(decode_order_add(&got, wire, 0) == 151);
  equal_order_add(&got, &sent);

  for (size_t i = 0; i < 151; i++) { wire[i] = arbitrary(); }
  assert(decode_order_add(&got, wire, 0) == 151);
  assert(encode_order_add(&got, again, 0) == 151);
  for (size_t i = 0; i < 151; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Add Response: 56 bytes -------------------------------------------- */

/* The message is a response to an OrderAdd message and includes the order execution status */
typedef struct {
  uint8_t order_id[8];                /* bytes 0 to 7 */
  uint8_t public_order_id[8];         /* bytes 8 to 15 */
  uint8_t display_qty[8];             /* bytes 16 to 23 */
  uint8_t filled[8];                  /* bytes 24 to 31 */
  uint8_t order_status;               /* byte 32 */
  uint8_t order_rejection_reason[2];  /* bytes 33 to 34 */
  uint8_t exec_type_reason;           /* byte 35 */
  uint8_t client_order_id[20];        /* bytes 36 to 55 */
} OrderAddResponse;

/* any Order Add Response at all: every byte one the checker chooses */
static void any_order_add_response(OrderAddResponse *record) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->public_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->filled[i] = arbitrary(); }
  record->order_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->order_rejection_reason[i] = arbitrary(); }
  record->exec_type_reason = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
}

/* Order Add Response to the wire: 56 bytes from at, returning where the next byte goes */
static size_t encode_order_add_response(const OrderAddResponse *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->public_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->filled[i]; }
  wire[at++] = record->order_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_rejection_reason[i]; }
  wire[at++] = record->exec_type_reason;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }

  return at;
}

/* Order Add Response off the wire: 56 bytes from at, returning where the next byte lies */
static size_t decode_order_add_response(OrderAddResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->public_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->filled[i] = wire[at++]; }
  record->order_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->order_rejection_reason[i] = wire[at++]; }
  record->exec_type_reason = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Add Response lies on the wire at its own offset */
static void lies_order_add_response(const OrderAddResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->public_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->filled[i]); }
  assert(wire[at + 32] == record->order_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 33 + i] == record->order_rejection_reason[i]); }
  assert(wire[at + 35] == record->exec_type_reason);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 36 + i] == record->client_order_id[i]); }
}

/* what was read of Order Add Response is what was written, byte for byte */
static void equal_order_add_response(const OrderAddResponse *read, const OrderAddResponse *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->public_order_id[i] == written->public_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->filled[i] == written->filled[i]); }
  assert(read->order_status == written->order_status);
  for (size_t i = 0; i < 2; i++) { assert(read->order_rejection_reason[i] == written->order_rejection_reason[i]); }
  assert(read->exec_type_reason == written->exec_type_reason);
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
}

/* Order Add Response: written and read back, then read and written back */
static void check_order_add_response(void) {
  OrderAddResponse sent;
  OrderAddResponse got;
  uint8_t wire[56];
  uint8_t again[56];

  any_order_add_response(&sent);
  assert(encode_order_add_response(&sent, wire, 0) == 56);
  lies_order_add_response(&sent, wire, 0);
  assert(decode_order_add_response(&got, wire, 0) == 56);
  equal_order_add_response(&got, &sent);

  for (size_t i = 0; i < 56; i++) { wire[i] = arbitrary(); }
  assert(decode_order_add_response(&got, wire, 0) == 56);
  assert(encode_order_add_response(&got, again, 0) == 56);
  for (size_t i = 0; i < 56; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel: 43 bytes -------------------------------------------------- */

/* Message used to cancel the previously submitted order */
typedef struct {
  uint8_t order_id[8];          /* bytes 0 to 7 */
  MifidFields mifid_fields;     /* bytes 8 to 22 */
  uint8_t client_order_id[20];  /* bytes 23 to 42 */
} OrderCancel;

/* any Order Cancel at all: every byte one the checker chooses */
static void any_order_cancel(OrderCancel *record) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  any_mifid_fields(&record->mifid_fields);
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
}

/* Order Cancel to the wire: 43 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel(const OrderCancel *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  at = encode_mifid_fields(&record->mifid_fields, wire, at);
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }

  return at;
}

/* Order Cancel off the wire: 43 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel(OrderCancel *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  at = decode_mifid_fields(&record->mifid_fields, wire, at);
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel lies on the wire at its own offset */
static void lies_order_cancel(const OrderCancel *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_id[i]); }
  lies_mifid_fields(&record->mifid_fields, wire, at + 8);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 23 + i] == record->client_order_id[i]); }
}

/* what was read of Order Cancel is what was written, byte for byte */
static void equal_order_cancel(const OrderCancel *read, const OrderCancel *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  equal_mifid_fields(&read->mifid_fields, &written->mifid_fields);
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
}

/* Order Cancel: written and read back, then read and written back */
static void check_order_cancel(void) {
  OrderCancel sent;
  OrderCancel got;
  uint8_t wire[43];
  uint8_t again[43];

  any_order_cancel(&sent);
  assert(encode_order_cancel(&sent, wire, 0) == 43);
  lies_order_cancel(&sent, wire, 0);
  assert(decode_order_cancel(&got, wire, 0) == 43);
  equal_order_cancel(&got, &sent);

  for (size_t i = 0; i < 43; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel(&got, wire, 0) == 43);
  assert(encode_order_cancel(&got, again, 0) == 43);
  for (size_t i = 0; i < 43; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Response: 32 bytes ----------------------------------------- */

/* The message is a response to an order cancel request and contains information about its execution, in particular whether the order to cancel was found or not */
typedef struct {
  uint8_t order_id[8];                /* bytes 0 to 7 */
  uint8_t order_status;               /* byte 8 */
  uint8_t order_rejection_reason[2];  /* bytes 9 to 10 */
  uint8_t exec_type_reason;           /* byte 11 */
  uint8_t client_order_id[20];        /* bytes 12 to 31 */
} OrderCancelResponse;

/* any Order Cancel Response at all: every byte one the checker chooses */
static void any_order_cancel_response(OrderCancelResponse *record) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  record->order_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->order_rejection_reason[i] = arbitrary(); }
  record->exec_type_reason = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
}

/* Order Cancel Response to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_response(const OrderCancelResponse *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  wire[at++] = record->order_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_rejection_reason[i]; }
  wire[at++] = record->exec_type_reason;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }

  return at;
}

/* Order Cancel Response off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_response(OrderCancelResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  record->order_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->order_rejection_reason[i] = wire[at++]; }
  record->exec_type_reason = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Response lies on the wire at its own offset */
static void lies_order_cancel_response(const OrderCancelResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_id[i]); }
  assert(wire[at + 8] == record->order_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 9 + i] == record->order_rejection_reason[i]); }
  assert(wire[at + 11] == record->exec_type_reason);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
}

/* what was read of Order Cancel Response is what was written, byte for byte */
static void equal_order_cancel_response(const OrderCancelResponse *read, const OrderCancelResponse *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  assert(read->order_status == written->order_status);
  for (size_t i = 0; i < 2; i++) { assert(read->order_rejection_reason[i] == written->order_rejection_reason[i]); }
  assert(read->exec_type_reason == written->exec_type_reason);
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
}

/* Order Cancel Response: written and read back, then read and written back */
static void check_order_cancel_response(void) {
  OrderCancelResponse sent;
  OrderCancelResponse got;
  uint8_t wire[32];
  uint8_t again[32];

  any_order_cancel_response(&sent);
  assert(encode_order_cancel_response(&sent, wire, 0) == 32);
  lies_order_cancel_response(&sent, wire, 0);
  assert(decode_order_cancel_response(&got, wire, 0) == 32);
  equal_order_cancel_response(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_response(&got, wire, 0) == 32);
  assert(encode_order_cancel_response(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Modify: 83 bytes -------------------------------------------------- */

/* Message used to modify the submitted order */
typedef struct {
  uint8_t order_id[8];          /* bytes 0 to 7 */
  uint8_t price[8];             /* bytes 8 to 15 */
  uint8_t trigger_price[8];     /* bytes 16 to 23 */
  uint8_t quantity[8];          /* bytes 24 to 31 */
  uint8_t display_qty[8];       /* bytes 32 to 39 */
  uint8_t expire[8];            /* bytes 40 to 47 */
  MifidFields mifid_fields;     /* bytes 48 to 62 */
  uint8_t client_order_id[20];  /* bytes 63 to 82 */
} OrderModify;

/* any Order Modify at all: every byte one the checker chooses */
static void any_order_modify(OrderModify *record) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trigger_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->expire[i] = arbitrary(); }
  any_mifid_fields(&record->mifid_fields);
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
}

/* Order Modify to the wire: 83 bytes from at, returning where the next byte goes */
static size_t encode_order_modify(const OrderModify *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trigger_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expire[i]; }
  at = encode_mifid_fields(&record->mifid_fields, wire, at);
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }

  return at;
}

/* Order Modify off the wire: 83 bytes from at, returning where the next byte lies */
static size_t decode_order_modify(OrderModify *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trigger_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->expire[i] = wire[at++]; }
  at = decode_mifid_fields(&record->mifid_fields, wire, at);
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Modify lies on the wire at its own offset */
static void lies_order_modify(const OrderModify *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->trigger_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->expire[i]); }
  lies_mifid_fields(&record->mifid_fields, wire, at + 48);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 63 + i] == record->client_order_id[i]); }
}

/* what was read of Order Modify is what was written, byte for byte */
static void equal_order_modify(const OrderModify *read, const OrderModify *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trigger_price[i] == written->trigger_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->expire[i] == written->expire[i]); }
  equal_mifid_fields(&read->mifid_fields, &written->mifid_fields);
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
}

/* Order Modify: written and read back, then read and written back */
static void check_order_modify(void) {
  OrderModify sent;
  OrderModify got;
  uint8_t wire[83];
  uint8_t again[83];

  any_order_modify(&sent);
  assert(encode_order_modify(&sent, wire, 0) == 83);
  lies_order_modify(&sent, wire, 0);
  assert(decode_order_modify(&got, wire, 0) == 83);
  equal_order_modify(&got, &sent);

  for (size_t i = 0; i < 83; i++) { wire[i] = arbitrary(); }
  assert(decode_order_modify(&got, wire, 0) == 83);
  assert(encode_order_modify(&got, again, 0) == 83);
  for (size_t i = 0; i < 83; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Modify Response: 40 bytes ----------------------------------------- */

/* The response message for an OrderModify */
typedef struct {
  uint8_t order_id[8];                /* bytes 0 to 7 */
  uint8_t filled[8];                  /* bytes 8 to 15 */
  uint8_t order_status;               /* byte 16 */
  uint8_t priority_flag;              /* byte 17 */
  uint8_t order_rejection_reason[2];  /* bytes 18 to 19 */
  uint8_t client_order_id[20];        /* bytes 20 to 39 */
} OrderModifyResponse;

/* any Order Modify Response at all: every byte one the checker chooses */
static void any_order_modify_response(OrderModifyResponse *record) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->filled[i] = arbitrary(); }
  record->order_status = arbitrary();
  record->priority_flag = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->order_rejection_reason[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
}

/* Order Modify Response to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_order_modify_response(const OrderModifyResponse *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->filled[i]; }
  wire[at++] = record->order_status;
  wire[at++] = record->priority_flag;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_rejection_reason[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }

  return at;
}

/* Order Modify Response off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_order_modify_response(OrderModifyResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->filled[i] = wire[at++]; }
  record->order_status = wire[at++];
  record->priority_flag = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->order_rejection_reason[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Modify Response lies on the wire at its own offset */
static void lies_order_modify_response(const OrderModifyResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->filled[i]); }
  assert(wire[at + 16] == record->order_status);
  assert(wire[at + 17] == record->priority_flag);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->order_rejection_reason[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 20 + i] == record->client_order_id[i]); }
}

/* what was read of Order Modify Response is what was written, byte for byte */
static void equal_order_modify_response(const OrderModifyResponse *read, const OrderModifyResponse *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->filled[i] == written->filled[i]); }
  assert(read->order_status == written->order_status);
  assert(read->priority_flag == written->priority_flag);
  for (size_t i = 0; i < 2; i++) { assert(read->order_rejection_reason[i] == written->order_rejection_reason[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
}

/* Order Modify Response: written and read back, then read and written back */
static void check_order_modify_response(void) {
  OrderModifyResponse sent;
  OrderModifyResponse got;
  uint8_t wire[40];
  uint8_t again[40];

  any_order_modify_response(&sent);
  assert(encode_order_modify_response(&sent, wire, 0) == 40);
  lies_order_modify_response(&sent, wire, 0);
  assert(decode_order_modify_response(&got, wire, 0) == 40);
  equal_order_modify_response(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_order_modify_response(&got, wire, 0) == 40);
  assert(encode_order_modify_response(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Mass Cancel: 39 bytes --------------------------------------------- */

/* Message used to cancel multiple existing orders */
typedef struct {
  uint8_t mass_cancel_request_type;  /* byte 0 */
  uint8_t target_party_role;         /* byte 1 */
  uint8_t target_party_id[4];        /* bytes 2 to 5 */
  uint8_t market_segment_id[4];      /* bytes 6 to 9 */
  uint8_t instrument_id[4];          /* bytes 10 to 13 */
  ExecutingTrader executing_trader;  /* bytes 14 to 18 */
  uint8_t client_order_id[20];       /* bytes 19 to 38 */
} OrderMassCancel;

/* any Order Mass Cancel at all: every byte one the checker chooses */
static void any_order_mass_cancel(OrderMassCancel *record) {
  record->mass_cancel_request_type = arbitrary();
  record->target_party_role = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->target_party_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_segment_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  any_executing_trader(&record->executing_trader);
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
}

/* Order Mass Cancel to the wire: 39 bytes from at, returning where the next byte goes */
static size_t encode_order_mass_cancel(const OrderMassCancel *record, uint8_t *wire, size_t at) {
  wire[at++] = record->mass_cancel_request_type;
  wire[at++] = record->target_party_role;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->target_party_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_segment_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  at = encode_executing_trader(&record->executing_trader, wire, at);
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }

  return at;
}

/* Order Mass Cancel off the wire: 39 bytes from at, returning where the next byte lies */
static size_t decode_order_mass_cancel(OrderMassCancel *record, const uint8_t *wire, size_t at) {
  record->mass_cancel_request_type = wire[at++];
  record->target_party_role = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->target_party_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_segment_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  at = decode_executing_trader(&record->executing_trader, wire, at);
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Mass Cancel lies on the wire at its own offset */
static void lies_order_mass_cancel(const OrderMassCancel *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->mass_cancel_request_type);
  assert(wire[at + 1] == record->target_party_role);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->target_party_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 6 + i] == record->market_segment_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  lies_executing_trader(&record->executing_trader, wire, at + 14);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 19 + i] == record->client_order_id[i]); }
}

/* what was read of Order Mass Cancel is what was written, byte for byte */
static void equal_order_mass_cancel(const OrderMassCancel *read, const OrderMassCancel *written) {
  assert(read->mass_cancel_request_type == written->mass_cancel_request_type);
  assert(read->target_party_role == written->target_party_role);
  for (size_t i = 0; i < 4; i++) { assert(read->target_party_id[i] == written->target_party_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_segment_id[i] == written->market_segment_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  equal_executing_trader(&read->executing_trader, &written->executing_trader);
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
}

/* Order Mass Cancel: written and read back, then read and written back */
static void check_order_mass_cancel(void) {
  OrderMassCancel sent;
  OrderMassCancel got;
  uint8_t wire[39];
  uint8_t again[39];

  any_order_mass_cancel(&sent);
  assert(encode_order_mass_cancel(&sent, wire, 0) == 39);
  lies_order_mass_cancel(&sent, wire, 0);
  assert(decode_order_mass_cancel(&got, wire, 0) == 39);
  equal_order_mass_cancel(&got, &sent);

  for (size_t i = 0; i < 39; i++) { wire[i] = arbitrary(); }
  assert(decode_order_mass_cancel(&got, wire, 0) == 39);
  assert(encode_order_mass_cancel(&got, again, 0) == 39);
  for (size_t i = 0; i < 39; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Mass Cancel Response: 48 bytes ------------------------------------ */

/* Response to message used to cancel multiple existing orders */
typedef struct {
  uint8_t total_affected_orders[8];         /* bytes 0 to 7 */
  uint8_t mass_cancel_request_type;         /* byte 8 */
  uint8_t mass_cancel_id[8];                /* bytes 9 to 16 */
  uint8_t target_party_role;                /* byte 17 */
  uint8_t target_party_id[4];               /* bytes 18 to 21 */
  uint8_t market_segment_id[4];             /* bytes 22 to 25 */
  uint8_t mass_cancel_rejection_reason[2];  /* bytes 26 to 27 */
  uint8_t client_order_id[20];              /* bytes 28 to 47 */
} OrderMassCancelResponse;

/* any Order Mass Cancel Response at all: every byte one the checker chooses */
static void any_order_mass_cancel_response(OrderMassCancelResponse *record) {
  for (size_t i = 0; i < 8; i++) { record->total_affected_orders[i] = arbitrary(); }
  record->mass_cancel_request_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->mass_cancel_id[i] = arbitrary(); }
  record->target_party_role = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->target_party_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_segment_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->mass_cancel_rejection_reason[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
}

/* Order Mass Cancel Response to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_order_mass_cancel_response(const OrderMassCancelResponse *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->total_affected_orders[i]; }
  wire[at++] = record->mass_cancel_request_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mass_cancel_id[i]; }
  wire[at++] = record->target_party_role;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->target_party_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_segment_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->mass_cancel_rejection_reason[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }

  return at;
}

/* Order Mass Cancel Response off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_order_mass_cancel_response(OrderMassCancelResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->total_affected_orders[i] = wire[at++]; }
  record->mass_cancel_request_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->mass_cancel_id[i] = wire[at++]; }
  record->target_party_role = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->target_party_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_segment_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->mass_cancel_rejection_reason[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Mass Cancel Response lies on the wire at its own offset */
static void lies_order_mass_cancel_response(const OrderMassCancelResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->total_affected_orders[i]); }
  assert(wire[at + 8] == record->mass_cancel_request_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->mass_cancel_id[i]); }
  assert(wire[at + 17] == record->target_party_role);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->target_party_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->market_segment_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 26 + i] == record->mass_cancel_rejection_reason[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 28 + i] == record->client_order_id[i]); }
}

/* what was read of Order Mass Cancel Response is what was written, byte for byte */
static void equal_order_mass_cancel_response(const OrderMassCancelResponse *read, const OrderMassCancelResponse *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->total_affected_orders[i] == written->total_affected_orders[i]); }
  assert(read->mass_cancel_request_type == written->mass_cancel_request_type);
  for (size_t i = 0; i < 8; i++) { assert(read->mass_cancel_id[i] == written->mass_cancel_id[i]); }
  assert(read->target_party_role == written->target_party_role);
  for (size_t i = 0; i < 4; i++) { assert(read->target_party_id[i] == written->target_party_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_segment_id[i] == written->market_segment_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->mass_cancel_rejection_reason[i] == written->mass_cancel_rejection_reason[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
}

/* Order Mass Cancel Response: written and read back, then read and written back */
static void check_order_mass_cancel_response(void) {
  OrderMassCancelResponse sent;
  OrderMassCancelResponse got;
  uint8_t wire[48];
  uint8_t again[48];

  any_order_mass_cancel_response(&sent);
  assert(encode_order_mass_cancel_response(&sent, wire, 0) == 48);
  lies_order_mass_cancel_response(&sent, wire, 0);
  assert(decode_order_mass_cancel_response(&got, wire, 0) == 48);
  equal_order_mass_cancel_response(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_order_mass_cancel_response(&got, wire, 0) == 48);
  assert(encode_order_mass_cancel_response(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Execute: 64 bytes ------------------------------------------------- */

/* The message used to report trades between counterparties (i.e. generated when two or more orders are matched) */
typedef struct {
  uint8_t instrument_id[4];     /* bytes 0 to 3 */
  uint8_t order_id[8];          /* bytes 4 to 11 */
  uint8_t trade_id[4];          /* bytes 12 to 15 */
  uint8_t price[8];             /* bytes 16 to 23 */
  uint8_t quantity[8];          /* bytes 24 to 31 */
  uint8_t leaves_qty[8];        /* bytes 32 to 39 */
  uint8_t liquidity_indicator;  /* byte 40 */
  uint8_t currency[2];          /* bytes 41 to 42 */
  uint8_t side;                 /* byte 43 */
  uint8_t client_order_id[20];  /* bytes 44 to 63 */
} OrderExecute;

/* any Order Execute at all: every byte one the checker chooses */
static void any_order_execute(OrderExecute *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->leaves_qty[i] = arbitrary(); }
  record->liquidity_indicator = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->currency[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
}

/* Order Execute to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_order_execute(const OrderExecute *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->leaves_qty[i]; }
  wire[at++] = record->liquidity_indicator;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->currency[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }

  return at;
}

/* Order Execute off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_order_execute(OrderExecute *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->leaves_qty[i] = wire[at++]; }
  record->liquidity_indicator = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->currency[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Execute lies on the wire at its own offset */
static void lies_order_execute(const OrderExecute *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->leaves_qty[i]); }
  assert(wire[at + 40] == record->liquidity_indicator);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 41 + i] == record->currency[i]); }
  assert(wire[at + 43] == record->side);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 44 + i] == record->client_order_id[i]); }
}

/* what was read of Order Execute is what was written, byte for byte */
static void equal_order_execute(const OrderExecute *read, const OrderExecute *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
  assert(read->liquidity_indicator == written->liquidity_indicator);
  for (size_t i = 0; i < 2; i++) { assert(read->currency[i] == written->currency[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
}

/* Order Execute: written and read back, then read and written back */
static void check_order_execute(void) {
  OrderExecute sent;
  OrderExecute got;
  uint8_t wire[64];
  uint8_t again[64];

  any_order_execute(&sent);
  assert(encode_order_execute(&sent, wire, 0) == 64);
  lies_order_execute(&sent, wire, 0);
  assert(decode_order_execute(&got, wire, 0) == 64);
  equal_order_execute(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_order_execute(&got, wire, 0) == 64);
  assert(encode_order_execute(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bid: 16 bytes ----------------------------------------------------------- */

/* QuoteOrder */
typedef struct {
  uint8_t price[8];     /* bytes 0 to 7 */
  uint8_t quantity[8];  /* bytes 8 to 15 */
} Bid;

/* any Bid at all: every byte one the checker chooses */
static void any_bid(Bid *record) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
}

/* Bid to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_bid(const Bid *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }

  return at;
}

/* Bid off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_bid(Bid *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }

  return at;
}

/* every field of Bid lies on the wire at its own offset */
static void lies_bid(const Bid *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->quantity[i]); }
}

/* what was read of Bid is what was written, byte for byte */
static void equal_bid(const Bid *read, const Bid *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
}

/* Bid: written and read back, then read and written back */
static void check_bid(void) {
  Bid sent;
  Bid got;
  uint8_t wire[16];
  uint8_t again[16];

  any_bid(&sent);
  assert(encode_bid(&sent, wire, 0) == 16);
  lies_bid(&sent, wire, 0);
  assert(decode_bid(&got, wire, 0) == 16);
  equal_bid(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_bid(&got, wire, 0) == 16);
  assert(encode_bid(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ask: 16 bytes ----------------------------------------------------------- */

/* QuoteOrder */
typedef struct {
  uint8_t price[8];     /* bytes 0 to 7 */
  uint8_t quantity[8];  /* bytes 8 to 15 */
} Ask;

/* any Ask at all: every byte one the checker chooses */
static void any_ask(Ask *record) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
}

/* Ask to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_ask(const Ask *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }

  return at;
}

/* Ask off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_ask(Ask *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }

  return at;
}

/* every field of Ask lies on the wire at its own offset */
static void lies_ask(const Ask *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->quantity[i]); }
}

/* what was read of Ask is what was written, byte for byte */
static void equal_ask(const Ask *read, const Ask *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
}

/* Ask: written and read back, then read and written back */
static void check_ask(void) {
  Ask sent;
  Ask got;
  uint8_t wire[16];
  uint8_t again[16];

  any_ask(&sent);
  assert(encode_ask(&sent, wire, 0) == 16);
  lies_ask(&sent, wire, 0);
  assert(decode_ask(&got, wire, 0) == 16);
  equal_ask(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_ask(&got, wire, 0) == 16);
  assert(encode_ask(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote: 36 bytes --------------------------------------------------------- */

/* Quote */
typedef struct {
  uint8_t instrument_id[4];  /* bytes 0 to 3 */
  Bid bid;                   /* bytes 4 to 19 */
  Ask ask;                   /* bytes 20 to 35 */
} Quote;

/* any Quote at all: every byte one the checker chooses */
static void any_quote(Quote *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  any_bid(&record->bid);
  any_ask(&record->ask);
}

/* Quote to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_quote(const Quote *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  at = encode_bid(&record->bid, wire, at);
  at = encode_ask(&record->ask, wire, at);

  return at;
}

/* Quote off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_quote(Quote *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  at = decode_bid(&record->bid, wire, at);
  at = decode_ask(&record->ask, wire, at);

  return at;
}

/* every field of Quote lies on the wire at its own offset */
static void lies_quote(const Quote *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  lies_bid(&record->bid, wire, at + 4);
  lies_ask(&record->ask, wire, at + 20);
}

/* what was read of Quote is what was written, byte for byte */
static void equal_quote(const Quote *read, const Quote *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  equal_bid(&read->bid, &written->bid);
  equal_ask(&read->ask, &written->ask);
}

/* Quote: written and read back, then read and written back */
static void check_quote(void) {
  Quote sent;
  Quote got;
  uint8_t wire[36];
  uint8_t again[36];

  any_quote(&sent);
  assert(encode_quote(&sent, wire, 0) == 36);
  lies_quote(&sent, wire, 0);
  assert(decode_quote(&got, wire, 0) == 36);
  equal_quote(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_quote(&got, wire, 0) == 36);
  assert(encode_quote(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Order Response: 23 bytes ------------------------------------------ */

/* QuoteOrderResponse */
typedef struct {
  uint8_t instrument_id[4];           /* bytes 0 to 3 */
  uint8_t bid_order_id[8];            /* bytes 4 to 11 */
  uint8_t ask_order_id[8];            /* bytes 12 to 19 */
  uint8_t order_status;               /* byte 20 */
  uint8_t order_rejection_reason[2];  /* bytes 21 to 22 */
} QuoteOrderResponse;

/* any Quote Order Response at all: every byte one the checker chooses */
static void any_quote_order_response(QuoteOrderResponse *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_order_id[i] = arbitrary(); }
  record->order_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->order_rejection_reason[i] = arbitrary(); }
}

/* Quote Order Response to the wire: 23 bytes from at, returning where the next byte goes */
static size_t encode_quote_order_response(const QuoteOrderResponse *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_order_id[i]; }
  wire[at++] = record->order_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_rejection_reason[i]; }

  return at;
}

/* Quote Order Response off the wire: 23 bytes from at, returning where the next byte lies */
static size_t decode_quote_order_response(QuoteOrderResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_order_id[i] = wire[at++]; }
  record->order_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->order_rejection_reason[i] = wire[at++]; }

  return at;
}

/* every field of Quote Order Response lies on the wire at its own offset */
static void lies_quote_order_response(const QuoteOrderResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->bid_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->ask_order_id[i]); }
  assert(wire[at + 20] == record->order_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 21 + i] == record->order_rejection_reason[i]); }
}

/* what was read of Quote Order Response is what was written, byte for byte */
static void equal_quote_order_response(const QuoteOrderResponse *read, const QuoteOrderResponse *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_order_id[i] == written->bid_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_order_id[i] == written->ask_order_id[i]); }
  assert(read->order_status == written->order_status);
  for (size_t i = 0; i < 2; i++) { assert(read->order_rejection_reason[i] == written->order_rejection_reason[i]); }
}

/* Quote Order Response: written and read back, then read and written back */
static void check_quote_order_response(void) {
  QuoteOrderResponse sent;
  QuoteOrderResponse got;
  uint8_t wire[23];
  uint8_t again[23];

  any_quote_order_response(&sent);
  assert(encode_quote_order_response(&sent, wire, 0) == 23);
  lies_quote_order_response(&sent, wire, 0);
  assert(decode_quote_order_response(&got, wire, 0) == 23);
  equal_quote_order_response(&got, &sent);

  for (size_t i = 0; i < 23; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_order_response(&got, wire, 0) == 23);
  assert(encode_quote_order_response(&got, again, 0) == 23);
  for (size_t i = 0; i < 23; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Maker Command: 5 bytes ------------------------------------------- */

/* Market Maker command request */
typedef struct {
  uint8_t instrument_id[4];  /* bytes 0 to 3 */
  uint8_t action;            /* byte 4 */
} MarketMakerCommand;

/* any Market Maker Command at all: every byte one the checker chooses */
static void any_market_maker_command(MarketMakerCommand *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  record->action = arbitrary();
}

/* Market Maker Command to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_market_maker_command(const MarketMakerCommand *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->action;

  return at;
}

/* Market Maker Command off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_market_maker_command(MarketMakerCommand *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  record->action = wire[at++];

  return at;
}

/* every field of Market Maker Command lies on the wire at its own offset */
static void lies_market_maker_command(const MarketMakerCommand *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  assert(wire[at + 4] == record->action);
}

/* what was read of Market Maker Command is what was written, byte for byte */
static void equal_market_maker_command(const MarketMakerCommand *read, const MarketMakerCommand *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->action == written->action);
}

/* Market Maker Command: written and read back, then read and written back */
static void check_market_maker_command(void) {
  MarketMakerCommand sent;
  MarketMakerCommand got;
  uint8_t wire[5];
  uint8_t again[5];

  any_market_maker_command(&sent);
  assert(encode_market_maker_command(&sent, wire, 0) == 5);
  lies_market_maker_command(&sent, wire, 0);
  assert(decode_market_maker_command(&got, wire, 0) == 5);
  equal_market_maker_command(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_market_maker_command(&got, wire, 0) == 5);
  assert(encode_market_maker_command(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Maker Command Response: 7 bytes ---------------------------------- */

/* The response to the Market Maker command */
typedef struct {
  uint8_t ref_id[4];          /* bytes 0 to 3 */
  uint8_t command_result;     /* byte 4 */
  uint8_t rejection_code[2];  /* bytes 5 to 6 */
} MarketMakerCommandResponse;

/* any Market Maker Command Response at all: every byte one the checker chooses */
static void any_market_maker_command_response(MarketMakerCommandResponse *record) {
  for (size_t i = 0; i < 4; i++) { record->ref_id[i] = arbitrary(); }
  record->command_result = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->rejection_code[i] = arbitrary(); }
}

/* Market Maker Command Response to the wire: 7 bytes from at, returning where the next byte goes */
static size_t encode_market_maker_command_response(const MarketMakerCommandResponse *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ref_id[i]; }
  wire[at++] = record->command_result;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->rejection_code[i]; }

  return at;
}

/* Market Maker Command Response off the wire: 7 bytes from at, returning where the next byte lies */
static size_t decode_market_maker_command_response(MarketMakerCommandResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->ref_id[i] = wire[at++]; }
  record->command_result = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->rejection_code[i] = wire[at++]; }

  return at;
}

/* every field of Market Maker Command Response lies on the wire at its own offset */
static void lies_market_maker_command_response(const MarketMakerCommandResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->ref_id[i]); }
  assert(wire[at + 4] == record->command_result);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 5 + i] == record->rejection_code[i]); }
}

/* what was read of Market Maker Command Response is what was written, byte for byte */
static void equal_market_maker_command_response(const MarketMakerCommandResponse *read, const MarketMakerCommandResponse *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->ref_id[i] == written->ref_id[i]); }
  assert(read->command_result == written->command_result);
  for (size_t i = 0; i < 2; i++) { assert(read->rejection_code[i] == written->rejection_code[i]); }
}

/* Market Maker Command Response: written and read back, then read and written back */
static void check_market_maker_command_response(void) {
  MarketMakerCommandResponse sent;
  MarketMakerCommandResponse got;
  uint8_t wire[7];
  uint8_t again[7];

  any_market_maker_command_response(&sent);
  assert(encode_market_maker_command_response(&sent, wire, 0) == 7);
  lies_market_maker_command_response(&sent, wire, 0);
  assert(decode_market_maker_command_response(&got, wire, 0) == 7);
  equal_market_maker_command_response(&got, &sent);

  for (size_t i = 0; i < 7; i++) { wire[i] = arbitrary(); }
  assert(decode_market_maker_command_response(&got, wire, 0) == 7);
  assert(encode_market_maker_command_response(&got, again, 0) == 7);
  for (size_t i = 0; i < 7; i++) { assert(again[i] == wire[i]); }
}

/* ---- Request For Execution: 5 bytes ------------------------------------------ */

/* The information for the MM that one of the quotes has been crossed */
typedef struct {
  uint8_t instrument_id[4];              /* bytes 0 to 3 */
  uint8_t request_for_execution_reason;  /* byte 4 */
} RequestForExecution;

/* any Request For Execution at all: every byte one the checker chooses */
static void any_request_for_execution(RequestForExecution *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  record->request_for_execution_reason = arbitrary();
}

/* Request For Execution to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_request_for_execution(const RequestForExecution *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->request_for_execution_reason;

  return at;
}

/* Request For Execution off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_request_for_execution(RequestForExecution *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  record->request_for_execution_reason = wire[at++];

  return at;
}

/* every field of Request For Execution lies on the wire at its own offset */
static void lies_request_for_execution(const RequestForExecution *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  assert(wire[at + 4] == record->request_for_execution_reason);
}

/* what was read of Request For Execution is what was written, byte for byte */
static void equal_request_for_execution(const RequestForExecution *read, const RequestForExecution *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->request_for_execution_reason == written->request_for_execution_reason);
}

/* Request For Execution: written and read back, then read and written back */
static void check_request_for_execution(void) {
  RequestForExecution sent;
  RequestForExecution got;
  uint8_t wire[5];
  uint8_t again[5];

  any_request_for_execution(&sent);
  assert(encode_request_for_execution(&sent, wire, 0) == 5);
  lies_request_for_execution(&sent, wire, 0);
  assert(decode_request_for_execution(&got, wire, 0) == 5);
  equal_request_for_execution(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_request_for_execution(&got, wire, 0) == 5);
  assert(encode_request_for_execution(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bid Offer Update: 29 bytes ---------------------------------------------- */

/* Message send during the IPO to the sell side or during the Tender Offer to the buy side */
typedef struct {
  uint8_t instrument_id[4];     /* bytes 0 to 3 */
  uint8_t update_type;          /* byte 4 */
  uint8_t total_bid_size[8];    /* bytes 5 to 12 */
  uint8_t total_offer_size[8];  /* bytes 13 to 20 */
  uint8_t bid_orders[4];        /* bytes 21 to 24 */
  uint8_t offer_orders[4];      /* bytes 25 to 28 */
} BidOfferUpdate;

/* any Bid Offer Update at all: every byte one the checker chooses */
static void any_bid_offer_update(BidOfferUpdate *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  record->update_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->total_bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->total_offer_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_orders[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->offer_orders[i] = arbitrary(); }
}

/* Bid Offer Update to the wire: 29 bytes from at, returning where the next byte goes */
static size_t encode_bid_offer_update(const BidOfferUpdate *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->update_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->total_bid_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->total_offer_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_orders[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->offer_orders[i]; }

  return at;
}

/* Bid Offer Update off the wire: 29 bytes from at, returning where the next byte lies */
static size_t decode_bid_offer_update(BidOfferUpdate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  record->update_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->total_bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->total_offer_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_orders[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->offer_orders[i] = wire[at++]; }

  return at;
}

/* every field of Bid Offer Update lies on the wire at its own offset */
static void lies_bid_offer_update(const BidOfferUpdate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  assert(wire[at + 4] == record->update_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 5 + i] == record->total_bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 13 + i] == record->total_offer_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 21 + i] == record->bid_orders[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->offer_orders[i]); }
}

/* what was read of Bid Offer Update is what was written, byte for byte */
static void equal_bid_offer_update(const BidOfferUpdate *read, const BidOfferUpdate *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->update_type == written->update_type);
  for (size_t i = 0; i < 8; i++) { assert(read->total_bid_size[i] == written->total_bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->total_offer_size[i] == written->total_offer_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_orders[i] == written->bid_orders[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->offer_orders[i] == written->offer_orders[i]); }
}

/* Bid Offer Update: written and read back, then read and written back */
static void check_bid_offer_update(void) {
  BidOfferUpdate sent;
  BidOfferUpdate got;
  uint8_t wire[29];
  uint8_t again[29];

  any_bid_offer_update(&sent);
  assert(encode_bid_offer_update(&sent, wire, 0) == 29);
  lies_bid_offer_update(&sent, wire, 0);
  assert(decode_bid_offer_update(&got, wire, 0) == 29);
  equal_bid_offer_update(&got, &sent);

  for (size_t i = 0; i < 29; i++) { wire[i] = arbitrary(); }
  assert(decode_bid_offer_update(&got, wire, 0) == 29);
  assert(encode_bid_offer_update(&got, again, 0) == 29);
  for (size_t i = 0; i < 29; i++) { assert(again[i] == wire[i]); }
}

/* ---- Tcr Party: 82 bytes ----------------------------------------------------- */

/* TcrParty */
typedef struct {
  uint8_t flags;                                /* byte 0 */
  MifidFields mifid_fields;                     /* bytes 1 to 15 */
  uint8_t clearing_member_code[20];             /* bytes 16 to 35 */
  uint8_t clearing_member_clearing_identifier;  /* byte 36 */
  uint8_t account[16];                          /* bytes 37 to 52 */
  uint8_t account_type;                         /* byte 53 */
  uint8_t order_capacity;                       /* byte 54 */
  uint8_t fee_structure_id;                     /* byte 55 */
  uint8_t interested_party[8];                  /* bytes 56 to 63 */
  uint8_t memo[18];                             /* bytes 64 to 81 */
} TcrParty;

/* any Tcr Party at all: every byte one the checker chooses */
static void any_tcr_party(TcrParty *record) {
  record->flags = arbitrary();
  any_mifid_fields(&record->mifid_fields);
  for (size_t i = 0; i < 20; i++) { record->clearing_member_code[i] = arbitrary(); }
  record->clearing_member_clearing_identifier = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->account[i] = arbitrary(); }
  record->account_type = arbitrary();
  record->order_capacity = arbitrary();
  record->fee_structure_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->interested_party[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->memo[i] = arbitrary(); }
}

/* Tcr Party to the wire: 82 bytes from at, returning where the next byte goes */
static size_t encode_tcr_party(const TcrParty *record, uint8_t *wire, size_t at) {
  wire[at++] = record->flags;
  at = encode_mifid_fields(&record->mifid_fields, wire, at);
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->clearing_member_code[i]; }
  wire[at++] = record->clearing_member_clearing_identifier;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->account[i]; }
  wire[at++] = record->account_type;
  wire[at++] = record->order_capacity;
  wire[at++] = record->fee_structure_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->interested_party[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->memo[i]; }

  return at;
}

/* Tcr Party off the wire: 82 bytes from at, returning where the next byte lies */
static size_t decode_tcr_party(TcrParty *record, const uint8_t *wire, size_t at) {
  record->flags = wire[at++];
  at = decode_mifid_fields(&record->mifid_fields, wire, at);
  for (size_t i = 0; i < 20; i++) { record->clearing_member_code[i] = wire[at++]; }
  record->clearing_member_clearing_identifier = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->account[i] = wire[at++]; }
  record->account_type = wire[at++];
  record->order_capacity = wire[at++];
  record->fee_structure_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->interested_party[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->memo[i] = wire[at++]; }

  return at;
}

/* every field of Tcr Party lies on the wire at its own offset */
static void lies_tcr_party(const TcrParty *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->flags);
  lies_mifid_fields(&record->mifid_fields, wire, at + 1);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 16 + i] == record->clearing_member_code[i]); }
  assert(wire[at + 36] == record->clearing_member_clearing_identifier);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 37 + i] == record->account[i]); }
  assert(wire[at + 53] == record->account_type);
  assert(wire[at + 54] == record->order_capacity);
  assert(wire[at + 55] == record->fee_structure_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->interested_party[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 64 + i] == record->memo[i]); }
}

/* what was read of Tcr Party is what was written, byte for byte */
static void equal_tcr_party(const TcrParty *read, const TcrParty *written) {
  assert(read->flags == written->flags);
  equal_mifid_fields(&read->mifid_fields, &written->mifid_fields);
  for (size_t i = 0; i < 20; i++) { assert(read->clearing_member_code[i] == written->clearing_member_code[i]); }
  assert(read->clearing_member_clearing_identifier == written->clearing_member_clearing_identifier);
  for (size_t i = 0; i < 16; i++) { assert(read->account[i] == written->account[i]); }
  assert(read->account_type == written->account_type);
  assert(read->order_capacity == written->order_capacity);
  assert(read->fee_structure_id == written->fee_structure_id);
  for (size_t i = 0; i < 8; i++) { assert(read->interested_party[i] == written->interested_party[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->memo[i] == written->memo[i]); }
}

/* Tcr Party: written and read back, then read and written back */
static void check_tcr_party(void) {
  TcrParty sent;
  TcrParty got;
  uint8_t wire[82];
  uint8_t again[82];

  any_tcr_party(&sent);
  assert(encode_tcr_party(&sent, wire, 0) == 82);
  lies_tcr_party(&sent, wire, 0);
  assert(decode_tcr_party(&got, wire, 0) == 82);
  equal_tcr_party(&got, &sent);

  for (size_t i = 0; i < 82; i++) { wire[i] = arbitrary(); }
  assert(decode_tcr_party(&got, wire, 0) == 82);
  assert(encode_tcr_party(&got, again, 0) == 82);
  for (size_t i = 0; i < 82; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Capture Report Single: 182 bytes ---------------------------------- */

/* Trade Capture Report - single side */
typedef struct {
  uint8_t instrument_id[4];              /* bytes 0 to 3 */
  uint8_t trade_report_id[21];           /* bytes 4 to 24 */
  uint8_t secondary_trade_report_id[8];  /* bytes 25 to 32 */
  uint8_t trade_id[4];                   /* bytes 33 to 36 */
  uint8_t trade_report_trans_type;       /* byte 37 */
  uint8_t trade_report_type;             /* byte 38 */
  uint8_t trade_type;                    /* byte 39 */
  uint8_t algorithmic_trade_indicator;   /* byte 40 */
  uint8_t exec_type;                     /* byte 41 */
  uint8_t trade_report_ref_id[21];       /* bytes 42 to 62 */
  uint8_t last_qty[8];                   /* bytes 63 to 70 */
  uint8_t last_px[8];                    /* bytes 71 to 78 */
  uint8_t settlement_date[4];            /* bytes 79 to 82 */
  uint8_t side;                          /* byte 83 */
  uint8_t counterparty_code[16];         /* bytes 84 to 99 */
  TcrParty tcr_party;                    /* bytes 100 to 181 */
} TradeCaptureReportSingle;

/* any Trade Capture Report Single at all: every byte one the checker chooses */
static void any_trade_capture_report_single(TradeCaptureReportSingle *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 21; i++) { record->trade_report_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->secondary_trade_report_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = arbitrary(); }
  record->trade_report_trans_type = arbitrary();
  record->trade_report_type = arbitrary();
  record->trade_type = arbitrary();
  record->algorithmic_trade_indicator = arbitrary();
  record->exec_type = arbitrary();
  for (size_t i = 0; i < 21; i++) { record->trade_report_ref_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->settlement_date[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->counterparty_code[i] = arbitrary(); }
  any_tcr_party(&record->tcr_party);
}

/* Trade Capture Report Single to the wire: 182 bytes from at, returning where the next byte goes */
static size_t encode_trade_capture_report_single(const TradeCaptureReportSingle *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 21; i++) { wire[at++] = record->trade_report_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->secondary_trade_report_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id[i]; }
  wire[at++] = record->trade_report_trans_type;
  wire[at++] = record->trade_report_type;
  wire[at++] = record->trade_type;
  wire[at++] = record->algorithmic_trade_indicator;
  wire[at++] = record->exec_type;
  for (size_t i = 0; i < 21; i++) { wire[at++] = record->trade_report_ref_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_px[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->settlement_date[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->counterparty_code[i]; }
  at = encode_tcr_party(&record->tcr_party, wire, at);

  return at;
}

/* Trade Capture Report Single off the wire: 182 bytes from at, returning where the next byte lies */
static size_t decode_trade_capture_report_single(TradeCaptureReportSingle *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 21; i++) { record->trade_report_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->secondary_trade_report_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = wire[at++]; }
  record->trade_report_trans_type = wire[at++];
  record->trade_report_type = wire[at++];
  record->trade_type = wire[at++];
  record->algorithmic_trade_indicator = wire[at++];
  record->exec_type = wire[at++];
  for (size_t i = 0; i < 21; i++) { record->trade_report_ref_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->settlement_date[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->counterparty_code[i] = wire[at++]; }
  at = decode_tcr_party(&record->tcr_party, wire, at);

  return at;
}

/* every field of Trade Capture Report Single lies on the wire at its own offset */
static void lies_trade_capture_report_single(const TradeCaptureReportSingle *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 21; i++) { assert(wire[at + 4 + i] == record->trade_report_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 25 + i] == record->secondary_trade_report_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->trade_id[i]); }
  assert(wire[at + 37] == record->trade_report_trans_type);
  assert(wire[at + 38] == record->trade_report_type);
  assert(wire[at + 39] == record->trade_type);
  assert(wire[at + 40] == record->algorithmic_trade_indicator);
  assert(wire[at + 41] == record->exec_type);
  for (size_t i = 0; i < 21; i++) { assert(wire[at + 42 + i] == record->trade_report_ref_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 63 + i] == record->last_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 71 + i] == record->last_px[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 79 + i] == record->settlement_date[i]); }
  assert(wire[at + 83] == record->side);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 84 + i] == record->counterparty_code[i]); }
  lies_tcr_party(&record->tcr_party, wire, at + 100);
}

/* what was read of Trade Capture Report Single is what was written, byte for byte */
static void equal_trade_capture_report_single(const TradeCaptureReportSingle *read, const TradeCaptureReportSingle *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 21; i++) { assert(read->trade_report_id[i] == written->trade_report_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->secondary_trade_report_id[i] == written->secondary_trade_report_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  assert(read->trade_report_trans_type == written->trade_report_trans_type);
  assert(read->trade_report_type == written->trade_report_type);
  assert(read->trade_type == written->trade_type);
  assert(read->algorithmic_trade_indicator == written->algorithmic_trade_indicator);
  assert(read->exec_type == written->exec_type);
  for (size_t i = 0; i < 21; i++) { assert(read->trade_report_ref_id[i] == written->trade_report_ref_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_qty[i] == written->last_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_px[i] == written->last_px[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->settlement_date[i] == written->settlement_date[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 16; i++) { assert(read->counterparty_code[i] == written->counterparty_code[i]); }
  equal_tcr_party(&read->tcr_party, &written->tcr_party);
}

/* Trade Capture Report Single: written and read back, then read and written back */
static void check_trade_capture_report_single(void) {
  TradeCaptureReportSingle sent;
  TradeCaptureReportSingle got;
  uint8_t wire[182];
  uint8_t again[182];

  any_trade_capture_report_single(&sent);
  assert(encode_trade_capture_report_single(&sent, wire, 0) == 182);
  lies_trade_capture_report_single(&sent, wire, 0);
  assert(decode_trade_capture_report_single(&got, wire, 0) == 182);
  equal_trade_capture_report_single(&got, &sent);

  for (size_t i = 0; i < 182; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_capture_report_single(&got, wire, 0) == 182);
  assert(encode_trade_capture_report_single(&got, again, 0) == 182);
  for (size_t i = 0; i < 182; i++) { assert(again[i] == wire[i]); }
}

/* ---- Tcr Party Buy: 82 bytes ------------------------------------------------- */

/* TcrParty */
typedef struct {
  uint8_t flags;                                /* byte 0 */
  MifidFields mifid_fields;                     /* bytes 1 to 15 */
  uint8_t clearing_member_code[20];             /* bytes 16 to 35 */
  uint8_t clearing_member_clearing_identifier;  /* byte 36 */
  uint8_t account[16];                          /* bytes 37 to 52 */
  uint8_t account_type;                         /* byte 53 */
  uint8_t order_capacity;                       /* byte 54 */
  uint8_t fee_structure_id;                     /* byte 55 */
  uint8_t interested_party[8];                  /* bytes 56 to 63 */
  uint8_t memo[18];                             /* bytes 64 to 81 */
} TcrPartyBuy;

/* any Tcr Party Buy at all: every byte one the checker chooses */
static void any_tcr_party_buy(TcrPartyBuy *record) {
  record->flags = arbitrary();
  any_mifid_fields(&record->mifid_fields);
  for (size_t i = 0; i < 20; i++) { record->clearing_member_code[i] = arbitrary(); }
  record->clearing_member_clearing_identifier = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->account[i] = arbitrary(); }
  record->account_type = arbitrary();
  record->order_capacity = arbitrary();
  record->fee_structure_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->interested_party[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->memo[i] = arbitrary(); }
}

/* Tcr Party Buy to the wire: 82 bytes from at, returning where the next byte goes */
static size_t encode_tcr_party_buy(const TcrPartyBuy *record, uint8_t *wire, size_t at) {
  wire[at++] = record->flags;
  at = encode_mifid_fields(&record->mifid_fields, wire, at);
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->clearing_member_code[i]; }
  wire[at++] = record->clearing_member_clearing_identifier;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->account[i]; }
  wire[at++] = record->account_type;
  wire[at++] = record->order_capacity;
  wire[at++] = record->fee_structure_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->interested_party[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->memo[i]; }

  return at;
}

/* Tcr Party Buy off the wire: 82 bytes from at, returning where the next byte lies */
static size_t decode_tcr_party_buy(TcrPartyBuy *record, const uint8_t *wire, size_t at) {
  record->flags = wire[at++];
  at = decode_mifid_fields(&record->mifid_fields, wire, at);
  for (size_t i = 0; i < 20; i++) { record->clearing_member_code[i] = wire[at++]; }
  record->clearing_member_clearing_identifier = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->account[i] = wire[at++]; }
  record->account_type = wire[at++];
  record->order_capacity = wire[at++];
  record->fee_structure_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->interested_party[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->memo[i] = wire[at++]; }

  return at;
}

/* every field of Tcr Party Buy lies on the wire at its own offset */
static void lies_tcr_party_buy(const TcrPartyBuy *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->flags);
  lies_mifid_fields(&record->mifid_fields, wire, at + 1);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 16 + i] == record->clearing_member_code[i]); }
  assert(wire[at + 36] == record->clearing_member_clearing_identifier);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 37 + i] == record->account[i]); }
  assert(wire[at + 53] == record->account_type);
  assert(wire[at + 54] == record->order_capacity);
  assert(wire[at + 55] == record->fee_structure_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->interested_party[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 64 + i] == record->memo[i]); }
}

/* what was read of Tcr Party Buy is what was written, byte for byte */
static void equal_tcr_party_buy(const TcrPartyBuy *read, const TcrPartyBuy *written) {
  assert(read->flags == written->flags);
  equal_mifid_fields(&read->mifid_fields, &written->mifid_fields);
  for (size_t i = 0; i < 20; i++) { assert(read->clearing_member_code[i] == written->clearing_member_code[i]); }
  assert(read->clearing_member_clearing_identifier == written->clearing_member_clearing_identifier);
  for (size_t i = 0; i < 16; i++) { assert(read->account[i] == written->account[i]); }
  assert(read->account_type == written->account_type);
  assert(read->order_capacity == written->order_capacity);
  assert(read->fee_structure_id == written->fee_structure_id);
  for (size_t i = 0; i < 8; i++) { assert(read->interested_party[i] == written->interested_party[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->memo[i] == written->memo[i]); }
}

/* Tcr Party Buy: written and read back, then read and written back */
static void check_tcr_party_buy(void) {
  TcrPartyBuy sent;
  TcrPartyBuy got;
  uint8_t wire[82];
  uint8_t again[82];

  any_tcr_party_buy(&sent);
  assert(encode_tcr_party_buy(&sent, wire, 0) == 82);
  lies_tcr_party_buy(&sent, wire, 0);
  assert(decode_tcr_party_buy(&got, wire, 0) == 82);
  equal_tcr_party_buy(&got, &sent);

  for (size_t i = 0; i < 82; i++) { wire[i] = arbitrary(); }
  assert(decode_tcr_party_buy(&got, wire, 0) == 82);
  assert(encode_tcr_party_buy(&got, again, 0) == 82);
  for (size_t i = 0; i < 82; i++) { assert(again[i] == wire[i]); }
}

/* ---- Tcr Party Sell: 82 bytes ------------------------------------------------ */

/* TcrParty */
typedef struct {
  uint8_t flags;                                /* byte 0 */
  MifidFields mifid_fields;                     /* bytes 1 to 15 */
  uint8_t clearing_member_code[20];             /* bytes 16 to 35 */
  uint8_t clearing_member_clearing_identifier;  /* byte 36 */
  uint8_t account[16];                          /* bytes 37 to 52 */
  uint8_t account_type;                         /* byte 53 */
  uint8_t order_capacity;                       /* byte 54 */
  uint8_t fee_structure_id;                     /* byte 55 */
  uint8_t interested_party[8];                  /* bytes 56 to 63 */
  uint8_t memo[18];                             /* bytes 64 to 81 */
} TcrPartySell;

/* any Tcr Party Sell at all: every byte one the checker chooses */
static void any_tcr_party_sell(TcrPartySell *record) {
  record->flags = arbitrary();
  any_mifid_fields(&record->mifid_fields);
  for (size_t i = 0; i < 20; i++) { record->clearing_member_code[i] = arbitrary(); }
  record->clearing_member_clearing_identifier = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->account[i] = arbitrary(); }
  record->account_type = arbitrary();
  record->order_capacity = arbitrary();
  record->fee_structure_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->interested_party[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->memo[i] = arbitrary(); }
}

/* Tcr Party Sell to the wire: 82 bytes from at, returning where the next byte goes */
static size_t encode_tcr_party_sell(const TcrPartySell *record, uint8_t *wire, size_t at) {
  wire[at++] = record->flags;
  at = encode_mifid_fields(&record->mifid_fields, wire, at);
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->clearing_member_code[i]; }
  wire[at++] = record->clearing_member_clearing_identifier;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->account[i]; }
  wire[at++] = record->account_type;
  wire[at++] = record->order_capacity;
  wire[at++] = record->fee_structure_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->interested_party[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->memo[i]; }

  return at;
}

/* Tcr Party Sell off the wire: 82 bytes from at, returning where the next byte lies */
static size_t decode_tcr_party_sell(TcrPartySell *record, const uint8_t *wire, size_t at) {
  record->flags = wire[at++];
  at = decode_mifid_fields(&record->mifid_fields, wire, at);
  for (size_t i = 0; i < 20; i++) { record->clearing_member_code[i] = wire[at++]; }
  record->clearing_member_clearing_identifier = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->account[i] = wire[at++]; }
  record->account_type = wire[at++];
  record->order_capacity = wire[at++];
  record->fee_structure_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->interested_party[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->memo[i] = wire[at++]; }

  return at;
}

/* every field of Tcr Party Sell lies on the wire at its own offset */
static void lies_tcr_party_sell(const TcrPartySell *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->flags);
  lies_mifid_fields(&record->mifid_fields, wire, at + 1);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 16 + i] == record->clearing_member_code[i]); }
  assert(wire[at + 36] == record->clearing_member_clearing_identifier);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 37 + i] == record->account[i]); }
  assert(wire[at + 53] == record->account_type);
  assert(wire[at + 54] == record->order_capacity);
  assert(wire[at + 55] == record->fee_structure_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->interested_party[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 64 + i] == record->memo[i]); }
}

/* what was read of Tcr Party Sell is what was written, byte for byte */
static void equal_tcr_party_sell(const TcrPartySell *read, const TcrPartySell *written) {
  assert(read->flags == written->flags);
  equal_mifid_fields(&read->mifid_fields, &written->mifid_fields);
  for (size_t i = 0; i < 20; i++) { assert(read->clearing_member_code[i] == written->clearing_member_code[i]); }
  assert(read->clearing_member_clearing_identifier == written->clearing_member_clearing_identifier);
  for (size_t i = 0; i < 16; i++) { assert(read->account[i] == written->account[i]); }
  assert(read->account_type == written->account_type);
  assert(read->order_capacity == written->order_capacity);
  assert(read->fee_structure_id == written->fee_structure_id);
  for (size_t i = 0; i < 8; i++) { assert(read->interested_party[i] == written->interested_party[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->memo[i] == written->memo[i]); }
}

/* Tcr Party Sell: written and read back, then read and written back */
static void check_tcr_party_sell(void) {
  TcrPartySell sent;
  TcrPartySell got;
  uint8_t wire[82];
  uint8_t again[82];

  any_tcr_party_sell(&sent);
  assert(encode_tcr_party_sell(&sent, wire, 0) == 82);
  lies_tcr_party_sell(&sent, wire, 0);
  assert(decode_tcr_party_sell(&got, wire, 0) == 82);
  equal_tcr_party_sell(&got, &sent);

  for (size_t i = 0; i < 82; i++) { wire[i] = arbitrary(); }
  assert(decode_tcr_party_sell(&got, wire, 0) == 82);
  assert(encode_tcr_party_sell(&got, again, 0) == 82);
  for (size_t i = 0; i < 82; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Capture Report Dual: 247 bytes ------------------------------------ */

/* Trade Capture Report - dual sided */
typedef struct {
  uint8_t instrument_id[4];              /* bytes 0 to 3 */
  uint8_t trade_report_id[21];           /* bytes 4 to 24 */
  uint8_t secondary_trade_report_id[8];  /* bytes 25 to 32 */
  uint8_t trade_id[4];                   /* bytes 33 to 36 */
  uint8_t trade_report_trans_type;       /* byte 37 */
  uint8_t trade_report_type;             /* byte 38 */
  uint8_t trade_type;                    /* byte 39 */
  uint8_t algorithmic_trade_indicator;   /* byte 40 */
  uint8_t exec_type;                     /* byte 41 */
  uint8_t trade_report_ref_id[21];       /* bytes 42 to 62 */
  uint8_t last_qty[8];                   /* bytes 63 to 70 */
  uint8_t last_px[8];                    /* bytes 71 to 78 */
  uint8_t settlement_date[4];            /* bytes 79 to 82 */
  TcrPartyBuy tcr_party_buy;             /* bytes 83 to 164 */
  TcrPartySell tcr_party_sell;           /* bytes 165 to 246 */
} TradeCaptureReportDual;

/* any Trade Capture Report Dual at all: every byte one the checker chooses */
static void any_trade_capture_report_dual(TradeCaptureReportDual *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 21; i++) { record->trade_report_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->secondary_trade_report_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = arbitrary(); }
  record->trade_report_trans_type = arbitrary();
  record->trade_report_type = arbitrary();
  record->trade_type = arbitrary();
  record->algorithmic_trade_indicator = arbitrary();
  record->exec_type = arbitrary();
  for (size_t i = 0; i < 21; i++) { record->trade_report_ref_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->settlement_date[i] = arbitrary(); }
  any_tcr_party_buy(&record->tcr_party_buy);
  any_tcr_party_sell(&record->tcr_party_sell);
}

/* Trade Capture Report Dual to the wire: 247 bytes from at, returning where the next byte goes */
static size_t encode_trade_capture_report_dual(const TradeCaptureReportDual *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 21; i++) { wire[at++] = record->trade_report_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->secondary_trade_report_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id[i]; }
  wire[at++] = record->trade_report_trans_type;
  wire[at++] = record->trade_report_type;
  wire[at++] = record->trade_type;
  wire[at++] = record->algorithmic_trade_indicator;
  wire[at++] = record->exec_type;
  for (size_t i = 0; i < 21; i++) { wire[at++] = record->trade_report_ref_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_px[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->settlement_date[i]; }
  at = encode_tcr_party_buy(&record->tcr_party_buy, wire, at);
  at = encode_tcr_party_sell(&record->tcr_party_sell, wire, at);

  return at;
}

/* Trade Capture Report Dual off the wire: 247 bytes from at, returning where the next byte lies */
static size_t decode_trade_capture_report_dual(TradeCaptureReportDual *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 21; i++) { record->trade_report_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->secondary_trade_report_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = wire[at++]; }
  record->trade_report_trans_type = wire[at++];
  record->trade_report_type = wire[at++];
  record->trade_type = wire[at++];
  record->algorithmic_trade_indicator = wire[at++];
  record->exec_type = wire[at++];
  for (size_t i = 0; i < 21; i++) { record->trade_report_ref_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->settlement_date[i] = wire[at++]; }
  at = decode_tcr_party_buy(&record->tcr_party_buy, wire, at);
  at = decode_tcr_party_sell(&record->tcr_party_sell, wire, at);

  return at;
}

/* every field of Trade Capture Report Dual lies on the wire at its own offset */
static void lies_trade_capture_report_dual(const TradeCaptureReportDual *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 21; i++) { assert(wire[at + 4 + i] == record->trade_report_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 25 + i] == record->secondary_trade_report_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->trade_id[i]); }
  assert(wire[at + 37] == record->trade_report_trans_type);
  assert(wire[at + 38] == record->trade_report_type);
  assert(wire[at + 39] == record->trade_type);
  assert(wire[at + 40] == record->algorithmic_trade_indicator);
  assert(wire[at + 41] == record->exec_type);
  for (size_t i = 0; i < 21; i++) { assert(wire[at + 42 + i] == record->trade_report_ref_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 63 + i] == record->last_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 71 + i] == record->last_px[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 79 + i] == record->settlement_date[i]); }
  lies_tcr_party_buy(&record->tcr_party_buy, wire, at + 83);
  lies_tcr_party_sell(&record->tcr_party_sell, wire, at + 165);
}

/* what was read of Trade Capture Report Dual is what was written, byte for byte */
static void equal_trade_capture_report_dual(const TradeCaptureReportDual *read, const TradeCaptureReportDual *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 21; i++) { assert(read->trade_report_id[i] == written->trade_report_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->secondary_trade_report_id[i] == written->secondary_trade_report_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  assert(read->trade_report_trans_type == written->trade_report_trans_type);
  assert(read->trade_report_type == written->trade_report_type);
  assert(read->trade_type == written->trade_type);
  assert(read->algorithmic_trade_indicator == written->algorithmic_trade_indicator);
  assert(read->exec_type == written->exec_type);
  for (size_t i = 0; i < 21; i++) { assert(read->trade_report_ref_id[i] == written->trade_report_ref_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_qty[i] == written->last_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_px[i] == written->last_px[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->settlement_date[i] == written->settlement_date[i]); }
  equal_tcr_party_buy(&read->tcr_party_buy, &written->tcr_party_buy);
  equal_tcr_party_sell(&read->tcr_party_sell, &written->tcr_party_sell);
}

/* Trade Capture Report Dual: written and read back, then read and written back */
static void check_trade_capture_report_dual(void) {
  TradeCaptureReportDual sent;
  TradeCaptureReportDual got;
  uint8_t wire[247];
  uint8_t again[247];

  any_trade_capture_report_dual(&sent);
  assert(encode_trade_capture_report_dual(&sent, wire, 0) == 247);
  lies_trade_capture_report_dual(&sent, wire, 0);
  assert(decode_trade_capture_report_dual(&got, wire, 0) == 247);
  equal_trade_capture_report_dual(&got, &sent);

  for (size_t i = 0; i < 247; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_capture_report_dual(&got, wire, 0) == 247);
  assert(encode_trade_capture_report_dual(&got, again, 0) == 247);
  for (size_t i = 0; i < 247; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Capture Report Response: 40 bytes --------------------------------- */

/* The message is a response to an Trade Capture Report message, containing the state of TCR execution */
typedef struct {
  uint8_t instrument_id[4];              /* bytes 0 to 3 */
  uint8_t trade_id[4];                   /* bytes 4 to 7 */
  uint8_t trade_report_id[21];           /* bytes 8 to 28 */
  uint8_t secondary_trade_report_id[8];  /* bytes 29 to 36 */
  uint8_t tcr_status;                    /* byte 37 */
  uint8_t tcr_rejection_reason[2];       /* bytes 38 to 39 */
} TradeCaptureReportResponse;

/* any Trade Capture Report Response at all: every byte one the checker chooses */
static void any_trade_capture_report_response(TradeCaptureReportResponse *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 21; i++) { record->trade_report_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->secondary_trade_report_id[i] = arbitrary(); }
  record->tcr_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->tcr_rejection_reason[i] = arbitrary(); }
}

/* Trade Capture Report Response to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_trade_capture_report_response(const TradeCaptureReportResponse *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 21; i++) { wire[at++] = record->trade_report_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->secondary_trade_report_id[i]; }
  wire[at++] = record->tcr_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tcr_rejection_reason[i]; }

  return at;
}

/* Trade Capture Report Response off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_trade_capture_report_response(TradeCaptureReportResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 21; i++) { record->trade_report_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->secondary_trade_report_id[i] = wire[at++]; }
  record->tcr_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->tcr_rejection_reason[i] = wire[at++]; }

  return at;
}

/* every field of Trade Capture Report Response lies on the wire at its own offset */
static void lies_trade_capture_report_response(const TradeCaptureReportResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 21; i++) { assert(wire[at + 8 + i] == record->trade_report_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->secondary_trade_report_id[i]); }
  assert(wire[at + 37] == record->tcr_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->tcr_rejection_reason[i]); }
}

/* what was read of Trade Capture Report Response is what was written, byte for byte */
static void equal_trade_capture_report_response(const TradeCaptureReportResponse *read, const TradeCaptureReportResponse *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 21; i++) { assert(read->trade_report_id[i] == written->trade_report_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->secondary_trade_report_id[i] == written->secondary_trade_report_id[i]); }
  assert(read->tcr_status == written->tcr_status);
  for (size_t i = 0; i < 2; i++) { assert(read->tcr_rejection_reason[i] == written->tcr_rejection_reason[i]); }
}

/* Trade Capture Report Response: written and read back, then read and written back */
static void check_trade_capture_report_response(void) {
  TradeCaptureReportResponse sent;
  TradeCaptureReportResponse got;
  uint8_t wire[40];
  uint8_t again[40];

  any_trade_capture_report_response(&sent);
  assert(encode_trade_capture_report_response(&sent, wire, 0) == 40);
  lies_trade_capture_report_response(&sent, wire, 0);
  assert(decode_trade_capture_report_response(&got, wire, 0) == 40);
  equal_trade_capture_report_response(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_capture_report_response(&got, wire, 0) == 40);
  assert(encode_trade_capture_report_response(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Bust: 4 bytes ----------------------------------------------------- */

/* Message used to inform about cancellation of previously accepted Trade */
typedef struct {
  uint8_t trade_id[4];  /* bytes 0 to 3 */
} TradeBust;

/* any Trade Bust at all: every byte one the checker chooses */
static void any_trade_bust(TradeBust *record) {
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = arbitrary(); }
}

/* Trade Bust to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_trade_bust(const TradeBust *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id[i]; }

  return at;
}

/* Trade Bust off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_trade_bust(TradeBust *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = wire[at++]; }

  return at;
}

/* every field of Trade Bust lies on the wire at its own offset */
static void lies_trade_bust(const TradeBust *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->trade_id[i]); }
}

/* what was read of Trade Bust is what was written, byte for byte */
static void equal_trade_bust(const TradeBust *read, const TradeBust *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
}

/* Trade Bust: written and read back, then read and written back */
static void check_trade_bust(void) {
  TradeBust sent;
  TradeBust got;
  uint8_t wire[4];
  uint8_t again[4];

  any_trade_bust(&sent);
  assert(encode_trade_bust(&sent, wire, 0) == 4);
  lies_trade_bust(&sent, wire, 0);
  assert(decode_trade_bust(&got, wire, 0) == 4);
  equal_trade_bust(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_bust(&got, wire, 0) == 4);
  assert(encode_trade_bust(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_message_header();
  check_login();
  check_login_response();
  check_connection_close();
  check_reject();
  check_test();
  check_test_event();
  check_trading_session_status();
  check_client();
  check_executing_trader();
  check_investment_decision_maker();
  check_mifid_fields();
  check_order_add();
  check_order_add_response();
  check_order_cancel();
  check_order_cancel_response();
  check_order_modify();
  check_order_modify_response();
  check_order_mass_cancel();
  check_order_mass_cancel_response();
  check_order_execute();
  check_bid();
  check_ask();
  check_quote();
  check_quote_order_response();
  check_market_maker_command();
  check_market_maker_command_response();
  check_request_for_execution();
  check_bid_offer_update();
  check_tcr_party();
  check_trade_capture_report_single();
  check_tcr_party_buy();
  check_tcr_party_sell();
  check_trade_capture_report_dual();
  check_trade_capture_report_response();
  check_trade_bust();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
