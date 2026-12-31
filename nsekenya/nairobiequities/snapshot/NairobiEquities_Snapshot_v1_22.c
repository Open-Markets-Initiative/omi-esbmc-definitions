// nsekenya/nairobiequities/snapshot/NairobiEquities_Snapshot_v1_22.c
/*
 * Nairobi Securities Exchange Nairobi Equities Snapshot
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

/* Nairobi Mitch Unit Header, defining the length of a unit, its message count, market data group and first sequence number */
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

/* Nairobi Mitch Tcp Message Header */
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

/* ---- Login Request Message: 16 bytes ----------------------------------------- */

/* Used by the client to login to the Replay or Snapshot channel. */
typedef struct {
  uint8_t username[6];   /* bytes 0 to 5 */
  uint8_t password[10];  /* bytes 6 to 15 */
} LoginRequestMessage;

/* any Login Request Message at all: every byte one the checker chooses */
static void any_login_request_message(LoginRequestMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->username[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->password[i] = arbitrary(); }
}

/* Login Request Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_login_request_message(const LoginRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->username[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->password[i]; }

  return at;
}

/* Login Request Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_login_request_message(LoginRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->username[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->password[i] = wire[at++]; }

  return at;
}

/* every field of Login Request Message lies on the wire at its own offset */
static void lies_login_request_message(const LoginRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->username[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 6 + i] == record->password[i]); }
}

/* what was read of Login Request Message is what was written, byte for byte */
static void equal_login_request_message(const LoginRequestMessage *read, const LoginRequestMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->username[i] == written->username[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->password[i] == written->password[i]); }
}

/* Login Request Message: written and read back, then read and written back */
static void check_login_request_message(void) {
  LoginRequestMessage sent;
  LoginRequestMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_login_request_message(&sent);
  assert(encode_login_request_message(&sent, wire, 0) == 16);
  lies_login_request_message(&sent, wire, 0);
  assert(decode_login_request_message(&got, wire, 0) == 16);
  equal_login_request_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_login_request_message(&got, wire, 0) == 16);
  assert(encode_login_request_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Response Message: 1 byte ------------------------------------------ */

/* Used by the server to accept or reject a login request to the Replay or Snapshot channel. */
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

/* ---- Snapshot Request Message: 36 bytes -------------------------------------- */

/* Used by the client to request for a snapshot of the current order book on the Snapshot channel. */
typedef struct {
  uint8_t sequence_number[4];    /* bytes 0 to 3 */
  uint8_t segment[6];            /* bytes 4 to 9 */
  uint8_t symbol[12];            /* bytes 10 to 21 */
  uint8_t sub_book_flags;        /* byte 22 */
  uint8_t snapshot_type;         /* byte 23 */
  uint8_t recover_from_time[8];  /* bytes 24 to 31 */
  uint8_t request_id[4];         /* bytes 32 to 35 */
} SnapshotRequestMessage;

/* any Snapshot Request Message at all: every byte one the checker chooses */
static void any_snapshot_request_message(SnapshotRequestMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  record->sub_book_flags = arbitrary();
  record->snapshot_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->recover_from_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = arbitrary(); }
}

/* Snapshot Request Message to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_snapshot_request_message(const SnapshotRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->segment[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->sub_book_flags;
  wire[at++] = record->snapshot_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->recover_from_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->request_id[i]; }

  return at;
}

/* Snapshot Request Message off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_snapshot_request_message(SnapshotRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  record->sub_book_flags = wire[at++];
  record->snapshot_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->recover_from_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = wire[at++]; }

  return at;
}

/* every field of Snapshot Request Message lies on the wire at its own offset */
static void lies_snapshot_request_message(const SnapshotRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->segment[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 10 + i] == record->symbol[i]); }
  assert(wire[at + 22] == record->sub_book_flags);
  assert(wire[at + 23] == record->snapshot_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->recover_from_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->request_id[i]); }
}

/* what was read of Snapshot Request Message is what was written, byte for byte */
static void equal_snapshot_request_message(const SnapshotRequestMessage *read, const SnapshotRequestMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->segment[i] == written->segment[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->sub_book_flags == written->sub_book_flags);
  assert(read->snapshot_type == written->snapshot_type);
  for (size_t i = 0; i < 8; i++) { assert(read->recover_from_time[i] == written->recover_from_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->request_id[i] == written->request_id[i]); }
}

/* Snapshot Request Message: written and read back, then read and written back */
static void check_snapshot_request_message(void) {
  SnapshotRequestMessage sent;
  SnapshotRequestMessage got;
  uint8_t wire[36];
  uint8_t again[36];

  any_snapshot_request_message(&sent);
  assert(encode_snapshot_request_message(&sent, wire, 0) == 36);
  lies_snapshot_request_message(&sent, wire, 0);
  assert(decode_snapshot_request_message(&got, wire, 0) == 36);
  equal_snapshot_request_message(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_snapshot_request_message(&got, wire, 0) == 36);
  assert(encode_snapshot_request_message(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Snapshot Response Message: 14 bytes ------------------------------------- */

/* Used by the server to respond to a snapshot request on the Snapshot channel. */
typedef struct {
  uint8_t sequence_number[4];  /* bytes 0 to 3 */
  uint8_t order_count[4];      /* bytes 4 to 7 */
  uint8_t snapshot_status;     /* byte 8 */
  uint8_t snapshot_type;       /* byte 9 */
  uint8_t request_id[4];       /* bytes 10 to 13 */
} SnapshotResponseMessage;

/* any Snapshot Response Message at all: every byte one the checker chooses */
static void any_snapshot_response_message(SnapshotResponseMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_count[i] = arbitrary(); }
  record->snapshot_status = arbitrary();
  record->snapshot_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = arbitrary(); }
}

/* Snapshot Response Message to the wire: 14 bytes from at, returning where the next byte goes */
static size_t encode_snapshot_response_message(const SnapshotResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_count[i]; }
  wire[at++] = record->snapshot_status;
  wire[at++] = record->snapshot_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->request_id[i]; }

  return at;
}

/* Snapshot Response Message off the wire: 14 bytes from at, returning where the next byte lies */
static size_t decode_snapshot_response_message(SnapshotResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_count[i] = wire[at++]; }
  record->snapshot_status = wire[at++];
  record->snapshot_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = wire[at++]; }

  return at;
}

/* every field of Snapshot Response Message lies on the wire at its own offset */
static void lies_snapshot_response_message(const SnapshotResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->order_count[i]); }
  assert(wire[at + 8] == record->snapshot_status);
  assert(wire[at + 9] == record->snapshot_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->request_id[i]); }
}

/* what was read of Snapshot Response Message is what was written, byte for byte */
static void equal_snapshot_response_message(const SnapshotResponseMessage *read, const SnapshotResponseMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_count[i] == written->order_count[i]); }
  assert(read->snapshot_status == written->snapshot_status);
  assert(read->snapshot_type == written->snapshot_type);
  for (size_t i = 0; i < 4; i++) { assert(read->request_id[i] == written->request_id[i]); }
}

/* Snapshot Response Message: written and read back, then read and written back */
static void check_snapshot_response_message(void) {
  SnapshotResponseMessage sent;
  SnapshotResponseMessage got;
  uint8_t wire[14];
  uint8_t again[14];

  any_snapshot_response_message(&sent);
  assert(encode_snapshot_response_message(&sent, wire, 0) == 14);
  lies_snapshot_response_message(&sent, wire, 0);
  assert(decode_snapshot_response_message(&got, wire, 0) == 14);
  equal_snapshot_response_message(&got, &sent);

  for (size_t i = 0; i < 14; i++) { wire[i] = arbitrary(); }
  assert(decode_snapshot_response_message(&got, wire, 0) == 14);
  assert(encode_snapshot_response_message(&got, again, 0) == 14);
  for (size_t i = 0; i < 14; i++) { assert(again[i] == wire[i]); }
}

/* ---- Snapshot Complete Message: 29 bytes ------------------------------------- */

/* Used by the server to indicate that the transmission of an order book snapshot is complete. */
typedef struct {
  uint8_t sequence_number[4];  /* bytes 0 to 3 */
  uint8_t segment[6];          /* bytes 4 to 9 */
  uint8_t symbol[12];          /* bytes 10 to 21 */
  uint8_t sub_book_flags;      /* byte 22 */
  uint8_t trading_status;      /* byte 23 */
  uint8_t snapshot_type;       /* byte 24 */
  uint8_t request_id[4];       /* bytes 25 to 28 */
} SnapshotCompleteMessage;

/* any Snapshot Complete Message at all: every byte one the checker chooses */
static void any_snapshot_complete_message(SnapshotCompleteMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  record->sub_book_flags = arbitrary();
  record->trading_status = arbitrary();
  record->snapshot_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = arbitrary(); }
}

/* Snapshot Complete Message to the wire: 29 bytes from at, returning where the next byte goes */
static size_t encode_snapshot_complete_message(const SnapshotCompleteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->segment[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->sub_book_flags;
  wire[at++] = record->trading_status;
  wire[at++] = record->snapshot_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->request_id[i]; }

  return at;
}

/* Snapshot Complete Message off the wire: 29 bytes from at, returning where the next byte lies */
static size_t decode_snapshot_complete_message(SnapshotCompleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  record->sub_book_flags = wire[at++];
  record->trading_status = wire[at++];
  record->snapshot_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->request_id[i] = wire[at++]; }

  return at;
}

/* every field of Snapshot Complete Message lies on the wire at its own offset */
static void lies_snapshot_complete_message(const SnapshotCompleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->segment[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 10 + i] == record->symbol[i]); }
  assert(wire[at + 22] == record->sub_book_flags);
  assert(wire[at + 23] == record->trading_status);
  assert(wire[at + 24] == record->snapshot_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->request_id[i]); }
}

/* what was read of Snapshot Complete Message is what was written, byte for byte */
static void equal_snapshot_complete_message(const SnapshotCompleteMessage *read, const SnapshotCompleteMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->segment[i] == written->segment[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->sub_book_flags == written->sub_book_flags);
  assert(read->trading_status == written->trading_status);
  assert(read->snapshot_type == written->snapshot_type);
  for (size_t i = 0; i < 4; i++) { assert(read->request_id[i] == written->request_id[i]); }
}

/* Snapshot Complete Message: written and read back, then read and written back */
static void check_snapshot_complete_message(void) {
  SnapshotCompleteMessage sent;
  SnapshotCompleteMessage got;
  uint8_t wire[29];
  uint8_t again[29];

  any_snapshot_complete_message(&sent);
  assert(encode_snapshot_complete_message(&sent, wire, 0) == 29);
  lies_snapshot_complete_message(&sent, wire, 0);
  assert(decode_snapshot_complete_message(&got, wire, 0) == 29);
  equal_snapshot_complete_message(&got, &sent);

  for (size_t i = 0; i < 29; i++) { wire[i] = arbitrary(); }
  assert(decode_snapshot_complete_message(&got, wire, 0) == 29);
  assert(encode_snapshot_complete_message(&got, again, 0) == 29);
  for (size_t i = 0; i < 29; i++) { assert(again[i] == wire[i]); }
}

/* ---- Time Message: 4 bytes --------------------------------------------------- */

/* Sent by the server for every second for which at least one application message is generated; its time is the reference for the nanosecond offsets of every other application message. */
typedef struct {
  uint8_t seconds[4];  /* bytes 0 to 3 */
} TimeMessage;

/* any Time Message at all: every byte one the checker chooses */
static void any_time_message(TimeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = arbitrary(); }
}

/* Time Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_time_message(const TimeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seconds[i]; }

  return at;
}

/* Time Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_time_message(TimeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = wire[at++]; }

  return at;
}

/* every field of Time Message lies on the wire at its own offset */
static void lies_time_message(const TimeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seconds[i]); }
}

