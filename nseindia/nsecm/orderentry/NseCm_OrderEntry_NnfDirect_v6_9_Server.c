// nseindia/nsecm/orderentry/NseCm_OrderEntry_NnfDirect_v6_9_Server.c
/*
 * National Stock Exchange of India Ltd Order Entry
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
 *   - a Integrity rule
 *   - a run of a stated number of entries
 *   - a Composite rule
 *   - the dispatch that chooses a message by its type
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

/* ---- Packet Header: 6 bytes -------------------------------------------------- */

/* Packet Length and Sequence number, the first six bytes of the direct interface's twenty two byte packet header; its last sixteen open each packet body branch */
typedef struct {
  uint8_t packet_length[2];           /* bytes 0 to 1 */
  uint8_t packet_sequence_number[4];  /* bytes 2 to 5 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->packet_length[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->packet_sequence_number[i] = arbitrary(); }
}

/* Packet Header to the wire: 6 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->packet_length[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->packet_sequence_number[i]; }

  return at;
}

/* Packet Header off the wire: 6 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->packet_length[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->packet_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->packet_length[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->packet_sequence_number[i]); }
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->packet_length[i] == written->packet_length[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->packet_sequence_number[i] == written->packet_sequence_number[i]); }
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[6];
  uint8_t again[6];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 6);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 6);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 6; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 6);
  assert(encode_packet_header(&got, again, 0) == 6);
  for (size_t i = 0; i < 6; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 40 bytes ------------------------------------------------ */

/* MESSAGE_HEADER */
typedef struct {
  uint8_t transaction_code[2];  /* bytes 0 to 1 */
  uint8_t log_time[4];          /* bytes 2 to 5 */
  uint8_t alpha_char[2];        /* bytes 6 to 7 */
  uint8_t trader_id[4];         /* bytes 8 to 11 */
  uint8_t error_code[2];        /* bytes 12 to 13 */
  uint8_t header_timestamp[8];  /* bytes 14 to 21 */
  uint8_t time_stamp_1[8];      /* bytes 22 to 29 */
  uint8_t time_stamp_2[8];      /* bytes 30 to 37 */
  uint8_t message_length[2];    /* bytes 38 to 39 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->transaction_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->log_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->alpha_char[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->error_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->header_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time_stamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time_stamp_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
}

/* Message Header to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->transaction_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->log_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->alpha_char[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trader_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->error_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->header_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time_stamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time_stamp_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }

  return at;
}

/* Message Header off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->transaction_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->log_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->alpha_char[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->error_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->header_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time_stamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time_stamp_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->transaction_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->log_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->alpha_char[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->trader_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->error_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->header_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->time_stamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->time_stamp_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->message_length[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->transaction_code[i] == written->transaction_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->log_time[i] == written->log_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->alpha_char[i] == written->alpha_char[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->error_code[i] == written->error_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->header_timestamp[i] == written->header_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time_stamp_1[i] == written->time_stamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time_stamp_2[i] == written->time_stamp_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[40];
  uint8_t again[40];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 40);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 40);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 40);
  assert(encode_message_header(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cancel On Logout Status Response Message: 6 bytes ----------------------- */

/* Sent as COL_USER_STATUS_CHANGE _OUT */
typedef struct {
  uint8_t user_id[4];     /* bytes 0 to 3 */
  uint8_t colo_user_bit;  /* byte 4 */
  uint8_t reserved_1;     /* byte 5 */
} CancelOnLogoutStatusResponseMessage;

/* any Cancel On Logout Status Response Message at all: every byte one the checker chooses */
static void any_cancel_on_logout_status_response_message(CancelOnLogoutStatusResponseMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  record->colo_user_bit = arbitrary();
  record->reserved_1 = arbitrary();
}

/* Cancel On Logout Status Response Message to the wire: 6 bytes from at, returning where the next byte goes */
static size_t encode_cancel_on_logout_status_response_message(const CancelOnLogoutStatusResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  wire[at++] = record->colo_user_bit;
  wire[at++] = record->reserved_1;

  return at;
}

/* Cancel On Logout Status Response Message off the wire: 6 bytes from at, returning where the next byte lies */
static size_t decode_cancel_on_logout_status_response_message(CancelOnLogoutStatusResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  record->colo_user_bit = wire[at++];
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Cancel On Logout Status Response Message lies on the wire at its own offset */
static void lies_cancel_on_logout_status_response_message(const CancelOnLogoutStatusResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  assert(wire[at + 4] == record->colo_user_bit);
  assert(wire[at + 5] == record->reserved_1);
}

/* what was read of Cancel On Logout Status Response Message is what was written, byte for byte */
static void equal_cancel_on_logout_status_response_message(const CancelOnLogoutStatusResponseMessage *read, const CancelOnLogoutStatusResponseMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  assert(read->colo_user_bit == written->colo_user_bit);
  assert(read->reserved_1 == written->reserved_1);
}

/* Cancel On Logout Status Response Message: written and read back, then read and written back */
static void check_cancel_on_logout_status_response_message(void) {
  CancelOnLogoutStatusResponseMessage sent;
  CancelOnLogoutStatusResponseMessage got;
  uint8_t wire[6];
  uint8_t again[6];

  any_cancel_on_logout_status_response_message(&sent);
  assert(encode_cancel_on_logout_status_response_message(&sent, wire, 0) == 6);
  lies_cancel_on_logout_status_response_message(&sent, wire, 0);
  assert(decode_cancel_on_logout_status_response_message(&got, wire, 0) == 6);
  equal_cancel_on_logout_status_response_message(&got, &sent);

  for (size_t i = 0; i < 6; i++) { wire[i] = arbitrary(); }
  assert(decode_cancel_on_logout_status_response_message(&got, wire, 0) == 6);
  assert(encode_cancel_on_logout_status_response_message(&got, again, 0) == 6);
  for (size_t i = 0; i < 6; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sec Info: 12 bytes ------------------------------------------------------ */

/* SEC_INFO */
typedef struct {
  uint8_t symbol[10];  /* bytes 0 to 9 */
  uint8_t series[2];   /* bytes 10 to 11 */
} SecInfo;

/* any Sec Info at all: every byte one the checker chooses */
static void any_sec_info(SecInfo *record) {
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->series[i] = arbitrary(); }
}

/* Sec Info to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_sec_info(const SecInfo *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->series[i]; }

  return at;
}

/* Sec Info off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_sec_info(SecInfo *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->series[i] = wire[at++]; }

  return at;
}

/* every field of Sec Info lies on the wire at its own offset */
static void lies_sec_info(const SecInfo *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 0 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->series[i]); }
}

/* what was read of Sec Info is what was written, byte for byte */
static void equal_sec_info(const SecInfo *read, const SecInfo *written) {
  for (size_t i = 0; i < 10; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->series[i] == written->series[i]); }
}

/* Sec Info: written and read back, then read and written back */
static void check_sec_info(void) {
  SecInfo sent;
  SecInfo got;
  uint8_t wire[12];
  uint8_t again[12];

  any_sec_info(&sent);
  assert(encode_sec_info(&sent, wire, 0) == 12);
  lies_sec_info(&sent, wire, 0);
  assert(decode_sec_info(&got, wire, 0) == 12);
  equal_sec_info(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_sec_info(&got, wire, 0) == 12);
  assert(encode_sec_info(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Error Response Message: 140 bytes --------------------------------------- */

/* Sent as ERROR_RESPONSE_OUT */
typedef struct {
  SecInfo sec_info;            /* bytes 0 to 11 */
  uint8_t error_message[128];  /* bytes 12 to 139 */
} ErrorResponseMessage;

/* any Error Response Message at all: every byte one the checker chooses */
static void any_error_response_message(ErrorResponseMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 128; i++) { record->error_message[i] = arbitrary(); }
}

/* Error Response Message to the wire: 140 bytes from at, returning where the next byte goes */
static size_t encode_error_response_message(const ErrorResponseMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 128; i++) { wire[at++] = record->error_message[i]; }

  return at;
}

/* Error Response Message off the wire: 140 bytes from at, returning where the next byte lies */
static size_t decode_error_response_message(ErrorResponseMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 128; i++) { record->error_message[i] = wire[at++]; }

  return at;
}

/* every field of Error Response Message lies on the wire at its own offset */
static void lies_error_response_message(const ErrorResponseMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 128; i++) { assert(wire[at + 12 + i] == record->error_message[i]); }
}

