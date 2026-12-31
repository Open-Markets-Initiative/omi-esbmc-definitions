// jse/itac/enhancednativetrading/Jse_Itac_EnhancedNativeTrading_v4_04.c
/*
 * JSE Limited Enhanced Native Trading Gateway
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
 *   - a length prefix framing what follows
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

/* ---- Message Header: 4 bytes ------------------------------------------------- */

/* Jse Native Trading Gateway Message Header */
typedef struct {
  uint8_t start_of_message;   /* byte 0 */
  uint8_t message_length[2];  /* bytes 1 to 2 */
  uint8_t message_type;       /* byte 3 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  record->start_of_message = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
  record->message_type = arbitrary();
}

/* Message Header to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  wire[at++] = record->start_of_message;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }
  wire[at++] = record->message_type;

  return at;
}

/* Message Header off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  record->start_of_message = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }
  record->message_type = wire[at++];

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->start_of_message);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 1 + i] == record->message_length[i]); }
  assert(wire[at + 3] == record->message_type);
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  assert(read->start_of_message == written->start_of_message);
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
  assert(read->message_type == written->message_type);
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[4];
  uint8_t again[4];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 4);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 4);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 4);
  assert(encode_message_header(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logon Message: 60 bytes ------------------------------------------------- */

/* Allows the client to login to the server. */
typedef struct {
  uint8_t comp_id[6];           /* bytes 0 to 5 */
  uint8_t password[25];         /* bytes 6 to 30 */
  uint8_t new_password[25];     /* bytes 31 to 55 */
  uint8_t protocol_version[4];  /* bytes 56 to 59 */
} LogonMessage;

/* any Logon Message at all: every byte one the checker chooses */
static void any_logon_message(LogonMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->comp_id[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->password[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->new_password[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->protocol_version[i] = arbitrary(); }
}

/* Logon Message to the wire: 60 bytes from at, returning where the next byte goes */
static size_t encode_logon_message(const LogonMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->comp_id[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->password[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->new_password[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->protocol_version[i]; }

  return at;
}

/* Logon Message off the wire: 60 bytes from at, returning where the next byte lies */
static size_t decode_logon_message(LogonMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->comp_id[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->password[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->new_password[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->protocol_version[i] = wire[at++]; }

  return at;
}

/* every field of Logon Message lies on the wire at its own offset */
static void lies_logon_message(const LogonMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->comp_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 6 + i] == record->password[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 31 + i] == record->new_password[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 56 + i] == record->protocol_version[i]); }
}

/* what was read of Logon Message is what was written, byte for byte */
static void equal_logon_message(const LogonMessage *read, const LogonMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->comp_id[i] == written->comp_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->password[i] == written->password[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->new_password[i] == written->new_password[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->protocol_version[i] == written->protocol_version[i]); }
}

/* Logon Message: written and read back, then read and written back */
static void check_logon_message(void) {
  LogonMessage sent;
  LogonMessage got;
  uint8_t wire[60];
  uint8_t again[60];

  any_logon_message(&sent);
  assert(encode_logon_message(&sent, wire, 0) == 60);
  lies_logon_message(&sent, wire, 0);
  assert(decode_logon_message(&got, wire, 0) == 60);
  equal_logon_message(&got, &sent);

  for (size_t i = 0; i < 60; i++) { wire[i] = arbitrary(); }
  assert(decode_logon_message(&got, wire, 0) == 60);
  assert(encode_logon_message(&got, again, 0) == 60);
  for (size_t i = 0; i < 60; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logon Response Message: 8 bytes ----------------------------------------- */

/* Used by the server to accept or reject a login request. */
typedef struct {
  uint8_t reject_code[4];      /* bytes 0 to 3 */
  uint8_t password_expiry[4];  /* bytes 4 to 7 */
} LogonResponseMessage;

/* any Logon Response Message at all: every byte one the checker chooses */
static void any_logon_response_message(LogonResponseMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->password_expiry[i] = arbitrary(); }
}

/* Logon Response Message to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_logon_response_message(const LogonResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reject_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->password_expiry[i]; }

  return at;
}

/* Logon Response Message off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_logon_response_message(LogonResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->password_expiry[i] = wire[at++]; }

  return at;
}

/* every field of Logon Response Message lies on the wire at its own offset */
static void lies_logon_response_message(const LogonResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->reject_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->password_expiry[i]); }
}

/* what was read of Logon Response Message is what was written, byte for byte */
static void equal_logon_response_message(const LogonResponseMessage *read, const LogonResponseMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->reject_code[i] == written->reject_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->password_expiry[i] == written->password_expiry[i]); }
}

/* Logon Response Message: written and read back, then read and written back */
static void check_logon_response_message(void) {
  LogonResponseMessage sent;
  LogonResponseMessage got;
  uint8_t wire[8];
  uint8_t again[8];

  any_logon_response_message(&sent);
  assert(encode_logon_response_message(&sent, wire, 0) == 8);
  lies_logon_response_message(&sent, wire, 0);
  assert(decode_logon_response_message(&got, wire, 0) == 8);
  equal_logon_response_message(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_logon_response_message(&got, wire, 0) == 8);
  assert(encode_logon_response_message(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logout Message: 20 bytes ------------------------------------------------ */

/* Used by the client or server to terminate a session. */
typedef struct {
  uint8_t reason[20];  /* bytes 0 to 19 */
} LogoutMessage;

/* any Logout Message at all: every byte one the checker chooses */
static void any_logout_message(LogoutMessage *record) {
  for (size_t i = 0; i < 20; i++) { record->reason[i] = arbitrary(); }
}

/* Logout Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_logout_message(const LogoutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->reason[i]; }

  return at;
}

/* Logout Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_logout_message(LogoutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->reason[i] = wire[at++]; }

  return at;
}

/* every field of Logout Message lies on the wire at its own offset */
static void lies_logout_message(const LogoutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->reason[i]); }
}

/* what was read of Logout Message is what was written, byte for byte */
static void equal_logout_message(const LogoutMessage *read, const LogoutMessage *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->reason[i] == written->reason[i]); }
}

/* Logout Message: written and read back, then read and written back */
static void check_logout_message(void) {
  LogoutMessage sent;
  LogoutMessage got;
  uint8_t wire[20];
  uint8_t again[20];

  any_logout_message(&sent);
  assert(encode_logout_message(&sent, wire, 0) == 20);
  lies_logout_message(&sent, wire, 0);
  assert(decode_logout_message(&got, wire, 0) == 20);
  equal_logout_message(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_logout_message(&got, wire, 0) == 20);
  assert(encode_logout_message(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Reject Message: 55 bytes ------------------------------------------------ */

/* Used by the server to reject a message that does not comply with the specifications. */
typedef struct {
  uint8_t reject_code[4];       /* bytes 0 to 3 */
  uint8_t reject_reason[30];    /* bytes 4 to 33 */
  uint8_t message_type;         /* byte 34 */
  uint8_t client_order_id[20];  /* bytes 35 to 54 */
} RejectMessage;

/* any Reject Message at all: every byte one the checker chooses */
static void any_reject_message(RejectMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->reject_reason[i] = arbitrary(); }
  record->message_type = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
}

/* Reject Message to the wire: 55 bytes from at, returning where the next byte goes */
static size_t encode_reject_message(const RejectMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reject_code[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->reject_reason[i]; }
  wire[at++] = record->message_type;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }

  return at;
}

/* Reject Message off the wire: 55 bytes from at, returning where the next byte lies */
static size_t decode_reject_message(RejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->reject_reason[i] = wire[at++]; }
  record->message_type = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }

  return at;
}

/* every field of Reject Message lies on the wire at its own offset */
static void lies_reject_message(const RejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->reject_code[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 4 + i] == record->reject_reason[i]); }
  assert(wire[at + 34] == record->message_type);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 35 + i] == record->client_order_id[i]); }
}

/* what was read of Reject Message is what was written, byte for byte */
static void equal_reject_message(const RejectMessage *read, const RejectMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->reject_code[i] == written->reject_code[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->reject_reason[i] == written->reject_reason[i]); }
  assert(read->message_type == written->message_type);
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
}

