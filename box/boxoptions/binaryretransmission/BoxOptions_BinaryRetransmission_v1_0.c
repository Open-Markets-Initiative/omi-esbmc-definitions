// box/boxoptions/binaryretransmission/BoxOptions_BinaryRetransmission_v1_0.c
/*
 * Box Options Market Binary Retransmission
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

/* ---- Binary Block Header: 32 bytes ------------------------------------------- */

/* Binary Messages Block Header: 32 bytes (2.4.1) */
typedef struct {
  uint8_t block_size[2];                   /* bytes 0 to 1 */
  uint8_t number_of_messages_in_block[2];  /* bytes 2 to 3 */
  uint8_t block_content_bit_field[4];      /* bytes 4 to 7 */
  uint8_t line_name;                       /* byte 8 */
  uint8_t block_header_filler[7];          /* bytes 9 to 15 */
  uint8_t reference_timestamp[8];          /* bytes 16 to 23 */
  uint8_t message_sequence_number[8];      /* bytes 24 to 31 */
} BinaryBlockHeader;

/* any Binary Block Header at all: every byte one the checker chooses */
static void any_binary_block_header(BinaryBlockHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->block_size[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->number_of_messages_in_block[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->block_content_bit_field[i] = arbitrary(); }
  record->line_name = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->block_header_filler[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reference_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->message_sequence_number[i] = arbitrary(); }
}

/* Binary Block Header to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_binary_block_header(const BinaryBlockHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_size[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->number_of_messages_in_block[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->block_content_bit_field[i]; }
  wire[at++] = record->line_name;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->block_header_filler[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reference_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->message_sequence_number[i]; }

  return at;
}

/* Binary Block Header off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_binary_block_header(BinaryBlockHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_size[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->number_of_messages_in_block[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->block_content_bit_field[i] = wire[at++]; }
  record->line_name = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->block_header_filler[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reference_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->message_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Binary Block Header lies on the wire at its own offset */
static void lies_binary_block_header(const BinaryBlockHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->number_of_messages_in_block[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->block_content_bit_field[i]); }
  assert(wire[at + 8] == record->line_name);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 9 + i] == record->block_header_filler[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->reference_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->message_sequence_number[i]); }
}

/* what was read of Binary Block Header is what was written, byte for byte */
static void equal_binary_block_header(const BinaryBlockHeader *read, const BinaryBlockHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_size[i] == written->block_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->number_of_messages_in_block[i] == written->number_of_messages_in_block[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->block_content_bit_field[i] == written->block_content_bit_field[i]); }
  assert(read->line_name == written->line_name);
  for (size_t i = 0; i < 7; i++) { assert(read->block_header_filler[i] == written->block_header_filler[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reference_timestamp[i] == written->reference_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->message_sequence_number[i] == written->message_sequence_number[i]); }
}

/* Binary Block Header: written and read back, then read and written back */
static void check_binary_block_header(void) {
  BinaryBlockHeader sent;
  BinaryBlockHeader got;
  uint8_t wire[32];
  uint8_t again[32];

  any_binary_block_header(&sent);
  assert(encode_binary_block_header(&sent, wire, 0) == 32);
  lies_binary_block_header(&sent, wire, 0);
  assert(decode_binary_block_header(&got, wire, 0) == 32);
  equal_binary_block_header(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_binary_block_header(&got, wire, 0) == 32);
  assert(encode_binary_block_header(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 8 bytes ------------------------------------------------- */

/* Message Header of every Technical and Business message (3.1.3) */
typedef struct {
  uint8_t message_length[2];                   /* bytes 0 to 1 */
  uint8_t message_type;                        /* byte 2 */
  uint8_t message_header_filler;               /* byte 3 */
  uint8_t time_offset_from_reference_time[4];  /* bytes 4 to 7 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
  record->message_type = arbitrary();
  record->message_header_filler = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->time_offset_from_reference_time[i] = arbitrary(); }
}

/* Message Header to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }
  wire[at++] = record->message_type;
  wire[at++] = record->message_header_filler;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->time_offset_from_reference_time[i]; }

  return at;
}

/* Message Header off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }
  record->message_type = wire[at++];
  record->message_header_filler = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->time_offset_from_reference_time[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->message_length[i]); }
  assert(wire[at + 2] == record->message_type);
  assert(wire[at + 3] == record->message_header_filler);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->time_offset_from_reference_time[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
  assert(read->message_type == written->message_type);
  assert(read->message_header_filler == written->message_header_filler);
  for (size_t i = 0; i < 4; i++) { assert(read->time_offset_from_reference_time[i] == written->time_offset_from_reference_time[i]); }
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

/* ---- Login Message: 32 bytes ------------------------------------------------- */

/* This message is used by Data Recipients to login to the TCP Retransmission Service. */
typedef struct {
  uint8_t user[16];      /* bytes 0 to 15 */
  uint8_t password[16];  /* bytes 16 to 31 */
} LoginMessage;

/* any Login Message at all: every byte one the checker chooses */
static void any_login_message(LoginMessage *record) {
  for (size_t i = 0; i < 16; i++) { record->user[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->password[i] = arbitrary(); }
}

/* Login Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_login_message(const LoginMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->user[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->password[i]; }

  return at;
}

/* Login Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_login_message(LoginMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { record->user[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->password[i] = wire[at++]; }

  return at;
}

/* every field of Login Message lies on the wire at its own offset */
static void lies_login_message(const LoginMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 0 + i] == record->user[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 16 + i] == record->password[i]); }
}

/* what was read of Login Message is what was written, byte for byte */
static void equal_login_message(const LoginMessage *read, const LoginMessage *written) {
  for (size_t i = 0; i < 16; i++) { assert(read->user[i] == written->user[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->password[i] == written->password[i]); }
}

/* Login Message: written and read back, then read and written back */
static void check_login_message(void) {
  LoginMessage sent;
  LoginMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_login_message(&sent);
  assert(encode_login_message(&sent, wire, 0) == 32);
  lies_login_message(&sent, wire, 0);
  assert(decode_login_message(&got, wire, 0) == 32);
  equal_login_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_login_message(&got, wire, 0) == 32);
  assert(encode_login_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Retransmission Request Message: 24 bytes -------------------------------- */

/* This message is used by Data Recipient to request retransmission of messages by Retransmission Request Types. */
typedef struct {
  uint8_t line_name;                         /* byte 0 */
  uint8_t filler_7[7];                       /* bytes 1 to 7 */
  uint8_t start_message_sequence_number[8];  /* bytes 8 to 15 */
  uint8_t end_message_sequence_number[8];    /* bytes 16 to 23 */
} RetransmissionRequestMessage;

/* any Retransmission Request Message at all: every byte one the checker chooses */
static void any_retransmission_request_message(RetransmissionRequestMessage *record) {
  record->line_name = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->filler_7[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->start_message_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->end_message_sequence_number[i] = arbitrary(); }
}

/* Retransmission Request Message to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_retransmission_request_message(const RetransmissionRequestMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->line_name;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->filler_7[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->start_message_sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->end_message_sequence_number[i]; }

  return at;
}

/* Retransmission Request Message off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_retransmission_request_message(RetransmissionRequestMessage *record, const uint8_t *wire, size_t at) {
  record->line_name = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->filler_7[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->start_message_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->end_message_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Retransmission Request Message lies on the wire at its own offset */
static void lies_retransmission_request_message(const RetransmissionRequestMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->line_name);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 1 + i] == record->filler_7[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->start_message_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->end_message_sequence_number[i]); }
}

/* what was read of Retransmission Request Message is what was written, byte for byte */
static void equal_retransmission_request_message(const RetransmissionRequestMessage *read, const RetransmissionRequestMessage *written) {
  assert(read->line_name == written->line_name);
  for (size_t i = 0; i < 7; i++) { assert(read->filler_7[i] == written->filler_7[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->start_message_sequence_number[i] == written->start_message_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->end_message_sequence_number[i] == written->end_message_sequence_number[i]); }
}

/* Retransmission Request Message: written and read back, then read and written back */
static void check_retransmission_request_message(void) {
  RetransmissionRequestMessage sent;
  RetransmissionRequestMessage got;
  uint8_t wire[24];
  uint8_t again[24];

  any_retransmission_request_message(&sent);
  assert(encode_retransmission_request_message(&sent, wire, 0) == 24);
  lies_retransmission_request_message(&sent, wire, 0);
  assert(decode_retransmission_request_message(&got, wire, 0) == 24);
  equal_retransmission_request_message(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_retransmission_request_message(&got, wire, 0) == 24);
  assert(encode_retransmission_request_message(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Heartbeat Message: 8 bytes ---------------------------------------------- */

/* The Heartbeat message is sent out if no messages are sent by BOX for more than one second after the broadcast has started. */
typedef struct {
  uint8_t time[8];  /* bytes 0 to 7 */
} HeartbeatMessage;

/* any Heartbeat Message at all: every byte one the checker chooses */
static void any_heartbeat_message(HeartbeatMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->time[i] = arbitrary(); }
}

/* Heartbeat Message to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_heartbeat_message(const HeartbeatMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time[i]; }

  return at;
}

/* Heartbeat Message off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_heartbeat_message(HeartbeatMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->time[i] = wire[at++]; }

  return at;
}

/* every field of Heartbeat Message lies on the wire at its own offset */
static void lies_heartbeat_message(const HeartbeatMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->time[i]); }
}

/* what was read of Heartbeat Message is what was written, byte for byte */
static void equal_heartbeat_message(const HeartbeatMessage *read, const HeartbeatMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->time[i] == written->time[i]); }
}

/* Heartbeat Message: written and read back, then read and written back */
static void check_heartbeat_message(void) {
  HeartbeatMessage sent;
  HeartbeatMessage got;
  uint8_t wire[8];
  uint8_t again[8];

  any_heartbeat_message(&sent);
  assert(encode_heartbeat_message(&sent, wire, 0) == 8);
  lies_heartbeat_message(&sent, wire, 0);
  assert(decode_heartbeat_message(&got, wire, 0) == 8);
  equal_heartbeat_message(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_heartbeat_message(&got, wire, 0) == 8);
  assert(encode_heartbeat_message(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Error Message: 88 bytes ------------------------------------------------- */

/* This message will be sent to indicate an error. */
typedef struct {
  uint8_t message_type_in_error;  /* byte 0 */
  uint8_t error_code;             /* byte 1 */
  uint8_t filler_6[6];            /* bytes 2 to 7 */
  uint8_t error_text[80];         /* bytes 8 to 87 */
} ErrorMessage;

/* any Error Message at all: every byte one the checker chooses */
static void any_error_message(ErrorMessage *record) {
  record->message_type_in_error = arbitrary();
  record->error_code = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->filler_6[i] = arbitrary(); }
  for (size_t i = 0; i < 80; i++) { record->error_text[i] = arbitrary(); }
}

/* Error Message to the wire: 88 bytes from at, returning where the next byte goes */
static size_t encode_error_message(const ErrorMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_type_in_error;
  wire[at++] = record->error_code;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->filler_6[i]; }
  for (size_t i = 0; i < 80; i++) { wire[at++] = record->error_text[i]; }

  return at;
}

/* Error Message off the wire: 88 bytes from at, returning where the next byte lies */
static size_t decode_error_message(ErrorMessage *record, const uint8_t *wire, size_t at) {
  record->message_type_in_error = wire[at++];
  record->error_code = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->filler_6[i] = wire[at++]; }
  for (size_t i = 0; i < 80; i++) { record->error_text[i] = wire[at++]; }

  return at;
}