/* what was read of Time Message is what was written, byte for byte */
static void equal_time_message(const TimeMessage *read, const TimeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seconds[i] == written->seconds[i]); }
}

/* Time Message: written and read back, then read and written back */
static void check_time_message(void) {
  TimeMessage sent;
  TimeMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_time_message(&sent);
  assert(encode_time_message(&sent, wire, 0) == 4);
  lies_time_message(&sent, wire, 0);
  assert(decode_time_message(&got, wire, 0) == 4);
  equal_time_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_time_message(&got, wire, 0) == 4);
  assert(encode_time_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Event Message: 5 bytes ------------------------------------------- */

/* Sent to indicate the start and end of the day. */
typedef struct {
  uint8_t nanosecond[4];  /* bytes 0 to 3 */
  uint8_t event_code;     /* byte 4 */
} SystemEventMessage;

/* any System Event Message at all: every byte one the checker chooses */
static void any_system_event_message(SystemEventMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  record->event_code = arbitrary();
}

/* System Event Message to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_system_event_message(const SystemEventMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  wire[at++] = record->event_code;

  return at;
}

/* System Event Message off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_system_event_message(SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  record->event_code = wire[at++];

  return at;
}

/* every field of System Event Message lies on the wire at its own offset */
static void lies_system_event_message(const SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  assert(wire[at + 4] == record->event_code);
}

/* what was read of System Event Message is what was written, byte for byte */
static void equal_system_event_message(const SystemEventMessage *read, const SystemEventMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  assert(read->event_code == written->event_code);
}

/* System Event Message: written and read back, then read and written back */
static void check_system_event_message(void) {
  SystemEventMessage sent;
  SystemEventMessage got;
  uint8_t wire[5];
  uint8_t again[5];

  any_system_event_message(&sent);
  assert(encode_system_event_message(&sent, wire, 0) == 5);
  lies_system_event_message(&sent, wire, 0);
  assert(decode_system_event_message(&got, wire, 0) == 5);
  equal_system_event_message(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_system_event_message(&got, wire, 0) == 5);
  assert(encode_system_event_message(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Symbol Directory Message: 87 bytes -------------------------------------- */

/* Used to disseminate information (e.g. symbol, segment, ISIN, underlying, etc.) on each instrument. */
typedef struct {
  uint8_t nanosecond[4];              /* bytes 0 to 3 */
  uint8_t symbol[12];                 /* bytes 4 to 15 */
  uint8_t symbol_status;              /* byte 16 */
  uint8_t identification_number[12];  /* bytes 17 to 28 */
  uint8_t segment[6];                 /* bytes 29 to 34 */
  uint8_t expiration_date[8];         /* bytes 35 to 42 */
  uint8_t underlying[6];              /* bytes 43 to 48 */
  uint8_t strike_price[4];            /* bytes 49 to 52 */
  uint8_t option_type;                /* byte 53 */
  uint8_t issuer[6];                  /* bytes 54 to 59 */
  uint8_t issue_date[8];              /* bytes 60 to 67 */
  uint8_t coupon[4];                  /* bytes 68 to 71 */
  uint8_t symbol_directory_flags;     /* byte 72 */
  uint8_t sub_book_flags;             /* byte 73 */
  uint8_t corporate_action[5];        /* bytes 74 to 78 */
  uint8_t issued_quantity[8];         /* bytes 79 to 86 */
} SymbolDirectoryMessage;

/* any Symbol Directory Message at all: every byte one the checker chooses */
static void any_symbol_directory_message(SymbolDirectoryMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  record->symbol_status = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->identification_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->expiration_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->underlying[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  record->option_type = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->issuer[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->issue_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->coupon[i] = arbitrary(); }
  record->symbol_directory_flags = arbitrary();
  record->sub_book_flags = arbitrary();
  for (size_t i = 0; i < 5; i++) { record->corporate_action[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->issued_quantity[i] = arbitrary(); }
}

/* Symbol Directory Message to the wire: 87 bytes from at, returning where the next byte goes */
static size_t encode_symbol_directory_message(const SymbolDirectoryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->symbol_status;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->identification_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->segment[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expiration_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->underlying[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  wire[at++] = record->option_type;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->issuer[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->issue_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->coupon[i]; }
  wire[at++] = record->symbol_directory_flags;
  wire[at++] = record->sub_book_flags;
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->corporate_action[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->issued_quantity[i]; }

  return at;
}

/* Symbol Directory Message off the wire: 87 bytes from at, returning where the next byte lies */
static size_t decode_symbol_directory_message(SymbolDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  record->symbol_status = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->identification_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->expiration_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->underlying[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  record->option_type = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->issuer[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->issue_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->coupon[i] = wire[at++]; }
  record->symbol_directory_flags = wire[at++];
  record->sub_book_flags = wire[at++];
  for (size_t i = 0; i < 5; i++) { record->corporate_action[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->issued_quantity[i] = wire[at++]; }

  return at;
}

/* every field of Symbol Directory Message lies on the wire at its own offset */
static void lies_symbol_directory_message(const SymbolDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  assert(wire[at + 16] == record->symbol_status);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 17 + i] == record->identification_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 29 + i] == record->segment[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 35 + i] == record->expiration_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 43 + i] == record->underlying[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 49 + i] == record->strike_price[i]); }
  assert(wire[at + 53] == record->option_type);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 54 + i] == record->issuer[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->issue_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 68 + i] == record->coupon[i]); }
  assert(wire[at + 72] == record->symbol_directory_flags);
  assert(wire[at + 73] == record->sub_book_flags);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 74 + i] == record->corporate_action[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 79 + i] == record->issued_quantity[i]); }
}

/* what was read of Symbol Directory Message is what was written, byte for byte */
static void equal_symbol_directory_message(const SymbolDirectoryMessage *read, const SymbolDirectoryMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->symbol_status == written->symbol_status);
  for (size_t i = 0; i < 12; i++) { assert(read->identification_number[i] == written->identification_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->segment[i] == written->segment[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->expiration_date[i] == written->expiration_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->underlying[i] == written->underlying[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  assert(read->option_type == written->option_type);
  for (size_t i = 0; i < 6; i++) { assert(read->issuer[i] == written->issuer[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->issue_date[i] == written->issue_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->coupon[i] == written->coupon[i]); }
  assert(read->symbol_directory_flags == written->symbol_directory_flags);
  assert(read->sub_book_flags == written->sub_book_flags);
  for (size_t i = 0; i < 5; i++) { assert(read->corporate_action[i] == written->corporate_action[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->issued_quantity[i] == written->issued_quantity[i]); }
}

/* Symbol Directory Message: written and read back, then read and written back */
static void check_symbol_directory_message(void) {
  SymbolDirectoryMessage sent;
  SymbolDirectoryMessage got;
  uint8_t wire[87];
  uint8_t again[87];

  any_symbol_directory_message(&sent);
  assert(encode_symbol_directory_message(&sent, wire, 0) == 87);
  lies_symbol_directory_message(&sent, wire, 0);
  assert(decode_symbol_directory_message(&got, wire, 0) == 87);
  equal_symbol_directory_message(&got, &sent);

  for (size_t i = 0; i < 87; i++) { wire[i] = arbitrary(); }
  assert(decode_symbol_directory_message(&got, wire, 0) == 87);
  assert(encode_symbol_directory_message(&got, again, 0) == 87);
  for (size_t i = 0; i < 87; i++) { assert(again[i] == wire[i]); }
}

/* ---- Symbol Status Message: 32 bytes ----------------------------------------- */

/* Indicates the trading session (e.g. pre-opening, regular trading, etc.) that currently applies to an instrument. */
typedef struct {
  uint8_t nanosecond[4];          /* bytes 0 to 3 */
  uint8_t symbol[12];             /* bytes 4 to 15 */
  uint8_t trading_status;         /* byte 16 */
  uint8_t symbol_status_flags;    /* byte 17 */
  uint8_t halt_reason[4];         /* bytes 18 to 21 */
  uint8_t session_change_reason;  /* byte 22 */
  uint8_t new_end_time[8];        /* bytes 23 to 30 */
  uint8_t sub_book;               /* byte 31 */
} SymbolStatusMessage;

/* any Symbol Status Message at all: every byte one the checker chooses */
static void any_symbol_status_message(SymbolStatusMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  record->trading_status = arbitrary();
  record->symbol_status_flags = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->halt_reason[i] = arbitrary(); }
  record->session_change_reason = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->new_end_time[i] = arbitrary(); }
  record->sub_book = arbitrary();
}

/* Symbol Status Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_symbol_status_message(const SymbolStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->trading_status;
  wire[at++] = record->symbol_status_flags;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->halt_reason[i]; }
  wire[at++] = record->session_change_reason;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->new_end_time[i]; }
  wire[at++] = record->sub_book;

  return at;
}

/* Symbol Status Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_symbol_status_message(SymbolStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  record->trading_status = wire[at++];
  record->symbol_status_flags = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->halt_reason[i] = wire[at++]; }
  record->session_change_reason = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->new_end_time[i] = wire[at++]; }
  record->sub_book = wire[at++];

  return at;
}

/* every field of Symbol Status Message lies on the wire at its own offset */
static void lies_symbol_status_message(const SymbolStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  assert(wire[at + 16] == record->trading_status);
  assert(wire[at + 17] == record->symbol_status_flags);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->halt_reason[i]); }
  assert(wire[at + 22] == record->session_change_reason);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 23 + i] == record->new_end_time[i]); }
  assert(wire[at + 31] == record->sub_book);
}

/* what was read of Symbol Status Message is what was written, byte for byte */
static void equal_symbol_status_message(const SymbolStatusMessage *read, const SymbolStatusMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->trading_status == written->trading_status);
  assert(read->symbol_status_flags == written->symbol_status_flags);
  for (size_t i = 0; i < 4; i++) { assert(read->halt_reason[i] == written->halt_reason[i]); }
  assert(read->session_change_reason == written->session_change_reason);
  for (size_t i = 0; i < 8; i++) { assert(read->new_end_time[i] == written->new_end_time[i]); }
  assert(read->sub_book == written->sub_book);
}

/* Symbol Status Message: written and read back, then read and written back */
static void check_symbol_status_message(void) {
  SymbolStatusMessage sent;
  SymbolStatusMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_symbol_status_message(&sent);
  assert(encode_symbol_status_message(&sent, wire, 0) == 32);
  lies_symbol_status_message(&sent, wire, 0);
  assert(decode_symbol_status_message(&got, wire, 0) == 32);
  equal_symbol_status_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_symbol_status_message(&got, wire, 0) == 32);
  assert(encode_symbol_status_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Order Message: 41 bytes --------------------------------------------- */

/* Sent to indicate that an anonymous limit or market order is added to the order book. */
typedef struct {
  uint8_t nanosecond[4];     /* bytes 0 to 3 */
  uint8_t order_id[8];       /* bytes 4 to 11 */
  uint8_t side;              /* byte 12 */
  uint8_t quantity[4];       /* bytes 13 to 16 */
  uint8_t symbol[12];        /* bytes 17 to 28 */
  uint8_t price[4];          /* bytes 29 to 32 */
  uint8_t add_order_flags;   /* byte 33 */
  uint8_t sub_book;          /* byte 34 */
  uint8_t settlement_type;   /* byte 35 */
  uint8_t interest_rate[4];  /* bytes 36 to 39 */
  uint8_t term;              /* byte 40 */
} AddOrderMessage;

/* any Add Order Message at all: every byte one the checker chooses */
static void any_add_order_message(AddOrderMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  record->add_order_flags = arbitrary();
  record->sub_book = arbitrary();
  record->settlement_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->interest_rate[i] = arbitrary(); }
  record->term = arbitrary();
}