/* Reject Message: written and read back, then read and written back */
static void check_reject_message(void) {
  RejectMessage sent;
  RejectMessage got;
  uint8_t wire[55];
  uint8_t again[55];

  any_reject_message(&sent);
  assert(encode_reject_message(&sent, wire, 0) == 55);
  lies_reject_message(&sent, wire, 0);
  assert(decode_reject_message(&got, wire, 0) == 55);
  equal_reject_message(&got, &sent);

  for (size_t i = 0; i < 55; i++) { wire[i] = arbitrary(); }
  assert(decode_reject_message(&got, wire, 0) == 55);
  assert(encode_reject_message(&got, again, 0) == 55);
  for (size_t i = 0; i < 55; i++) { assert(again[i] == wire[i]); }
}

/* ---- Missed Message Request Message: 5 bytes --------------------------------- */

/* Used by the client to recover missed messages through the Recovery Channel. */
typedef struct {
  uint8_t partition_id;        /* byte 0 */
  uint8_t sequence_number[4];  /* bytes 1 to 4 */
} MissedMessageRequestMessage;

/* any Missed Message Request Message at all: every byte one the checker chooses */
static void any_missed_message_request_message(MissedMessageRequestMessage *record) {
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
}

/* Missed Message Request Message to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_missed_message_request_message(const MissedMessageRequestMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }

  return at;
}

/* Missed Message Request Message off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_missed_message_request_message(MissedMessageRequestMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Missed Message Request Message lies on the wire at its own offset */
static void lies_missed_message_request_message(const MissedMessageRequestMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_number[i]); }
}

/* what was read of Missed Message Request Message is what was written, byte for byte */
static void equal_missed_message_request_message(const MissedMessageRequestMessage *read, const MissedMessageRequestMessage *written) {
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
}