/* every field of Error Message lies on the wire at its own offset */
static void lies_error_message(const ErrorMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_type_in_error);
  assert(wire[at + 1] == record->error_code);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->filler_6[i]); }
  for (size_t i = 0; i < 80; i++) { assert(wire[at + 8 + i] == record->error_text[i]); }
}

/* what was read of Error Message is what was written, byte for byte */
static void equal_error_message(const ErrorMessage *read, const ErrorMessage *written) {
  assert(read->message_type_in_error == written->message_type_in_error);
  assert(read->error_code == written->error_code);
  for (size_t i = 0; i < 6; i++) { assert(read->filler_6[i] == written->filler_6[i]); }
  for (size_t i = 0; i < 80; i++) { assert(read->error_text[i] == written->error_text[i]); }
}

/* Error Message: written and read back, then read and written back */
static void check_error_message(void) {
  ErrorMessage sent;
  ErrorMessage got;
  uint8_t wire[88];
  uint8_t again[88];

  any_error_message(&sent);
  assert(encode_error_message(&sent, wire, 0) == 88);
  lies_error_message(&sent, wire, 0);
  assert(decode_error_message(&got, wire, 0) == 88);
  equal_error_message(&got, &sent);

  for (size_t i = 0; i < 88; i++) { wire[i] = arbitrary(); }
  assert(decode_error_message(&got, wire, 0) == 88);
  assert(encode_error_message(&got, again, 0) == 88);
  for (size_t i = 0; i < 88; i++) { assert(again[i] == wire[i]); }
}

/* ---- Non Flex Option Instrument Message: 56 bytes ---------------------------- */

/* Non-FLEX Option Instrument */
typedef struct {
  uint8_t product_id[4];                /* bytes 0 to 3 */
  uint8_t unique_group_id[2];           /* bytes 4 to 5 */
  uint8_t group[2];                     /* bytes 6 to 7 */
  uint8_t instrument_id[4];             /* bytes 8 to 11 */
  uint8_t root_symbol[6];               /* bytes 12 to 17 */
  uint8_t expiration_year[2];           /* bytes 18 to 19 */
  uint8_t expiration_month;             /* byte 20 */
  uint8_t expiration_day;               /* byte 21 */
  uint8_t call_put_code;                /* byte 22 */
  uint8_t option_type;                  /* byte 23 */
  uint8_t strike_price[8];              /* bytes 24 to 31 */
  uint8_t underlying_symbol[10];        /* bytes 32 to 41 */
  uint8_t tick_increment_indicator[2];  /* bytes 42 to 43 */
  uint8_t posting_action;               /* byte 44 */
  uint8_t filler_11[11];                /* bytes 45 to 55 */
} NonFlexOptionInstrumentMessage;

/* any Non Flex Option Instrument Message at all: every byte one the checker chooses */
static void any_non_flex_option_instrument_message(NonFlexOptionInstrumentMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->unique_group_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->group[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->root_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expiration_year[i] = arbitrary(); }
  record->expiration_month = arbitrary();
  record->expiration_day = arbitrary();
  record->call_put_code = arbitrary();
  record->option_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->underlying_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tick_increment_indicator[i] = arbitrary(); }
  record->posting_action = arbitrary();
  for (size_t i = 0; i < 11; i++) { record->filler_11[i] = arbitrary(); }
}

/* Non Flex Option Instrument Message to the wire: 56 bytes from at, returning where the next byte goes */
static size_t encode_non_flex_option_instrument_message(const NonFlexOptionInstrumentMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->unique_group_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->group[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->root_symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expiration_year[i]; }
  wire[at++] = record->expiration_month;
  wire[at++] = record->expiration_day;
  wire[at++] = record->call_put_code;
  wire[at++] = record->option_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->underlying_symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tick_increment_indicator[i]; }
  wire[at++] = record->posting_action;
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->filler_11[i]; }

  return at;
}

/* Non Flex Option Instrument Message off the wire: 56 bytes from at, returning where the next byte lies */
static size_t decode_non_flex_option_instrument_message(NonFlexOptionInstrumentMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->unique_group_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->group[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->root_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expiration_year[i] = wire[at++]; }
  record->expiration_month = wire[at++];
  record->expiration_day = wire[at++];
  record->call_put_code = wire[at++];
  record->option_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->underlying_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tick_increment_indicator[i] = wire[at++]; }
  record->posting_action = wire[at++];
  for (size_t i = 0; i < 11; i++) { record->filler_11[i] = wire[at++]; }

  return at;
}

/* every field of Non Flex Option Instrument Message lies on the wire at its own offset */
static void lies_non_flex_option_instrument_message(const NonFlexOptionInstrumentMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->unique_group_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->group[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 12 + i] == record->root_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->expiration_year[i]); }
  assert(wire[at + 20] == record->expiration_month);
  assert(wire[at + 21] == record->expiration_day);
  assert(wire[at + 22] == record->call_put_code);
  assert(wire[at + 23] == record->option_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 32 + i] == record->underlying_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 42 + i] == record->tick_increment_indicator[i]); }
  assert(wire[at + 44] == record->posting_action);
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 45 + i] == record->filler_11[i]); }
}

/* what was read of Non Flex Option Instrument Message is what was written, byte for byte */
static void equal_non_flex_option_instrument_message(const NonFlexOptionInstrumentMessage *read, const NonFlexOptionInstrumentMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->unique_group_id[i] == written->unique_group_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->group[i] == written->group[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->root_symbol[i] == written->root_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expiration_year[i] == written->expiration_year[i]); }
  assert(read->expiration_month == written->expiration_month);
  assert(read->expiration_day == written->expiration_day);
  assert(read->call_put_code == written->call_put_code);
  assert(read->option_type == written->option_type);
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->underlying_symbol[i] == written->underlying_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tick_increment_indicator[i] == written->tick_increment_indicator[i]); }
  assert(read->posting_action == written->posting_action);
  for (size_t i = 0; i < 11; i++) { assert(read->filler_11[i] == written->filler_11[i]); }
}

/* Non Flex Option Instrument Message: written and read back, then read and written back */
static void check_non_flex_option_instrument_message(void) {
  NonFlexOptionInstrumentMessage sent;
  NonFlexOptionInstrumentMessage got;
  uint8_t wire[56];
  uint8_t again[56];

  any_non_flex_option_instrument_message(&sent);
  assert(encode_non_flex_option_instrument_message(&sent, wire, 0) == 56);
  lies_non_flex_option_instrument_message(&sent, wire, 0);
  assert(decode_non_flex_option_instrument_message(&got, wire, 0) == 56);
  equal_non_flex_option_instrument_message(&got, &sent);

  for (size_t i = 0; i < 56; i++) { wire[i] = arbitrary(); }
  assert(decode_non_flex_option_instrument_message(&got, wire, 0) == 56);
  assert(encode_non_flex_option_instrument_message(&got, again, 0) == 56);
  for (size_t i = 0; i < 56; i++) { assert(again[i] == wire[i]); }
}

/* ---- Flex Option Instrument Message: 56 bytes -------------------------------- */

/* FLEX Option Instrument */
typedef struct {
  uint8_t product_id[4];                /* bytes 0 to 3 */
  uint8_t unique_group_id[2];           /* bytes 4 to 5 */
  uint8_t group[2];                     /* bytes 6 to 7 */
  uint8_t instrument_id[4];             /* bytes 8 to 11 */
  uint8_t root_symbol[6];               /* bytes 12 to 17 */
  uint8_t expiration_year[2];           /* bytes 18 to 19 */
  uint8_t expiration_month;             /* byte 20 */
  uint8_t expiration_day;               /* byte 21 */
  uint8_t call_put_code;                /* byte 22 */
  uint8_t option_type;                  /* byte 23 */
  uint8_t strike_price[8];              /* bytes 24 to 31 */
  uint8_t underlying_symbol[10];        /* bytes 32 to 41 */
  uint8_t tick_increment_indicator[2];  /* bytes 42 to 43 */
  uint8_t posting_action;               /* byte 44 */
  uint8_t filler_11[11];                /* bytes 45 to 55 */
} FlexOptionInstrumentMessage;

/* any Flex Option Instrument Message at all: every byte one the checker chooses */
static void any_flex_option_instrument_message(FlexOptionInstrumentMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->unique_group_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->group[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->root_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expiration_year[i] = arbitrary(); }
  record->expiration_month = arbitrary();
  record->expiration_day = arbitrary();
  record->call_put_code = arbitrary();
  record->option_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->underlying_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tick_increment_indicator[i] = arbitrary(); }
  record->posting_action = arbitrary();
  for (size_t i = 0; i < 11; i++) { record->filler_11[i] = arbitrary(); }
}

/* Flex Option Instrument Message to the wire: 56 bytes from at, returning where the next byte goes */
static size_t encode_flex_option_instrument_message(const FlexOptionInstrumentMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->unique_group_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->group[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->root_symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expiration_year[i]; }
  wire[at++] = record->expiration_month;
  wire[at++] = record->expiration_day;
  wire[at++] = record->call_put_code;
  wire[at++] = record->option_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->underlying_symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tick_increment_indicator[i]; }
  wire[at++] = record->posting_action;
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->filler_11[i]; }

  return at;
}

/* Flex Option Instrument Message off the wire: 56 bytes from at, returning where the next byte lies */
static size_t decode_flex_option_instrument_message(FlexOptionInstrumentMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->unique_group_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->group[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->root_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expiration_year[i] = wire[at++]; }
  record->expiration_month = wire[at++];
  record->expiration_day = wire[at++];
  record->call_put_code = wire[at++];
  record->option_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->underlying_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tick_increment_indicator[i] = wire[at++]; }
  record->posting_action = wire[at++];
  for (size_t i = 0; i < 11; i++) { record->filler_11[i] = wire[at++]; }

  return at;
}

