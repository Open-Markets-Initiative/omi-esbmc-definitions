// imperative/snapshot/IntelligentCross_Snapshot_v1_08_Client.c
/*
 * Imperative Execution Intelligent Cross Tcp Snapshot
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
 *   - a Reassemble rule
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

/* ---- Client Packet Header: 3 bytes ------------------------------------------- */

/* Header of a TCPOut message sent by the client */
typedef struct {
  uint8_t length[2];            /* bytes 0 to 1 */
  uint8_t client_message_type;  /* byte 2 */
} ClientPacketHeader;

/* any Client Packet Header at all: every byte one the checker chooses */
static void any_client_packet_header(ClientPacketHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->length[i] = arbitrary(); }
  record->client_message_type = arbitrary();
}

/* Client Packet Header to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_client_packet_header(const ClientPacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->length[i]; }
  wire[at++] = record->client_message_type;

  return at;
}

/* Client Packet Header off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_client_packet_header(ClientPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->length[i] = wire[at++]; }
  record->client_message_type = wire[at++];

  return at;
}

/* every field of Client Packet Header lies on the wire at its own offset */
static void lies_client_packet_header(const ClientPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->length[i]); }
  assert(wire[at + 2] == record->client_message_type);
}

/* what was read of Client Packet Header is what was written, byte for byte */
static void equal_client_packet_header(const ClientPacketHeader *read, const ClientPacketHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->length[i] == written->length[i]); }
  assert(read->client_message_type == written->client_message_type);
}

/* Client Packet Header: written and read back, then read and written back */
static void check_client_packet_header(void) {
  ClientPacketHeader sent;
  ClientPacketHeader got;
  uint8_t wire[3];
  uint8_t again[3];

  any_client_packet_header(&sent);
  assert(encode_client_packet_header(&sent, wire, 0) == 3);
  lies_client_packet_header(&sent, wire, 0);
  assert(decode_client_packet_header(&got, wire, 0) == 3);
  equal_client_packet_header(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_client_packet_header(&got, wire, 0) == 3);
  assert(encode_client_packet_header(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Message: 46 bytes ------------------------------------------------- */

/* The client must login to the server before it will receive data */
typedef struct {
  uint8_t user[6];                   /* bytes 0 to 5 */
  uint8_t pass[10];                  /* bytes 6 to 15 */
  uint8_t market_day_identifier[9];  /* bytes 16 to 24 */
  uint8_t feed_identifier;           /* byte 25 */
  uint8_t login_sequence[20];        /* bytes 26 to 45 */
} LoginMessage;

/* any Login Message at all: every byte one the checker chooses */
static void any_login_message(LoginMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->user[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->pass[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->market_day_identifier[i] = arbitrary(); }
  record->feed_identifier = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->login_sequence[i] = arbitrary(); }
}

/* Login Message to the wire: 46 bytes from at, returning where the next byte goes */
static size_t encode_login_message(const LoginMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->user[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->pass[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->market_day_identifier[i]; }
  wire[at++] = record->feed_identifier;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->login_sequence[i]; }

  return at;
}

/* Login Message off the wire: 46 bytes from at, returning where the next byte lies */
static size_t decode_login_message(LoginMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->user[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->pass[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->market_day_identifier[i] = wire[at++]; }
  record->feed_identifier = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->login_sequence[i] = wire[at++]; }

  return at;
}

/* every field of Login Message lies on the wire at its own offset */
static void lies_login_message(const LoginMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->user[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 6 + i] == record->pass[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 16 + i] == record->market_day_identifier[i]); }
  assert(wire[at + 25] == record->feed_identifier);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 26 + i] == record->login_sequence[i]); }
}

/* what was read of Login Message is what was written, byte for byte */
static void equal_login_message(const LoginMessage *read, const LoginMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->user[i] == written->user[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->pass[i] == written->pass[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->market_day_identifier[i] == written->market_day_identifier[i]); }
  assert(read->feed_identifier == written->feed_identifier);
  for (size_t i = 0; i < 20; i++) { assert(read->login_sequence[i] == written->login_sequence[i]); }
}

/* Login Message: written and read back, then read and written back */
static void check_login_message(void) {
  LoginMessage sent;
  LoginMessage got;
  uint8_t wire[46];
  uint8_t again[46];

  any_login_message(&sent);
  assert(encode_login_message(&sent, wire, 0) == 46);
  lies_login_message(&sent, wire, 0);
  assert(decode_login_message(&got, wire, 0) == 46);
  equal_login_message(&got, &sent);

  for (size_t i = 0; i < 46; i++) { wire[i] = arbitrary(); }
  assert(decode_login_message(&got, wire, 0) == 46);
  assert(encode_login_message(&got, again, 0) == 46);
  for (size_t i = 0; i < 46; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_client_packet_header();
  check_login_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