/* Missed Message Request Message: written and read back, then read and written back */
static void check_missed_message_request_message(void) {
  MissedMessageRequestMessage sent;
  MissedMessageRequestMessage got;
  uint8_t wire[5];
  uint8_t again[5];

  any_missed_message_request_message(&sent);
  assert(encode_missed_message_request_message(&sent, wire, 0) == 5);
  lies_missed_message_request_message(&sent, wire, 0);
  assert(decode_missed_message_request_message(&got, wire, 0) == 5);
  equal_missed_message_request_message(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_missed_message_request_message(&got, wire, 0) == 5);
  assert(encode_missed_message_request_message(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Missed Message Request Ack Message: 1 byte ------------------------------ */

/* Used by the server to accept or reject a request for missed messages. */
typedef struct {
  uint8_t missed_message_status;  /* byte 0 */
} MissedMessageRequestAckMessage;

/* any Missed Message Request Ack Message at all: every byte one the checker chooses */
static void any_missed_message_request_ack_message(MissedMessageRequestAckMessage *record) {
  record->missed_message_status = arbitrary();
}

/* Missed Message Request Ack Message to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_missed_message_request_ack_message(const MissedMessageRequestAckMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->missed_message_status;

  return at;
}

/* Missed Message Request Ack Message off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_missed_message_request_ack_message(MissedMessageRequestAckMessage *record, const uint8_t *wire, size_t at) {
  record->missed_message_status = wire[at++];

  return at;
}

/* every field of Missed Message Request Ack Message lies on the wire at its own offset */
static void lies_missed_message_request_ack_message(const MissedMessageRequestAckMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->missed_message_status);
}

/* what was read of Missed Message Request Ack Message is what was written, byte for byte */
static void equal_missed_message_request_ack_message(const MissedMessageRequestAckMessage *read, const MissedMessageRequestAckMessage *written) {
  assert(read->missed_message_status == written->missed_message_status);
}

/* Missed Message Request Ack Message: written and read back, then read and written back */
static void check_missed_message_request_ack_message(void) {
  MissedMessageRequestAckMessage sent;
  MissedMessageRequestAckMessage got;
  uint8_t wire[1];
  uint8_t again[1];

  any_missed_message_request_ack_message(&sent);
  assert(encode_missed_message_request_ack_message(&sent, wire, 0) == 1);
  lies_missed_message_request_ack_message(&sent, wire, 0);
  assert(decode_missed_message_request_ack_message(&got, wire, 0) == 1);
  equal_missed_message_request_ack_message(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_missed_message_request_ack_message(&got, wire, 0) == 1);
  assert(encode_missed_message_request_ack_message(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- Transmission Complete Message: 1 byte ----------------------------------- */

/* Used by the server to indicate that the transmission of missed messages is complete. */
typedef struct {
  uint8_t transmission_status;  /* byte 0 */
} TransmissionCompleteMessage;

/* any Transmission Complete Message at all: every byte one the checker chooses */
static void any_transmission_complete_message(TransmissionCompleteMessage *record) {
  record->transmission_status = arbitrary();
}

/* Transmission Complete Message to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_transmission_complete_message(const TransmissionCompleteMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->transmission_status;

  return at;
}

/* Transmission Complete Message off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_transmission_complete_message(TransmissionCompleteMessage *record, const uint8_t *wire, size_t at) {
  record->transmission_status = wire[at++];

  return at;
}

/* every field of Transmission Complete Message lies on the wire at its own offset */
static void lies_transmission_complete_message(const TransmissionCompleteMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->transmission_status);
}

/* what was read of Transmission Complete Message is what was written, byte for byte */
static void equal_transmission_complete_message(const TransmissionCompleteMessage *read, const TransmissionCompleteMessage *written) {
  assert(read->transmission_status == written->transmission_status);
}

/* Transmission Complete Message: written and read back, then read and written back */
static void check_transmission_complete_message(void) {
  TransmissionCompleteMessage sent;
  TransmissionCompleteMessage got;
  uint8_t wire[1];
  uint8_t again[1];

  any_transmission_complete_message(&sent);
  assert(encode_transmission_complete_message(&sent, wire, 0) == 1);
  lies_transmission_complete_message(&sent, wire, 0);
  assert(decode_transmission_complete_message(&got, wire, 0) == 1);
  equal_transmission_complete_message(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_transmission_complete_message(&got, wire, 0) == 1);
  assert(encode_transmission_complete_message(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Status Message: 2 bytes ------------------------------------------ */

/* Disseminated in the recovery channel to indicate the status of a partition. */
typedef struct {
  uint8_t partition_id;   /* byte 0 */
  uint8_t system_status;  /* byte 1 */
} SystemStatusMessage;

/* any System Status Message at all: every byte one the checker chooses */
static void any_system_status_message(SystemStatusMessage *record) {
  record->partition_id = arbitrary();
  record->system_status = arbitrary();
}

/* System Status Message to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_system_status_message(const SystemStatusMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  wire[at++] = record->system_status;

  return at;
}

/* System Status Message off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_system_status_message(SystemStatusMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  record->system_status = wire[at++];

  return at;
}

/* every field of System Status Message lies on the wire at its own offset */
static void lies_system_status_message(const SystemStatusMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  assert(wire[at + 1] == record->system_status);
}

/* what was read of System Status Message is what was written, byte for byte */
static void equal_system_status_message(const SystemStatusMessage *read, const SystemStatusMessage *written) {
  assert(read->partition_id == written->partition_id);
  assert(read->system_status == written->system_status);
}

/* System Status Message: written and read back, then read and written back */
static void check_system_status_message(void) {
  SystemStatusMessage sent;
  SystemStatusMessage got;
  uint8_t wire[2];
  uint8_t again[2];

  any_system_status_message(&sent);
  assert(encode_system_status_message(&sent, wire, 0) == 2);
  lies_system_status_message(&sent, wire, 0);
  assert(decode_system_status_message(&got, wire, 0) == 2);
  equal_system_status_message(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_system_status_message(&got, wire, 0) == 2);
  assert(encode_system_status_message(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- New Order Message: 121 bytes -------------------------------------------- */

/* Allows the client to submit a new order. */
typedef struct {
  uint8_t client_order_id[20];            /* bytes 0 to 19 */
  uint8_t security_id[4];                 /* bytes 20 to 23 */
  uint8_t trader_mnemonic[17];            /* bytes 24 to 40 */
  uint8_t account[10];                    /* bytes 41 to 50 */
  uint8_t order_type;                     /* byte 51 */
  uint8_t time_in_force;                  /* byte 52 */
  uint8_t expire_time[17];                /* bytes 53 to 69 */
  uint8_t side;                           /* byte 70 */
  uint8_t order_quantity[4];              /* bytes 71 to 74 */
  uint8_t display_quantity[4];            /* bytes 75 to 78 */
  uint8_t minimum_quantity[4];            /* bytes 79 to 82 */
  uint8_t limit_price[8];                 /* bytes 83 to 90 */
  uint8_t stop_price[8];                  /* bytes 91 to 98 */
  uint8_t capacity;                       /* byte 99 */
  uint8_t cancel_on_disconnect;           /* byte 100 */
  uint8_t order_book;                     /* byte 101 */
  uint8_t anonymity;                      /* byte 102 */
  uint8_t trailing_offset[8];             /* bytes 103 to 110 */
  uint8_t secondary_trade_report_id[10];  /* bytes 111 to 120 */
} NewOrderMessage;

/* any New Order Message at all: every byte one the checker chooses */
static void any_new_order_message(NewOrderMessage *record) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 17; i++) { record->trader_mnemonic[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->account[i] = arbitrary(); }
  record->order_type = arbitrary();
  record->time_in_force = arbitrary();
  for (size_t i = 0; i < 17; i++) { record->expire_time[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->minimum_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stop_price[i] = arbitrary(); }
  record->capacity = arbitrary();
  record->cancel_on_disconnect = arbitrary();
  record->order_book = arbitrary();
  record->anonymity = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->trailing_offset[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->secondary_trade_report_id[i] = arbitrary(); }
}

/* New Order Message to the wire: 121 bytes from at, returning where the next byte goes */
static size_t encode_new_order_message(const NewOrderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 17; i++) { wire[at++] = record->trader_mnemonic[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->account[i]; }
  wire[at++] = record->order_type;
  wire[at++] = record->time_in_force;
  for (size_t i = 0; i < 17; i++) { wire[at++] = record->expire_time[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->minimum_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stop_price[i]; }
  wire[at++] = record->capacity;
  wire[at++] = record->cancel_on_disconnect;
  wire[at++] = record->order_book;
  wire[at++] = record->anonymity;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trailing_offset[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->secondary_trade_report_id[i]; }

  return at;
}

/* New Order Message off the wire: 121 bytes from at, returning where the next byte lies */
static size_t decode_new_order_message(NewOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 17; i++) { record->trader_mnemonic[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->account[i] = wire[at++]; }
  record->order_type = wire[at++];
  record->time_in_force = wire[at++];
  for (size_t i = 0; i < 17; i++) { record->expire_time[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->minimum_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stop_price[i] = wire[at++]; }
  record->capacity = wire[at++];
  record->cancel_on_disconnect = wire[at++];
  record->order_book = wire[at++];
  record->anonymity = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->trailing_offset[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->secondary_trade_report_id[i] = wire[at++]; }

  return at;
}

/* every field of New Order Message lies on the wire at its own offset */
static void lies_new_order_message(const NewOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 17; i++) { assert(wire[at + 24 + i] == record->trader_mnemonic[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 41 + i] == record->account[i]); }
  assert(wire[at + 51] == record->order_type);
  assert(wire[at + 52] == record->time_in_force);
  for (size_t i = 0; i < 17; i++) { assert(wire[at + 53 + i] == record->expire_time[i]); }
  assert(wire[at + 70] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 71 + i] == record->order_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 75 + i] == record->display_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 79 + i] == record->minimum_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 83 + i] == record->limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 91 + i] == record->stop_price[i]); }
  assert(wire[at + 99] == record->capacity);
  assert(wire[at + 100] == record->cancel_on_disconnect);
  assert(wire[at + 101] == record->order_book);
  assert(wire[at + 102] == record->anonymity);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 103 + i] == record->trailing_offset[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 111 + i] == record->secondary_trade_report_id[i]); }
}

/* what was read of New Order Message is what was written, byte for byte */
static void equal_new_order_message(const NewOrderMessage *read, const NewOrderMessage *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 17; i++) { assert(read->trader_mnemonic[i] == written->trader_mnemonic[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->account[i] == written->account[i]); }
  assert(read->order_type == written->order_type);
  assert(read->time_in_force == written->time_in_force);
  for (size_t i = 0; i < 17; i++) { assert(read->expire_time[i] == written->expire_time[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->order_quantity[i] == written->order_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_quantity[i] == written->display_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->minimum_quantity[i] == written->minimum_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_price[i] == written->limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stop_price[i] == written->stop_price[i]); }
  assert(read->capacity == written->capacity);
  assert(read->cancel_on_disconnect == written->cancel_on_disconnect);
  assert(read->order_book == written->order_book);
  assert(read->anonymity == written->anonymity);
  for (size_t i = 0; i < 8; i++) { assert(read->trailing_offset[i] == written->trailing_offset[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->secondary_trade_report_id[i] == written->secondary_trade_report_id[i]); }
}

/* New Order Message: written and read back, then read and written back */
static void check_new_order_message(void) {
  NewOrderMessage sent;
  NewOrderMessage got;
  uint8_t wire[121];
  uint8_t again[121];

  any_new_order_message(&sent);
  assert(encode_new_order_message(&sent, wire, 0) == 121);
  lies_new_order_message(&sent, wire, 0);
  assert(decode_new_order_message(&got, wire, 0) == 121);
  equal_new_order_message(&got, &sent);

  for (size_t i = 0; i < 121; i++) { wire[i] = arbitrary(); }
  assert(decode_new_order_message(&got, wire, 0) == 121);
  assert(encode_new_order_message(&got, again, 0) == 121);
  for (size_t i = 0; i < 121; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Request Message: 85 bytes ---------------------------------- */

/* Allows the client to cancel an Open or Parked order. */
typedef struct {
  uint8_t client_order_id[20];       /* bytes 0 to 19 */
  uint8_t orig_client_order_id[20];  /* bytes 20 to 39 */
  uint8_t order_id_alpha_12[12];     /* bytes 40 to 51 */
  uint8_t security_id[4];            /* bytes 52 to 55 */
  uint8_t trader_mnemonic[17];       /* bytes 56 to 72 */
  uint8_t side;                      /* byte 73 */
  uint8_t order_book;                /* byte 74 */
  uint8_t rfq_id[10];                /* bytes 75 to 84 */
} OrderCancelRequestMessage;

/* any Order Cancel Request Message at all: every byte one the checker chooses */
static void any_order_cancel_request_message(OrderCancelRequestMessage *record) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->orig_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->order_id_alpha_12[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 17; i++) { record->trader_mnemonic[i] = arbitrary(); }
  record->side = arbitrary();
  record->order_book = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = arbitrary(); }
}

/* Order Cancel Request Message to the wire: 85 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_request_message(const OrderCancelRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->orig_client_order_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->order_id_alpha_12[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 17; i++) { wire[at++] = record->trader_mnemonic[i]; }
  wire[at++] = record->side;
  wire[at++] = record->order_book;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->rfq_id[i]; }

  return at;
}

/* Order Cancel Request Message off the wire: 85 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_request_message(OrderCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->orig_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->order_id_alpha_12[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 17; i++) { record->trader_mnemonic[i] = wire[at++]; }
  record->side = wire[at++];
  record->order_book = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Request Message lies on the wire at its own offset */
static void lies_order_cancel_request_message(const OrderCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 20 + i] == record->orig_client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 40 + i] == record->order_id_alpha_12[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 17; i++) { assert(wire[at + 56 + i] == record->trader_mnemonic[i]); }
  assert(wire[at + 73] == record->side);
  assert(wire[at + 74] == record->order_book);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 75 + i] == record->rfq_id[i]); }
}

/* what was read of Order Cancel Request Message is what was written, byte for byte */
static void equal_order_cancel_request_message(const OrderCancelRequestMessage *read, const OrderCancelRequestMessage *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->orig_client_order_id[i] == written->orig_client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->order_id_alpha_12[i] == written->order_id_alpha_12[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 17; i++) { assert(read->trader_mnemonic[i] == written->trader_mnemonic[i]); }
  assert(read->side == written->side);
  assert(read->order_book == written->order_book);
  for (size_t i = 0; i < 10; i++) { assert(read->rfq_id[i] == written->rfq_id[i]); }
}