/* every field of Flex Option Instrument Message lies on the wire at its own offset */
static void lies_flex_option_instrument_message(const FlexOptionInstrumentMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->unique_group_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->group[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 12 + i] == record->root_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->expiration_year[i]); }
  assert(wire[at + 20] == record->expiration_month);
  assert(wire[at + 21] == record->expiration_day);
  assert(wire[at + 22] == record->call_put_code);
  assert(wire[at + 23] == record->option_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 32 + i] == record->underlying_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 42 + i] == record->tick_increment_indicator[i]); }
  assert(wire[at + 44] == record->posting_action);
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 45 + i] == record->filler_11[i]); }
}

/* what was read of Flex Option Instrument Message is what was written, byte for byte */
static void equal_flex_option_instrument_message(const FlexOptionInstrumentMessage *read, const FlexOptionInstrumentMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->unique_group_id[i] == written->unique_group_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->group[i] == written->group[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->root_symbol[i] == written->root_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expiration_year[i] == written->expiration_year[i]); }
  assert(read->expiration_month == written->expiration_month);
  assert(read->expiration_day == written->expiration_day);
  assert(read->call_put_code == written->call_put_code);
  assert(read->option_type == written->option_type);
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->underlying_symbol[i] == written->underlying_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tick_increment_indicator[i] == written->tick_increment_indicator[i]); }
  assert(read->posting_action == written->posting_action);
  for (size_t i = 0; i < 11; i++) { assert(read->filler_11[i] == written->filler_11[i]); }
}

/* Flex Option Instrument Message: written and read back, then read and written back */
static void check_flex_option_instrument_message(void) {
  FlexOptionInstrumentMessage sent;
  FlexOptionInstrumentMessage got;
  uint8_t wire[56];
  uint8_t again[56];

  any_flex_option_instrument_message(&sent);
  assert(encode_flex_option_instrument_message(&sent, wire, 0) == 56);
  lies_flex_option_instrument_message(&sent, wire, 0);
  assert(decode_flex_option_instrument_message(&got, wire, 0) == 56);
  equal_flex_option_instrument_message(&got, &sent);

  for (size_t i = 0; i < 56; i++) { wire[i] = arbitrary(); }
  assert(decode_flex_option_instrument_message(&got, wire, 0) == 56);
  assert(encode_flex_option_instrument_message(&got, again, 0) == 56);
  for (size_t i = 0; i < 56; i++) { assert(again[i] == wire[i]); }
}

/* ---- Option Opening Price Message: 48 bytes ---------------------------------- */

/* This message is used to disseminate the Opening Price on an Option instrument. */
typedef struct {
  uint8_t product_id[4];                  /* bytes 0 to 3 */
  uint8_t status;                         /* byte 4 */
  uint8_t opening_price_bit_field;        /* byte 5 */
  uint8_t filler_2[2];                    /* bytes 6 to 7 */
  uint8_t opening_price[8];               /* bytes 8 to 15 */
  uint8_t bid_size_long[4];               /* bytes 16 to 19 */
  uint8_t public_customer_bid_size[4];    /* bytes 20 to 23 */
  uint8_t market_on_opening_bid_size[4];  /* bytes 24 to 27 */
  uint8_t total_number_of_bid_orders[4];  /* bytes 28 to 31 */
  uint8_t ask_size_long[4];               /* bytes 32 to 35 */
  uint8_t public_customer_ask_size[4];    /* bytes 36 to 39 */
  uint8_t market_on_opening_ask_size[4];  /* bytes 40 to 43 */
  uint8_t total_number_of_ask_orders[4];  /* bytes 44 to 47 */
} OptionOpeningPriceMessage;

/* any Option Opening Price Message at all: every byte one the checker chooses */
static void any_option_opening_price_message(OptionOpeningPriceMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  record->status = arbitrary();
  record->opening_price_bit_field = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->opening_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->public_customer_bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_on_opening_bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_number_of_bid_orders[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->public_customer_ask_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_on_opening_ask_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_number_of_ask_orders[i] = arbitrary(); }
}

/* Option Opening Price Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_option_opening_price_message(const OptionOpeningPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  wire[at++] = record->status;
  wire[at++] = record->opening_price_bit_field;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->opening_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->public_customer_bid_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_on_opening_bid_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_number_of_bid_orders[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->public_customer_ask_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_on_opening_ask_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_number_of_ask_orders[i]; }

  return at;
}

/* Option Opening Price Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_option_opening_price_message(OptionOpeningPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  record->status = wire[at++];
  record->opening_price_bit_field = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->opening_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->public_customer_bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_on_opening_bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_number_of_bid_orders[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->public_customer_ask_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_on_opening_ask_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_number_of_ask_orders[i] = wire[at++]; }

  return at;
}

/* every field of Option Opening Price Message lies on the wire at its own offset */
static void lies_option_opening_price_message(const OptionOpeningPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  assert(wire[at + 4] == record->status);
  assert(wire[at + 5] == record->opening_price_bit_field);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->opening_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->bid_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->public_customer_bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->market_on_opening_bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->total_number_of_bid_orders[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->ask_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->public_customer_ask_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->market_on_opening_ask_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->total_number_of_ask_orders[i]); }
}

/* what was read of Option Opening Price Message is what was written, byte for byte */
static void equal_option_opening_price_message(const OptionOpeningPriceMessage *read, const OptionOpeningPriceMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  assert(read->status == written->status);
  assert(read->opening_price_bit_field == written->opening_price_bit_field);
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->opening_price[i] == written->opening_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size_long[i] == written->bid_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->public_customer_bid_size[i] == written->public_customer_bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_on_opening_bid_size[i] == written->market_on_opening_bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_number_of_bid_orders[i] == written->total_number_of_bid_orders[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_size_long[i] == written->ask_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->public_customer_ask_size[i] == written->public_customer_ask_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_on_opening_ask_size[i] == written->market_on_opening_ask_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_number_of_ask_orders[i] == written->total_number_of_ask_orders[i]); }
}

/* Option Opening Price Message: written and read back, then read and written back */
static void check_option_opening_price_message(void) {
  OptionOpeningPriceMessage sent;
  OptionOpeningPriceMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_option_opening_price_message(&sent);
  assert(encode_option_opening_price_message(&sent, wire, 0) == 48);
  lies_option_opening_price_message(&sent, wire, 0);
  assert(decode_option_opening_price_message(&got, wire, 0) == 48);
  equal_option_opening_price_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_option_opening_price_message(&got, wire, 0) == 48);
  assert(encode_option_opening_price_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Option 2 Sided Quote Long Message: 56 bytes ----------------------------- */

/* Option 2-Sided Quote - Long */
typedef struct {
  uint8_t product_id[4];                     /* bytes 0 to 3 */
  uint8_t status;                            /* byte 4 */
  uint8_t quote_indicator_bitfield;          /* byte 5 */
  uint8_t filler_2[2];                       /* bytes 6 to 7 */
  uint8_t bid_price_long[8];                 /* bytes 8 to 15 */
  uint8_t bid_size_long[4];                  /* bytes 16 to 19 */
  uint8_t bid_public_customer_size_long[4];  /* bytes 20 to 23 */
  uint8_t number_of_bid_orders_long[4];      /* bytes 24 to 27 */
  uint8_t filler_4[4];                       /* bytes 28 to 31 */
  uint8_t ask_price_long[8];                 /* bytes 32 to 39 */
  uint8_t ask_size_long[4];                  /* bytes 40 to 43 */
  uint8_t ask_public_customer_size_long[4];  /* bytes 44 to 47 */
  uint8_t number_of_ask_orders_long[4];      /* bytes 48 to 51 */
  uint8_t second_filler_4[4];                /* bytes 52 to 55 */
} Option2SidedQuoteLongMessage;

/* any Option 2 Sided Quote Long Message at all: every byte one the checker chooses */
static void any_option2_sided_quote_long_message(Option2SidedQuoteLongMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  record->status = arbitrary();
  record->quote_indicator_bitfield = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_public_customer_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->number_of_bid_orders_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_public_customer_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->number_of_ask_orders_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->second_filler_4[i] = arbitrary(); }
}

/* Option 2 Sided Quote Long Message to the wire: 56 bytes from at, returning where the next byte goes */
static size_t encode_option2_sided_quote_long_message(const Option2SidedQuoteLongMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  wire[at++] = record->status;
  wire[at++] = record->quote_indicator_bitfield;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_public_customer_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->number_of_bid_orders_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_public_customer_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->number_of_ask_orders_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->second_filler_4[i]; }

  return at;
}

/* Option 2 Sided Quote Long Message off the wire: 56 bytes from at, returning where the next byte lies */
static size_t decode_option2_sided_quote_long_message(Option2SidedQuoteLongMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  record->status = wire[at++];
  record->quote_indicator_bitfield = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_public_customer_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->number_of_bid_orders_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_public_customer_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->number_of_ask_orders_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->second_filler_4[i] = wire[at++]; }

  return at;
}

/* every field of Option 2 Sided Quote Long Message lies on the wire at its own offset */
static void lies_option2_sided_quote_long_message(const Option2SidedQuoteLongMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  assert(wire[at + 4] == record->status);
  assert(wire[at + 5] == record->quote_indicator_bitfield);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->bid_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->bid_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->bid_public_customer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->number_of_bid_orders_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->filler_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->ask_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->ask_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->ask_public_customer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 48 + i] == record->number_of_ask_orders_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->second_filler_4[i]); }
}

/* what was read of Option 2 Sided Quote Long Message is what was written, byte for byte */
static void equal_option2_sided_quote_long_message(const Option2SidedQuoteLongMessage *read, const Option2SidedQuoteLongMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  assert(read->status == written->status);
  assert(read->quote_indicator_bitfield == written->quote_indicator_bitfield);
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_price_long[i] == written->bid_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size_long[i] == written->bid_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_public_customer_size_long[i] == written->bid_public_customer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->number_of_bid_orders_long[i] == written->number_of_bid_orders_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_price_long[i] == written->ask_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_size_long[i] == written->ask_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_public_customer_size_long[i] == written->ask_public_customer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->number_of_ask_orders_long[i] == written->number_of_ask_orders_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->second_filler_4[i] == written->second_filler_4[i]); }
}

/* Option 2 Sided Quote Long Message: written and read back, then read and written back */
static void check_option2_sided_quote_long_message(void) {
  Option2SidedQuoteLongMessage sent;
  Option2SidedQuoteLongMessage got;
  uint8_t wire[56];
  uint8_t again[56];

  any_option2_sided_quote_long_message(&sent);
  assert(encode_option2_sided_quote_long_message(&sent, wire, 0) == 56);
  lies_option2_sided_quote_long_message(&sent, wire, 0);
  assert(decode_option2_sided_quote_long_message(&got, wire, 0) == 56);
  equal_option2_sided_quote_long_message(&got, &sent);

  for (size_t i = 0; i < 56; i++) { wire[i] = arbitrary(); }
  assert(decode_option2_sided_quote_long_message(&got, wire, 0) == 56);
  assert(encode_option2_sided_quote_long_message(&got, again, 0) == 56);
  for (size_t i = 0; i < 56; i++) { assert(again[i] == wire[i]); }
}