/* Add Order Message to the wire: 41 bytes from at, returning where the next byte goes */
static size_t encode_add_order_message(const AddOrderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->add_order_flags;
  wire[at++] = record->sub_book;
  wire[at++] = record->settlement_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->interest_rate[i]; }
  wire[at++] = record->term;

  return at;
}

/* Add Order Message off the wire: 41 bytes from at, returning where the next byte lies */
static size_t decode_add_order_message(AddOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  record->add_order_flags = wire[at++];
  record->sub_book = wire[at++];
  record->settlement_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->interest_rate[i] = wire[at++]; }
  record->term = wire[at++];

  return at;
}

/* every field of Add Order Message lies on the wire at its own offset */
static void lies_add_order_message(const AddOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  assert(wire[at + 12] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 13 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 17 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->price[i]); }
  assert(wire[at + 33] == record->add_order_flags);
  assert(wire[at + 34] == record->sub_book);
  assert(wire[at + 35] == record->settlement_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->interest_rate[i]); }
  assert(wire[at + 40] == record->term);
}

/* what was read of Add Order Message is what was written, byte for byte */
static void equal_add_order_message(const AddOrderMessage *read, const AddOrderMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->add_order_flags == written->add_order_flags);
  assert(read->sub_book == written->sub_book);
  assert(read->settlement_type == written->settlement_type);
  for (size_t i = 0; i < 4; i++) { assert(read->interest_rate[i] == written->interest_rate[i]); }
  assert(read->term == written->term);
}

/* Add Order Message: written and read back, then read and written back */
static void check_add_order_message(void) {
  AddOrderMessage sent;
  AddOrderMessage got;
  uint8_t wire[41];
  uint8_t again[41];

  any_add_order_message(&sent);
  assert(encode_add_order_message(&sent, wire, 0) == 41);
  lies_add_order_message(&sent, wire, 0);
  assert(decode_add_order_message(&got, wire, 0) == 41);
  equal_add_order_message(&got, &sent);

  for (size_t i = 0; i < 41; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order_message(&got, wire, 0) == 41);
  assert(encode_add_order_message(&got, again, 0) == 41);
  for (size_t i = 0; i < 41; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Attributed Order Message: 41 bytes ---------------------------------- */

/* Indicates that an attributable limit order is added to the order book. The identity of the submitting firm is included in the message. */
typedef struct {
  uint8_t nanosecond[4];               /* bytes 0 to 3 */
  uint8_t order_id[8];                 /* bytes 4 to 11 */
  uint8_t side;                        /* byte 12 */
  uint8_t quantity[4];                 /* bytes 13 to 16 */
  uint8_t symbol[12];                  /* bytes 17 to 28 */
  uint8_t price[4];                    /* bytes 29 to 32 */
  uint8_t attribution[6];              /* bytes 33 to 38 */
  uint8_t add_attributed_order_flags;  /* byte 39 */
  uint8_t sub_book;                    /* byte 40 */
} AddAttributedOrderMessage;

/* any Add Attributed Order Message at all: every byte one the checker chooses */
static void any_add_attributed_order_message(AddAttributedOrderMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->attribution[i] = arbitrary(); }
  record->add_attributed_order_flags = arbitrary();
  record->sub_book = arbitrary();
}

/* Add Attributed Order Message to the wire: 41 bytes from at, returning where the next byte goes */
static size_t encode_add_attributed_order_message(const AddAttributedOrderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->attribution[i]; }
  wire[at++] = record->add_attributed_order_flags;
  wire[at++] = record->sub_book;

  return at;
}

/* Add Attributed Order Message off the wire: 41 bytes from at, returning where the next byte lies */
static size_t decode_add_attributed_order_message(AddAttributedOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->attribution[i] = wire[at++]; }
  record->add_attributed_order_flags = wire[at++];
  record->sub_book = wire[at++];

  return at;
}

/* every field of Add Attributed Order Message lies on the wire at its own offset */
static void lies_add_attributed_order_message(const AddAttributedOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  assert(wire[at + 12] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 13 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 17 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 33 + i] == record->attribution[i]); }
  assert(wire[at + 39] == record->add_attributed_order_flags);
  assert(wire[at + 40] == record->sub_book);
}

/* what was read of Add Attributed Order Message is what was written, byte for byte */
static void equal_add_attributed_order_message(const AddAttributedOrderMessage *read, const AddAttributedOrderMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->attribution[i] == written->attribution[i]); }
  assert(read->add_attributed_order_flags == written->add_attributed_order_flags);
  assert(read->sub_book == written->sub_book);
}

/* Add Attributed Order Message: written and read back, then read and written back */
static void check_add_attributed_order_message(void) {
  AddAttributedOrderMessage sent;
  AddAttributedOrderMessage got;
  uint8_t wire[41];
  uint8_t again[41];

  any_add_attributed_order_message(&sent);
  assert(encode_add_attributed_order_message(&sent, wire, 0) == 41);
  lies_add_attributed_order_message(&sent, wire, 0);
  assert(decode_add_attributed_order_message(&got, wire, 0) == 41);
  equal_add_attributed_order_message(&got, &sent);

  for (size_t i = 0; i < 41; i++) { wire[i] = arbitrary(); }
  assert(decode_add_attributed_order_message(&got, wire, 0) == 41);
  assert(encode_add_attributed_order_message(&got, again, 0) == 41);
  for (size_t i = 0; i < 41; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Deleted Message: 12 bytes ----------------------------------------- */

/* Sent to indicate that the remainder of a displayed order is cancelled. */
typedef struct {
  uint8_t nanosecond[4];  /* bytes 0 to 3 */
  uint8_t order_id[8];    /* bytes 4 to 11 */
} OrderDeletedMessage;

/* any Order Deleted Message at all: every byte one the checker chooses */
static void any_order_deleted_message(OrderDeletedMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
}

/* Order Deleted Message to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_order_deleted_message(const OrderDeletedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }

  return at;
}

/* Order Deleted Message off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_order_deleted_message(OrderDeletedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Deleted Message lies on the wire at its own offset */
static void lies_order_deleted_message(const OrderDeletedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
}

/* what was read of Order Deleted Message is what was written, byte for byte */
static void equal_order_deleted_message(const OrderDeletedMessage *read, const OrderDeletedMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
}

/* Order Deleted Message: written and read back, then read and written back */
static void check_order_deleted_message(void) {
  OrderDeletedMessage sent;
  OrderDeletedMessage got;
  uint8_t wire[12];
  uint8_t again[12];

  any_order_deleted_message(&sent);
  assert(encode_order_deleted_message(&sent, wire, 0) == 12);
  lies_order_deleted_message(&sent, wire, 0);
  assert(decode_order_deleted_message(&got, wire, 0) == 12);
  equal_order_deleted_message(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_order_deleted_message(&got, wire, 0) == 12);
  assert(encode_order_deleted_message(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Modified Message: 27 bytes ---------------------------------------- */

/* Indicates that the displayed quantity or price of a displayed order has been updated, and whether the order has retained or lost its time priority. */
typedef struct {
  uint8_t nanosecond[4];         /* bytes 0 to 3 */
  uint8_t order_id[8];           /* bytes 4 to 11 */
  uint8_t new_quantity[4];       /* bytes 12 to 15 */
  uint8_t new_price[4];          /* bytes 16 to 19 */
  uint8_t order_modified_flags;  /* byte 20 */
  uint8_t settlement_type;       /* byte 21 */
  uint8_t interest_rate[4];      /* bytes 22 to 25 */
  uint8_t term;                  /* byte 26 */
} OrderModifiedMessage;

/* any Order Modified Message at all: every byte one the checker chooses */
static void any_order_modified_message(OrderModifiedMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->new_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->new_price[i] = arbitrary(); }
  record->order_modified_flags = arbitrary();
  record->settlement_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->interest_rate[i] = arbitrary(); }
  record->term = arbitrary();
}

/* Order Modified Message to the wire: 27 bytes from at, returning where the next byte goes */
static size_t encode_order_modified_message(const OrderModifiedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->new_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->new_price[i]; }
  wire[at++] = record->order_modified_flags;
  wire[at++] = record->settlement_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->interest_rate[i]; }
  wire[at++] = record->term;

  return at;
}

/* Order Modified Message off the wire: 27 bytes from at, returning where the next byte lies */
static size_t decode_order_modified_message(OrderModifiedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->new_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->new_price[i] = wire[at++]; }
  record->order_modified_flags = wire[at++];
  record->settlement_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->interest_rate[i] = wire[at++]; }
  record->term = wire[at++];

  return at;
}

/* every field of Order Modified Message lies on the wire at its own offset */
static void lies_order_modified_message(const OrderModifiedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->new_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->new_price[i]); }
  assert(wire[at + 20] == record->order_modified_flags);
  assert(wire[at + 21] == record->settlement_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->interest_rate[i]); }
  assert(wire[at + 26] == record->term);
}

/* what was read of Order Modified Message is what was written, byte for byte */
static void equal_order_modified_message(const OrderModifiedMessage *read, const OrderModifiedMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->new_quantity[i] == written->new_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->new_price[i] == written->new_price[i]); }
  assert(read->order_modified_flags == written->order_modified_flags);
  assert(read->settlement_type == written->settlement_type);
  for (size_t i = 0; i < 4; i++) { assert(read->interest_rate[i] == written->interest_rate[i]); }
  assert(read->term == written->term);
}