/* Order Cancel Request Message: written and read back, then read and written back */
static void check_order_cancel_request_message(void) {
  OrderCancelRequestMessage sent;
  OrderCancelRequestMessage got;
  uint8_t wire[85];
  uint8_t again[85];

  any_order_cancel_request_message(&sent);
  assert(encode_order_cancel_request_message(&sent, wire, 0) == 85);
  lies_order_cancel_request_message(&sent, wire, 0);
  assert(decode_order_cancel_request_message(&got, wire, 0) == 85);
  equal_order_cancel_request_message(&got, &sent);

  for (size_t i = 0; i < 85; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_request_message(&got, wire, 0) == 85);
  assert(encode_order_cancel_request_message(&got, again, 0) == 85);
  for (size_t i = 0; i < 85; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Mass Cancel Request Message: 33 bytes ----------------------------- */

/* Allows the client to mass cancel orders. */
typedef struct {
  uint8_t client_order_id[20];       /* bytes 0 to 19 */
  uint8_t mass_cancel_request_type;  /* byte 20 */
  uint8_t security_id[4];            /* bytes 21 to 24 */
  uint8_t segment[6];                /* bytes 25 to 30 */
  uint8_t order_sub_type;            /* byte 31 */
  uint8_t order_book;                /* byte 32 */
} OrderMassCancelRequestMessage;

/* any Order Mass Cancel Request Message at all: every byte one the checker chooses */
static void any_order_mass_cancel_request_message(OrderMassCancelRequestMessage *record) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  record->mass_cancel_request_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = arbitrary(); }
  record->order_sub_type = arbitrary();
  record->order_book = arbitrary();
}

/* Order Mass Cancel Request Message to the wire: 33 bytes from at, returning where the next byte goes */
static size_t encode_order_mass_cancel_request_message(const OrderMassCancelRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  wire[at++] = record->mass_cancel_request_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->segment[i]; }
  wire[at++] = record->order_sub_type;
  wire[at++] = record->order_book;

  return at;
}

/* Order Mass Cancel Request Message off the wire: 33 bytes from at, returning where the next byte lies */
static size_t decode_order_mass_cancel_request_message(OrderMassCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  record->mass_cancel_request_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = wire[at++]; }
  record->order_sub_type = wire[at++];
  record->order_book = wire[at++];

  return at;
}

/* every field of Order Mass Cancel Request Message lies on the wire at its own offset */
static void lies_order_mass_cancel_request_message(const OrderMassCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->client_order_id[i]); }
  assert(wire[at + 20] == record->mass_cancel_request_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 21 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 25 + i] == record->segment[i]); }
  assert(wire[at + 31] == record->order_sub_type);
  assert(wire[at + 32] == record->order_book);
}

/* what was read of Order Mass Cancel Request Message is what was written, byte for byte */
static void equal_order_mass_cancel_request_message(const OrderMassCancelRequestMessage *read, const OrderMassCancelRequestMessage *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  assert(read->mass_cancel_request_type == written->mass_cancel_request_type);
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->segment[i] == written->segment[i]); }
  assert(read->order_sub_type == written->order_sub_type);
  assert(read->order_book == written->order_book);
}

/* Order Mass Cancel Request Message: written and read back, then read and written back */
static void check_order_mass_cancel_request_message(void) {
  OrderMassCancelRequestMessage sent;
  OrderMassCancelRequestMessage got;
  uint8_t wire[33];
  uint8_t again[33];

  any_order_mass_cancel_request_message(&sent);
  assert(encode_order_mass_cancel_request_message(&sent, wire, 0) == 33);
  lies_order_mass_cancel_request_message(&sent, wire, 0);
  assert(decode_order_mass_cancel_request_message(&got, wire, 0) == 33);
  equal_order_mass_cancel_request_message(&got, &sent);

  for (size_t i = 0; i < 33; i++) { wire[i] = arbitrary(); }
  assert(decode_order_mass_cancel_request_message(&got, wire, 0) == 33);
  assert(encode_order_mass_cancel_request_message(&got, again, 0) == 33);
  for (size_t i = 0; i < 33; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Replace Request Message: 142 bytes ------------------------- */

/* Allows the client to modify an Open or Parked order. */
typedef struct {
  uint8_t client_order_id[20];            /* bytes 0 to 19 */
  uint8_t original_client_order_id[20];   /* bytes 20 to 39 */
  uint8_t order_id_string_12[12];         /* bytes 40 to 51 */
  uint8_t security_id[4];                 /* bytes 52 to 55 */
  uint8_t trader_mnemonic[17];            /* bytes 56 to 72 */
  uint8_t account[10];                    /* bytes 73 to 82 */
  uint8_t order_type;                     /* byte 83 */
  uint8_t time_in_force;                  /* byte 84 */
  uint8_t expire_time[17];                /* bytes 85 to 101 */
  uint8_t side;                           /* byte 102 */
  uint8_t order_quantity[4];              /* bytes 103 to 106 */
  uint8_t display_quantity[4];            /* bytes 107 to 110 */
  uint8_t minimum_quantity[4];            /* bytes 111 to 114 */
  uint8_t limit_price[8];                 /* bytes 115 to 122 */
  uint8_t stop_price[8];                  /* bytes 123 to 130 */
  uint8_t order_book;                     /* byte 131 */
  uint8_t secondary_trade_report_id[10];  /* bytes 132 to 141 */
} OrderCancelReplaceRequestMessage;

/* any Order Cancel Replace Request Message at all: every byte one the checker chooses */
static void any_order_cancel_replace_request_message(OrderCancelReplaceRequestMessage *record) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->order_id_string_12[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 17; i++) { record->trader_mnemonic[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->account[i] = arbitrary(); }
  record->order_type = arbitrary();
  record->time_in_force = arbitrary();
  for (size_t i = 0; i < 17; i++) { record->expire_time[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->minimum_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stop_price[i] = arbitrary(); }
  record->order_book = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->secondary_trade_report_id[i] = arbitrary(); }
}

/* Order Cancel Replace Request Message to the wire: 142 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_replace_request_message(const OrderCancelReplaceRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->original_client_order_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->order_id_string_12[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 17; i++) { wire[at++] = record->trader_mnemonic[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->account[i]; }
  wire[at++] = record->order_type;
  wire[at++] = record->time_in_force;
  for (size_t i = 0; i < 17; i++) { wire[at++] = record->expire_time[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->minimum_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stop_price[i]; }
  wire[at++] = record->order_book;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->secondary_trade_report_id[i]; }

  return at;
}

/* Order Cancel Replace Request Message off the wire: 142 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_replace_request_message(OrderCancelReplaceRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->order_id_string_12[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 17; i++) { record->trader_mnemonic[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->account[i] = wire[at++]; }
  record->order_type = wire[at++];
  record->time_in_force = wire[at++];
  for (size_t i = 0; i < 17; i++) { record->expire_time[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->minimum_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stop_price[i] = wire[at++]; }
  record->order_book = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->secondary_trade_report_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Replace Request Message lies on the wire at its own offset */
static void lies_order_cancel_replace_request_message(const OrderCancelReplaceRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 20 + i] == record->original_client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 40 + i] == record->order_id_string_12[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 17; i++) { assert(wire[at + 56 + i] == record->trader_mnemonic[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 73 + i] == record->account[i]); }
  assert(wire[at + 83] == record->order_type);
  assert(wire[at + 84] == record->time_in_force);
  for (size_t i = 0; i < 17; i++) { assert(wire[at + 85 + i] == record->expire_time[i]); }
  assert(wire[at + 102] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 103 + i] == record->order_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 107 + i] == record->display_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 111 + i] == record->minimum_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 115 + i] == record->limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 123 + i] == record->stop_price[i]); }
  assert(wire[at + 131] == record->order_book);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 132 + i] == record->secondary_trade_report_id[i]); }
}