/* ---- Complex 2 Sided Quote Long Message: 56 bytes ---------------------------- */

/* Complex 2-Sided Quote - Long */
typedef struct {
  uint8_t product_id[4];                     /* bytes 0 to 3 */
  uint8_t status;                            /* byte 4 */
  uint8_t quote_indicator_bitfield;          /* byte 5 */
  uint8_t filler_2[2];                       /* bytes 6 to 7 */
  uint8_t bid_price_long[8];                 /* bytes 8 to 15 */
  uint8_t bid_size_long[4];                  /* bytes 16 to 19 */
  uint8_t bid_public_customer_size_long[4];  /* bytes 20 to 23 */
  uint8_t number_of_bid_orders_long[4];      /* bytes 24 to 27 */
  uint8_t filler_4[4];                       /* bytes 28 to 31 */
  uint8_t ask_price_long[8];                 /* bytes 32 to 39 */
  uint8_t ask_size_long[4];                  /* bytes 40 to 43 */
  uint8_t ask_public_customer_size_long[4];  /* bytes 44 to 47 */
  uint8_t number_of_ask_orders_long[4];      /* bytes 48 to 51 */
  uint8_t second_filler_4[4];                /* bytes 52 to 55 */
} Complex2SidedQuoteLongMessage;

/* any Complex 2 Sided Quote Long Message at all: every byte one the checker chooses */
static void any_complex2_sided_quote_long_message(Complex2SidedQuoteLongMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  record->status = arbitrary();
  record->quote_indicator_bitfield = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_public_customer_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->number_of_bid_orders_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_public_customer_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->number_of_ask_orders_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->second_filler_4[i] = arbitrary(); }
}

/* Complex 2 Sided Quote Long Message to the wire: 56 bytes from at, returning where the next byte goes */
static size_t encode_complex2_sided_quote_long_message(const Complex2SidedQuoteLongMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  wire[at++] = record->status;
  wire[at++] = record->quote_indicator_bitfield;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_public_customer_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->number_of_bid_orders_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_public_customer_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->number_of_ask_orders_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->second_filler_4[i]; }

  return at;
}

/* Complex 2 Sided Quote Long Message off the wire: 56 bytes from at, returning where the next byte lies */
static size_t decode_complex2_sided_quote_long_message(Complex2SidedQuoteLongMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  record->status = wire[at++];
  record->quote_indicator_bitfield = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_public_customer_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->number_of_bid_orders_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_public_customer_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->number_of_ask_orders_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->second_filler_4[i] = wire[at++]; }

  return at;
}

/* every field of Complex 2 Sided Quote Long Message lies on the wire at its own offset */
static void lies_complex2_sided_quote_long_message(const Complex2SidedQuoteLongMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  assert(wire[at + 4] == record->status);
  assert(wire[at + 5] == record->quote_indicator_bitfield);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->bid_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->bid_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->bid_public_customer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->number_of_bid_orders_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->filler_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->ask_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->ask_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->ask_public_customer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 48 + i] == record->number_of_ask_orders_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->second_filler_4[i]); }
}

/* what was read of Complex 2 Sided Quote Long Message is what was written, byte for byte */
static void equal_complex2_sided_quote_long_message(const Complex2SidedQuoteLongMessage *read, const Complex2SidedQuoteLongMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  assert(read->status == written->status);
  assert(read->quote_indicator_bitfield == written->quote_indicator_bitfield);
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_price_long[i] == written->bid_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size_long[i] == written->bid_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_public_customer_size_long[i] == written->bid_public_customer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->number_of_bid_orders_long[i] == written->number_of_bid_orders_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_price_long[i] == written->ask_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_size_long[i] == written->ask_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_public_customer_size_long[i] == written->ask_public_customer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->number_of_ask_orders_long[i] == written->number_of_ask_orders_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->second_filler_4[i] == written->second_filler_4[i]); }
}

/* Complex 2 Sided Quote Long Message: written and read back, then read and written back */
static void check_complex2_sided_quote_long_message(void) {
  Complex2SidedQuoteLongMessage sent;
  Complex2SidedQuoteLongMessage got;
  uint8_t wire[56];
  uint8_t again[56];

  any_complex2_sided_quote_long_message(&sent);
  assert(encode_complex2_sided_quote_long_message(&sent, wire, 0) == 56);
  lies_complex2_sided_quote_long_message(&sent, wire, 0);
  assert(decode_complex2_sided_quote_long_message(&got, wire, 0) == 56);
  equal_complex2_sided_quote_long_message(&got, &sent);

  for (size_t i = 0; i < 56; i++) { wire[i] = arbitrary(); }
  assert(decode_complex2_sided_quote_long_message(&got, wire, 0) == 56);
  assert(encode_complex2_sided_quote_long_message(&got, again, 0) == 56);
  for (size_t i = 0; i < 56; i++) { assert(again[i] == wire[i]); }
}

/* ---- Option 2 Sided Quote Short Message: 24 bytes ---------------------------- */

/* Option 2-Sided Quote - Short */
typedef struct {
  uint8_t product_id[4];                      /* bytes 0 to 3 */
  uint8_t status;                             /* byte 4 */
  uint8_t quote_indicator_bitfield;           /* byte 5 */
  uint8_t filler_2[2];                        /* bytes 6 to 7 */
  uint8_t bid_price_short[2];                 /* bytes 8 to 9 */
  uint8_t bid_size_short[2];                  /* bytes 10 to 11 */
  uint8_t bid_public_customer_size_short[2];  /* bytes 12 to 13 */
  uint8_t number_of_bid_orders_short[2];      /* bytes 14 to 15 */
  uint8_t ask_price_short[2];                 /* bytes 16 to 17 */
  uint8_t ask_size_short[2];                  /* bytes 18 to 19 */
  uint8_t ask_public_customer_size_short[2];  /* bytes 20 to 21 */
  uint8_t number_of_ask_orders_short[2];      /* bytes 22 to 23 */
} Option2SidedQuoteShortMessage;

/* any Option 2 Sided Quote Short Message at all: every byte one the checker chooses */
static void any_option2_sided_quote_short_message(Option2SidedQuoteShortMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  record->status = arbitrary();
  record->quote_indicator_bitfield = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->bid_price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->bid_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->bid_public_customer_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->number_of_bid_orders_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ask_price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ask_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ask_public_customer_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->number_of_ask_orders_short[i] = arbitrary(); }
}

/* Option 2 Sided Quote Short Message to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_option2_sided_quote_short_message(const Option2SidedQuoteShortMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  wire[at++] = record->status;
  wire[at++] = record->quote_indicator_bitfield;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->bid_price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->bid_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->bid_public_customer_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->number_of_bid_orders_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ask_price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ask_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ask_public_customer_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->number_of_ask_orders_short[i]; }

  return at;
}

/* Option 2 Sided Quote Short Message off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_option2_sided_quote_short_message(Option2SidedQuoteShortMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  record->status = wire[at++];
  record->quote_indicator_bitfield = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->bid_price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->bid_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->bid_public_customer_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->number_of_bid_orders_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ask_price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ask_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ask_public_customer_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->number_of_ask_orders_short[i] = wire[at++]; }

  return at;
}

/* every field of Option 2 Sided Quote Short Message lies on the wire at its own offset */
static void lies_option2_sided_quote_short_message(const Option2SidedQuoteShortMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  assert(wire[at + 4] == record->status);
  assert(wire[at + 5] == record->quote_indicator_bitfield);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->filler_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->bid_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->bid_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->bid_public_customer_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->number_of_bid_orders_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->ask_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->ask_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->ask_public_customer_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 22 + i] == record->number_of_ask_orders_short[i]); }
}

/* what was read of Option 2 Sided Quote Short Message is what was written, byte for byte */
static void equal_option2_sided_quote_short_message(const Option2SidedQuoteShortMessage *read, const Option2SidedQuoteShortMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  assert(read->status == written->status);
  assert(read->quote_indicator_bitfield == written->quote_indicator_bitfield);
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->bid_price_short[i] == written->bid_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->bid_size_short[i] == written->bid_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->bid_public_customer_size_short[i] == written->bid_public_customer_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->number_of_bid_orders_short[i] == written->number_of_bid_orders_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ask_price_short[i] == written->ask_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ask_size_short[i] == written->ask_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ask_public_customer_size_short[i] == written->ask_public_customer_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->number_of_ask_orders_short[i] == written->number_of_ask_orders_short[i]); }
}