/* Order Modified Message: written and read back, then read and written back */
static void check_order_modified_message(void) {
  OrderModifiedMessage sent;
  OrderModifiedMessage got;
  uint8_t wire[27];
  uint8_t again[27];

  any_order_modified_message(&sent);
  assert(encode_order_modified_message(&sent, wire, 0) == 27);
  lies_order_modified_message(&sent, wire, 0);
  assert(decode_order_modified_message(&got, wire, 0) == 27);
  equal_order_modified_message(&got, &sent);

  for (size_t i = 0; i < 27; i++) { wire[i] = arbitrary(); }
  assert(decode_order_modified_message(&got, wire, 0) == 27);
  assert(encode_order_modified_message(&got, again, 0) == 27);
  for (size_t i = 0; i < 27; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Book Clear Message: 18 bytes -------------------------------------- */

/* Sent to instruct recipients to remove all orders from the order book for the specified instrument. */
typedef struct {
  uint8_t nanosecond[4];  /* bytes 0 to 3 */
  uint8_t symbol[12];     /* bytes 4 to 15 */
  uint8_t sub_book;       /* byte 16 */
  uint8_t book_type;      /* byte 17 */
} OrderBookClearMessage;

/* any Order Book Clear Message at all: every byte one the checker chooses */
static void any_order_book_clear_message(OrderBookClearMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  record->sub_book = arbitrary();
  record->book_type = arbitrary();
}

/* Order Book Clear Message to the wire: 18 bytes from at, returning where the next byte goes */
static size_t encode_order_book_clear_message(const OrderBookClearMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->sub_book;
  wire[at++] = record->book_type;

  return at;
}

/* Order Book Clear Message off the wire: 18 bytes from at, returning where the next byte lies */
static size_t decode_order_book_clear_message(OrderBookClearMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  record->sub_book = wire[at++];
  record->book_type = wire[at++];

  return at;
}

/* every field of Order Book Clear Message lies on the wire at its own offset */
static void lies_order_book_clear_message(const OrderBookClearMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  assert(wire[at + 16] == record->sub_book);
  assert(wire[at + 17] == record->book_type);
}

/* what was read of Order Book Clear Message is what was written, byte for byte */
static void equal_order_book_clear_message(const OrderBookClearMessage *read, const OrderBookClearMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->sub_book == written->sub_book);
  assert(read->book_type == written->book_type);
}

/* Order Book Clear Message: written and read back, then read and written back */
static void check_order_book_clear_message(void) {
  OrderBookClearMessage sent;
  OrderBookClearMessage got;
  uint8_t wire[18];
  uint8_t again[18];

  any_order_book_clear_message(&sent);
  assert(encode_order_book_clear_message(&sent, wire, 0) == 18);
  lies_order_book_clear_message(&sent, wire, 0);
  assert(decode_order_book_clear_message(&got, wire, 0) == 18);
  equal_order_book_clear_message(&got, &sent);

  for (size_t i = 0; i < 18; i++) { wire[i] = arbitrary(); }
  assert(decode_order_book_clear_message(&got, wire, 0) == 18);
  assert(encode_order_book_clear_message(&got, again, 0) == 18);
  for (size_t i = 0; i < 18; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Executed Message: 60 bytes ---------------------------------------- */

/* Indicates that the displayed portion of an order is fully or partially filled at its displayed price. The executed quantity is included in the message. */
typedef struct {
  uint8_t nanosecond[4];                  /* bytes 0 to 3 */
  uint8_t order_id[8];                    /* bytes 4 to 11 */
  uint8_t executed_quantity[4];           /* bytes 12 to 15 */
  uint8_t trade_id[8];                    /* bytes 16 to 23 */
  uint8_t buy_firm[6];                    /* bytes 24 to 29 */
  uint8_t sell_firm[6];                   /* bytes 30 to 35 */
  uint8_t last_opt_px[8];                 /* bytes 36 to 43 */
  uint8_t volatility[8];                  /* bytes 44 to 51 */
  uint8_t underlying_reference_price[8];  /* bytes 52 to 59 */
} OrderExecutedMessage;

/* any Order Executed Message at all: every byte one the checker chooses */
static void any_order_executed_message(OrderExecutedMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->buy_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->sell_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->underlying_reference_price[i] = arbitrary(); }
}

/* Order Executed Message to the wire: 60 bytes from at, returning where the next byte goes */
static size_t encode_order_executed_message(const OrderExecutedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->buy_firm[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->sell_firm[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_opt_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->volatility[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->underlying_reference_price[i]; }

  return at;
}

/* Order Executed Message off the wire: 60 bytes from at, returning where the next byte lies */
static size_t decode_order_executed_message(OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->buy_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->sell_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->underlying_reference_price[i] = wire[at++]; }

  return at;
}

/* every field of Order Executed Message lies on the wire at its own offset */
static void lies_order_executed_message(const OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 24 + i] == record->buy_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 30 + i] == record->sell_firm[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->volatility[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->underlying_reference_price[i]); }
}

/* what was read of Order Executed Message is what was written, byte for byte */
static void equal_order_executed_message(const OrderExecutedMessage *read, const OrderExecutedMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->buy_firm[i] == written->buy_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->sell_firm[i] == written->sell_firm[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_opt_px[i] == written->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->volatility[i] == written->volatility[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->underlying_reference_price[i] == written->underlying_reference_price[i]); }
}

/* Order Executed Message: written and read back, then read and written back */
static void check_order_executed_message(void) {
  OrderExecutedMessage sent;
  OrderExecutedMessage got;
  uint8_t wire[60];
  uint8_t again[60];

  any_order_executed_message(&sent);
  assert(encode_order_executed_message(&sent, wire, 0) == 60);
  lies_order_executed_message(&sent, wire, 0);
  assert(decode_order_executed_message(&got, wire, 0) == 60);
  equal_order_executed_message(&got, &sent);

  for (size_t i = 0; i < 60; i++) { wire[i] = arbitrary(); }
  assert(decode_order_executed_message(&got, wire, 0) == 60);
  assert(encode_order_executed_message(&got, again, 0) == 60);
  for (size_t i = 0; i < 60; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Executed With Price Size Message: 69 bytes ------------------------ */

/* Sent if a displayed order is fully or partially filled at a price that is different from its displayed price, with an indication of whether the trade should update time and sales and statistics displays. */
typedef struct {
  uint8_t nanosecond[4];                  /* bytes 0 to 3 */
  uint8_t order_id[8];                    /* bytes 4 to 11 */
  uint8_t executed_quantity[4];           /* bytes 12 to 15 */
  uint8_t display_quantity[4];            /* bytes 16 to 19 */
  uint8_t trade_id[8];                    /* bytes 20 to 27 */
  uint8_t printable;                      /* byte 28 */
  uint8_t price[4];                       /* bytes 29 to 32 */
  uint8_t buy_firm[6];                    /* bytes 33 to 38 */
  uint8_t sell_firm[6];                   /* bytes 39 to 44 */
  uint8_t last_opt_px[8];                 /* bytes 45 to 52 */
  uint8_t volatility[8];                  /* bytes 53 to 60 */
  uint8_t underlying_reference_price[8];  /* bytes 61 to 68 */
} OrderExecutedWithPriceSizeMessage;

/* any Order Executed With Price Size Message at all: every byte one the checker chooses */
static void any_order_executed_with_price_size_message(OrderExecutedWithPriceSizeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  record->printable = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->buy_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->sell_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->underlying_reference_price[i] = arbitrary(); }
}

/* Order Executed With Price Size Message to the wire: 69 bytes from at, returning where the next byte goes */
static size_t encode_order_executed_with_price_size_message(const OrderExecutedWithPriceSizeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  wire[at++] = record->printable;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->buy_firm[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->sell_firm[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_opt_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->volatility[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->underlying_reference_price[i]; }

  return at;
}

/* Order Executed With Price Size Message off the wire: 69 bytes from at, returning where the next byte lies */
static size_t decode_order_executed_with_price_size_message(OrderExecutedWithPriceSizeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  record->printable = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->buy_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->sell_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->underlying_reference_price[i] = wire[at++]; }

  return at;
}

/* every field of Order Executed With Price Size Message lies on the wire at its own offset */
static void lies_order_executed_with_price_size_message(const OrderExecutedWithPriceSizeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->display_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->trade_id[i]); }
  assert(wire[at + 28] == record->printable);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 33 + i] == record->buy_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 39 + i] == record->sell_firm[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 45 + i] == record->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 53 + i] == record->volatility[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 61 + i] == record->underlying_reference_price[i]); }
}

/* what was read of Order Executed With Price Size Message is what was written, byte for byte */
static void equal_order_executed_with_price_size_message(const OrderExecutedWithPriceSizeMessage *read, const OrderExecutedWithPriceSizeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_quantity[i] == written->display_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  assert(read->printable == written->printable);
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->buy_firm[i] == written->buy_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->sell_firm[i] == written->sell_firm[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_opt_px[i] == written->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->volatility[i] == written->volatility[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->underlying_reference_price[i] == written->underlying_reference_price[i]); }
}

/* Order Executed With Price Size Message: written and read back, then read and written back */
static void check_order_executed_with_price_size_message(void) {
  OrderExecutedWithPriceSizeMessage sent;
  OrderExecutedWithPriceSizeMessage got;
  uint8_t wire[69];
  uint8_t again[69];

  any_order_executed_with_price_size_message(&sent);
  assert(encode_order_executed_with_price_size_message(&sent, wire, 0) == 69);
  lies_order_executed_with_price_size_message(&sent, wire, 0);
  assert(decode_order_executed_with_price_size_message(&got, wire, 0) == 69);
  equal_order_executed_with_price_size_message(&got, &sent);

  for (size_t i = 0; i < 69; i++) { wire[i] = arbitrary(); }
  assert(decode_order_executed_with_price_size_message(&got, wire, 0) == 69);
  assert(encode_order_executed_with_price_size_message(&got, again, 0) == 69);
  for (size_t i = 0; i < 69; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 69 bytes ------------------------------------------------- */

/* Sent if the non-displayed portion of an iceberg order or a reserve order is fully or partially filled, or if the negotiated non-disclosed order in the block trade order book is executed. */
typedef struct {
  uint8_t nanosecond[4];                  /* bytes 0 to 3 */
  uint8_t executed_quantity[4];           /* bytes 4 to 7 */
  uint8_t symbol[12];                     /* bytes 8 to 19 */
  uint8_t price[4];                       /* bytes 20 to 23 */
  uint8_t trade_id[8];                    /* bytes 24 to 31 */
  uint8_t sub_book;                       /* byte 32 */
  uint8_t buy_firm[6];                    /* bytes 33 to 38 */
  uint8_t sell_firm[6];                   /* bytes 39 to 44 */
  uint8_t last_opt_px[8];                 /* bytes 45 to 52 */
  uint8_t volatility[8];                  /* bytes 53 to 60 */
  uint8_t underlying_reference_price[8];  /* bytes 61 to 68 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  record->sub_book = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->buy_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->sell_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->underlying_reference_price[i] = arbitrary(); }
}

/* Trade Message to the wire: 69 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  wire[at++] = record->sub_book;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->buy_firm[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->sell_firm[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_opt_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->volatility[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->underlying_reference_price[i]; }

  return at;
}

/* Trade Message off the wire: 69 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  record->sub_book = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->buy_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->sell_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->underlying_reference_price[i] = wire[at++]; }

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->trade_id[i]); }
  assert(wire[at + 32] == record->sub_book);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 33 + i] == record->buy_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 39 + i] == record->sell_firm[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 45 + i] == record->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 53 + i] == record->volatility[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 61 + i] == record->underlying_reference_price[i]); }
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  assert(read->sub_book == written->sub_book);
  for (size_t i = 0; i < 6; i++) { assert(read->buy_firm[i] == written->buy_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->sell_firm[i] == written->sell_firm[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_opt_px[i] == written->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->volatility[i] == written->volatility[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->underlying_reference_price[i] == written->underlying_reference_price[i]); }
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[69];
  uint8_t again[69];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 69);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 69);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 69; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 69);
  assert(encode_trade_message(&got, again, 0) == 69);
  for (size_t i = 0; i < 69; i++) { assert(again[i] == wire[i]); }
}

/* ---- Auction Trade Message: 57 bytes ----------------------------------------- */

/* Sent to report details of an auction (e.g. opening, closing, intra-day, etc.). */
typedef struct {
  uint8_t nanosecond[4];                  /* bytes 0 to 3 */
  uint8_t executed_quantity[4];           /* bytes 4 to 7 */
  uint8_t symbol[12];                     /* bytes 8 to 19 */
  uint8_t price[4];                       /* bytes 20 to 23 */
  uint8_t trade_id[8];                    /* bytes 24 to 31 */
  uint8_t auction_type;                   /* byte 32 */
  uint8_t last_opt_px[8];                 /* bytes 33 to 40 */
  uint8_t volatility[8];                  /* bytes 41 to 48 */
  uint8_t underlying_reference_price[8];  /* bytes 49 to 56 */
} AuctionTradeMessage;

/* any Auction Trade Message at all: every byte one the checker chooses */
static void any_auction_trade_message(AuctionTradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  record->auction_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->underlying_reference_price[i] = arbitrary(); }
}

/* Auction Trade Message to the wire: 57 bytes from at, returning where the next byte goes */
static size_t encode_auction_trade_message(const AuctionTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  wire[at++] = record->auction_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_opt_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->volatility[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->underlying_reference_price[i]; }

  return at;
}

/* Auction Trade Message off the wire: 57 bytes from at, returning where the next byte lies */
static size_t decode_auction_trade_message(AuctionTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  record->auction_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->underlying_reference_price[i] = wire[at++]; }

  return at;
}

/* every field of Auction Trade Message lies on the wire at its own offset */
static void lies_auction_trade_message(const AuctionTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->trade_id[i]); }
  assert(wire[at + 32] == record->auction_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 33 + i] == record->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 41 + i] == record->volatility[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 49 + i] == record->underlying_reference_price[i]); }
}