/* what was read of Order Cancel Replace Request Message is what was written, byte for byte */
static void equal_order_cancel_replace_request_message(const OrderCancelReplaceRequestMessage *read, const OrderCancelReplaceRequestMessage *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->original_client_order_id[i] == written->original_client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->order_id_string_12[i] == written->order_id_string_12[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 17; i++) { assert(read->trader_mnemonic[i] == written->trader_mnemonic[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->account[i] == written->account[i]); }
  assert(read->order_type == written->order_type);
  assert(read->time_in_force == written->time_in_force);
  for (size_t i = 0; i < 17; i++) { assert(read->expire_time[i] == written->expire_time[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->order_quantity[i] == written->order_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_quantity[i] == written->display_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->minimum_quantity[i] == written->minimum_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_price[i] == written->limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stop_price[i] == written->stop_price[i]); }
  assert(read->order_book == written->order_book);
  for (size_t i = 0; i < 10; i++) { assert(read->secondary_trade_report_id[i] == written->secondary_trade_report_id[i]); }
}

/* Order Cancel Replace Request Message: written and read back, then read and written back */
static void check_order_cancel_replace_request_message(void) {
  OrderCancelReplaceRequestMessage sent;
  OrderCancelReplaceRequestMessage got;
  uint8_t wire[142];
  uint8_t again[142];

  any_order_cancel_replace_request_message(&sent);
  assert(encode_order_cancel_replace_request_message(&sent, wire, 0) == 142);
  lies_order_cancel_replace_request_message(&sent, wire, 0);
  assert(decode_order_cancel_replace_request_message(&got, wire, 0) == 142);
  equal_order_cancel_replace_request_message(&got, &sent);

  for (size_t i = 0; i < 142; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_replace_request_message(&got, wire, 0) == 142);
  assert(encode_order_cancel_replace_request_message(&got, again, 0) == 142);
  for (size_t i = 0; i < 142; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Definition Request Message: 77 bytes --------------------------- */

/* Allows the client to request an instrument creation intra-day. */
typedef struct {
  uint8_t security_request_id[10];          /* bytes 0 to 9 */
  uint8_t security_type;                    /* byte 10 */
  uint8_t strike_price[8];                  /* bytes 11 to 18 */
  uint8_t maturity_date[8];                 /* bytes 19 to 26 */
  uint8_t reference_instrument_identifier;  /* byte 27 */
  uint8_t reference_instrument[25];         /* bytes 28 to 52 */
  uint8_t reference_price[8];               /* bytes 53 to 60 */
  uint8_t near_month_type[4];               /* bytes 61 to 64 */
  uint8_t far_month_type[4];                /* bytes 65 to 68 */
  uint8_t far_maturity_date[8];             /* bytes 69 to 76 */
} SecurityDefinitionRequestMessage;

/* any Security Definition Request Message at all: every byte one the checker chooses */
static void any_security_definition_request_message(SecurityDefinitionRequestMessage *record) {
  for (size_t i = 0; i < 10; i++) { record->security_request_id[i] = arbitrary(); }
  record->security_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date[i] = arbitrary(); }
  record->reference_instrument_identifier = arbitrary();
  for (size_t i = 0; i < 25; i++) { record->reference_instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reference_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->near_month_type[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->far_month_type[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->far_maturity_date[i] = arbitrary(); }
}

/* Security Definition Request Message to the wire: 77 bytes from at, returning where the next byte goes */
static size_t encode_security_definition_request_message(const SecurityDefinitionRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->security_request_id[i]; }
  wire[at++] = record->security_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date[i]; }
  wire[at++] = record->reference_instrument_identifier;
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->reference_instrument[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reference_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->near_month_type[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->far_month_type[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->far_maturity_date[i]; }

  return at;
}

/* Security Definition Request Message off the wire: 77 bytes from at, returning where the next byte lies */
static size_t decode_security_definition_request_message(SecurityDefinitionRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { record->security_request_id[i] = wire[at++]; }
  record->security_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date[i] = wire[at++]; }
  record->reference_instrument_identifier = wire[at++];
  for (size_t i = 0; i < 25; i++) { record->reference_instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reference_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->near_month_type[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->far_month_type[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->far_maturity_date[i] = wire[at++]; }

  return at;
}

/* every field of Security Definition Request Message lies on the wire at its own offset */
static void lies_security_definition_request_message(const SecurityDefinitionRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 0 + i] == record->security_request_id[i]); }
  assert(wire[at + 10] == record->security_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 11 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 19 + i] == record->maturity_date[i]); }
  assert(wire[at + 27] == record->reference_instrument_identifier);
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 28 + i] == record->reference_instrument[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 53 + i] == record->reference_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 61 + i] == record->near_month_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 65 + i] == record->far_month_type[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 69 + i] == record->far_maturity_date[i]); }
}

/* what was read of Security Definition Request Message is what was written, byte for byte */
static void equal_security_definition_request_message(const SecurityDefinitionRequestMessage *read, const SecurityDefinitionRequestMessage *written) {
  for (size_t i = 0; i < 10; i++) { assert(read->security_request_id[i] == written->security_request_id[i]); }
  assert(read->security_type == written->security_type);
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date[i] == written->maturity_date[i]); }
  assert(read->reference_instrument_identifier == written->reference_instrument_identifier);
  for (size_t i = 0; i < 25; i++) { assert(read->reference_instrument[i] == written->reference_instrument[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reference_price[i] == written->reference_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->near_month_type[i] == written->near_month_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->far_month_type[i] == written->far_month_type[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->far_maturity_date[i] == written->far_maturity_date[i]); }
}

/* Security Definition Request Message: written and read back, then read and written back */
static void check_security_definition_request_message(void) {
  SecurityDefinitionRequestMessage sent;
  SecurityDefinitionRequestMessage got;
  uint8_t wire[77];
  uint8_t again[77];

  any_security_definition_request_message(&sent);
  assert(encode_security_definition_request_message(&sent, wire, 0) == 77);
  lies_security_definition_request_message(&sent, wire, 0);
  assert(decode_security_definition_request_message(&got, wire, 0) == 77);
  equal_security_definition_request_message(&got, &sent);

  for (size_t i = 0; i < 77; i++) { wire[i] = arbitrary(); }
  assert(decode_security_definition_request_message(&got, wire, 0) == 77);
  assert(encode_security_definition_request_message(&got, again, 0) == 77);
  for (size_t i = 0; i < 77; i++) { assert(again[i] == wire[i]); }
}

/* ---- Transact Time: 8 bytes -------------------------------------------------- */

/* Time the Execution Report was generated */
typedef struct {
  uint8_t transact_time_seconds[4];      /* bytes 0 to 3 */
  uint8_t transact_time_nanoseconds[4];  /* bytes 4 to 7 */
} TransactTime;

/* any Transact Time at all: every byte one the checker chooses */
static void any_transact_time(TransactTime *record) {
  for (size_t i = 0; i < 4; i++) { record->transact_time_seconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->transact_time_nanoseconds[i] = arbitrary(); }
}

/* Transact Time to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_transact_time(const TransactTime *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->transact_time_seconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->transact_time_nanoseconds[i]; }

  return at;
}

/* Transact Time off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_transact_time(TransactTime *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->transact_time_seconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->transact_time_nanoseconds[i] = wire[at++]; }

  return at;
}

/* every field of Transact Time lies on the wire at its own offset */
static void lies_transact_time(const TransactTime *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->transact_time_seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->transact_time_nanoseconds[i]); }
}

/* what was read of Transact Time is what was written, byte for byte */
static void equal_transact_time(const TransactTime *read, const TransactTime *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->transact_time_seconds[i] == written->transact_time_seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->transact_time_nanoseconds[i] == written->transact_time_nanoseconds[i]); }
}

/* Transact Time: written and read back, then read and written back */
static void check_transact_time(void) {
  TransactTime sent;
  TransactTime got;
  uint8_t wire[8];
  uint8_t again[8];

  any_transact_time(&sent);
  assert(encode_transact_time(&sent, wire, 0) == 8);
  lies_transact_time(&sent, wire, 0);
  assert(decode_transact_time(&got, wire, 0) == 8);
  equal_transact_time(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_transact_time(&got, wire, 0) == 8);
  assert(encode_transact_time(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Report Message: 152 bytes ------------------------------------- */

/* Indicates the status of an order. */
typedef struct {
  uint8_t partition_id;                   /* byte 0 */
  uint8_t sequence_number[4];             /* bytes 1 to 4 */
  uint8_t execution_id[21];               /* bytes 5 to 25 */
  uint8_t client_order_id[20];            /* bytes 26 to 45 */
  uint8_t order_id_alpha_12[12];          /* bytes 46 to 57 */
  uint8_t execution_type;                 /* byte 58 */
  uint8_t order_status;                   /* byte 59 */
  uint8_t reject_code[4];                 /* bytes 60 to 63 */
  uint8_t executed_price[8];              /* bytes 64 to 71 */
  uint8_t executed_quantity[4];           /* bytes 72 to 75 */
  uint8_t leaves_quantity[4];             /* bytes 76 to 79 */
  uint8_t working_indicator;              /* byte 80 */
  uint8_t security_id[4];                 /* bytes 81 to 84 */
  uint8_t side;                           /* byte 85 */
  uint8_t trader_mnemonic[17];            /* bytes 86 to 102 */
  uint8_t account[10];                    /* bytes 103 to 112 */
  uint8_t is_market_ops_request;          /* byte 113 */
  TransactTime transact_time;             /* bytes 114 to 121 */
  uint8_t order_book;                     /* byte 122 */
  uint8_t execution_instruction;          /* byte 123 */
  uint8_t multi_leg_reporting_type;       /* byte 124 */
  uint8_t last_opt_px[8];                 /* bytes 125 to 132 */
  uint8_t volatility[8];                  /* bytes 133 to 140 */
  uint8_t secondary_trade_report_id[10];  /* bytes 141 to 150 */
  uint8_t indicator_flags;                /* byte 151 */
} ExecutionReportMessage;

/* any Execution Report Message at all: every byte one the checker chooses */
static void any_execution_report_message(ExecutionReportMessage *record) {
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 21; i++) { record->execution_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->order_id_alpha_12[i] = arbitrary(); }
  record->execution_type = arbitrary();
  record->order_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->executed_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_quantity[i] = arbitrary(); }
  record->working_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 17; i++) { record->trader_mnemonic[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->account[i] = arbitrary(); }
  record->is_market_ops_request = arbitrary();
  any_transact_time(&record->transact_time);
  record->order_book = arbitrary();
  record->execution_instruction = arbitrary();
  record->multi_leg_reporting_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->secondary_trade_report_id[i] = arbitrary(); }
  record->indicator_flags = arbitrary();
}