/* Option 2 Sided Quote Short Message: written and read back, then read and written back */
static void check_option2_sided_quote_short_message(void) {
  Option2SidedQuoteShortMessage sent;
  Option2SidedQuoteShortMessage got;
  uint8_t wire[24];
  uint8_t again[24];

  any_option2_sided_quote_short_message(&sent);
  assert(encode_option2_sided_quote_short_message(&sent, wire, 0) == 24);
  lies_option2_sided_quote_short_message(&sent, wire, 0);
  assert(decode_option2_sided_quote_short_message(&got, wire, 0) == 24);
  equal_option2_sided_quote_short_message(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_option2_sided_quote_short_message(&got, wire, 0) == 24);
  assert(encode_option2_sided_quote_short_message(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Option 1 Sided Quote Long Message: 32 bytes ----------------------------- */

/* Option 1-Sided Quote Long */
typedef struct {
  uint8_t product_id[4];             /* bytes 0 to 3 */
  uint8_t status;                    /* byte 4 */
  uint8_t quote_indicator_bitfield;  /* byte 5 */
  uint8_t filler_1;                  /* byte 6 */
  uint8_t side;                      /* byte 7 */
  uint8_t price_long[8];             /* bytes 8 to 15 */
  uint8_t size_long[4];              /* bytes 16 to 19 */
  uint8_t customer_size_long[4];     /* bytes 20 to 23 */
  uint8_t number_of_orders_long[4];  /* bytes 24 to 27 */
  uint8_t filler_4[4];               /* bytes 28 to 31 */
} Option1SidedQuoteLongMessage;

/* any Option 1 Sided Quote Long Message at all: every byte one the checker chooses */
static void any_option1_sided_quote_long_message(Option1SidedQuoteLongMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  record->status = arbitrary();
  record->quote_indicator_bitfield = arbitrary();
  record->filler_1 = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->customer_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->number_of_orders_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
}

/* Option 1 Sided Quote Long Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_option1_sided_quote_long_message(const Option1SidedQuoteLongMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  wire[at++] = record->status;
  wire[at++] = record->quote_indicator_bitfield;
  wire[at++] = record->filler_1;
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->customer_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->number_of_orders_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }

  return at;
}

/* Option 1 Sided Quote Long Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_option1_sided_quote_long_message(Option1SidedQuoteLongMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  record->status = wire[at++];
  record->quote_indicator_bitfield = wire[at++];
  record->filler_1 = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->customer_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->number_of_orders_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }

  return at;
}

/* every field of Option 1 Sided Quote Long Message lies on the wire at its own offset */
static void lies_option1_sided_quote_long_message(const Option1SidedQuoteLongMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  assert(wire[at + 4] == record->status);
  assert(wire[at + 5] == record->quote_indicator_bitfield);
  assert(wire[at + 6] == record->filler_1);
  assert(wire[at + 7] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->customer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->number_of_orders_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->filler_4[i]); }
}

/* what was read of Option 1 Sided Quote Long Message is what was written, byte for byte */
static void equal_option1_sided_quote_long_message(const Option1SidedQuoteLongMessage *read, const Option1SidedQuoteLongMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  assert(read->status == written->status);
  assert(read->quote_indicator_bitfield == written->quote_indicator_bitfield);
  assert(read->filler_1 == written->filler_1);
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->price_long[i] == written->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size_long[i] == written->size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->customer_size_long[i] == written->customer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->number_of_orders_long[i] == written->number_of_orders_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
}

/* Option 1 Sided Quote Long Message: written and read back, then read and written back */
static void check_option1_sided_quote_long_message(void) {
  Option1SidedQuoteLongMessage sent;
  Option1SidedQuoteLongMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_option1_sided_quote_long_message(&sent);
  assert(encode_option1_sided_quote_long_message(&sent, wire, 0) == 32);
  lies_option1_sided_quote_long_message(&sent, wire, 0);
  assert(decode_option1_sided_quote_long_message(&got, wire, 0) == 32);
  equal_option1_sided_quote_long_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_option1_sided_quote_long_message(&got, wire, 0) == 32);
  assert(encode_option1_sided_quote_long_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Complex 1 Sided Quote Long Message: 32 bytes ---------------------------- */

/* Complex 1-Sided Quote Long */
typedef struct {
  uint8_t product_id[4];             /* bytes 0 to 3 */
  uint8_t status;                    /* byte 4 */
  uint8_t quote_indicator_bitfield;  /* byte 5 */
  uint8_t filler_1;                  /* byte 6 */
  uint8_t side;                      /* byte 7 */
  uint8_t price_long[8];             /* bytes 8 to 15 */
  uint8_t size_long[4];              /* bytes 16 to 19 */
  uint8_t customer_size_long[4];     /* bytes 20 to 23 */
  uint8_t number_of_orders_long[4];  /* bytes 24 to 27 */
  uint8_t filler_4[4];               /* bytes 28 to 31 */
} Complex1SidedQuoteLongMessage;

/* any Complex 1 Sided Quote Long Message at all: every byte one the checker chooses */
static void any_complex1_sided_quote_long_message(Complex1SidedQuoteLongMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  record->status = arbitrary();
  record->quote_indicator_bitfield = arbitrary();
  record->filler_1 = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->customer_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->number_of_orders_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
}

/* Complex 1 Sided Quote Long Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_complex1_sided_quote_long_message(const Complex1SidedQuoteLongMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  wire[at++] = record->status;
  wire[at++] = record->quote_indicator_bitfield;
  wire[at++] = record->filler_1;
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->customer_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->number_of_orders_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }

  return at;
}

/* Complex 1 Sided Quote Long Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_complex1_sided_quote_long_message(Complex1SidedQuoteLongMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  record->status = wire[at++];
  record->quote_indicator_bitfield = wire[at++];
  record->filler_1 = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->customer_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->number_of_orders_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }

  return at;
}

/* every field of Complex 1 Sided Quote Long Message lies on the wire at its own offset */
static void lies_complex1_sided_quote_long_message(const Complex1SidedQuoteLongMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  assert(wire[at + 4] == record->status);
  assert(wire[at + 5] == record->quote_indicator_bitfield);
  assert(wire[at + 6] == record->filler_1);
  assert(wire[at + 7] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->customer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->number_of_orders_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->filler_4[i]); }
}

/* what was read of Complex 1 Sided Quote Long Message is what was written, byte for byte */
static void equal_complex1_sided_quote_long_message(const Complex1SidedQuoteLongMessage *read, const Complex1SidedQuoteLongMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  assert(read->status == written->status);
  assert(read->quote_indicator_bitfield == written->quote_indicator_bitfield);
  assert(read->filler_1 == written->filler_1);
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->price_long[i] == written->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size_long[i] == written->size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->customer_size_long[i] == written->customer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->number_of_orders_long[i] == written->number_of_orders_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
}

/* Complex 1 Sided Quote Long Message: written and read back, then read and written back */
static void check_complex1_sided_quote_long_message(void) {
  Complex1SidedQuoteLongMessage sent;
  Complex1SidedQuoteLongMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_complex1_sided_quote_long_message(&sent);
  assert(encode_complex1_sided_quote_long_message(&sent, wire, 0) == 32);
  lies_complex1_sided_quote_long_message(&sent, wire, 0);
  assert(decode_complex1_sided_quote_long_message(&got, wire, 0) == 32);
  equal_complex1_sided_quote_long_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_complex1_sided_quote_long_message(&got, wire, 0) == 32);
  assert(encode_complex1_sided_quote_long_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Option 1 Sided Quote Short Message: 16 bytes ---------------------------- */

/* Option 1-Sided Quote Short */
typedef struct {
  uint8_t product_id[4];              /* bytes 0 to 3 */
  uint8_t status;                     /* byte 4 */
  uint8_t quote_indicator_bitfield;   /* byte 5 */
  uint8_t filler_1;                   /* byte 6 */
  uint8_t side;                       /* byte 7 */
  uint8_t price_short[2];             /* bytes 8 to 9 */
  uint8_t size_short[2];              /* bytes 10 to 11 */
  uint8_t customer_size_short[2];     /* bytes 12 to 13 */
  uint8_t number_of_orders_short[2];  /* bytes 14 to 15 */
} Option1SidedQuoteShortMessage;

/* any Option 1 Sided Quote Short Message at all: every byte one the checker chooses */
static void any_option1_sided_quote_short_message(Option1SidedQuoteShortMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  record->status = arbitrary();
  record->quote_indicator_bitfield = arbitrary();
  record->filler_1 = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->customer_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->number_of_orders_short[i] = arbitrary(); }
}

/* Option 1 Sided Quote Short Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_option1_sided_quote_short_message(const Option1SidedQuoteShortMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  wire[at++] = record->status;
  wire[at++] = record->quote_indicator_bitfield;
  wire[at++] = record->filler_1;
  wire[at++] = record->side;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->customer_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->number_of_orders_short[i]; }

  return at;
}

/* Option 1 Sided Quote Short Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_option1_sided_quote_short_message(Option1SidedQuoteShortMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  record->status = wire[at++];
  record->quote_indicator_bitfield = wire[at++];
  record->filler_1 = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->customer_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->number_of_orders_short[i] = wire[at++]; }

  return at;
}

/* every field of Option 1 Sided Quote Short Message lies on the wire at its own offset */
static void lies_option1_sided_quote_short_message(const Option1SidedQuoteShortMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  assert(wire[at + 4] == record->status);
  assert(wire[at + 5] == record->quote_indicator_bitfield);
  assert(wire[at + 6] == record->filler_1);
  assert(wire[at + 7] == record->side);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->customer_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->number_of_orders_short[i]); }
}

/* what was read of Option 1 Sided Quote Short Message is what was written, byte for byte */
static void equal_option1_sided_quote_short_message(const Option1SidedQuoteShortMessage *read, const Option1SidedQuoteShortMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  assert(read->status == written->status);
  assert(read->quote_indicator_bitfield == written->quote_indicator_bitfield);
  assert(read->filler_1 == written->filler_1);
  assert(read->side == written->side);
  for (size_t i = 0; i < 2; i++) { assert(read->price_short[i] == written->price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->size_short[i] == written->size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->customer_size_short[i] == written->customer_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->number_of_orders_short[i] == written->number_of_orders_short[i]); }
}

/* Option 1 Sided Quote Short Message: written and read back, then read and written back */
static void check_option1_sided_quote_short_message(void) {
  Option1SidedQuoteShortMessage sent;
  Option1SidedQuoteShortMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_option1_sided_quote_short_message(&sent);
  assert(encode_option1_sided_quote_short_message(&sent, wire, 0) == 16);
  lies_option1_sided_quote_short_message(&sent, wire, 0);
  assert(decode_option1_sided_quote_short_message(&got, wire, 0) == 16);
  equal_option1_sided_quote_short_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_option1_sided_quote_short_message(&got, wire, 0) == 16);
  assert(encode_option1_sided_quote_short_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Option Request For Quote Message: 8 bytes ------------------------------- */

/* This message is sent out to Data Recipients to request a quote on a given Product ID. */
typedef struct {
  uint8_t product_id[4];  /* bytes 0 to 3 */
  uint8_t size_long[4];   /* bytes 4 to 7 */
} OptionRequestForQuoteMessage;

/* any Option Request For Quote Message at all: every byte one the checker chooses */
static void any_option_request_for_quote_message(OptionRequestForQuoteMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = arbitrary(); }
}

/* Option Request For Quote Message to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_option_request_for_quote_message(const OptionRequestForQuoteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size_long[i]; }

  return at;
}

/* Option Request For Quote Message off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_option_request_for_quote_message(OptionRequestForQuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = wire[at++]; }

  return at;
}

/* every field of Option Request For Quote Message lies on the wire at its own offset */
static void lies_option_request_for_quote_message(const OptionRequestForQuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->size_long[i]); }
}

/* what was read of Option Request For Quote Message is what was written, byte for byte */
static void equal_option_request_for_quote_message(const OptionRequestForQuoteMessage *read, const OptionRequestForQuoteMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size_long[i] == written->size_long[i]); }
}