/* what was read of Error Response Message is what was written, byte for byte */
static void equal_error_response_message(const ErrorResponseMessage *read, const ErrorResponseMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 128; i++) { assert(read->error_message[i] == written->error_message[i]); }
}

/* Error Response Message: written and read back, then read and written back */
static void check_error_response_message(void) {
  ErrorResponseMessage sent;
  ErrorResponseMessage got;
  uint8_t wire[140];
  uint8_t again[140];

  any_error_response_message(&sent);
  assert(encode_error_response_message(&sent, wire, 0) == 140);
  lies_error_response_message(&sent, wire, 0);
  assert(decode_error_response_message(&got, wire, 0) == 140);
  equal_error_response_message(&got, &sent);

  for (size_t i = 0; i < 140; i++) { wire[i] = arbitrary(); }
  assert(decode_error_response_message(&got, wire, 0) == 140);
  assert(encode_error_response_message(&got, again, 0) == 140);
  for (size_t i = 0; i < 140; i++) { assert(again[i] == wire[i]); }
}

/* ---- Box Sign On Response Message: 12 bytes ---------------------------------- */

/* Sent as BOX_SIGN_ON_REQUEST_OUT */
typedef struct {
  uint8_t box_id[2];        /* bytes 0 to 1 */
  uint8_t reserved_10[10];  /* bytes 2 to 11 */
} BoxSignOnResponseMessage;

/* any Box Sign On Response Message at all: every byte one the checker chooses */
static void any_box_sign_on_response_message(BoxSignOnResponseMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* Box Sign On Response Message to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_box_sign_on_response_message(const BoxSignOnResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->box_id[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* Box Sign On Response Message off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_box_sign_on_response_message(BoxSignOnResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of Box Sign On Response Message lies on the wire at its own offset */
static void lies_box_sign_on_response_message(const BoxSignOnResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->box_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 2 + i] == record->reserved_10[i]); }
}

/* what was read of Box Sign On Response Message is what was written, byte for byte */
static void equal_box_sign_on_response_message(const BoxSignOnResponseMessage *read, const BoxSignOnResponseMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->box_id[i] == written->box_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* Box Sign On Response Message: written and read back, then read and written back */
static void check_box_sign_on_response_message(void) {
  BoxSignOnResponseMessage sent;
  BoxSignOnResponseMessage got;
  uint8_t wire[12];
  uint8_t again[12];

  any_box_sign_on_response_message(&sent);
  assert(encode_box_sign_on_response_message(&sent, wire, 0) == 12);
  lies_box_sign_on_response_message(&sent, wire, 0);
  assert(decode_box_sign_on_response_message(&got, wire, 0) == 12);
  equal_box_sign_on_response_message(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_box_sign_on_response_message(&got, wire, 0) == 12);
  assert(encode_box_sign_on_response_message(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Existing Encryption Tail: 16 bytes -------------------------------------- */

/* Initialisation vector used by the existing encryption */
typedef struct {
  uint8_t cryptographic_iv[16];  /* bytes 0 to 15 */
} ExistingEncryptionTail;

/* any Existing Encryption Tail at all: every byte one the checker chooses */
static void any_existing_encryption_tail(ExistingEncryptionTail *record) {
  for (size_t i = 0; i < 16; i++) { record->cryptographic_iv[i] = arbitrary(); }
}

/* Existing Encryption Tail to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_existing_encryption_tail(const ExistingEncryptionTail *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->cryptographic_iv[i]; }

  return at;
}

/* Existing Encryption Tail off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_existing_encryption_tail(ExistingEncryptionTail *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { record->cryptographic_iv[i] = wire[at++]; }

  return at;
}

/* every field of Existing Encryption Tail lies on the wire at its own offset */
static void lies_existing_encryption_tail(const ExistingEncryptionTail *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 0 + i] == record->cryptographic_iv[i]); }
}

/* what was read of Existing Encryption Tail is what was written, byte for byte */
static void equal_existing_encryption_tail(const ExistingEncryptionTail *read, const ExistingEncryptionTail *written) {
  for (size_t i = 0; i < 16; i++) { assert(read->cryptographic_iv[i] == written->cryptographic_iv[i]); }
}

/* Existing Encryption Tail: written and read back, then read and written back */
static void check_existing_encryption_tail(void) {
  ExistingEncryptionTail sent;
  ExistingEncryptionTail got;
  uint8_t wire[16];
  uint8_t again[16];

  any_existing_encryption_tail(&sent);
  assert(encode_existing_encryption_tail(&sent, wire, 0) == 16);
  lies_existing_encryption_tail(&sent, wire, 0);
  assert(decode_existing_encryption_tail(&got, wire, 0) == 16);
  equal_existing_encryption_tail(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_existing_encryption_tail(&got, wire, 0) == 16);
  assert(encode_existing_encryption_tail(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- New Encryption Tail: 28 bytes ------------------------------------------- */

/* Initialisation vectors used by the new authenticated encryption */
typedef struct {
  uint8_t static_cryptographic_iv[8];        /* bytes 0 to 7 */
  uint8_t dynamic_cryptographic_iv[8];       /* bytes 8 to 15 */
  uint8_t cryptographic_additional_key[12];  /* bytes 16 to 27 */
} NewEncryptionTail;

/* any New Encryption Tail at all: every byte one the checker chooses */
static void any_new_encryption_tail(NewEncryptionTail *record) {
  for (size_t i = 0; i < 8; i++) { record->static_cryptographic_iv[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->dynamic_cryptographic_iv[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->cryptographic_additional_key[i] = arbitrary(); }
}

/* New Encryption Tail to the wire: 28 bytes from at, returning where the next byte goes */
static size_t encode_new_encryption_tail(const NewEncryptionTail *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->static_cryptographic_iv[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->dynamic_cryptographic_iv[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->cryptographic_additional_key[i]; }

  return at;
}

/* New Encryption Tail off the wire: 28 bytes from at, returning where the next byte lies */
static size_t decode_new_encryption_tail(NewEncryptionTail *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->static_cryptographic_iv[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->dynamic_cryptographic_iv[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->cryptographic_additional_key[i] = wire[at++]; }

  return at;
}

/* every field of New Encryption Tail lies on the wire at its own offset */
static void lies_new_encryption_tail(const NewEncryptionTail *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->static_cryptographic_iv[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->dynamic_cryptographic_iv[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 16 + i] == record->cryptographic_additional_key[i]); }
}

/* what was read of New Encryption Tail is what was written, byte for byte */
static void equal_new_encryption_tail(const NewEncryptionTail *read, const NewEncryptionTail *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->static_cryptographic_iv[i] == written->static_cryptographic_iv[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->dynamic_cryptographic_iv[i] == written->dynamic_cryptographic_iv[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->cryptographic_additional_key[i] == written->cryptographic_additional_key[i]); }
}

/* New Encryption Tail: written and read back, then read and written back */
static void check_new_encryption_tail(void) {
  NewEncryptionTail sent;
  NewEncryptionTail got;
  uint8_t wire[28];
  uint8_t again[28];

  any_new_encryption_tail(&sent);
  assert(encode_new_encryption_tail(&sent, wire, 0) == 28);
  lies_new_encryption_tail(&sent, wire, 0);
  assert(decode_new_encryption_tail(&got, wire, 0) == 28);
  equal_new_encryption_tail(&got, &sent);

  for (size_t i = 0; i < 28; i++) { wire[i] = arbitrary(); }
  assert(decode_new_encryption_tail(&got, wire, 0) == 28);
  assert(encode_new_encryption_tail(&got, again, 0) == 28);
  for (size_t i = 0; i < 28; i++) { assert(again[i] == wire[i]); }
}

/* ---- Control Message To Trader Message: 250 bytes ---------------------------- */

/* Sent as CTRL_MSG_TO_TRADER */
typedef struct {
  uint8_t trader_id[4];    /* bytes 0 to 3 */
  uint8_t action_code[3];  /* bytes 4 to 6 */
  uint8_t reserved_1;      /* byte 7 */
  uint8_t msg_length[2];   /* bytes 8 to 9 */
  uint8_t msg[240];        /* bytes 10 to 249 */
} ControlMessageToTraderMessage;

/* any Control Message To Trader Message at all: every byte one the checker chooses */
static void any_control_message_to_trader_message(ControlMessageToTraderMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->action_code[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->msg_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->msg[i] = arbitrary(); }
}

/* Control Message To Trader Message to the wire: 250 bytes from at, returning where the next byte goes */
static size_t encode_control_message_to_trader_message(const ControlMessageToTraderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trader_id[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->action_code[i]; }
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->msg_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->msg[i]; }

  return at;
}

/* Control Message To Trader Message off the wire: 250 bytes from at, returning where the next byte lies */
static size_t decode_control_message_to_trader_message(ControlMessageToTraderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->action_code[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->msg_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->msg[i] = wire[at++]; }

  return at;
}

/* every field of Control Message To Trader Message lies on the wire at its own offset */
static void lies_control_message_to_trader_message(const ControlMessageToTraderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->trader_id[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 4 + i] == record->action_code[i]); }
  assert(wire[at + 7] == record->reserved_1);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->msg_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 10 + i] == record->msg[i]); }
}

/* what was read of Control Message To Trader Message is what was written, byte for byte */
static void equal_control_message_to_trader_message(const ControlMessageToTraderMessage *read, const ControlMessageToTraderMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->action_code[i] == written->action_code[i]); }
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 2; i++) { assert(read->msg_length[i] == written->msg_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->msg[i] == written->msg[i]); }
}