/* what was read of Auction Trade Message is what was written, byte for byte */
static void equal_auction_trade_message(const AuctionTradeMessage *read, const AuctionTradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  assert(read->auction_type == written->auction_type);
  for (size_t i = 0; i < 8; i++) { assert(read->last_opt_px[i] == written->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->volatility[i] == written->volatility[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->underlying_reference_price[i] == written->underlying_reference_price[i]); }
}

/* Auction Trade Message: written and read back, then read and written back */
static void check_auction_trade_message(void) {
  AuctionTradeMessage sent;
  AuctionTradeMessage got;
  uint8_t wire[57];
  uint8_t again[57];

  any_auction_trade_message(&sent);
  assert(encode_auction_trade_message(&sent, wire, 0) == 57);
  lies_auction_trade_message(&sent, wire, 0);
  assert(decode_auction_trade_message(&got, wire, 0) == 57);
  equal_auction_trade_message(&got, &sent);

  for (size_t i = 0; i < 57; i++) { wire[i] = arbitrary(); }
  assert(decode_auction_trade_message(&got, wire, 0) == 57);
  assert(encode_auction_trade_message(&got, again, 0) == 57);
  for (size_t i = 0; i < 57; i++) { assert(again[i] == wire[i]); }
}

/* ---- Off Book Trade Message: 76 bytes ---------------------------------------- */

/* Sent to report the details of an off-book trade. */
typedef struct {
  uint8_t nanosecond[4];                  /* bytes 0 to 3 */
  uint8_t executed_quantity[4];           /* bytes 4 to 7 */
  uint8_t symbol[12];                     /* bytes 8 to 19 */
  uint8_t price[4];                       /* bytes 20 to 23 */
  uint8_t trade_id[8];                    /* bytes 24 to 31 */
  uint8_t off_book_trade_type[4];         /* bytes 32 to 35 */
  uint8_t trade_time[8];                  /* bytes 36 to 43 */
  uint8_t trade_date[8];                  /* bytes 44 to 51 */
  uint8_t last_opt_px[8];                 /* bytes 52 to 59 */
  uint8_t volatility[8];                  /* bytes 60 to 67 */
  uint8_t underlying_reference_price[8];  /* bytes 68 to 75 */
} OffBookTradeMessage;

/* any Off Book Trade Message at all: every byte one the checker chooses */
static void any_off_book_trade_message(OffBookTradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->off_book_trade_type[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->underlying_reference_price[i] = arbitrary(); }
}

/* Off Book Trade Message to the wire: 76 bytes from at, returning where the next byte goes */
static size_t encode_off_book_trade_message(const OffBookTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->off_book_trade_type[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_opt_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->volatility[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->underlying_reference_price[i]; }

  return at;
}

/* Off Book Trade Message off the wire: 76 bytes from at, returning where the next byte lies */
static size_t decode_off_book_trade_message(OffBookTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->off_book_trade_type[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->underlying_reference_price[i] = wire[at++]; }

  return at;
}

/* every field of Off Book Trade Message lies on the wire at its own offset */
static void lies_off_book_trade_message(const OffBookTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->off_book_trade_type[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->trade_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->volatility[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 68 + i] == record->underlying_reference_price[i]); }
}

/* what was read of Off Book Trade Message is what was written, byte for byte */
static void equal_off_book_trade_message(const OffBookTradeMessage *read, const OffBookTradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->off_book_trade_type[i] == written->off_book_trade_type[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_time[i] == written->trade_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_opt_px[i] == written->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->volatility[i] == written->volatility[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->underlying_reference_price[i] == written->underlying_reference_price[i]); }
}

/* Off Book Trade Message: written and read back, then read and written back */
static void check_off_book_trade_message(void) {
  OffBookTradeMessage sent;
  OffBookTradeMessage got;
  uint8_t wire[76];
  uint8_t again[76];

  any_off_book_trade_message(&sent);
  assert(encode_off_book_trade_message(&sent, wire, 0) == 76);
  lies_off_book_trade_message(&sent, wire, 0);
  assert(decode_off_book_trade_message(&got, wire, 0) == 76);
  equal_off_book_trade_message(&got, &sent);

  for (size_t i = 0; i < 76; i++) { wire[i] = arbitrary(); }
  assert(decode_off_book_trade_message(&got, wire, 0) == 76);
  assert(encode_off_book_trade_message(&got, again, 0) == 76);
  for (size_t i = 0; i < 76; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Break Message: 13 bytes ------------------------------------------- */

/* Sent to indicate that a previously reported trade is cancelled. */
typedef struct {
  uint8_t nanosecond[4];  /* bytes 0 to 3 */
  uint8_t trade_id[8];    /* bytes 4 to 11 */
  uint8_t trade_type;     /* byte 12 */
} TradeBreakMessage;

/* any Trade Break Message at all: every byte one the checker chooses */
static void any_trade_break_message(TradeBreakMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  record->trade_type = arbitrary();
}

/* Trade Break Message to the wire: 13 bytes from at, returning where the next byte goes */
static size_t encode_trade_break_message(const TradeBreakMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  wire[at++] = record->trade_type;

  return at;
}

/* Trade Break Message off the wire: 13 bytes from at, returning where the next byte lies */
static size_t decode_trade_break_message(TradeBreakMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  record->trade_type = wire[at++];

  return at;
}

/* every field of Trade Break Message lies on the wire at its own offset */
static void lies_trade_break_message(const TradeBreakMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->trade_id[i]); }
  assert(wire[at + 12] == record->trade_type);
}

/* what was read of Trade Break Message is what was written, byte for byte */
static void equal_trade_break_message(const TradeBreakMessage *read, const TradeBreakMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  assert(read->trade_type == written->trade_type);
}

/* Trade Break Message: written and read back, then read and written back */
static void check_trade_break_message(void) {
  TradeBreakMessage sent;
  TradeBreakMessage got;
  uint8_t wire[13];
  uint8_t again[13];

  any_trade_break_message(&sent);
  assert(encode_trade_break_message(&sent, wire, 0) == 13);
  lies_trade_break_message(&sent, wire, 0);
  assert(decode_trade_break_message(&got, wire, 0) == 13);
  equal_trade_break_message(&got, &sent);

  for (size_t i = 0; i < 13; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_break_message(&got, wire, 0) == 13);
  assert(encode_trade_break_message(&got, again, 0) == 13);
  for (size_t i = 0; i < 13; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Correction Message: 45 bytes -------------------------------------- */

/* Sent to report the correction of the executed quantity of a trade. */
typedef struct {
  uint8_t nanosecond[4];  /* bytes 0 to 3 */
  uint8_t trade_id[8];    /* bytes 4 to 11 */
  uint8_t symbol[12];     /* bytes 12 to 23 */
  uint8_t price[4];       /* bytes 24 to 27 */
  uint8_t quantity[4];    /* bytes 28 to 31 */
  uint8_t sub_book;       /* byte 32 */
  uint8_t buy_firm[6];    /* bytes 33 to 38 */
  uint8_t sell_firm[6];   /* bytes 39 to 44 */
} TradeCorrectionMessage;

/* any Trade Correction Message at all: every byte one the checker chooses */
static void any_trade_correction_message(TradeCorrectionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  record->sub_book = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->buy_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->sell_firm[i] = arbitrary(); }
}

/* Trade Correction Message to the wire: 45 bytes from at, returning where the next byte goes */
static size_t encode_trade_correction_message(const TradeCorrectionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  wire[at++] = record->sub_book;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->buy_firm[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->sell_firm[i]; }

  return at;
}

/* Trade Correction Message off the wire: 45 bytes from at, returning where the next byte lies */
static size_t decode_trade_correction_message(TradeCorrectionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  record->sub_book = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->buy_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->sell_firm[i] = wire[at++]; }

  return at;
}

/* every field of Trade Correction Message lies on the wire at its own offset */
static void lies_trade_correction_message(const TradeCorrectionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 12 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->quantity[i]); }
  assert(wire[at + 32] == record->sub_book);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 33 + i] == record->buy_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 39 + i] == record->sell_firm[i]); }
}

/* what was read of Trade Correction Message is what was written, byte for byte */
static void equal_trade_correction_message(const TradeCorrectionMessage *read, const TradeCorrectionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  assert(read->sub_book == written->sub_book);
  for (size_t i = 0; i < 6; i++) { assert(read->buy_firm[i] == written->buy_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->sell_firm[i] == written->sell_firm[i]); }
}

/* Trade Correction Message: written and read back, then read and written back */
static void check_trade_correction_message(void) {
  TradeCorrectionMessage sent;
  TradeCorrectionMessage got;
  uint8_t wire[45];
  uint8_t again[45];

  any_trade_correction_message(&sent);
  assert(encode_trade_correction_message(&sent, wire, 0) == 45);
  lies_trade_correction_message(&sent, wire, 0);
  assert(decode_trade_correction_message(&got, wire, 0) == 45);
  equal_trade_correction_message(&got, &sent);

  for (size_t i = 0; i < 45; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_correction_message(&got, wire, 0) == 45);
  assert(encode_trade_correction_message(&got, again, 0) == 45);
  for (size_t i = 0; i < 45; i++) { assert(again[i] == wire[i]); }
}

/* ---- Recovery Trade Message: 92 bytes ---------------------------------------- */

/* Sent on the Snapshot channel to retransmit the trades published on the Real-Time channel. */
typedef struct {
  uint8_t nanosecond[4];                  /* bytes 0 to 3 */
  uint8_t executed_quantity[4];           /* bytes 4 to 7 */
  uint8_t symbol[12];                     /* bytes 8 to 19 */
  uint8_t price[4];                       /* bytes 20 to 23 */
  uint8_t trade_id[8];                    /* bytes 24 to 31 */
  uint8_t auction_type;                   /* byte 32 */
  uint8_t off_book_trade_type[4];         /* bytes 33 to 36 */
  uint8_t trade_time[8];                  /* bytes 37 to 44 */
  uint8_t trade_date[8];                  /* bytes 45 to 52 */
  uint8_t action_type;                    /* byte 53 */
  uint8_t sub_book;                       /* byte 54 */
  uint8_t buy_firm[6];                    /* bytes 55 to 60 */
  uint8_t sell_firm[6];                   /* bytes 61 to 66 */
  uint8_t last_opt_px[8];                 /* bytes 67 to 74 */
  uint8_t volatility[8];                  /* bytes 75 to 82 */
  uint8_t underlying_reference_price[8];  /* bytes 83 to 90 */
  uint8_t auction_trade_type;             /* byte 91 */
} RecoveryTradeMessage;

/* any Recovery Trade Message at all: every byte one the checker chooses */
static void any_recovery_trade_message(RecoveryTradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  record->auction_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->off_book_trade_type[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_date[i] = arbitrary(); }
  record->action_type = arbitrary();
  record->sub_book = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->buy_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->sell_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->underlying_reference_price[i] = arbitrary(); }
  record->auction_trade_type = arbitrary();
}