/* Option Request For Quote Message: written and read back, then read and written back */
static void check_option_request_for_quote_message(void) {
  OptionRequestForQuoteMessage sent;
  OptionRequestForQuoteMessage got;
  uint8_t wire[8];
  uint8_t again[8];

  any_option_request_for_quote_message(&sent);
  assert(encode_option_request_for_quote_message(&sent, wire, 0) == 8);
  lies_option_request_for_quote_message(&sent, wire, 0);
  assert(decode_option_request_for_quote_message(&got, wire, 0) == 8);
  equal_option_request_for_quote_message(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_option_request_for_quote_message(&got, wire, 0) == 8);
  assert(encode_option_request_for_quote_message(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Option Trade Message: 48 bytes ------------------------------------------ */

/* Option Trade */
typedef struct {
  uint8_t product_id[4];              /* bytes 0 to 3 */
  uint8_t trade_number[4];            /* bytes 4 to 7 */
  uint8_t trade_price[8];             /* bytes 8 to 15 */
  uint8_t trade_volume[4];            /* bytes 16 to 19 */
  uint8_t trade_indicator_opra_code;  /* byte 20 */
  uint8_t customer_indicator;         /* byte 21 */
  uint8_t filler_2[2];                /* bytes 22 to 23 */
  uint8_t match_number[8];            /* bytes 24 to 31 */
  uint8_t auction_id[4];              /* bytes 32 to 35 */
  uint8_t filler_12[12];              /* bytes 36 to 47 */
} OptionTradeMessage;

/* any Option Trade Message at all: every byte one the checker chooses */
static void any_option_trade_message(OptionTradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = arbitrary(); }
  record->trade_indicator_opra_code = arbitrary();
  record->customer_indicator = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->filler_12[i] = arbitrary(); }
}

/* Option Trade Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_option_trade_message(const OptionTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_volume[i]; }
  wire[at++] = record->trade_indicator_opra_code;
  wire[at++] = record->customer_indicator;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->filler_12[i]; }

  return at;
}

/* Option Trade Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_option_trade_message(OptionTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = wire[at++]; }
  record->trade_indicator_opra_code = wire[at++];
  record->customer_indicator = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->filler_12[i] = wire[at++]; }

  return at;
}

/* every field of Option Trade Message lies on the wire at its own offset */
static void lies_option_trade_message(const OptionTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->trade_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->trade_volume[i]); }
  assert(wire[at + 20] == record->trade_indicator_opra_code);
  assert(wire[at + 21] == record->customer_indicator);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 22 + i] == record->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->match_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->auction_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 36 + i] == record->filler_12[i]); }
}

/* what was read of Option Trade Message is what was written, byte for byte */
static void equal_option_trade_message(const OptionTradeMessage *read, const OptionTradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_number[i] == written->trade_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_volume[i] == written->trade_volume[i]); }
  assert(read->trade_indicator_opra_code == written->trade_indicator_opra_code);
  assert(read->customer_indicator == written->customer_indicator);
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_number[i] == written->match_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_id[i] == written->auction_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->filler_12[i] == written->filler_12[i]); }
}

/* Option Trade Message: written and read back, then read and written back */
static void check_option_trade_message(void) {
  OptionTradeMessage sent;
  OptionTradeMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_option_trade_message(&sent);
  assert(encode_option_trade_message(&sent, wire, 0) == 48);
  lies_option_trade_message(&sent, wire, 0);
  assert(decode_option_trade_message(&got, wire, 0) == 48);
  equal_option_trade_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_option_trade_message(&got, wire, 0) == 48);
  assert(encode_option_trade_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Option Trade Cancel Message: 48 bytes ----------------------------------- */

/* Option Trade Cancel */
typedef struct {
  uint8_t product_id[4];              /* bytes 0 to 3 */
  uint8_t trade_number[4];            /* bytes 4 to 7 */
  uint8_t trade_price[8];             /* bytes 8 to 15 */
  uint8_t trade_volume[4];            /* bytes 16 to 19 */
  uint8_t trade_indicator_opra_code;  /* byte 20 */
  uint8_t customer_indicator;         /* byte 21 */
  uint8_t filler_2[2];                /* bytes 22 to 23 */
  uint8_t match_number[8];            /* bytes 24 to 31 */
  uint8_t auction_id[4];              /* bytes 32 to 35 */
  uint8_t filler_12[12];              /* bytes 36 to 47 */
} OptionTradeCancelMessage;

/* any Option Trade Cancel Message at all: every byte one the checker chooses */
static void any_option_trade_cancel_message(OptionTradeCancelMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = arbitrary(); }
  record->trade_indicator_opra_code = arbitrary();
  record->customer_indicator = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->filler_12[i] = arbitrary(); }
}

/* Option Trade Cancel Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_option_trade_cancel_message(const OptionTradeCancelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_volume[i]; }
  wire[at++] = record->trade_indicator_opra_code;
  wire[at++] = record->customer_indicator;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->filler_12[i]; }

  return at;
}

/* Option Trade Cancel Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_option_trade_cancel_message(OptionTradeCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = wire[at++]; }
  record->trade_indicator_opra_code = wire[at++];
  record->customer_indicator = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->filler_12[i] = wire[at++]; }

  return at;
}

/* every field of Option Trade Cancel Message lies on the wire at its own offset */
static void lies_option_trade_cancel_message(const OptionTradeCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->trade_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->trade_volume[i]); }
  assert(wire[at + 20] == record->trade_indicator_opra_code);
  assert(wire[at + 21] == record->customer_indicator);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 22 + i] == record->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->match_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->auction_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 36 + i] == record->filler_12[i]); }
}

/* what was read of Option Trade Cancel Message is what was written, byte for byte */
static void equal_option_trade_cancel_message(const OptionTradeCancelMessage *read, const OptionTradeCancelMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_number[i] == written->trade_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_volume[i] == written->trade_volume[i]); }
  assert(read->trade_indicator_opra_code == written->trade_indicator_opra_code);
  assert(read->customer_indicator == written->customer_indicator);
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_number[i] == written->match_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_id[i] == written->auction_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->filler_12[i] == written->filler_12[i]); }
}

/* Option Trade Cancel Message: written and read back, then read and written back */
static void check_option_trade_cancel_message(void) {
  OptionTradeCancelMessage sent;
  OptionTradeCancelMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_option_trade_cancel_message(&sent);
  assert(encode_option_trade_cancel_message(&sent, wire, 0) == 48);
  lies_option_trade_cancel_message(&sent, wire, 0);
  assert(decode_option_trade_cancel_message(&got, wire, 0) == 48);
  equal_option_trade_cancel_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_option_trade_cancel_message(&got, wire, 0) == 48);
  assert(encode_option_trade_cancel_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Complex Order Trade Message: 48 bytes ----------------------------------- */

/* Complex Order Trade */
typedef struct {
  uint8_t product_id[4];              /* bytes 0 to 3 */
  uint8_t trade_number[4];            /* bytes 4 to 7 */
  uint8_t trade_price[8];             /* bytes 8 to 15 */
  uint8_t trade_volume[4];            /* bytes 16 to 19 */
  uint8_t trade_indicator_opra_code;  /* byte 20 */
  uint8_t customer_indicator;         /* byte 21 */
  uint8_t filler_2[2];                /* bytes 22 to 23 */
  uint8_t match_number[8];            /* bytes 24 to 31 */
  uint8_t auction_id[4];              /* bytes 32 to 35 */
  uint8_t filler_12[12];              /* bytes 36 to 47 */
} ComplexOrderTradeMessage;

/* any Complex Order Trade Message at all: every byte one the checker chooses */
static void any_complex_order_trade_message(ComplexOrderTradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = arbitrary(); }
  record->trade_indicator_opra_code = arbitrary();
  record->customer_indicator = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->filler_12[i] = arbitrary(); }
}

/* Complex Order Trade Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_complex_order_trade_message(const ComplexOrderTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_volume[i]; }
  wire[at++] = record->trade_indicator_opra_code;
  wire[at++] = record->customer_indicator;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->filler_12[i]; }

  return at;
}

/* Complex Order Trade Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_complex_order_trade_message(ComplexOrderTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = wire[at++]; }
  record->trade_indicator_opra_code = wire[at++];
  record->customer_indicator = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->filler_12[i] = wire[at++]; }

  return at;
}

/* every field of Complex Order Trade Message lies on the wire at its own offset */
static void lies_complex_order_trade_message(const ComplexOrderTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->trade_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->trade_volume[i]); }
  assert(wire[at + 20] == record->trade_indicator_opra_code);
  assert(wire[at + 21] == record->customer_indicator);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 22 + i] == record->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->match_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->auction_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 36 + i] == record->filler_12[i]); }
}

/* what was read of Complex Order Trade Message is what was written, byte for byte */
static void equal_complex_order_trade_message(const ComplexOrderTradeMessage *read, const ComplexOrderTradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_number[i] == written->trade_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_volume[i] == written->trade_volume[i]); }
  assert(read->trade_indicator_opra_code == written->trade_indicator_opra_code);
  assert(read->customer_indicator == written->customer_indicator);
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_number[i] == written->match_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_id[i] == written->auction_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->filler_12[i] == written->filler_12[i]); }
}

/* Complex Order Trade Message: written and read back, then read and written back */
static void check_complex_order_trade_message(void) {
  ComplexOrderTradeMessage sent;
  ComplexOrderTradeMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_complex_order_trade_message(&sent);
  assert(encode_complex_order_trade_message(&sent, wire, 0) == 48);
  lies_complex_order_trade_message(&sent, wire, 0);
  assert(decode_complex_order_trade_message(&got, wire, 0) == 48);
  equal_complex_order_trade_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_complex_order_trade_message(&got, wire, 0) == 48);
  assert(encode_complex_order_trade_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Complex Order Trade Cancel Message: 48 bytes ---------------------------- */

/* Complex Order Trade Cancel */
typedef struct {
  uint8_t product_id[4];              /* bytes 0 to 3 */
  uint8_t trade_number[4];            /* bytes 4 to 7 */
  uint8_t trade_price[8];             /* bytes 8 to 15 */
  uint8_t trade_volume[4];            /* bytes 16 to 19 */
  uint8_t trade_indicator_opra_code;  /* byte 20 */
  uint8_t customer_indicator;         /* byte 21 */
  uint8_t filler_2[2];                /* bytes 22 to 23 */
  uint8_t match_number[8];            /* bytes 24 to 31 */
  uint8_t auction_id[4];              /* bytes 32 to 35 */
  uint8_t filler_12[12];              /* bytes 36 to 47 */
} ComplexOrderTradeCancelMessage;

/* any Complex Order Trade Cancel Message at all: every byte one the checker chooses */
static void any_complex_order_trade_cancel_message(ComplexOrderTradeCancelMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = arbitrary(); }
  record->trade_indicator_opra_code = arbitrary();
  record->customer_indicator = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->filler_12[i] = arbitrary(); }
}

/* Complex Order Trade Cancel Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_complex_order_trade_cancel_message(const ComplexOrderTradeCancelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_volume[i]; }
  wire[at++] = record->trade_indicator_opra_code;
  wire[at++] = record->customer_indicator;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->filler_12[i]; }

  return at;
}

/* Complex Order Trade Cancel Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_complex_order_trade_cancel_message(ComplexOrderTradeCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = wire[at++]; }
  record->trade_indicator_opra_code = wire[at++];
  record->customer_indicator = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->filler_12[i] = wire[at++]; }

  return at;
}

/* every field of Complex Order Trade Cancel Message lies on the wire at its own offset */
static void lies_complex_order_trade_cancel_message(const ComplexOrderTradeCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->trade_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->trade_volume[i]); }
  assert(wire[at + 20] == record->trade_indicator_opra_code);
  assert(wire[at + 21] == record->customer_indicator);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 22 + i] == record->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->match_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->auction_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 36 + i] == record->filler_12[i]); }
}