/* Execution Report Message to the wire: 152 bytes from at, returning where the next byte goes */
static size_t encode_execution_report_message(const ExecutionReportMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 21; i++) { wire[at++] = record->execution_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->order_id_alpha_12[i]; }
  wire[at++] = record->execution_type;
  wire[at++] = record->order_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reject_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->executed_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_quantity[i]; }
  wire[at++] = record->working_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 17; i++) { wire[at++] = record->trader_mnemonic[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->account[i]; }
  wire[at++] = record->is_market_ops_request;
  at = encode_transact_time(&record->transact_time, wire, at);
  wire[at++] = record->order_book;
  wire[at++] = record->execution_instruction;
  wire[at++] = record->multi_leg_reporting_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_opt_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->volatility[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->secondary_trade_report_id[i]; }
  wire[at++] = record->indicator_flags;

  return at;
}

/* Execution Report Message off the wire: 152 bytes from at, returning where the next byte lies */
static size_t decode_execution_report_message(ExecutionReportMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 21; i++) { record->execution_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->order_id_alpha_12[i] = wire[at++]; }
  record->execution_type = wire[at++];
  record->order_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->executed_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_quantity[i] = wire[at++]; }
  record->working_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 17; i++) { record->trader_mnemonic[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->account[i] = wire[at++]; }
  record->is_market_ops_request = wire[at++];
  at = decode_transact_time(&record->transact_time, wire, at);
  record->order_book = wire[at++];
  record->execution_instruction = wire[at++];
  record->multi_leg_reporting_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->last_opt_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->volatility[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->secondary_trade_report_id[i] = wire[at++]; }
  record->indicator_flags = wire[at++];

  return at;
}

/* every field of Execution Report Message lies on the wire at its own offset */
static void lies_execution_report_message(const ExecutionReportMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 21; i++) { assert(wire[at + 5 + i] == record->execution_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 26 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 46 + i] == record->order_id_alpha_12[i]); }
  assert(wire[at + 58] == record->execution_type);
  assert(wire[at + 59] == record->order_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 60 + i] == record->reject_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 64 + i] == record->executed_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 72 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 76 + i] == record->leaves_quantity[i]); }
  assert(wire[at + 80] == record->working_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 81 + i] == record->security_id[i]); }
  assert(wire[at + 85] == record->side);
  for (size_t i = 0; i < 17; i++) { assert(wire[at + 86 + i] == record->trader_mnemonic[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 103 + i] == record->account[i]); }
  assert(wire[at + 113] == record->is_market_ops_request);
  lies_transact_time(&record->transact_time, wire, at + 114);
  assert(wire[at + 122] == record->order_book);
  assert(wire[at + 123] == record->execution_instruction);
  assert(wire[at + 124] == record->multi_leg_reporting_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 125 + i] == record->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 133 + i] == record->volatility[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 141 + i] == record->secondary_trade_report_id[i]); }
  assert(wire[at + 151] == record->indicator_flags);
}

/* what was read of Execution Report Message is what was written, byte for byte */
static void equal_execution_report_message(const ExecutionReportMessage *read, const ExecutionReportMessage *written) {
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 21; i++) { assert(read->execution_id[i] == written->execution_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->order_id_alpha_12[i] == written->order_id_alpha_12[i]); }
  assert(read->execution_type == written->execution_type);
  assert(read->order_status == written->order_status);
  for (size_t i = 0; i < 4; i++) { assert(read->reject_code[i] == written->reject_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->executed_price[i] == written->executed_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_quantity[i] == written->leaves_quantity[i]); }
  assert(read->working_indicator == written->working_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 17; i++) { assert(read->trader_mnemonic[i] == written->trader_mnemonic[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->account[i] == written->account[i]); }
  assert(read->is_market_ops_request == written->is_market_ops_request);
  equal_transact_time(&read->transact_time, &written->transact_time);
  assert(read->order_book == written->order_book);
  assert(read->execution_instruction == written->execution_instruction);
  assert(read->multi_leg_reporting_type == written->multi_leg_reporting_type);
  for (size_t i = 0; i < 8; i++) { assert(read->last_opt_px[i] == written->last_opt_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->volatility[i] == written->volatility[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->secondary_trade_report_id[i] == written->secondary_trade_report_id[i]); }
  assert(read->indicator_flags == written->indicator_flags);
}

/* Execution Report Message: written and read back, then read and written back */
static void check_execution_report_message(void) {
  ExecutionReportMessage sent;
  ExecutionReportMessage got;
  uint8_t wire[152];
  uint8_t again[152];

  any_execution_report_message(&sent);
  assert(encode_execution_report_message(&sent, wire, 0) == 152);
  lies_execution_report_message(&sent, wire, 0);
  assert(decode_execution_report_message(&got, wire, 0) == 152);
  equal_execution_report_message(&got, &sent);

  for (size_t i = 0; i < 152; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_report_message(&got, wire, 0) == 152);
  assert(encode_execution_report_message(&got, again, 0) == 152);
  for (size_t i = 0; i < 152; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Reject Message: 60 bytes ----------------------------------- */

/* Indicates that an order cancel or cancel replace request has been rejected. */
typedef struct {
  uint8_t partition_id;           /* byte 0 */
  uint8_t sequence_number[4];     /* bytes 1 to 4 */
  uint8_t client_order_id[20];    /* bytes 5 to 24 */
  uint8_t order_id_alpha_12[12];  /* bytes 25 to 36 */
  TransactTime transact_time;     /* bytes 37 to 44 */
  uint8_t reject_code[4];         /* bytes 45 to 48 */
  uint8_t order_book;             /* byte 49 */
  uint8_t rfq_id[10];             /* bytes 50 to 59 */
} OrderCancelRejectMessage;

/* any Order Cancel Reject Message at all: every byte one the checker chooses */
static void any_order_cancel_reject_message(OrderCancelRejectMessage *record) {
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->order_id_alpha_12[i] = arbitrary(); }
  any_transact_time(&record->transact_time);
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = arbitrary(); }
  record->order_book = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = arbitrary(); }
}

/* Order Cancel Reject Message to the wire: 60 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_reject_message(const OrderCancelRejectMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->order_id_alpha_12[i]; }
  at = encode_transact_time(&record->transact_time, wire, at);
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reject_code[i]; }
  wire[at++] = record->order_book;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->rfq_id[i]; }

  return at;
}

/* Order Cancel Reject Message off the wire: 60 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_reject_message(OrderCancelRejectMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->order_id_alpha_12[i] = wire[at++]; }
  at = decode_transact_time(&record->transact_time, wire, at);
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = wire[at++]; }
  record->order_book = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Reject Message lies on the wire at its own offset */
static void lies_order_cancel_reject_message(const OrderCancelRejectMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 5 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 25 + i] == record->order_id_alpha_12[i]); }
  lies_transact_time(&record->transact_time, wire, at + 37);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 45 + i] == record->reject_code[i]); }
  assert(wire[at + 49] == record->order_book);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 50 + i] == record->rfq_id[i]); }
}