/* Recovery Trade Message to the wire: 92 bytes from at, returning where the next byte goes */
static size_t encode_recovery_trade_message(const RecoveryTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  wire[at++] = record->auction_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->off_book_trade_type[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_date[i]; }
  wire[at++] = record->action_type;
  wire[at++] = record->sub_book;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->buy_firm[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->sell_firm[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_opt_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->volatility[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->underlying_reference_price[i]; }
  wire[at++] = record->auction_trade_type;

  return at;
}

/* Recovery Trade Message off the wire: 92 bytes from at, returning where the next byte lies */
static size_t decode_recovery_trade_message(RecoveryTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  record->auction_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->off_book_trade_type[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_date[i] = wire[at++]; }
  record->action_type = wire[at++];
  record->sub_book = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->buy_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->sell_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->underlying_reference_price[i] = wire[at++]; }
  record->auction_trade_type = wire[at++];

  return at;
}

/* every field of Recovery Trade Message lies on the wire at its own offset */
static void lies_recovery_trade_message(const RecoveryTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->trade_id[i]); }
  assert(wire[at + 32] == record->auction_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->off_book_trade_type[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 37 + i] == record->trade_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 45 + i] == record->trade_date[i]); }
  assert(wire[at + 53] == record->action_type);
  assert(wire[at + 54] == record->sub_book);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 55 + i] == record->buy_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 61 + i] == record->sell_firm[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 67 + i] == record->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 75 + i] == record->volatility[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 83 + i] == record->underlying_reference_price[i]); }
  assert(wire[at + 91] == record->auction_trade_type);
}

/* what was read of Recovery Trade Message is what was written, byte for byte */
static void equal_recovery_trade_message(const RecoveryTradeMessage *read, const RecoveryTradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  assert(read->auction_type == written->auction_type);
  for (size_t i = 0; i < 4; i++) { assert(read->off_book_trade_type[i] == written->off_book_trade_type[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_time[i] == written->trade_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  assert(read->action_type == written->action_type);
  assert(read->sub_book == written->sub_book);
  for (size_t i = 0; i < 6; i++) { assert(read->buy_firm[i] == written->buy_firm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->sell_firm[i] == written->sell_firm[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_opt_px[i] == written->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->volatility[i] == written->volatility[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->underlying_reference_price[i] == written->underlying_reference_price[i]); }
  assert(read->auction_trade_type == written->auction_trade_type);
}

/* Recovery Trade Message: written and read back, then read and written back */
static void check_recovery_trade_message(void) {
  RecoveryTradeMessage sent;
  RecoveryTradeMessage got;
  uint8_t wire[92];
  uint8_t again[92];

  any_recovery_trade_message(&sent);
  assert(encode_recovery_trade_message(&sent, wire, 0) == 92);
  lies_recovery_trade_message(&sent, wire, 0);
  assert(decode_recovery_trade_message(&got, wire, 0) == 92);
  equal_recovery_trade_message(&got, &sent);

  for (size_t i = 0; i < 92; i++) { wire[i] = arbitrary(); }
  assert(decode_recovery_trade_message(&got, wire, 0) == 92);
  assert(encode_recovery_trade_message(&got, again, 0) == 92);
  for (size_t i = 0; i < 92; i++) { assert(again[i] == wire[i]); }
}

/* ---- Auction Info Message: 30 bytes ------------------------------------------ */

/* Indicative auction information for an instrument; the document labels the message type Indicative Auction Info. */
typedef struct {
  uint8_t nanosecond[4];          /* bytes 0 to 3 */
  uint8_t paired_quantity[4];     /* bytes 4 to 7 */
  uint8_t imbalance_quantity[4];  /* bytes 8 to 11 */
  uint8_t imbalance_direction;    /* byte 12 */
  uint8_t symbol[12];             /* bytes 13 to 24 */
  uint8_t price[4];               /* bytes 25 to 28 */
  uint8_t auction_type;           /* byte 29 */
} AuctionInfoMessage;

/* any Auction Info Message at all: every byte one the checker chooses */
static void any_auction_info_message(AuctionInfoMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->paired_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->imbalance_quantity[i] = arbitrary(); }
  record->imbalance_direction = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  record->auction_type = arbitrary();
}

/* Auction Info Message to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_auction_info_message(const AuctionInfoMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->paired_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->imbalance_quantity[i]; }
  wire[at++] = record->imbalance_direction;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->auction_type;

  return at;
}

/* Auction Info Message off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_auction_info_message(AuctionInfoMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->paired_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->imbalance_quantity[i] = wire[at++]; }
  record->imbalance_direction = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  record->auction_type = wire[at++];

  return at;
}

/* every field of Auction Info Message lies on the wire at its own offset */
static void lies_auction_info_message(const AuctionInfoMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->paired_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->imbalance_quantity[i]); }
  assert(wire[at + 12] == record->imbalance_direction);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 13 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->price[i]); }
  assert(wire[at + 29] == record->auction_type);
}

/* what was read of Auction Info Message is what was written, byte for byte */
static void equal_auction_info_message(const AuctionInfoMessage *read, const AuctionInfoMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->paired_quantity[i] == written->paired_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->imbalance_quantity[i] == written->imbalance_quantity[i]); }
  assert(read->imbalance_direction == written->imbalance_direction);
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->auction_type == written->auction_type);
}

/* Auction Info Message: written and read back, then read and written back */
static void check_auction_info_message(void) {
  AuctionInfoMessage sent;
  AuctionInfoMessage got;
  uint8_t wire[30];
  uint8_t again[30];

  any_auction_info_message(&sent);
  assert(encode_auction_info_message(&sent, wire, 0) == 30);
  lies_auction_info_message(&sent, wire, 0);
  assert(decode_auction_info_message(&got, wire, 0) == 30);
  equal_auction_info_message(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_auction_info_message(&got, wire, 0) == 30);
  assert(encode_auction_info_message(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Statistics Message: 23 bytes -------------------------------------------- */

/* Sent to disseminate the opening, closing and previous closing prices of an instrument. */
typedef struct {
  uint8_t nanosecond[4];         /* bytes 0 to 3 */
  uint8_t symbol[12];            /* bytes 4 to 15 */
  uint8_t statistic_type;        /* byte 16 */
  uint8_t price[4];              /* bytes 17 to 20 */
  uint8_t open_close_indicator;  /* byte 21 */
  uint8_t sub_book;              /* byte 22 */
} StatisticsMessage;

/* any Statistics Message at all: every byte one the checker chooses */
static void any_statistics_message(StatisticsMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  record->statistic_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  record->open_close_indicator = arbitrary();
  record->sub_book = arbitrary();
}

/* Statistics Message to the wire: 23 bytes from at, returning where the next byte goes */
static size_t encode_statistics_message(const StatisticsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->statistic_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->open_close_indicator;
  wire[at++] = record->sub_book;

  return at;
}

/* Statistics Message off the wire: 23 bytes from at, returning where the next byte lies */
static size_t decode_statistics_message(StatisticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  record->statistic_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  record->open_close_indicator = wire[at++];
  record->sub_book = wire[at++];

  return at;
}

/* every field of Statistics Message lies on the wire at its own offset */
static void lies_statistics_message(const StatisticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  assert(wire[at + 16] == record->statistic_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->price[i]); }
  assert(wire[at + 21] == record->open_close_indicator);
  assert(wire[at + 22] == record->sub_book);
}

/* what was read of Statistics Message is what was written, byte for byte */
static void equal_statistics_message(const StatisticsMessage *read, const StatisticsMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->statistic_type == written->statistic_type);
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->open_close_indicator == written->open_close_indicator);
  assert(read->sub_book == written->sub_book);
}

/* Statistics Message: written and read back, then read and written back */
static void check_statistics_message(void) {
  StatisticsMessage sent;
  StatisticsMessage got;
  uint8_t wire[23];
  uint8_t again[23];

  any_statistics_message(&sent);
  assert(encode_statistics_message(&sent, wire, 0) == 23);
  lies_statistics_message(&sent, wire, 0);
  assert(decode_statistics_message(&got, wire, 0) == 23);
  equal_statistics_message(&got, &sent);

  for (size_t i = 0; i < 23; i++) { wire[i] = arbitrary(); }
  assert(decode_statistics_message(&got, wire, 0) == 23);
  assert(encode_statistics_message(&got, again, 0) == 23);
  for (size_t i = 0; i < 23; i++) { assert(again[i] == wire[i]); }
}

/* ---- Extended Statistics Message: 93 bytes ----------------------------------- */

/* Sent to disseminate the high, low, VWAP, volume, turnover and other statistics of an instrument for a sub book. */
typedef struct {
  uint8_t nanosecond[4];                /* bytes 0 to 3 */
  uint8_t symbol[12];                   /* bytes 4 to 15 */
  uint8_t high_price[4];                /* bytes 16 to 19 */
  uint8_t low_price[4];                 /* bytes 20 to 23 */
  uint8_t vwap[4];                      /* bytes 24 to 27 */
  uint8_t volume[4];                    /* bytes 28 to 31 */
  uint8_t turnover[8];                  /* bytes 32 to 39 */
  uint8_t trades[4];                    /* bytes 40 to 43 */
  uint8_t reserved_8[8];                /* bytes 44 to 51 */
  uint8_t sub_book;                     /* byte 52 */
  uint8_t notional_exposure[8];         /* bytes 53 to 60 */
  uint8_t notional_delta_exposure[8];   /* bytes 61 to 68 */
  uint8_t daily_foreign_buy_value[8];   /* bytes 69 to 76 */
  uint8_t daily_foreign_sell_value[8];  /* bytes 77 to 84 */
  uint8_t market_capitalization[8];     /* bytes 85 to 92 */
} ExtendedStatisticsMessage;