/* what was read of Complex Order Trade Cancel Message is what was written, byte for byte */
static void equal_complex_order_trade_cancel_message(const ComplexOrderTradeCancelMessage *read, const ComplexOrderTradeCancelMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_number[i] == written->trade_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_volume[i] == written->trade_volume[i]); }
  assert(read->trade_indicator_opra_code == written->trade_indicator_opra_code);
  assert(read->customer_indicator == written->customer_indicator);
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_number[i] == written->match_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_id[i] == written->auction_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->filler_12[i] == written->filler_12[i]); }
}

/* Complex Order Trade Cancel Message: written and read back, then read and written back */
static void check_complex_order_trade_cancel_message(void) {
  ComplexOrderTradeCancelMessage sent;
  ComplexOrderTradeCancelMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_complex_order_trade_cancel_message(&sent);
  assert(encode_complex_order_trade_cancel_message(&sent, wire, 0) == 48);
  lies_complex_order_trade_cancel_message(&sent, wire, 0);
  assert(decode_complex_order_trade_cancel_message(&got, wire, 0) == 48);
  equal_complex_order_trade_cancel_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_complex_order_trade_cancel_message(&got, wire, 0) == 48);
  assert(encode_complex_order_trade_cancel_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Option Auction Message: 48 bytes ---------------------------------------- */

/* Option Auction */
typedef struct {
  uint8_t product_id[4];              /* bytes 0 to 3 */
  uint8_t auction_id_or_order_id[4];  /* bytes 4 to 7 */
  uint8_t type;                       /* byte 8 */
  uint8_t auction_status;             /* byte 9 */
  uint8_t filler_5[5];                /* bytes 10 to 14 */
  uint8_t side;                       /* byte 15 */
  uint8_t price_long[8];              /* bytes 16 to 23 */
  uint8_t size_long[4];               /* bytes 24 to 27 */
  uint8_t customer_indicator;         /* byte 28 */
  uint8_t filler_9[9];                /* bytes 29 to 37 */
  uint8_t firm_id[2];                 /* bytes 38 to 39 */
  uint8_t end_time[8];                /* bytes 40 to 47 */
} OptionAuctionMessage;

/* any Option Auction Message at all: every byte one the checker chooses */
static void any_option_auction_message(OptionAuctionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_id_or_order_id[i] = arbitrary(); }
  record->type = arbitrary();
  record->auction_status = arbitrary();
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = arbitrary(); }
  record->customer_indicator = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->filler_9[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->end_time[i] = arbitrary(); }
}

/* Option Auction Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_option_auction_message(const OptionAuctionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_id_or_order_id[i]; }
  wire[at++] = record->type;
  wire[at++] = record->auction_status;
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->filler_5[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size_long[i]; }
  wire[at++] = record->customer_indicator;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->filler_9[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->end_time[i]; }

  return at;
}

/* Option Auction Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_option_auction_message(OptionAuctionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_id_or_order_id[i] = wire[at++]; }
  record->type = wire[at++];
  record->auction_status = wire[at++];
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = wire[at++]; }
  record->customer_indicator = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->filler_9[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->end_time[i] = wire[at++]; }

  return at;
}

/* every field of Option Auction Message lies on the wire at its own offset */
static void lies_option_auction_message(const OptionAuctionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->auction_id_or_order_id[i]); }
  assert(wire[at + 8] == record->type);
  assert(wire[at + 9] == record->auction_status);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 10 + i] == record->filler_5[i]); }
  assert(wire[at + 15] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->size_long[i]); }
  assert(wire[at + 28] == record->customer_indicator);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 29 + i] == record->filler_9[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->end_time[i]); }
}

/* what was read of Option Auction Message is what was written, byte for byte */
static void equal_option_auction_message(const OptionAuctionMessage *read, const OptionAuctionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_id_or_order_id[i] == written->auction_id_or_order_id[i]); }
  assert(read->type == written->type);
  assert(read->auction_status == written->auction_status);
  for (size_t i = 0; i < 5; i++) { assert(read->filler_5[i] == written->filler_5[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->price_long[i] == written->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size_long[i] == written->size_long[i]); }
  assert(read->customer_indicator == written->customer_indicator);
  for (size_t i = 0; i < 9; i++) { assert(read->filler_9[i] == written->filler_9[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->end_time[i] == written->end_time[i]); }
}

/* Option Auction Message: written and read back, then read and written back */
static void check_option_auction_message(void) {
  OptionAuctionMessage sent;
  OptionAuctionMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_option_auction_message(&sent);
  assert(encode_option_auction_message(&sent, wire, 0) == 48);
  lies_option_auction_message(&sent, wire, 0);
  assert(decode_option_auction_message(&got, wire, 0) == 48);
  equal_option_auction_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_option_auction_message(&got, wire, 0) == 48);
  assert(encode_option_auction_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Option Exposition Message: 48 bytes ------------------------------------- */

/* Option Exposition */
typedef struct {
  uint8_t product_id[4];              /* bytes 0 to 3 */
  uint8_t auction_id_or_order_id[4];  /* bytes 4 to 7 */
  uint8_t type;                       /* byte 8 */
  uint8_t auction_status;             /* byte 9 */
  uint8_t filler_5[5];                /* bytes 10 to 14 */
  uint8_t side;                       /* byte 15 */
  uint8_t price_long[8];              /* bytes 16 to 23 */
  uint8_t size_long[4];               /* bytes 24 to 27 */
  uint8_t customer_indicator;         /* byte 28 */
  uint8_t filler_9[9];                /* bytes 29 to 37 */
  uint8_t firm_id[2];                 /* bytes 38 to 39 */
  uint8_t end_time[8];                /* bytes 40 to 47 */
} OptionExpositionMessage;

/* any Option Exposition Message at all: every byte one the checker chooses */
static void any_option_exposition_message(OptionExpositionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_id_or_order_id[i] = arbitrary(); }
  record->type = arbitrary();
  record->auction_status = arbitrary();
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = arbitrary(); }
  record->customer_indicator = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->filler_9[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->end_time[i] = arbitrary(); }
}

/* Option Exposition Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_option_exposition_message(const OptionExpositionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_id_or_order_id[i]; }
  wire[at++] = record->type;
  wire[at++] = record->auction_status;
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->filler_5[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size_long[i]; }
  wire[at++] = record->customer_indicator;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->filler_9[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->end_time[i]; }

  return at;
}

/* Option Exposition Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_option_exposition_message(OptionExpositionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_id_or_order_id[i] = wire[at++]; }
  record->type = wire[at++];
  record->auction_status = wire[at++];
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = wire[at++]; }
  record->customer_indicator = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->filler_9[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->end_time[i] = wire[at++]; }

  return at;
}

/* every field of Option Exposition Message lies on the wire at its own offset */
static void lies_option_exposition_message(const OptionExpositionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->auction_id_or_order_id[i]); }
  assert(wire[at + 8] == record->type);
  assert(wire[at + 9] == record->auction_status);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 10 + i] == record->filler_5[i]); }
  assert(wire[at + 15] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->size_long[i]); }
  assert(wire[at + 28] == record->customer_indicator);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 29 + i] == record->filler_9[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->end_time[i]); }
}

/* what was read of Option Exposition Message is what was written, byte for byte */
static void equal_option_exposition_message(const OptionExpositionMessage *read, const OptionExpositionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_id_or_order_id[i] == written->auction_id_or_order_id[i]); }
  assert(read->type == written->type);
  assert(read->auction_status == written->auction_status);
  for (size_t i = 0; i < 5; i++) { assert(read->filler_5[i] == written->filler_5[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->price_long[i] == written->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size_long[i] == written->size_long[i]); }
  assert(read->customer_indicator == written->customer_indicator);
  for (size_t i = 0; i < 9; i++) { assert(read->filler_9[i] == written->filler_9[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->end_time[i] == written->end_time[i]); }
}

/* Option Exposition Message: written and read back, then read and written back */
static void check_option_exposition_message(void) {
  OptionExpositionMessage sent;
  OptionExpositionMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_option_exposition_message(&sent);
  assert(encode_option_exposition_message(&sent, wire, 0) == 48);
  lies_option_exposition_message(&sent, wire, 0);
  assert(decode_option_exposition_message(&got, wire, 0) == 48);
  equal_option_exposition_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_option_exposition_message(&got, wire, 0) == 48);
  assert(encode_option_exposition_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Complex Order Auction Message: 48 bytes --------------------------------- */

/* Complex Order Auction */
typedef struct {
  uint8_t product_id[4];              /* bytes 0 to 3 */
  uint8_t auction_id_or_order_id[4];  /* bytes 4 to 7 */
  uint8_t type;                       /* byte 8 */
  uint8_t auction_status;             /* byte 9 */
  uint8_t filler_5[5];                /* bytes 10 to 14 */
  uint8_t side;                       /* byte 15 */
  uint8_t price_long[8];              /* bytes 16 to 23 */
  uint8_t size_long[4];               /* bytes 24 to 27 */
  uint8_t customer_indicator;         /* byte 28 */
  uint8_t filler_9[9];                /* bytes 29 to 37 */
  uint8_t firm_id[2];                 /* bytes 38 to 39 */
  uint8_t end_time[8];                /* bytes 40 to 47 */
} ComplexOrderAuctionMessage;

/* any Complex Order Auction Message at all: every byte one the checker chooses */
static void any_complex_order_auction_message(ComplexOrderAuctionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_id_or_order_id[i] = arbitrary(); }
  record->type = arbitrary();
  record->auction_status = arbitrary();
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = arbitrary(); }
  record->customer_indicator = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->filler_9[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->end_time[i] = arbitrary(); }
}

/* Complex Order Auction Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_complex_order_auction_message(const ComplexOrderAuctionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_id_or_order_id[i]; }
  wire[at++] = record->type;
  wire[at++] = record->auction_status;
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->filler_5[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size_long[i]; }
  wire[at++] = record->customer_indicator;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->filler_9[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->end_time[i]; }

  return at;
}

/* Complex Order Auction Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_complex_order_auction_message(ComplexOrderAuctionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_id_or_order_id[i] = wire[at++]; }
  record->type = wire[at++];
  record->auction_status = wire[at++];
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = wire[at++]; }
  record->customer_indicator = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->filler_9[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->end_time[i] = wire[at++]; }

  return at;
}

/* every field of Complex Order Auction Message lies on the wire at its own offset */
static void lies_complex_order_auction_message(const ComplexOrderAuctionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->auction_id_or_order_id[i]); }
  assert(wire[at + 8] == record->type);
  assert(wire[at + 9] == record->auction_status);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 10 + i] == record->filler_5[i]); }
  assert(wire[at + 15] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->size_long[i]); }
  assert(wire[at + 28] == record->customer_indicator);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 29 + i] == record->filler_9[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->end_time[i]); }
}