/* Control Message To Trader Message: written and read back, then read and written back */
static void check_control_message_to_trader_message(void) {
  ControlMessageToTraderMessage sent;
  ControlMessageToTraderMessage got;
  uint8_t wire[250];
  uint8_t again[250];

  any_control_message_to_trader_message(&sent);
  assert(encode_control_message_to_trader_message(&sent, wire, 0) == 250);
  lies_control_message_to_trader_message(&sent, wire, 0);
  assert(decode_control_message_to_trader_message(&got, wire, 0) == 250);
  equal_control_message_to_trader_message(&got, &sent);

  for (size_t i = 0; i < 250; i++) { wire[i] = arbitrary(); }
  assert(decode_control_message_to_trader_message(&got, wire, 0) == 250);
  assert(encode_control_message_to_trader_message(&got, again, 0) == 250);
  for (size_t i = 0; i < 250; i++) { assert(again[i] == wire[i]); }
}

/* ---- Password Reset Out Message: 18 bytes ------------------------------------ */

/* Sent as RESET_PASSWORD_OUT */
typedef struct {
  uint8_t user_id[4];       /* bytes 0 to 3 */
  uint8_t reserved_14[14];  /* bytes 4 to 17 */
} PasswordResetOutMessage;

/* any Password Reset Out Message at all: every byte one the checker chooses */
static void any_password_reset_out_message(PasswordResetOutMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = arbitrary(); }
}

/* Password Reset Out Message to the wire: 18 bytes from at, returning where the next byte goes */
static size_t encode_password_reset_out_message(const PasswordResetOutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->reserved_14[i]; }

  return at;
}

/* Password Reset Out Message off the wire: 18 bytes from at, returning where the next byte lies */
static size_t decode_password_reset_out_message(PasswordResetOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = wire[at++]; }

  return at;
}

/* every field of Password Reset Out Message lies on the wire at its own offset */
static void lies_password_reset_out_message(const PasswordResetOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 4 + i] == record->reserved_14[i]); }
}

/* what was read of Password Reset Out Message is what was written, byte for byte */
static void equal_password_reset_out_message(const PasswordResetOutMessage *read, const PasswordResetOutMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->reserved_14[i] == written->reserved_14[i]); }
}

/* Password Reset Out Message: written and read back, then read and written back */
static void check_password_reset_out_message(void) {
  PasswordResetOutMessage sent;
  PasswordResetOutMessage got;
  uint8_t wire[18];
  uint8_t again[18];

  any_password_reset_out_message(&sent);
  assert(encode_password_reset_out_message(&sent, wire, 0) == 18);
  lies_password_reset_out_message(&sent, wire, 0);
  assert(decode_password_reset_out_message(&got, wire, 0) == 18);
  equal_password_reset_out_message(&got, &sent);

  for (size_t i = 0; i < 18; i++) { wire[i] = arbitrary(); }
  assert(decode_password_reset_out_message(&got, wire, 0) == 18);
  assert(encode_password_reset_out_message(&got, again, 0) == 18);
  for (size_t i = 0; i < 18; i++) { assert(again[i] == wire[i]); }
}

/* ---- Eligiblity Indicators: 2 bytes ------------------------------------------ */

/* ELIGIBLITY INDICATORS */
typedef struct {
  uint8_t eligiblity_indicator;  /* byte 0 */
  uint8_t reserved_1;            /* byte 1 */
} EligiblityIndicators;

/* any Eligiblity Indicators at all: every byte one the checker chooses */
static void any_eligiblity_indicators(EligiblityIndicators *record) {
  record->eligiblity_indicator = arbitrary();
  record->reserved_1 = arbitrary();
}

/* Eligiblity Indicators to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_eligiblity_indicators(const EligiblityIndicators *record, uint8_t *wire, size_t at) {
  wire[at++] = record->eligiblity_indicator;
  wire[at++] = record->reserved_1;

  return at;
}

/* Eligiblity Indicators off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_eligiblity_indicators(EligiblityIndicators *record, const uint8_t *wire, size_t at) {
  record->eligiblity_indicator = wire[at++];
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Eligiblity Indicators lies on the wire at its own offset */
static void lies_eligiblity_indicators(const EligiblityIndicators *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->eligiblity_indicator);
  assert(wire[at + 1] == record->reserved_1);
}

/* what was read of Eligiblity Indicators is what was written, byte for byte */
static void equal_eligiblity_indicators(const EligiblityIndicators *read, const EligiblityIndicators *written) {
  assert(read->eligiblity_indicator == written->eligiblity_indicator);
  assert(read->reserved_1 == written->reserved_1);
}