/* any Extended Statistics Message at all: every byte one the checker chooses */
static void any_extended_statistics_message(ExtendedStatisticsMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->vwap[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->turnover[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trades[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  record->sub_book = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->notional_exposure[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->notional_delta_exposure[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->daily_foreign_buy_value[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->daily_foreign_sell_value[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->market_capitalization[i] = arbitrary(); }
}

/* Extended Statistics Message to the wire: 93 bytes from at, returning where the next byte goes */
static size_t encode_extended_statistics_message(const ExtendedStatisticsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->high_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->low_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->vwap[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->turnover[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trades[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  wire[at++] = record->sub_book;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->notional_exposure[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->notional_delta_exposure[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->daily_foreign_buy_value[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->daily_foreign_sell_value[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->market_capitalization[i]; }

  return at;
}

/* Extended Statistics Message off the wire: 93 bytes from at, returning where the next byte lies */
static size_t decode_extended_statistics_message(ExtendedStatisticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->vwap[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->turnover[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trades[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  record->sub_book = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->notional_exposure[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->notional_delta_exposure[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->daily_foreign_buy_value[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->daily_foreign_sell_value[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->market_capitalization[i] = wire[at++]; }

  return at;
}

/* every field of Extended Statistics Message lies on the wire at its own offset */
static void lies_extended_statistics_message(const ExtendedStatisticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->high_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->low_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->vwap[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->turnover[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->trades[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->reserved_8[i]); }
  assert(wire[at + 52] == record->sub_book);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 53 + i] == record->notional_exposure[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 61 + i] == record->notional_delta_exposure[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 69 + i] == record->daily_foreign_buy_value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 77 + i] == record->daily_foreign_sell_value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 85 + i] == record->market_capitalization[i]); }
}

/* what was read of Extended Statistics Message is what was written, byte for byte */
static void equal_extended_statistics_message(const ExtendedStatisticsMessage *read, const ExtendedStatisticsMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->high_price[i] == written->high_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->low_price[i] == written->low_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->vwap[i] == written->vwap[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume[i] == written->volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->turnover[i] == written->turnover[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trades[i] == written->trades[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  assert(read->sub_book == written->sub_book);
  for (size_t i = 0; i < 8; i++) { assert(read->notional_exposure[i] == written->notional_exposure[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->notional_delta_exposure[i] == written->notional_delta_exposure[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->daily_foreign_buy_value[i] == written->daily_foreign_buy_value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->daily_foreign_sell_value[i] == written->daily_foreign_sell_value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->market_capitalization[i] == written->market_capitalization[i]); }
}

/* Extended Statistics Message: written and read back, then read and written back */
static void check_extended_statistics_message(void) {
  ExtendedStatisticsMessage sent;
  ExtendedStatisticsMessage got;
  uint8_t wire[93];
  uint8_t again[93];

  any_extended_statistics_message(&sent);
  assert(encode_extended_statistics_message(&sent, wire, 0) == 93);
  lies_extended_statistics_message(&sent, wire, 0);
  assert(decode_extended_statistics_message(&got, wire, 0) == 93);
  equal_extended_statistics_message(&got, &sent);

  for (size_t i = 0; i < 93; i++) { wire[i] = arbitrary(); }
  assert(decode_extended_statistics_message(&got, wire, 0) == 93);
  assert(encode_extended_statistics_message(&got, again, 0) == 93);
  for (size_t i = 0; i < 93; i++) { assert(again[i] == wire[i]); }
}

/* ---- Consolidated Statistics Message: 57 bytes ------------------------------- */

/* Sent to disseminate the volume, turnover and trades of a market, sector or instrument type. */
typedef struct {
  uint8_t nanosecond[4];                /* bytes 0 to 3 */
  uint8_t statistics_type;              /* byte 4 */
  uint8_t symbol[12];                   /* bytes 5 to 16 */
  uint8_t volume[4];                    /* bytes 17 to 20 */
  uint8_t turnover[8];                  /* bytes 21 to 28 */
  uint8_t trades[4];                    /* bytes 29 to 32 */
  uint8_t daily_foreign_buy_value[8];   /* bytes 33 to 40 */
  uint8_t daily_foreign_sell_value[8];  /* bytes 41 to 48 */
  uint8_t market_capitalization[8];     /* bytes 49 to 56 */
} ConsolidatedStatisticsMessage;

/* any Consolidated Statistics Message at all: every byte one the checker chooses */
static void any_consolidated_statistics_message(ConsolidatedStatisticsMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  record->statistics_type = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->turnover[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trades[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->daily_foreign_buy_value[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->daily_foreign_sell_value[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->market_capitalization[i] = arbitrary(); }
}

/* Consolidated Statistics Message to the wire: 57 bytes from at, returning where the next byte goes */
static size_t encode_consolidated_statistics_message(const ConsolidatedStatisticsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  wire[at++] = record->statistics_type;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->turnover[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trades[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->daily_foreign_buy_value[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->daily_foreign_sell_value[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->market_capitalization[i]; }

  return at;
}

/* Consolidated Statistics Message off the wire: 57 bytes from at, returning where the next byte lies */
static size_t decode_consolidated_statistics_message(ConsolidatedStatisticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  record->statistics_type = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->turnover[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trades[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->daily_foreign_buy_value[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->daily_foreign_sell_value[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->market_capitalization[i] = wire[at++]; }

  return at;
}

/* every field of Consolidated Statistics Message lies on the wire at its own offset */
static void lies_consolidated_statistics_message(const ConsolidatedStatisticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  assert(wire[at + 4] == record->statistics_type);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 5 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->turnover[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->trades[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 33 + i] == record->daily_foreign_buy_value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 41 + i] == record->daily_foreign_sell_value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 49 + i] == record->market_capitalization[i]); }
}

/* what was read of Consolidated Statistics Message is what was written, byte for byte */
static void equal_consolidated_statistics_message(const ConsolidatedStatisticsMessage *read, const ConsolidatedStatisticsMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  assert(read->statistics_type == written->statistics_type);
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume[i] == written->volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->turnover[i] == written->turnover[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trades[i] == written->trades[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->daily_foreign_buy_value[i] == written->daily_foreign_buy_value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->daily_foreign_sell_value[i] == written->daily_foreign_sell_value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->market_capitalization[i] == written->market_capitalization[i]); }
}

/* Consolidated Statistics Message: written and read back, then read and written back */
static void check_consolidated_statistics_message(void) {
  ConsolidatedStatisticsMessage sent;
  ConsolidatedStatisticsMessage got;
  uint8_t wire[57];
  uint8_t again[57];

  any_consolidated_statistics_message(&sent);
  assert(encode_consolidated_statistics_message(&sent, wire, 0) == 57);
  lies_consolidated_statistics_message(&sent, wire, 0);
  assert(decode_consolidated_statistics_message(&got, wire, 0) == 57);
  equal_consolidated_statistics_message(&got, &sent);

  for (size_t i = 0; i < 57; i++) { wire[i] = arbitrary(); }
  assert(decode_consolidated_statistics_message(&got, wire, 0) == 57);
  assert(encode_consolidated_statistics_message(&got, again, 0) == 57);
  for (size_t i = 0; i < 57; i++) { assert(again[i] == wire[i]); }
}

/* ---- Index Message: 25 bytes ------------------------------------------------- */

/* Sent to disseminate the value of an index. */
typedef struct {
  uint8_t nanosecond[4];                /* bytes 0 to 3 */
  uint8_t symbol[12];                   /* bytes 4 to 15 */
  uint8_t index_value[4];               /* bytes 16 to 19 */
  uint8_t update_type;                  /* byte 20 */
  uint8_t perctg_diff_from_closing[4];  /* bytes 21 to 24 */
} IndexMessage;

/* any Index Message at all: every byte one the checker chooses */
static void any_index_message(IndexMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->index_value[i] = arbitrary(); }
  record->update_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->perctg_diff_from_closing[i] = arbitrary(); }
}

/* Index Message to the wire: 25 bytes from at, returning where the next byte goes */
static size_t encode_index_message(const IndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->index_value[i]; }
  wire[at++] = record->update_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->perctg_diff_from_closing[i]; }

  return at;
}

/* Index Message off the wire: 25 bytes from at, returning where the next byte lies */
static size_t decode_index_message(IndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->index_value[i] = wire[at++]; }
  record->update_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->perctg_diff_from_closing[i] = wire[at++]; }

  return at;
}

/* every field of Index Message lies on the wire at its own offset */
static void lies_index_message(const IndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->index_value[i]); }
  assert(wire[at + 20] == record->update_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 21 + i] == record->perctg_diff_from_closing[i]); }
}

/* what was read of Index Message is what was written, byte for byte */
static void equal_index_message(const IndexMessage *read, const IndexMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->index_value[i] == written->index_value[i]); }
  assert(read->update_type == written->update_type);
  for (size_t i = 0; i < 4; i++) { assert(read->perctg_diff_from_closing[i] == written->perctg_diff_from_closing[i]); }
}

/* Index Message: written and read back, then read and written back */
static void check_index_message(void) {
  IndexMessage sent;
  IndexMessage got;
  uint8_t wire[25];
  uint8_t again[25];

  any_index_message(&sent);
  assert(encode_index_message(&sent, wire, 0) == 25);
  lies_index_message(&sent, wire, 0);
  assert(decode_index_message(&got, wire, 0) == 25);
  equal_index_message(&got, &sent);

  for (size_t i = 0; i < 25; i++) { wire[i] = arbitrary(); }
  assert(decode_index_message(&got, wire, 0) == 25);
  assert(encode_index_message(&got, again, 0) == 25);
  for (size_t i = 0; i < 25; i++) { assert(again[i] == wire[i]); }
}

/* ---- Aon Info Message: 34 bytes ---------------------------------------------- */

/* Sent to disseminate the details of an All or None auction. */
typedef struct {
  uint8_t nanosecond[4];  /* bytes 0 to 3 */
  uint8_t symbol[12];     /* bytes 4 to 15 */
  uint8_t price[4];       /* bytes 16 to 19 */
  uint8_t side;           /* byte 20 */
  uint8_t quantity[4];    /* bytes 21 to 24 */
  uint8_t aon_status;     /* byte 25 */
  uint8_t date[8];        /* bytes 26 to 33 */
} AonInfoMessage;

/* any Aon Info Message at all: every byte one the checker chooses */
static void any_aon_info_message(AonInfoMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  record->aon_status = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->date[i] = arbitrary(); }
}

/* Aon Info Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_aon_info_message(const AonInfoMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  wire[at++] = record->aon_status;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->date[i]; }

  return at;
}

/* Aon Info Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_aon_info_message(AonInfoMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  record->aon_status = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->date[i] = wire[at++]; }

  return at;
}

/* every field of Aon Info Message lies on the wire at its own offset */
static void lies_aon_info_message(const AonInfoMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->price[i]); }
  assert(wire[at + 20] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 21 + i] == record->quantity[i]); }
  assert(wire[at + 25] == record->aon_status);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->date[i]); }
}

/* what was read of Aon Info Message is what was written, byte for byte */
static void equal_aon_info_message(const AonInfoMessage *read, const AonInfoMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  assert(read->aon_status == written->aon_status);
  for (size_t i = 0; i < 8; i++) { assert(read->date[i] == written->date[i]); }
}

/* Aon Info Message: written and read back, then read and written back */
static void check_aon_info_message(void) {
  AonInfoMessage sent;
  AonInfoMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_aon_info_message(&sent);
  assert(encode_aon_info_message(&sent, wire, 0) == 34);
  lies_aon_info_message(&sent, wire, 0);
  assert(decode_aon_info_message(&got, wire, 0) == 34);
  equal_aon_info_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_aon_info_message(&got, wire, 0) == 34);
  assert(encode_aon_info_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- News Message: 1063 bytes ------------------------------------------------ */

/* Sent to disseminate an announcement. */
typedef struct {
  uint8_t nanosecond[4];     /* bytes 0 to 3 */
  uint8_t time[8];           /* bytes 4 to 11 */
  uint8_t urgency;           /* byte 12 */
  uint8_t headline[100];     /* bytes 13 to 112 */
  uint8_t text[750];         /* bytes 113 to 862 */
  uint8_t instruments[100];  /* bytes 863 to 962 */
  uint8_t underlyings[100];  /* bytes 963 to 1062 */
} NewsMessage;

/* any News Message at all: every byte one the checker chooses */
static void any_news_message(NewsMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time[i] = arbitrary(); }
  record->urgency = arbitrary();
  for (size_t i = 0; i < 100; i++) { record->headline[i] = arbitrary(); }
  for (size_t i = 0; i < 750; i++) { record->text[i] = arbitrary(); }
  for (size_t i = 0; i < 100; i++) { record->instruments[i] = arbitrary(); }
  for (size_t i = 0; i < 100; i++) { record->underlyings[i] = arbitrary(); }
}

/* News Message to the wire: 1063 bytes from at, returning where the next byte goes */
static size_t encode_news_message(const NewsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time[i]; }
  wire[at++] = record->urgency;
  for (size_t i = 0; i < 100; i++) { wire[at++] = record->headline[i]; }
  for (size_t i = 0; i < 750; i++) { wire[at++] = record->text[i]; }
  for (size_t i = 0; i < 100; i++) { wire[at++] = record->instruments[i]; }
  for (size_t i = 0; i < 100; i++) { wire[at++] = record->underlyings[i]; }

  return at;
}

/* News Message off the wire: 1063 bytes from at, returning where the next byte lies */
static size_t decode_news_message(NewsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time[i] = wire[at++]; }
  record->urgency = wire[at++];
  for (size_t i = 0; i < 100; i++) { record->headline[i] = wire[at++]; }
  for (size_t i = 0; i < 750; i++) { record->text[i] = wire[at++]; }
  for (size_t i = 0; i < 100; i++) { record->instruments[i] = wire[at++]; }
  for (size_t i = 0; i < 100; i++) { record->underlyings[i] = wire[at++]; }

  return at;
}

/* every field of News Message lies on the wire at its own offset */
static void lies_news_message(const NewsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->time[i]); }
  assert(wire[at + 12] == record->urgency);
  for (size_t i = 0; i < 100; i++) { assert(wire[at + 13 + i] == record->headline[i]); }
  for (size_t i = 0; i < 750; i++) { assert(wire[at + 113 + i] == record->text[i]); }
  for (size_t i = 0; i < 100; i++) { assert(wire[at + 863 + i] == record->instruments[i]); }
  for (size_t i = 0; i < 100; i++) { assert(wire[at + 963 + i] == record->underlyings[i]); }
}

/* what was read of News Message is what was written, byte for byte */
static void equal_news_message(const NewsMessage *read, const NewsMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time[i] == written->time[i]); }
  assert(read->urgency == written->urgency);
  for (size_t i = 0; i < 100; i++) { assert(read->headline[i] == written->headline[i]); }
  for (size_t i = 0; i < 750; i++) { assert(read->text[i] == written->text[i]); }
  for (size_t i = 0; i < 100; i++) { assert(read->instruments[i] == written->instruments[i]); }
  for (size_t i = 0; i < 100; i++) { assert(read->underlyings[i] == written->underlyings[i]); }
}