/* what was read of Complex Order Auction Message is what was written, byte for byte */
static void equal_complex_order_auction_message(const ComplexOrderAuctionMessage *read, const ComplexOrderAuctionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_id_or_order_id[i] == written->auction_id_or_order_id[i]); }
  assert(read->type == written->type);
  assert(read->auction_status == written->auction_status);
  for (size_t i = 0; i < 5; i++) { assert(read->filler_5[i] == written->filler_5[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->price_long[i] == written->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size_long[i] == written->size_long[i]); }
  assert(read->customer_indicator == written->customer_indicator);
  for (size_t i = 0; i < 9; i++) { assert(read->filler_9[i] == written->filler_9[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->end_time[i] == written->end_time[i]); }
}

/* Complex Order Auction Message: written and read back, then read and written back */
static void check_complex_order_auction_message(void) {
  ComplexOrderAuctionMessage sent;
  ComplexOrderAuctionMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_complex_order_auction_message(&sent);
  assert(encode_complex_order_auction_message(&sent, wire, 0) == 48);
  lies_complex_order_auction_message(&sent, wire, 0);
  assert(decode_complex_order_auction_message(&got, wire, 0) == 48);
  equal_complex_order_auction_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_complex_order_auction_message(&got, wire, 0) == 48);
  assert(encode_complex_order_auction_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Complex Order Exposition Message: 48 bytes ------------------------------ */

/* Complex Order Exposition */
typedef struct {
  uint8_t product_id[4];              /* bytes 0 to 3 */
  uint8_t auction_id_or_order_id[4];  /* bytes 4 to 7 */
  uint8_t type;                       /* byte 8 */
  uint8_t auction_status;             /* byte 9 */
  uint8_t filler_5[5];                /* bytes 10 to 14 */
  uint8_t side;                       /* byte 15 */
  uint8_t price_long[8];              /* bytes 16 to 23 */
  uint8_t size_long[4];               /* bytes 24 to 27 */
  uint8_t customer_indicator;         /* byte 28 */
  uint8_t filler_9[9];                /* bytes 29 to 37 */
  uint8_t firm_id[2];                 /* bytes 38 to 39 */
  uint8_t end_time[8];                /* bytes 40 to 47 */
} ComplexOrderExpositionMessage;

/* any Complex Order Exposition Message at all: every byte one the checker chooses */
static void any_complex_order_exposition_message(ComplexOrderExpositionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_id_or_order_id[i] = arbitrary(); }
  record->type = arbitrary();
  record->auction_status = arbitrary();
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = arbitrary(); }
  record->customer_indicator = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->filler_9[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->end_time[i] = arbitrary(); }
}

/* Complex Order Exposition Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_complex_order_exposition_message(const ComplexOrderExpositionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_id_or_order_id[i]; }
  wire[at++] = record->type;
  wire[at++] = record->auction_status;
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->filler_5[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size_long[i]; }
  wire[at++] = record->customer_indicator;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->filler_9[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->end_time[i]; }

  return at;
}

/* Complex Order Exposition Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_complex_order_exposition_message(ComplexOrderExpositionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_id_or_order_id[i] = wire[at++]; }
  record->type = wire[at++];
  record->auction_status = wire[at++];
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size_long[i] = wire[at++]; }
  record->customer_indicator = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->filler_9[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->end_time[i] = wire[at++]; }

  return at;
}

/* every field of Complex Order Exposition Message lies on the wire at its own offset */
static void lies_complex_order_exposition_message(const ComplexOrderExpositionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->auction_id_or_order_id[i]); }
  assert(wire[at + 8] == record->type);
  assert(wire[at + 9] == record->auction_status);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 10 + i] == record->filler_5[i]); }
  assert(wire[at + 15] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->size_long[i]); }
  assert(wire[at + 28] == record->customer_indicator);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 29 + i] == record->filler_9[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->end_time[i]); }
}

/* what was read of Complex Order Exposition Message is what was written, byte for byte */
static void equal_complex_order_exposition_message(const ComplexOrderExpositionMessage *read, const ComplexOrderExpositionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_id_or_order_id[i] == written->auction_id_or_order_id[i]); }
  assert(read->type == written->type);
  assert(read->auction_status == written->auction_status);
  for (size_t i = 0; i < 5; i++) { assert(read->filler_5[i] == written->filler_5[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->price_long[i] == written->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size_long[i] == written->size_long[i]); }
  assert(read->customer_indicator == written->customer_indicator);
  for (size_t i = 0; i < 9; i++) { assert(read->filler_9[i] == written->filler_9[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->end_time[i] == written->end_time[i]); }
}

/* Complex Order Exposition Message: written and read back, then read and written back */
static void check_complex_order_exposition_message(void) {
  ComplexOrderExpositionMessage sent;
  ComplexOrderExpositionMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_complex_order_exposition_message(&sent);
  assert(encode_complex_order_exposition_message(&sent, wire, 0) == 48);
  lies_complex_order_exposition_message(&sent, wire, 0);
  assert(decode_complex_order_exposition_message(&got, wire, 0) == 48);
  equal_complex_order_exposition_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_complex_order_exposition_message(&got, wire, 0) == 48);
  assert(encode_complex_order_exposition_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trading Status Message: 40 bytes ---------------------------------------- */

/* The trading status of Options on a given Underlying. */
typedef struct {
  uint8_t group[2];                   /* bytes 0 to 1 */
  uint8_t unique_group_id[2];         /* bytes 2 to 3 */
  uint8_t underlying_symbol[10];      /* bytes 4 to 13 */
  uint8_t status;                     /* byte 14 */
  uint8_t opening_type;               /* byte 15 */
  uint8_t group_trading_eligibility;  /* byte 16 */
  uint8_t current_trading_session;    /* byte 17 */
  uint8_t filler_6[6];                /* bytes 18 to 23 */
  uint8_t scheduled_opening_time[8];  /* bytes 24 to 31 */
  uint8_t quoting_width[2];           /* bytes 32 to 33 */
  uint8_t quoting_width_type;         /* byte 34 */
  uint8_t filler_5[5];                /* bytes 35 to 39 */
} TradingStatusMessage;

/* any Trading Status Message at all: every byte one the checker chooses */
static void any_trading_status_message(TradingStatusMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->group[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->unique_group_id[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->underlying_symbol[i] = arbitrary(); }
  record->status = arbitrary();
  record->opening_type = arbitrary();
  record->group_trading_eligibility = arbitrary();
  record->current_trading_session = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->filler_6[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->scheduled_opening_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->quoting_width[i] = arbitrary(); }
  record->quoting_width_type = arbitrary();
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = arbitrary(); }
}

/* Trading Status Message to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_trading_status_message(const TradingStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->group[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->unique_group_id[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->underlying_symbol[i]; }
  wire[at++] = record->status;
  wire[at++] = record->opening_type;
  wire[at++] = record->group_trading_eligibility;
  wire[at++] = record->current_trading_session;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->filler_6[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->scheduled_opening_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->quoting_width[i]; }
  wire[at++] = record->quoting_width_type;
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->filler_5[i]; }

  return at;
}

/* Trading Status Message off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_trading_status_message(TradingStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->group[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->unique_group_id[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->underlying_symbol[i] = wire[at++]; }
  record->status = wire[at++];
  record->opening_type = wire[at++];
  record->group_trading_eligibility = wire[at++];
  record->current_trading_session = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->filler_6[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->scheduled_opening_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->quoting_width[i] = wire[at++]; }
  record->quoting_width_type = wire[at++];
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = wire[at++]; }

  return at;
}

/* every field of Trading Status Message lies on the wire at its own offset */
static void lies_trading_status_message(const TradingStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->group[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->unique_group_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 4 + i] == record->underlying_symbol[i]); }
  assert(wire[at + 14] == record->status);
  assert(wire[at + 15] == record->opening_type);
  assert(wire[at + 16] == record->group_trading_eligibility);
  assert(wire[at + 17] == record->current_trading_session);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->filler_6[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->scheduled_opening_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->quoting_width[i]); }
  assert(wire[at + 34] == record->quoting_width_type);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 35 + i] == record->filler_5[i]); }
}

/* what was read of Trading Status Message is what was written, byte for byte */
static void equal_trading_status_message(const TradingStatusMessage *read, const TradingStatusMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->group[i] == written->group[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->unique_group_id[i] == written->unique_group_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->underlying_symbol[i] == written->underlying_symbol[i]); }
  assert(read->status == written->status);
  assert(read->opening_type == written->opening_type);
  assert(read->group_trading_eligibility == written->group_trading_eligibility);
  assert(read->current_trading_session == written->current_trading_session);
  for (size_t i = 0; i < 6; i++) { assert(read->filler_6[i] == written->filler_6[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->scheduled_opening_time[i] == written->scheduled_opening_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->quoting_width[i] == written->quoting_width[i]); }
  assert(read->quoting_width_type == written->quoting_width_type);
  for (size_t i = 0; i < 5; i++) { assert(read->filler_5[i] == written->filler_5[i]); }
}

/* Trading Status Message: written and read back, then read and written back */
static void check_trading_status_message(void) {
  TradingStatusMessage sent;
  TradingStatusMessage got;
  uint8_t wire[40];
  uint8_t again[40];

  any_trading_status_message(&sent);
  assert(encode_trading_status_message(&sent, wire, 0) == 40);
  lies_trading_status_message(&sent, wire, 0);
  assert(decode_trading_status_message(&got, wire, 0) == 40);
  equal_trading_status_message(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_trading_status_message(&got, wire, 0) == 40);
  assert(encode_trading_status_message(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_binary_block_header();
  check_message_header();
  check_login_message();
  check_retransmission_request_message();
  check_heartbeat_message();
  check_error_message();
  check_non_flex_option_instrument_message();
  check_flex_option_instrument_message();
  check_option_opening_price_message();
  check_option2_sided_quote_long_message();
  check_complex2_sided_quote_long_message();
  check_option2_sided_quote_short_message();
  check_option1_sided_quote_long_message();
  check_complex1_sided_quote_long_message();
  check_option1_sided_quote_short_message();
  check_option_request_for_quote_message();
  check_option_trade_message();
  check_option_trade_cancel_message();
  check_complex_order_trade_message();
  check_complex_order_trade_cancel_message();
  check_option_auction_message();
  check_option_exposition_message();
  check_complex_order_auction_message();
  check_complex_order_exposition_message();
  check_trading_status_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