/* Eligiblity Indicators: written and read back, then read and written back */
static void check_eligiblity_indicators(void) {
  EligiblityIndicators sent;
  EligiblityIndicators got;
  uint8_t wire[2];
  uint8_t again[2];

  any_eligiblity_indicators(&sent);
  assert(encode_eligiblity_indicators(&sent, wire, 0) == 2);
  lies_eligiblity_indicators(&sent, wire, 0);
  assert(decode_eligiblity_indicators(&got, wire, 0) == 2);
  equal_eligiblity_indicators(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_eligiblity_indicators(&got, wire, 0) == 2);
  assert(encode_eligiblity_indicators(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Purpose: 2 bytes -------------------------------------------------------- */

/* PURPOSE */
typedef struct {
  uint8_t purpose_indicator;  /* byte 0 */
  uint8_t reserved_1;         /* byte 1 */
} Purpose;

/* any Purpose at all: every byte one the checker chooses */
static void any_purpose(Purpose *record) {
  record->purpose_indicator = arbitrary();
  record->reserved_1 = arbitrary();
}

/* Purpose to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_purpose(const Purpose *record, uint8_t *wire, size_t at) {
  wire[at++] = record->purpose_indicator;
  wire[at++] = record->reserved_1;

  return at;
}

/* Purpose off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_purpose(Purpose *record, const uint8_t *wire, size_t at) {
  record->purpose_indicator = wire[at++];
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Purpose lies on the wire at its own offset */
static void lies_purpose(const Purpose *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->purpose_indicator);
  assert(wire[at + 1] == record->reserved_1);
}

/* what was read of Purpose is what was written, byte for byte */
static void equal_purpose(const Purpose *read, const Purpose *written) {
  assert(read->purpose_indicator == written->purpose_indicator);
  assert(read->reserved_1 == written->reserved_1);
}

/* Purpose: written and read back, then read and written back */
static void check_purpose(void) {
  Purpose sent;
  Purpose got;
  uint8_t wire[2];
  uint8_t again[2];

  any_purpose(&sent);
  assert(encode_purpose(&sent, wire, 0) == 2);
  lies_purpose(&sent, wire, 0);
  assert(decode_purpose(&got, wire, 0) == 2);
  equal_purpose(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_purpose(&got, wire, 0) == 2);
  assert(encode_purpose(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Eligible Indicators: 2 bytes ----------------------------------- */

/* SECURITY ELIGIBLE INDICATORS */
typedef struct {
  uint8_t security_eligible_indicator;  /* byte 0 */
  uint8_t reserved_1;                   /* byte 1 */
} SecurityEligibleIndicators;

/* any Security Eligible Indicators at all: every byte one the checker chooses */
static void any_security_eligible_indicators(SecurityEligibleIndicators *record) {
  record->security_eligible_indicator = arbitrary();
  record->reserved_1 = arbitrary();
}

/* Security Eligible Indicators to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_security_eligible_indicators(const SecurityEligibleIndicators *record, uint8_t *wire, size_t at) {
  wire[at++] = record->security_eligible_indicator;
  wire[at++] = record->reserved_1;

  return at;
}

/* Security Eligible Indicators off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_security_eligible_indicators(SecurityEligibleIndicators *record, const uint8_t *wire, size_t at) {
  record->security_eligible_indicator = wire[at++];
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Security Eligible Indicators lies on the wire at its own offset */
static void lies_security_eligible_indicators(const SecurityEligibleIndicators *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->security_eligible_indicator);
  assert(wire[at + 1] == record->reserved_1);
}

/* what was read of Security Eligible Indicators is what was written, byte for byte */
static void equal_security_eligible_indicators(const SecurityEligibleIndicators *read, const SecurityEligibleIndicators *written) {
  assert(read->security_eligible_indicator == written->security_eligible_indicator);
  assert(read->reserved_1 == written->reserved_1);
}

/* Security Eligible Indicators: written and read back, then read and written back */
static void check_security_eligible_indicators(void) {
  SecurityEligibleIndicators sent;
  SecurityEligibleIndicators got;
  uint8_t wire[2];
  uint8_t again[2];

  any_security_eligible_indicators(&sent);
  assert(encode_security_eligible_indicators(&sent, wire, 0) == 2);
  lies_security_eligible_indicators(&sent, wire, 0);
  assert(decode_security_eligible_indicators(&got, wire, 0) == 2);
  equal_security_eligible_indicators(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_security_eligible_indicators(&got, wire, 0) == 2);
  assert(encode_security_eligible_indicators(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Information Message: 54 bytes ------------------------------------ */

/* Sent as SYSTEM_INFORMATION_OUT, PARTIAL_SYSTEM_INFORMATION */
typedef struct {
  uint8_t normal[2];                                        /* bytes 0 to 1 */
  uint8_t oddlot[2];                                        /* bytes 2 to 3 */
  uint8_t spot[2];                                          /* bytes 4 to 5 */
  uint8_t auction[2];                                       /* bytes 6 to 7 */
  uint8_t call_auction_1[2];                                /* bytes 8 to 9 */
  uint8_t call_auction_2[2];                                /* bytes 10 to 11 */
  uint8_t market_index[4];                                  /* bytes 12 to 15 */
  uint8_t default_settlement_period[2];                     /* bytes 16 to 17 */
  uint8_t second_default_settlement_period[2];              /* bytes 18 to 19 */
  uint8_t third_default_settlement_period[2];               /* bytes 20 to 21 */
  uint8_t competitor_period[2];                             /* bytes 22 to 23 */
  uint8_t solicitor_period[2];                              /* bytes 24 to 25 */
  uint8_t warning_percent[2];                               /* bytes 26 to 27 */
  uint8_t volume_freeze_percent[2];                         /* bytes 28 to 29 */
  uint8_t reserved_2[2];                                    /* bytes 30 to 31 */
  uint8_t terminal_idle_time[2];                            /* bytes 32 to 33 */
  uint8_t board_lot_quantity[4];                            /* bytes 34 to 37 */
  uint8_t tick_size[4];                                     /* bytes 38 to 41 */
  uint8_t maximum_gtc_days[2];                              /* bytes 42 to 43 */
  SecurityEligibleIndicators security_eligible_indicators;  /* bytes 44 to 45 */
  uint8_t disclosed_quantity_percent_allowed[2];            /* bytes 46 to 47 */
  uint8_t reserved_6[6];                                    /* bytes 48 to 53 */
} SystemInformationMessage;

/* any System Information Message at all: every byte one the checker chooses */
static void any_system_information_message(SystemInformationMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->call_auction_1[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->call_auction_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_index[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->second_default_settlement_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->third_default_settlement_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->competitor_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->solicitor_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->warning_percent[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->volume_freeze_percent[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->terminal_idle_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->board_lot_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->tick_size[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maximum_gtc_days[i] = arbitrary(); }
  any_security_eligible_indicators(&record->security_eligible_indicators);
  for (size_t i = 0; i < 2; i++) { record->disclosed_quantity_percent_allowed[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->reserved_6[i] = arbitrary(); }
}

/* System Information Message to the wire: 54 bytes from at, returning where the next byte goes */
static size_t encode_system_information_message(const SystemInformationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->normal[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->oddlot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->spot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->auction[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->call_auction_1[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->call_auction_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_index[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->default_settlement_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->second_default_settlement_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->third_default_settlement_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->competitor_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->solicitor_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->warning_percent[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->volume_freeze_percent[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->terminal_idle_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->board_lot_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->tick_size[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maximum_gtc_days[i]; }
  at = encode_security_eligible_indicators(&record->security_eligible_indicators, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->disclosed_quantity_percent_allowed[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->reserved_6[i]; }

  return at;
}

/* System Information Message off the wire: 54 bytes from at, returning where the next byte lies */
static size_t decode_system_information_message(SystemInformationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->call_auction_1[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->call_auction_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_index[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->second_default_settlement_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->third_default_settlement_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->competitor_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->solicitor_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->warning_percent[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->volume_freeze_percent[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->terminal_idle_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->board_lot_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->tick_size[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maximum_gtc_days[i] = wire[at++]; }
  at = decode_security_eligible_indicators(&record->security_eligible_indicators, wire, at);
  for (size_t i = 0; i < 2; i++) { record->disclosed_quantity_percent_allowed[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->reserved_6[i] = wire[at++]; }

  return at;
}

/* every field of System Information Message lies on the wire at its own offset */
static void lies_system_information_message(const SystemInformationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->auction[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->call_auction_1[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->call_auction_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->market_index[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->default_settlement_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->second_default_settlement_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->third_default_settlement_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 22 + i] == record->competitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->solicitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 26 + i] == record->warning_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 28 + i] == record->volume_freeze_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->terminal_idle_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->board_lot_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 38 + i] == record->tick_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 42 + i] == record->maximum_gtc_days[i]); }
  lies_security_eligible_indicators(&record->security_eligible_indicators, wire, at + 44);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 46 + i] == record->disclosed_quantity_percent_allowed[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 48 + i] == record->reserved_6[i]); }
}

/* what was read of System Information Message is what was written, byte for byte */
static void equal_system_information_message(const SystemInformationMessage *read, const SystemInformationMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->normal[i] == written->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->oddlot[i] == written->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->spot[i] == written->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->auction[i] == written->auction[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->call_auction_1[i] == written->call_auction_1[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->call_auction_2[i] == written->call_auction_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_index[i] == written->market_index[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->default_settlement_period[i] == written->default_settlement_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->second_default_settlement_period[i] == written->second_default_settlement_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->third_default_settlement_period[i] == written->third_default_settlement_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->competitor_period[i] == written->competitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->solicitor_period[i] == written->solicitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->warning_percent[i] == written->warning_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->volume_freeze_percent[i] == written->volume_freeze_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->terminal_idle_time[i] == written->terminal_idle_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->board_lot_quantity[i] == written->board_lot_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->tick_size[i] == written->tick_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maximum_gtc_days[i] == written->maximum_gtc_days[i]); }
  equal_security_eligible_indicators(&read->security_eligible_indicators, &written->security_eligible_indicators);
  for (size_t i = 0; i < 2; i++) { assert(read->disclosed_quantity_percent_allowed[i] == written->disclosed_quantity_percent_allowed[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->reserved_6[i] == written->reserved_6[i]); }
}

/* System Information Message: written and read back, then read and written back */
static void check_system_information_message(void) {
  SystemInformationMessage sent;
  SystemInformationMessage got;
  uint8_t wire[54];
  uint8_t again[54];

  any_system_information_message(&sent);
  assert(encode_system_information_message(&sent, wire, 0) == 54);
  lies_system_information_message(&sent, wire, 0);
  assert(decode_system_information_message(&got, wire, 0) == 54);
  equal_system_information_message(&got, &sent);

  for (size_t i = 0; i < 54; i++) { wire[i] = arbitrary(); }
  assert(decode_system_information_message(&got, wire, 0) == 54);
  assert(encode_system_information_message(&got, again, 0) == 54);
  for (size_t i = 0; i < 54; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Inquiry Out Message: 170 bytes ------------------------------------ */

/* Sent as TRADE_ERROR, TRADE_CANCEL_OUT */
typedef struct {
  SecInfo sec_info;                 /* bytes 0 to 11 */
  uint8_t fill_number[4];           /* bytes 12 to 15 */
  uint8_t fill_qty[4];              /* bytes 16 to 19 */
  uint8_t fill_price[4];            /* bytes 20 to 23 */
  uint8_t market_type[2];           /* bytes 24 to 25 */
  uint8_t new_volume[4];            /* bytes 26 to 29 */
  uint8_t reserved_24[24];          /* bytes 30 to 53 */
  uint8_t buy_broker_id[5];         /* bytes 54 to 58 */
  uint8_t sell_broker_id[5];        /* bytes 59 to 63 */
  uint8_t trader_id[4];             /* bytes 64 to 67 */
  uint8_t requested_by[2];          /* bytes 68 to 69 */
  uint8_t buy_account_number[10];   /* bytes 70 to 79 */
  uint8_t sell_account_number[10];  /* bytes 80 to 89 */
  uint8_t buy_pan[10];              /* bytes 90 to 99 */
  uint8_t sell_pan[10];             /* bytes 100 to 109 */
  uint8_t reserved_60[60];          /* bytes 110 to 169 */
} TradeInquiryOutMessage;

/* any Trade Inquiry Out Message at all: every byte one the checker chooses */
static void any_trade_inquiry_out_message(TradeInquiryOutMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 4; i++) { record->fill_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->fill_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->fill_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->new_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 24; i++) { record->reserved_24[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->buy_broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->sell_broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->requested_by[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->buy_account_number[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->sell_account_number[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->buy_pan[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->sell_pan[i] = arbitrary(); }
  for (size_t i = 0; i < 60; i++) { record->reserved_60[i] = arbitrary(); }
}

/* Trade Inquiry Out Message to the wire: 170 bytes from at, returning where the next byte goes */
static size_t encode_trade_inquiry_out_message(const TradeInquiryOutMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->new_volume[i]; }
  for (size_t i = 0; i < 24; i++) { wire[at++] = record->reserved_24[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->buy_broker_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->sell_broker_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trader_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->requested_by[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->buy_account_number[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->sell_account_number[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->buy_pan[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->sell_pan[i]; }
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->reserved_60[i]; }

  return at;
}

/* Trade Inquiry Out Message off the wire: 170 bytes from at, returning where the next byte lies */
static size_t decode_trade_inquiry_out_message(TradeInquiryOutMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 4; i++) { record->fill_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->fill_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->fill_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->new_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 24; i++) { record->reserved_24[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->buy_broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->sell_broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->requested_by[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->buy_account_number[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->sell_account_number[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->buy_pan[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->sell_pan[i] = wire[at++]; }
  for (size_t i = 0; i < 60; i++) { record->reserved_60[i] = wire[at++]; }

  return at;
}

/* every field of Trade Inquiry Out Message lies on the wire at its own offset */
static void lies_trade_inquiry_out_message(const TradeInquiryOutMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->fill_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->fill_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->fill_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->new_volume[i]); }
  for (size_t i = 0; i < 24; i++) { assert(wire[at + 30 + i] == record->reserved_24[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 54 + i] == record->buy_broker_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 59 + i] == record->sell_broker_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 64 + i] == record->trader_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 68 + i] == record->requested_by[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 70 + i] == record->buy_account_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 80 + i] == record->sell_account_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 90 + i] == record->buy_pan[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 100 + i] == record->sell_pan[i]); }
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 110 + i] == record->reserved_60[i]); }
}

/* what was read of Trade Inquiry Out Message is what was written, byte for byte */
static void equal_trade_inquiry_out_message(const TradeInquiryOutMessage *read, const TradeInquiryOutMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 4; i++) { assert(read->fill_number[i] == written->fill_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->fill_qty[i] == written->fill_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->fill_price[i] == written->fill_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->new_volume[i] == written->new_volume[i]); }
  for (size_t i = 0; i < 24; i++) { assert(read->reserved_24[i] == written->reserved_24[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->buy_broker_id[i] == written->buy_broker_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->sell_broker_id[i] == written->sell_broker_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->requested_by[i] == written->requested_by[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->buy_account_number[i] == written->buy_account_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->sell_account_number[i] == written->sell_account_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->buy_pan[i] == written->buy_pan[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->sell_pan[i] == written->sell_pan[i]); }
  for (size_t i = 0; i < 60; i++) { assert(read->reserved_60[i] == written->reserved_60[i]); }
}

/* Trade Inquiry Out Message: written and read back, then read and written back */
static void check_trade_inquiry_out_message(void) {
  TradeInquiryOutMessage sent;
  TradeInquiryOutMessage got;
  uint8_t wire[170];
  uint8_t again[170];

  any_trade_inquiry_out_message(&sent);
  assert(encode_trade_inquiry_out_message(&sent, wire, 0) == 170);
  lies_trade_inquiry_out_message(&sent, wire, 0);
  assert(decode_trade_inquiry_out_message(&got, wire, 0) == 170);
  equal_trade_inquiry_out_message(&got, &sent);

  for (size_t i = 0; i < 170; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_inquiry_out_message(&got, wire, 0) == 170);
  assert(encode_trade_inquiry_out_message(&got, again, 0) == 170);
  for (size_t i = 0; i < 170; i++) { assert(again[i] == wire[i]); }
}

/* ---- Update Local Database Header Message: 2 bytes --------------------------- */

/* Sent as UPDATE_LOCALDB_HEADER */
typedef struct {
  uint8_t reserved_2[2];  /* bytes 0 to 1 */
} UpdateLocalDatabaseHeaderMessage;

/* any Update Local Database Header Message at all: every byte one the checker chooses */
static void any_update_local_database_header_message(UpdateLocalDatabaseHeaderMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
}

/* Update Local Database Header Message to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_update_local_database_header_message(const UpdateLocalDatabaseHeaderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }

  return at;
}

/* Update Local Database Header Message off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_update_local_database_header_message(UpdateLocalDatabaseHeaderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }

  return at;
}

/* every field of Update Local Database Header Message lies on the wire at its own offset */
static void lies_update_local_database_header_message(const UpdateLocalDatabaseHeaderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->reserved_2[i]); }
}

/* what was read of Update Local Database Header Message is what was written, byte for byte */
static void equal_update_local_database_header_message(const UpdateLocalDatabaseHeaderMessage *read, const UpdateLocalDatabaseHeaderMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
}

/* Update Local Database Header Message: written and read back, then read and written back */
static void check_update_local_database_header_message(void) {
  UpdateLocalDatabaseHeaderMessage sent;
  UpdateLocalDatabaseHeaderMessage got;
  uint8_t wire[2];
  uint8_t again[2];

  any_update_local_database_header_message(&sent);
  assert(encode_update_local_database_header_message(&sent, wire, 0) == 2);
  lies_update_local_database_header_message(&sent, wire, 0);
  assert(decode_update_local_database_header_message(&got, wire, 0) == 2);
  equal_update_local_database_header_message(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_update_local_database_header_message(&got, wire, 0) == 2);
  assert(encode_update_local_database_header_message(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Update Local Database Trailer Message: 2 bytes -------------------------- */

/* Sent as UPDATE_LOCALDB_TRAILER */
typedef struct {
  uint8_t reserved_2[2];  /* bytes 0 to 1 */
} UpdateLocalDatabaseTrailerMessage;

/* any Update Local Database Trailer Message at all: every byte one the checker chooses */
static void any_update_local_database_trailer_message(UpdateLocalDatabaseTrailerMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
}

/* Update Local Database Trailer Message to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_update_local_database_trailer_message(const UpdateLocalDatabaseTrailerMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }

  return at;
}

/* Update Local Database Trailer Message off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_update_local_database_trailer_message(UpdateLocalDatabaseTrailerMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }

  return at;
}

/* every field of Update Local Database Trailer Message lies on the wire at its own offset */
static void lies_update_local_database_trailer_message(const UpdateLocalDatabaseTrailerMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->reserved_2[i]); }
}

/* what was read of Update Local Database Trailer Message is what was written, byte for byte */
static void equal_update_local_database_trailer_message(const UpdateLocalDatabaseTrailerMessage *read, const UpdateLocalDatabaseTrailerMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
}

/* Update Local Database Trailer Message: written and read back, then read and written back */
static void check_update_local_database_trailer_message(void) {
  UpdateLocalDatabaseTrailerMessage sent;
  UpdateLocalDatabaseTrailerMessage got;
  uint8_t wire[2];
  uint8_t again[2];

  any_update_local_database_trailer_message(&sent);
  assert(encode_update_local_database_trailer_message(&sent, wire, 0) == 2);
  lies_update_local_database_trailer_message(&sent, wire, 0);
  assert(decode_update_local_database_trailer_message(&got, wire, 0) == 2);
  equal_update_local_database_trailer_message(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_update_local_database_trailer_message(&got, wire, 0) == 2);
  assert(encode_update_local_database_trailer_message(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- User Unlock Approval Rejection Message: 4 bytes ------------------------- */

/* Sent as USER_ADDR_UNLOCK_APPROVE_OUT, USER_ADDR_UNLOCK_REJECT_OUT */
typedef struct {
  uint8_t user_id[4];  /* bytes 0 to 3 */
} UserUnlockApprovalRejectionMessage;

/* any User Unlock Approval Rejection Message at all: every byte one the checker chooses */
static void any_user_unlock_approval_rejection_message(UserUnlockApprovalRejectionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
}

/* User Unlock Approval Rejection Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_user_unlock_approval_rejection_message(const UserUnlockApprovalRejectionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }

  return at;
}

/* User Unlock Approval Rejection Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_user_unlock_approval_rejection_message(UserUnlockApprovalRejectionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }

  return at;
}

/* every field of User Unlock Approval Rejection Message lies on the wire at its own offset */
static void lies_user_unlock_approval_rejection_message(const UserUnlockApprovalRejectionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
}

/* what was read of User Unlock Approval Rejection Message is what was written, byte for byte */
static void equal_user_unlock_approval_rejection_message(const UserUnlockApprovalRejectionMessage *read, const UserUnlockApprovalRejectionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
}

/* User Unlock Approval Rejection Message: written and read back, then read and written back */
static void check_user_unlock_approval_rejection_message(void) {
  UserUnlockApprovalRejectionMessage sent;
  UserUnlockApprovalRejectionMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_user_unlock_approval_rejection_message(&sent);
  assert(encode_user_unlock_approval_rejection_message(&sent, wire, 0) == 4);
  lies_user_unlock_approval_rejection_message(&sent, wire, 0);
  assert(decode_user_unlock_approval_rejection_message(&got, wire, 0) == 4);
  equal_user_unlock_approval_rejection_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_user_unlock_approval_rejection_message(&got, wire, 0) == 4);
  assert(encode_user_unlock_approval_rejection_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- User Unlock Requested Response Message: 4 bytes ------------------------- */

/* Sent as USER_ADDR_UNLOCK_OUT */
typedef struct {
  uint8_t user_id[4];  /* bytes 0 to 3 */
} UserUnlockRequestedResponseMessage;

/* any User Unlock Requested Response Message at all: every byte one the checker chooses */
static void any_user_unlock_requested_response_message(UserUnlockRequestedResponseMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
}

/* User Unlock Requested Response Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_user_unlock_requested_response_message(const UserUnlockRequestedResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }

  return at;
}

/* User Unlock Requested Response Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_user_unlock_requested_response_message(UserUnlockRequestedResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }

  return at;
}

/* every field of User Unlock Requested Response Message lies on the wire at its own offset */
static void lies_user_unlock_requested_response_message(const UserUnlockRequestedResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
}

/* what was read of User Unlock Requested Response Message is what was written, byte for byte */
static void equal_user_unlock_requested_response_message(const UserUnlockRequestedResponseMessage *read, const UserUnlockRequestedResponseMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
}

/* User Unlock Requested Response Message: written and read back, then read and written back */
static void check_user_unlock_requested_response_message(void) {
  UserUnlockRequestedResponseMessage sent;
  UserUnlockRequestedResponseMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_user_unlock_requested_response_message(&sent);
  assert(encode_user_unlock_requested_response_message(&sent, wire, 0) == 4);
  lies_user_unlock_requested_response_message(&sent, wire, 0);
  assert(decode_user_unlock_requested_response_message(&got, wire, 0) == 4);
  equal_user_unlock_requested_response_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_user_unlock_requested_response_message(&got, wire, 0) == 4);
  assert(encode_user_unlock_requested_response_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Modification Cancellation Status Response Message: 6 bytes -------- */

/* Sent as TRD_MOD_CXL_STATUS_CHANGE _OUT */
typedef struct {
  uint8_t user_id[4];       /* bytes 0 to 3 */
  uint8_t trd_mod_cxl_bit;  /* byte 4 */
  uint8_t reserved_1;       /* byte 5 */
} TradeModificationCancellationStatusResponseMessage;

/* any Trade Modification Cancellation Status Response Message at all: every byte one the checker chooses */
static void any_trade_modification_cancellation_status_response_message(TradeModificationCancellationStatusResponseMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  record->trd_mod_cxl_bit = arbitrary();
  record->reserved_1 = arbitrary();
}

/* Trade Modification Cancellation Status Response Message to the wire: 6 bytes from at, returning where the next byte goes */
static size_t encode_trade_modification_cancellation_status_response_message(const TradeModificationCancellationStatusResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  wire[at++] = record->trd_mod_cxl_bit;
  wire[at++] = record->reserved_1;

  return at;
}

/* Trade Modification Cancellation Status Response Message off the wire: 6 bytes from at, returning where the next byte lies */
static size_t decode_trade_modification_cancellation_status_response_message(TradeModificationCancellationStatusResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  record->trd_mod_cxl_bit = wire[at++];
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Trade Modification Cancellation Status Response Message lies on the wire at its own offset */
static void lies_trade_modification_cancellation_status_response_message(const TradeModificationCancellationStatusResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  assert(wire[at + 4] == record->trd_mod_cxl_bit);
  assert(wire[at + 5] == record->reserved_1);
}

/* what was read of Trade Modification Cancellation Status Response Message is what was written, byte for byte */
static void equal_trade_modification_cancellation_status_response_message(const TradeModificationCancellationStatusResponseMessage *read, const TradeModificationCancellationStatusResponseMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  assert(read->trd_mod_cxl_bit == written->trd_mod_cxl_bit);
  assert(read->reserved_1 == written->reserved_1);
}

/* Trade Modification Cancellation Status Response Message: written and read back, then read and written back */
static void check_trade_modification_cancellation_status_response_message(void) {
  TradeModificationCancellationStatusResponseMessage sent;
  TradeModificationCancellationStatusResponseMessage got;
  uint8_t wire[6];
  uint8_t again[6];

  any_trade_modification_cancellation_status_response_message(&sent);
  assert(encode_trade_modification_cancellation_status_response_message(&sent, wire, 0) == 6);
  lies_trade_modification_cancellation_status_response_message(&sent, wire, 0);
  assert(decode_trade_modification_cancellation_status_response_message(&got, wire, 0) == 6);
  equal_trade_modification_cancellation_status_response_message(&got, &sent);

  for (size_t i = 0; i < 6; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_modification_cancellation_status_response_message(&got, wire, 0) == 6);
  assert(encode_trade_modification_cancellation_status_response_message(&got, again, 0) == 6);
  for (size_t i = 0; i < 6; i++) { assert(again[i] == wire[i]); }
}

/* ---- Inner Header: 40 bytes -------------------------------------------------- */

/* Forty byte header prefacing each downloaded record */
typedef struct {
  uint8_t inner_trader_id[4];         /* bytes 0 to 3 */
  uint8_t inner_log_time[4];          /* bytes 4 to 7 */
  uint8_t inner_alpha_char[2];        /* bytes 8 to 9 */
  uint8_t inner_transaction_code[2];  /* bytes 10 to 11 */
  uint8_t inner_error_code[2];        /* bytes 12 to 13 */
  uint8_t inner_timestamp[8];         /* bytes 14 to 21 */
  uint8_t inner_time_stamp_1[8];      /* bytes 22 to 29 */
  uint8_t inner_time_stamp_2[8];      /* bytes 30 to 37 */
  uint8_t inner_message_length[2];    /* bytes 38 to 39 */
} InnerHeader;

/* any Inner Header at all: every byte one the checker chooses */
static void any_inner_header(InnerHeader *record) {
  for (size_t i = 0; i < 4; i++) { record->inner_trader_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->inner_log_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->inner_alpha_char[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->inner_transaction_code[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->inner_error_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->inner_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->inner_time_stamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->inner_time_stamp_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->inner_message_length[i] = arbitrary(); }
}

/* Inner Header to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_inner_header(const InnerHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->inner_trader_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->inner_log_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->inner_alpha_char[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->inner_transaction_code[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->inner_error_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->inner_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->inner_time_stamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->inner_time_stamp_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->inner_message_length[i]; }

  return at;
}

/* Inner Header off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_inner_header(InnerHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->inner_trader_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->inner_log_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->inner_alpha_char[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->inner_transaction_code[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->inner_error_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->inner_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->inner_time_stamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->inner_time_stamp_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->inner_message_length[i] = wire[at++]; }

  return at;
}

/* every field of Inner Header lies on the wire at its own offset */
static void lies_inner_header(const InnerHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->inner_trader_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->inner_log_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->inner_alpha_char[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->inner_transaction_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->inner_error_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->inner_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->inner_time_stamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->inner_time_stamp_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->inner_message_length[i]); }
}

/* what was read of Inner Header is what was written, byte for byte */
static void equal_inner_header(const InnerHeader *read, const InnerHeader *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->inner_trader_id[i] == written->inner_trader_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->inner_log_time[i] == written->inner_log_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->inner_alpha_char[i] == written->inner_alpha_char[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->inner_transaction_code[i] == written->inner_transaction_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->inner_error_code[i] == written->inner_error_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->inner_timestamp[i] == written->inner_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->inner_time_stamp_1[i] == written->inner_time_stamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->inner_time_stamp_2[i] == written->inner_time_stamp_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->inner_message_length[i] == written->inner_message_length[i]); }
}

/* Inner Header: written and read back, then read and written back */
static void check_inner_header(void) {
  InnerHeader sent;
  InnerHeader got;
  uint8_t wire[40];
  uint8_t again[40];

  any_inner_header(&sent);
  assert(encode_inner_header(&sent, wire, 0) == 40);
  lies_inner_header(&sent, wire, 0);
  assert(decode_inner_header(&got, wire, 0) == 40);
  equal_inner_header(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_inner_header(&got, wire, 0) == 40);
  assert(encode_inner_header(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Contingency Broadcast Message: 204 bytes -------------------------------- */

/* Signals the start or end of an outage on one or all matching engine streams */
typedef struct {
  uint8_t stream_number[2];   /* bytes 0 to 1 */
  uint8_t outage_status[2];   /* bytes 2 to 3 */
  uint8_t reserved_200[200];  /* bytes 4 to 203 */
} ContingencyBroadcastMessage;

/* any Contingency Broadcast Message at all: every byte one the checker chooses */
static void any_contingency_broadcast_message(ContingencyBroadcastMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stream_number[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->outage_status[i] = arbitrary(); }
  for (size_t i = 0; i < 200; i++) { record->reserved_200[i] = arbitrary(); }
}

/* Contingency Broadcast Message to the wire: 204 bytes from at, returning where the next byte goes */
static size_t encode_contingency_broadcast_message(const ContingencyBroadcastMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stream_number[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->outage_status[i]; }
  for (size_t i = 0; i < 200; i++) { wire[at++] = record->reserved_200[i]; }

  return at;
}

/* Contingency Broadcast Message off the wire: 204 bytes from at, returning where the next byte lies */
static size_t decode_contingency_broadcast_message(ContingencyBroadcastMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stream_number[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->outage_status[i] = wire[at++]; }
  for (size_t i = 0; i < 200; i++) { record->reserved_200[i] = wire[at++]; }

  return at;
}

/* every field of Contingency Broadcast Message lies on the wire at its own offset */
static void lies_contingency_broadcast_message(const ContingencyBroadcastMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stream_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->outage_status[i]); }
  for (size_t i = 0; i < 200; i++) { assert(wire[at + 4 + i] == record->reserved_200[i]); }
}

/* what was read of Contingency Broadcast Message is what was written, byte for byte */
static void equal_contingency_broadcast_message(const ContingencyBroadcastMessage *read, const ContingencyBroadcastMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stream_number[i] == written->stream_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->outage_status[i] == written->outage_status[i]); }
  for (size_t i = 0; i < 200; i++) { assert(read->reserved_200[i] == written->reserved_200[i]); }
}

/* Contingency Broadcast Message: written and read back, then read and written back */
static void check_contingency_broadcast_message(void) {
  ContingencyBroadcastMessage sent;
  ContingencyBroadcastMessage got;
  uint8_t wire[204];
  uint8_t again[204];

  any_contingency_broadcast_message(&sent);
  assert(encode_contingency_broadcast_message(&sent, wire, 0) == 204);
  lies_contingency_broadcast_message(&sent, wire, 0);
  assert(decode_contingency_broadcast_message(&got, wire, 0) == 204);
  equal_contingency_broadcast_message(&got, &sent);

  for (size_t i = 0; i < 204; i++) { wire[i] = arbitrary(); }
  assert(decode_contingency_broadcast_message(&got, wire, 0) == 204);
  assert(encode_contingency_broadcast_message(&got, again, 0) == 204);
  for (size_t i = 0; i < 204; i++) { assert(again[i] == wire[i]); }
}

/* ---- Report Header Body: 64 bytes -------------------------------------------- */

/* Report Header Body */
typedef struct {
  uint8_t report_date[4];           /* bytes 0 to 3 */
  uint8_t user_type[2];             /* bytes 4 to 5 */
  uint8_t broker_id[5];             /* bytes 6 to 10 */
  uint8_t broker_name_char_25[25];  /* bytes 11 to 35 */
  uint8_t trader_number[2];         /* bytes 36 to 37 */
  uint8_t trader_name[26];          /* bytes 38 to 63 */
} ReportHeaderBody;

/* any Report Header Body at all: every byte one the checker chooses */
static void any_report_header_body(ReportHeaderBody *record) {
  for (size_t i = 0; i < 4; i++) { record->report_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->user_type[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->broker_name_char_25[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trader_number[i] = arbitrary(); }
  for (size_t i = 0; i < 26; i++) { record->trader_name[i] = arbitrary(); }
}

/* Report Header Body to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_report_header_body(const ReportHeaderBody *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->report_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->user_type[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->broker_id[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->broker_name_char_25[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trader_number[i]; }
  for (size_t i = 0; i < 26; i++) { wire[at++] = record->trader_name[i]; }

  return at;
}

/* Report Header Body off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_report_header_body(ReportHeaderBody *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->report_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->user_type[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->broker_name_char_25[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trader_number[i] = wire[at++]; }
  for (size_t i = 0; i < 26; i++) { record->trader_name[i] = wire[at++]; }

  return at;
}

/* every field of Report Header Body lies on the wire at its own offset */
static void lies_report_header_body(const ReportHeaderBody *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->report_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->user_type[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 6 + i] == record->broker_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 11 + i] == record->broker_name_char_25[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 36 + i] == record->trader_number[i]); }
  for (size_t i = 0; i < 26; i++) { assert(wire[at + 38 + i] == record->trader_name[i]); }
}

/* what was read of Report Header Body is what was written, byte for byte */
static void equal_report_header_body(const ReportHeaderBody *read, const ReportHeaderBody *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->report_date[i] == written->report_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->user_type[i] == written->user_type[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->broker_id[i] == written->broker_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->broker_name_char_25[i] == written->broker_name_char_25[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trader_number[i] == written->trader_number[i]); }
  for (size_t i = 0; i < 26; i++) { assert(read->trader_name[i] == written->trader_name[i]); }
}

/* Report Header Body: written and read back, then read and written back */
static void check_report_header_body(void) {
  ReportHeaderBody sent;
  ReportHeaderBody got;
  uint8_t wire[64];
  uint8_t again[64];

  any_report_header_body(&sent);
  assert(encode_report_header_body(&sent, wire, 0) == 64);
  lies_report_header_body(&sent, wire, 0);
  assert(decode_report_header_body(&got, wire, 0) == 64);
  equal_report_header_body(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_report_header_body(&got, wire, 0) == 64);
  assert(encode_report_header_body(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- Report Trailer Body: 5 bytes -------------------------------------------- */

/* Report Trailer Body */
typedef struct {
  uint8_t number_of_records_long_4[4];  /* bytes 0 to 3 */
  uint8_t reserved_1;                   /* byte 4 */
} ReportTrailerBody;

/* any Report Trailer Body at all: every byte one the checker chooses */
static void any_report_trailer_body(ReportTrailerBody *record) {
  for (size_t i = 0; i < 4; i++) { record->number_of_records_long_4[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
}

/* Report Trailer Body to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_report_trailer_body(const ReportTrailerBody *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->number_of_records_long_4[i]; }
  wire[at++] = record->reserved_1;

  return at;
}

/* Report Trailer Body off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_report_trailer_body(ReportTrailerBody *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->number_of_records_long_4[i] = wire[at++]; }
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Report Trailer Body lies on the wire at its own offset */
static void lies_report_trailer_body(const ReportTrailerBody *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->number_of_records_long_4[i]); }
  assert(wire[at + 4] == record->reserved_1);
}

/* what was read of Report Trailer Body is what was written, byte for byte */
static void equal_report_trailer_body(const ReportTrailerBody *read, const ReportTrailerBody *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->number_of_records_long_4[i] == written->number_of_records_long_4[i]); }
  assert(read->reserved_1 == written->reserved_1);
}

/* Report Trailer Body: written and read back, then read and written back */
static void check_report_trailer_body(void) {
  ReportTrailerBody sent;
  ReportTrailerBody got;
  uint8_t wire[5];
  uint8_t again[5];

  any_report_trailer_body(&sent);
  assert(encode_report_trailer_body(&sent, wire, 0) == 5);
  lies_report_trailer_body(&sent, wire, 0);
  assert(decode_report_trailer_body(&got, wire, 0) == 5);
  equal_report_trailer_body(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_report_trailer_body(&got, wire, 0) == 5);
  assert(encode_report_trailer_body(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quick Acknowledgement Message: 20 bytes --------------------------------- */

/* Immediate acknowledgement of a trimmed order entry, modification or cancellation request, answered on the separate port of the gateway router server */
typedef struct {
  uint8_t trader_id[4];       /* bytes 0 to 3 */
  uint8_t timestamp[8];       /* bytes 4 to 11 */
  uint8_t reference[4];       /* bytes 12 to 15 */
  uint8_t error_code[2];      /* bytes 16 to 17 */
  uint8_t message_length[2];  /* bytes 18 to 19 */
} QuickAcknowledgementMessage;

/* any Quick Acknowledgement Message at all: every byte one the checker chooses */
static void any_quick_acknowledgement_message(QuickAcknowledgementMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reference[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->error_code[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
}

/* Quick Acknowledgement Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_quick_acknowledgement_message(const QuickAcknowledgementMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trader_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reference[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->error_code[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }

  return at;
}

/* Quick Acknowledgement Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_quick_acknowledgement_message(QuickAcknowledgementMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reference[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->error_code[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }

  return at;
}

/* every field of Quick Acknowledgement Message lies on the wire at its own offset */
static void lies_quick_acknowledgement_message(const QuickAcknowledgementMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->trader_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->reference[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->error_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->message_length[i]); }
}

/* what was read of Quick Acknowledgement Message is what was written, byte for byte */
static void equal_quick_acknowledgement_message(const QuickAcknowledgementMessage *read, const QuickAcknowledgementMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reference[i] == written->reference[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->error_code[i] == written->error_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
}

/* Quick Acknowledgement Message: written and read back, then read and written back */
static void check_quick_acknowledgement_message(void) {
  QuickAcknowledgementMessage sent;
  QuickAcknowledgementMessage got;
  uint8_t wire[20];
  uint8_t again[20];

  any_quick_acknowledgement_message(&sent);
  assert(encode_quick_acknowledgement_message(&sent, wire, 0) == 20);
  lies_quick_acknowledgement_message(&sent, wire, 0);
  assert(decode_quick_acknowledgement_message(&got, wire, 0) == 20);
  equal_quick_acknowledgement_message(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_quick_acknowledgement_message(&got, wire, 0) == 20);
  assert(encode_quick_acknowledgement_message(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_cancel_on_logout_status_response_message();
  check_sec_info();
  check_error_response_message();
  check_box_sign_on_response_message();
  check_existing_encryption_tail();
  check_new_encryption_tail();
  check_control_message_to_trader_message();
  check_password_reset_out_message();
  check_eligiblity_indicators();
  check_purpose();
  check_security_eligible_indicators();
  check_system_information_message();
  check_trade_inquiry_out_message();
  check_update_local_database_header_message();
  check_update_local_database_trailer_message();
  check_user_unlock_approval_rejection_message();
  check_user_unlock_requested_response_message();
  check_trade_modification_cancellation_status_response_message();
  check_inner_header();
  check_contingency_broadcast_message();
  check_report_header_body();
  check_report_trailer_body();
  check_quick_acknowledgement_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