/* News Message: written and read back, then read and written back */
static void check_news_message(void) {
  NewsMessage sent;
  NewsMessage got;
  uint8_t wire[1063];
  uint8_t again[1063];

  any_news_message(&sent);
  assert(encode_news_message(&sent, wire, 0) == 1063);
  lies_news_message(&sent, wire, 0);
  assert(decode_news_message(&got, wire, 0) == 1063);
  equal_news_message(&got, &sent);

  for (size_t i = 0; i < 1063; i++) { wire[i] = arbitrary(); }
  assert(decode_news_message(&got, wire, 0) == 1063);
  assert(encode_news_message(&got, again, 0) == 1063);
  for (size_t i = 0; i < 1063; i++) { assert(again[i] == wire[i]); }
}

/* ---- Update Price Point Message: 34 bytes ------------------------------------ */

/* Communicates the addition of a new price point or a size update to an already published price point. */
typedef struct {
  uint8_t nanosecond[4];               /* bytes 0 to 3 */
  uint8_t symbol[12];                  /* bytes 4 to 15 */
  uint8_t price_point_sub_book_flags;  /* byte 16 */
  uint8_t price_point_action;          /* byte 17 */
  uint8_t side;                        /* byte 18 */
  uint8_t price_level;                 /* byte 19 */
  uint8_t price[4];                    /* bytes 20 to 23 */
  uint8_t quantity[4];                 /* bytes 24 to 27 */
  uint8_t splits[4];                   /* bytes 28 to 31 */
  uint8_t update_price_point_flags;    /* byte 32 */
  uint8_t reserved_1;                  /* byte 33 */
} UpdatePricePointMessage;

/* any Update Price Point Message at all: every byte one the checker chooses */
static void any_update_price_point_message(UpdatePricePointMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  record->price_point_sub_book_flags = arbitrary();
  record->price_point_action = arbitrary();
  record->side = arbitrary();
  record->price_level = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->splits[i] = arbitrary(); }
  record->update_price_point_flags = arbitrary();
  record->reserved_1 = arbitrary();
}

/* Update Price Point Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_update_price_point_message(const UpdatePricePointMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->price_point_sub_book_flags;
  wire[at++] = record->price_point_action;
  wire[at++] = record->side;
  wire[at++] = record->price_level;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->splits[i]; }
  wire[at++] = record->update_price_point_flags;
  wire[at++] = record->reserved_1;

  return at;
}

/* Update Price Point Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_update_price_point_message(UpdatePricePointMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  record->price_point_sub_book_flags = wire[at++];
  record->price_point_action = wire[at++];
  record->side = wire[at++];
  record->price_level = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->splits[i] = wire[at++]; }
  record->update_price_point_flags = wire[at++];
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Update Price Point Message lies on the wire at its own offset */
static void lies_update_price_point_message(const UpdatePricePointMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  assert(wire[at + 16] == record->price_point_sub_book_flags);
  assert(wire[at + 17] == record->price_point_action);
  assert(wire[at + 18] == record->side);
  assert(wire[at + 19] == record->price_level);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->splits[i]); }
  assert(wire[at + 32] == record->update_price_point_flags);
  assert(wire[at + 33] == record->reserved_1);
}

/* what was read of Update Price Point Message is what was written, byte for byte */
static void equal_update_price_point_message(const UpdatePricePointMessage *read, const UpdatePricePointMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->price_point_sub_book_flags == written->price_point_sub_book_flags);
  assert(read->price_point_action == written->price_point_action);
  assert(read->side == written->side);
  assert(read->price_level == written->price_level);
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->splits[i] == written->splits[i]); }
  assert(read->update_price_point_flags == written->update_price_point_flags);
  assert(read->reserved_1 == written->reserved_1);
}

/* Update Price Point Message: written and read back, then read and written back */
static void check_update_price_point_message(void) {
  UpdatePricePointMessage sent;
  UpdatePricePointMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_update_price_point_message(&sent);
  assert(encode_update_price_point_message(&sent, wire, 0) == 34);
  lies_update_price_point_message(&sent, wire, 0);
  assert(decode_update_price_point_message(&got, wire, 0) == 34);
  equal_update_price_point_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_update_price_point_message(&got, wire, 0) == 34);
  assert(encode_update_price_point_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Delete Price Point Message: 20 bytes ------------------------------------ */

/* Communicates the removal of a price point. */
typedef struct {
  uint8_t nanosecond[4];               /* bytes 0 to 3 */
  uint8_t symbol[12];                  /* bytes 4 to 15 */
  uint8_t price_point_sub_book_flags;  /* byte 16 */
  uint8_t side;                        /* byte 17 */
  uint8_t price_level;                 /* byte 18 */
  uint8_t reserved_1;                  /* byte 19 */
} DeletePricePointMessage;

/* any Delete Price Point Message at all: every byte one the checker chooses */
static void any_delete_price_point_message(DeletePricePointMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  record->price_point_sub_book_flags = arbitrary();
  record->side = arbitrary();
  record->price_level = arbitrary();
  record->reserved_1 = arbitrary();
}

/* Delete Price Point Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_delete_price_point_message(const DeletePricePointMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->price_point_sub_book_flags;
  wire[at++] = record->side;
  wire[at++] = record->price_level;
  wire[at++] = record->reserved_1;

  return at;
}

/* Delete Price Point Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_delete_price_point_message(DeletePricePointMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  record->price_point_sub_book_flags = wire[at++];
  record->side = wire[at++];
  record->price_level = wire[at++];
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Delete Price Point Message lies on the wire at its own offset */
static void lies_delete_price_point_message(const DeletePricePointMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  assert(wire[at + 16] == record->price_point_sub_book_flags);
  assert(wire[at + 17] == record->side);
  assert(wire[at + 18] == record->price_level);
  assert(wire[at + 19] == record->reserved_1);
}

/* what was read of Delete Price Point Message is what was written, byte for byte */
static void equal_delete_price_point_message(const DeletePricePointMessage *read, const DeletePricePointMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->price_point_sub_book_flags == written->price_point_sub_book_flags);
  assert(read->side == written->side);
  assert(read->price_level == written->price_level);
  assert(read->reserved_1 == written->reserved_1);
}

/* Delete Price Point Message: written and read back, then read and written back */
static void check_delete_price_point_message(void) {
  DeletePricePointMessage sent;
  DeletePricePointMessage got;
  uint8_t wire[20];
  uint8_t again[20];

  any_delete_price_point_message(&sent);
  assert(encode_delete_price_point_message(&sent, wire, 0) == 20);
  lies_delete_price_point_message(&sent, wire, 0);
  assert(decode_delete_price_point_message(&got, wire, 0) == 20);
  equal_delete_price_point_message(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_delete_price_point_message(&got, wire, 0) == 20);
  assert(encode_delete_price_point_message(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Top Of Book Message: 33 bytes ------------------------------------------- */

/* Communicates the best price and cumulative visible size of a side of an order book. */
typedef struct {
  uint8_t nanosecond[4];               /* bytes 0 to 3 */
  uint8_t symbol[12];                  /* bytes 4 to 15 */
  uint8_t price_point_sub_book_flags;  /* byte 16 */
  uint8_t top_of_book_action;          /* byte 17 */
  uint8_t side;                        /* byte 18 */
  uint8_t price[4];                    /* bytes 19 to 22 */
  uint8_t quantity[4];                 /* bytes 23 to 26 */
  uint8_t market_order_quantity[4];    /* bytes 27 to 30 */
  uint8_t reserved_2[2];               /* bytes 31 to 32 */
} TopOfBookMessage;

/* any Top Of Book Message at all: every byte one the checker chooses */
static void any_top_of_book_message(TopOfBookMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  record->price_point_sub_book_flags = arbitrary();
  record->top_of_book_action = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_order_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
}

/* Top Of Book Message to the wire: 33 bytes from at, returning where the next byte goes */
static size_t encode_top_of_book_message(const TopOfBookMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanosecond[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->price_point_sub_book_flags;
  wire[at++] = record->top_of_book_action;
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_order_quantity[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }

  return at;
}

/* Top Of Book Message off the wire: 33 bytes from at, returning where the next byte lies */
static size_t decode_top_of_book_message(TopOfBookMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanosecond[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  record->price_point_sub_book_flags = wire[at++];
  record->top_of_book_action = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_order_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }

  return at;
}

/* every field of Top Of Book Message lies on the wire at its own offset */
static void lies_top_of_book_message(const TopOfBookMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  assert(wire[at + 16] == record->price_point_sub_book_flags);
  assert(wire[at + 17] == record->top_of_book_action);
  assert(wire[at + 18] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 19 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 27 + i] == record->market_order_quantity[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 31 + i] == record->reserved_2[i]); }
}

/* what was read of Top Of Book Message is what was written, byte for byte */
static void equal_top_of_book_message(const TopOfBookMessage *read, const TopOfBookMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanosecond[i] == written->nanosecond[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->price_point_sub_book_flags == written->price_point_sub_book_flags);
  assert(read->top_of_book_action == written->top_of_book_action);
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_order_quantity[i] == written->market_order_quantity[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
}

/* Top Of Book Message: written and read back, then read and written back */
static void check_top_of_book_message(void) {
  TopOfBookMessage sent;
  TopOfBookMessage got;
  uint8_t wire[33];
  uint8_t again[33];

  any_top_of_book_message(&sent);
  assert(encode_top_of_book_message(&sent, wire, 0) == 33);
  lies_top_of_book_message(&sent, wire, 0);
  assert(decode_top_of_book_message(&got, wire, 0) == 33);
  equal_top_of_book_message(&got, &sent);

  for (size_t i = 0; i < 33; i++) { wire[i] = arbitrary(); }
  assert(decode_top_of_book_message(&got, wire, 0) == 33);
  assert(encode_top_of_book_message(&got, again, 0) == 33);
  for (size_t i = 0; i < 33; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_unit_header();
  check_message_header();
  check_login_request_message();
  check_login_response_message();
  check_snapshot_request_message();
  check_snapshot_response_message();
  check_snapshot_complete_message();
  check_time_message();
  check_system_event_message();
  check_symbol_directory_message();
  check_symbol_status_message();
  check_add_order_message();
  check_add_attributed_order_message();
  check_order_deleted_message();
  check_order_modified_message();
  check_order_book_clear_message();
  check_order_executed_message();
  check_order_executed_with_price_size_message();
  check_trade_message();
  check_auction_trade_message();
  check_off_book_trade_message();
  check_trade_break_message();
  check_trade_correction_message();
  check_recovery_trade_message();
  check_auction_info_message();
  check_statistics_message();
  check_extended_statistics_message();
  check_consolidated_statistics_message();
  check_index_message();
  check_aon_info_message();
  check_news_message();
  check_update_price_point_message();
  check_delete_price_point_message();
  check_top_of_book_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