/* what was read of Order Cancel Reject Message is what was written, byte for byte */
static void equal_order_cancel_reject_message(const OrderCancelRejectMessage *read, const OrderCancelRejectMessage *written) {
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->order_id_alpha_12[i] == written->order_id_alpha_12[i]); }
  equal_transact_time(&read->transact_time, &written->transact_time);
  for (size_t i = 0; i < 4; i++) { assert(read->reject_code[i] == written->reject_code[i]); }
  assert(read->order_book == written->order_book);
  for (size_t i = 0; i < 10; i++) { assert(read->rfq_id[i] == written->rfq_id[i]); }
}

/* Order Cancel Reject Message: written and read back, then read and written back */
static void check_order_cancel_reject_message(void) {
  OrderCancelRejectMessage sent;
  OrderCancelRejectMessage got;
  uint8_t wire[60];
  uint8_t again[60];

  any_order_cancel_reject_message(&sent);
  assert(encode_order_cancel_reject_message(&sent, wire, 0) == 60);
  lies_order_cancel_reject_message(&sent, wire, 0);
  assert(decode_order_cancel_reject_message(&got, wire, 0) == 60);
  equal_order_cancel_reject_message(&got, &sent);

  for (size_t i = 0; i < 60; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_reject_message(&got, wire, 0) == 60);
  assert(encode_order_cancel_reject_message(&got, again, 0) == 60);
  for (size_t i = 0; i < 60; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Mass Cancel Report Message: 39 bytes ------------------------------ */

/* Indicates the outcome of an order mass cancel request. */
typedef struct {
  uint8_t partition_id;         /* byte 0 */
  uint8_t sequence_number[4];   /* bytes 1 to 4 */
  uint8_t client_order_id[20];  /* bytes 5 to 24 */
  uint8_t mass_cancel_status;   /* byte 25 */
  uint8_t reject_code[4];       /* bytes 26 to 29 */
  TransactTime transact_time;   /* bytes 30 to 37 */
  uint8_t order_book;           /* byte 38 */
} OrderMassCancelReportMessage;

/* any Order Mass Cancel Report Message at all: every byte one the checker chooses */
static void any_order_mass_cancel_report_message(OrderMassCancelReportMessage *record) {
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  record->mass_cancel_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = arbitrary(); }
  any_transact_time(&record->transact_time);
  record->order_book = arbitrary();
}

/* Order Mass Cancel Report Message to the wire: 39 bytes from at, returning where the next byte goes */
static size_t encode_order_mass_cancel_report_message(const OrderMassCancelReportMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  wire[at++] = record->mass_cancel_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reject_code[i]; }
  at = encode_transact_time(&record->transact_time, wire, at);
  wire[at++] = record->order_book;

  return at;
}

/* Order Mass Cancel Report Message off the wire: 39 bytes from at, returning where the next byte lies */
static size_t decode_order_mass_cancel_report_message(OrderMassCancelReportMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  record->mass_cancel_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = wire[at++]; }
  at = decode_transact_time(&record->transact_time, wire, at);
  record->order_book = wire[at++];

  return at;
}

/* every field of Order Mass Cancel Report Message lies on the wire at its own offset */
static void lies_order_mass_cancel_report_message(const OrderMassCancelReportMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 5 + i] == record->client_order_id[i]); }
  assert(wire[at + 25] == record->mass_cancel_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->reject_code[i]); }
  lies_transact_time(&record->transact_time, wire, at + 30);
  assert(wire[at + 38] == record->order_book);
}

/* what was read of Order Mass Cancel Report Message is what was written, byte for byte */
static void equal_order_mass_cancel_report_message(const OrderMassCancelReportMessage *read, const OrderMassCancelReportMessage *written) {
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  assert(read->mass_cancel_status == written->mass_cancel_status);
  for (size_t i = 0; i < 4; i++) { assert(read->reject_code[i] == written->reject_code[i]); }
  equal_transact_time(&read->transact_time, &written->transact_time);
  assert(read->order_book == written->order_book);
}

/* Order Mass Cancel Report Message: written and read back, then read and written back */
static void check_order_mass_cancel_report_message(void) {
  OrderMassCancelReportMessage sent;
  OrderMassCancelReportMessage got;
  uint8_t wire[39];
  uint8_t again[39];

  any_order_mass_cancel_report_message(&sent);
  assert(encode_order_mass_cancel_report_message(&sent, wire, 0) == 39);
  lies_order_mass_cancel_report_message(&sent, wire, 0);
  assert(decode_order_mass_cancel_report_message(&got, wire, 0) == 39);
  equal_order_mass_cancel_report_message(&got, &sent);

  for (size_t i = 0; i < 39; i++) { wire[i] = arbitrary(); }
  assert(decode_order_mass_cancel_report_message(&got, wire, 0) == 39);
  assert(encode_order_mass_cancel_report_message(&got, again, 0) == 39);
  for (size_t i = 0; i < 39; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Definition Response Message: 20 bytes -------------------------- */

/* Indicates that a Security Definition Request has been accepted or rejected. */
typedef struct {
  uint8_t security_request_id[10];  /* bytes 0 to 9 */
  uint8_t security_response_type;   /* byte 10 */
  uint8_t reject_code[4];           /* bytes 11 to 14 */
  uint8_t security_id[4];           /* bytes 15 to 18 */
  uint8_t security_type;            /* byte 19 */
} SecurityDefinitionResponseMessage;

/* any Security Definition Response Message at all: every byte one the checker chooses */
static void any_security_definition_response_message(SecurityDefinitionResponseMessage *record) {
  for (size_t i = 0; i < 10; i++) { record->security_request_id[i] = arbitrary(); }
  record->security_response_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->security_type = arbitrary();
}

/* Security Definition Response Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_security_definition_response_message(const SecurityDefinitionResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->security_request_id[i]; }
  wire[at++] = record->security_response_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reject_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->security_type;

  return at;
}

/* Security Definition Response Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_security_definition_response_message(SecurityDefinitionResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { record->security_request_id[i] = wire[at++]; }
  record->security_response_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->security_type = wire[at++];

  return at;
}

/* every field of Security Definition Response Message lies on the wire at its own offset */
static void lies_security_definition_response_message(const SecurityDefinitionResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 0 + i] == record->security_request_id[i]); }
  assert(wire[at + 10] == record->security_response_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 11 + i] == record->reject_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 15 + i] == record->security_id[i]); }
  assert(wire[at + 19] == record->security_type);
}

/* what was read of Security Definition Response Message is what was written, byte for byte */
static void equal_security_definition_response_message(const SecurityDefinitionResponseMessage *read, const SecurityDefinitionResponseMessage *written) {
  for (size_t i = 0; i < 10; i++) { assert(read->security_request_id[i] == written->security_request_id[i]); }
  assert(read->security_response_type == written->security_response_type);
  for (size_t i = 0; i < 4; i++) { assert(read->reject_code[i] == written->reject_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->security_type == written->security_type);
}

/* Security Definition Response Message: written and read back, then read and written back */
static void check_security_definition_response_message(void) {
  SecurityDefinitionResponseMessage sent;
  SecurityDefinitionResponseMessage got;
  uint8_t wire[20];
  uint8_t again[20];

  any_security_definition_response_message(&sent);
  assert(encode_security_definition_response_message(&sent, wire, 0) == 20);
  lies_security_definition_response_message(&sent, wire, 0);
  assert(decode_security_definition_response_message(&got, wire, 0) == 20);
  equal_security_definition_response_message(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_security_definition_response_message(&got, wire, 0) == 20);
  assert(encode_security_definition_response_message(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- News Message: 1188 bytes ------------------------------------------------ */

/* Carries a market operations announcement. */
typedef struct {
  uint8_t partition_id;        /* byte 0 */
  uint8_t sequence_number[4];  /* bytes 1 to 4 */
  uint8_t orig_time[24];       /* bytes 5 to 28 */
  uint8_t urgency;             /* byte 29 */
  uint8_t headline[100];       /* bytes 30 to 129 */
  uint8_t text[750];           /* bytes 130 to 879 */
  uint8_t instruments[100];    /* bytes 880 to 979 */
  uint8_t underlyings[100];    /* bytes 980 to 1079 */
  uint8_t firm_list[54];       /* bytes 1080 to 1133 */
  uint8_t user_list[54];       /* bytes 1134 to 1187 */
} NewsMessage;

/* any News Message at all: every byte one the checker chooses */
static void any_news_message(NewsMessage *record) {
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 24; i++) { record->orig_time[i] = arbitrary(); }
  record->urgency = arbitrary();
  for (size_t i = 0; i < 100; i++) { record->headline[i] = arbitrary(); }
  for (size_t i = 0; i < 750; i++) { record->text[i] = arbitrary(); }
  for (size_t i = 0; i < 100; i++) { record->instruments[i] = arbitrary(); }
  for (size_t i = 0; i < 100; i++) { record->underlyings[i] = arbitrary(); }
  for (size_t i = 0; i < 54; i++) { record->firm_list[i] = arbitrary(); }
  for (size_t i = 0; i < 54; i++) { record->user_list[i] = arbitrary(); }
}

/* News Message to the wire: 1188 bytes from at, returning where the next byte goes */
static size_t encode_news_message(const NewsMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 24; i++) { wire[at++] = record->orig_time[i]; }
  wire[at++] = record->urgency;
  for (size_t i = 0; i < 100; i++) { wire[at++] = record->headline[i]; }
  for (size_t i = 0; i < 750; i++) { wire[at++] = record->text[i]; }
  for (size_t i = 0; i < 100; i++) { wire[at++] = record->instruments[i]; }
  for (size_t i = 0; i < 100; i++) { wire[at++] = record->underlyings[i]; }
  for (size_t i = 0; i < 54; i++) { wire[at++] = record->firm_list[i]; }
  for (size_t i = 0; i < 54; i++) { wire[at++] = record->user_list[i]; }

  return at;
}

/* News Message off the wire: 1188 bytes from at, returning where the next byte lies */
static size_t decode_news_message(NewsMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 24; i++) { record->orig_time[i] = wire[at++]; }
  record->urgency = wire[at++];
  for (size_t i = 0; i < 100; i++) { record->headline[i] = wire[at++]; }
  for (size_t i = 0; i < 750; i++) { record->text[i] = wire[at++]; }
  for (size_t i = 0; i < 100; i++) { record->instruments[i] = wire[at++]; }
  for (size_t i = 0; i < 100; i++) { record->underlyings[i] = wire[at++]; }
  for (size_t i = 0; i < 54; i++) { record->firm_list[i] = wire[at++]; }
  for (size_t i = 0; i < 54; i++) { record->user_list[i] = wire[at++]; }

  return at;
}

/* every field of News Message lies on the wire at its own offset */
static void lies_news_message(const NewsMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 24; i++) { assert(wire[at + 5 + i] == record->orig_time[i]); }
  assert(wire[at + 29] == record->urgency);
  for (size_t i = 0; i < 100; i++) { assert(wire[at + 30 + i] == record->headline[i]); }
  for (size_t i = 0; i < 750; i++) { assert(wire[at + 130 + i] == record->text[i]); }
  for (size_t i = 0; i < 100; i++) { assert(wire[at + 880 + i] == record->instruments[i]); }
  for (size_t i = 0; i < 100; i++) { assert(wire[at + 980 + i] == record->underlyings[i]); }
  for (size_t i = 0; i < 54; i++) { assert(wire[at + 1080 + i] == record->firm_list[i]); }
  for (size_t i = 0; i < 54; i++) { assert(wire[at + 1134 + i] == record->user_list[i]); }
}

/* what was read of News Message is what was written, byte for byte */
static void equal_news_message(const NewsMessage *read, const NewsMessage *written) {
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 24; i++) { assert(read->orig_time[i] == written->orig_time[i]); }
  assert(read->urgency == written->urgency);
  for (size_t i = 0; i < 100; i++) { assert(read->headline[i] == written->headline[i]); }
  for (size_t i = 0; i < 750; i++) { assert(read->text[i] == written->text[i]); }
  for (size_t i = 0; i < 100; i++) { assert(read->instruments[i] == written->instruments[i]); }
  for (size_t i = 0; i < 100; i++) { assert(read->underlyings[i] == written->underlyings[i]); }
  for (size_t i = 0; i < 54; i++) { assert(read->firm_list[i] == written->firm_list[i]); }
  for (size_t i = 0; i < 54; i++) { assert(read->user_list[i] == written->user_list[i]); }
}

/* News Message: written and read back, then read and written back */
static void check_news_message(void) {
  NewsMessage sent;
  NewsMessage got;
  uint8_t wire[1188];
  uint8_t again[1188];

  any_news_message(&sent);
  assert(encode_news_message(&sent, wire, 0) == 1188);
  lies_news_message(&sent, wire, 0);
  assert(decode_news_message(&got, wire, 0) == 1188);
  equal_news_message(&got, &sent);

  for (size_t i = 0; i < 1188; i++) { wire[i] = arbitrary(); }
  assert(decode_news_message(&got, wire, 0) == 1188);
  assert(encode_news_message(&got, again, 0) == 1188);
  for (size_t i = 0; i < 1188; i++) { assert(again[i] == wire[i]); }
}

/* ---- Business Reject Message: 49 bytes --------------------------------------- */

/* Indicates that an application message could not be processed. */
typedef struct {
  uint8_t partition_id;           /* byte 0 */
  uint8_t sequence_number[4];     /* bytes 1 to 4 */
  uint8_t reject_code[4];         /* bytes 5 to 8 */
  uint8_t client_order_id[20];    /* bytes 9 to 28 */
  uint8_t order_id_alpha_12[12];  /* bytes 29 to 40 */
  TransactTime transact_time;     /* bytes 41 to 48 */
} BusinessRejectMessage;

/* any Business Reject Message at all: every byte one the checker chooses */
static void any_business_reject_message(BusinessRejectMessage *record) {
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->order_id_alpha_12[i] = arbitrary(); }
  any_transact_time(&record->transact_time);
}

/* Business Reject Message to the wire: 49 bytes from at, returning where the next byte goes */
static size_t encode_business_reject_message(const BusinessRejectMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reject_code[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->order_id_alpha_12[i]; }
  at = encode_transact_time(&record->transact_time, wire, at);

  return at;
}

/* Business Reject Message off the wire: 49 bytes from at, returning where the next byte lies */
static size_t decode_business_reject_message(BusinessRejectMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->order_id_alpha_12[i] = wire[at++]; }
  at = decode_transact_time(&record->transact_time, wire, at);

  return at;
}

/* every field of Business Reject Message lies on the wire at its own offset */
static void lies_business_reject_message(const BusinessRejectMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->reject_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 9 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 29 + i] == record->order_id_alpha_12[i]); }
  lies_transact_time(&record->transact_time, wire, at + 41);
}

/* what was read of Business Reject Message is what was written, byte for byte */
static void equal_business_reject_message(const BusinessRejectMessage *read, const BusinessRejectMessage *written) {
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reject_code[i] == written->reject_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->order_id_alpha_12[i] == written->order_id_alpha_12[i]); }
  equal_transact_time(&read->transact_time, &written->transact_time);
}

/* Business Reject Message: written and read back, then read and written back */
static void check_business_reject_message(void) {
  BusinessRejectMessage sent;
  BusinessRejectMessage got;
  uint8_t wire[49];
  uint8_t again[49];

  any_business_reject_message(&sent);
  assert(encode_business_reject_message(&sent, wire, 0) == 49);
  lies_business_reject_message(&sent, wire, 0);
  assert(decode_business_reject_message(&got, wire, 0) == 49);
  equal_business_reject_message(&got, &sent);

  for (size_t i = 0; i < 49; i++) { wire[i] = arbitrary(); }
  assert(decode_business_reject_message(&got, wire, 0) == 49);
  assert(encode_business_reject_message(&got, again, 0) == 49);
  for (size_t i = 0; i < 49; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_message_header();
  check_logon_message();
  check_logon_response_message();
  check_logout_message();
  check_reject_message();
  check_missed_message_request_message();
  check_missed_message_request_ack_message();
  check_transmission_complete_message();
  check_system_status_message();
  check_new_order_message();
  check_order_cancel_request_message();
  check_order_mass_cancel_request_message();
  check_order_cancel_replace_request_message();
  check_security_definition_request_message();
  check_transact_time();
  check_execution_report_message();
  check_order_cancel_reject_message();
  check_order_mass_cancel_report_message();
  check_security_definition_response_message();
  check_news_message();
  check_business_reject_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
