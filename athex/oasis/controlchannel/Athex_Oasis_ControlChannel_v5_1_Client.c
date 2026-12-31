// athex/oasis/controlchannel/Athex_Oasis_ControlChannel_v5_1_Client.c
/*
 * Athens Exchange Group Iocp Control Channel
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
 *   - the dispatch that chooses a message by its type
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

/* ---- Client Message Header: 2 bytes ------------------------------------------ */

/* Two characters opening every control message sent by the client, naming the message */
typedef struct {
  uint8_t client_message_type[2];  /* bytes 0 to 1 */
} ClientMessageHeader;

/* any Client Message Header at all: every byte one the checker chooses */
static void any_client_message_header(ClientMessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->client_message_type[i] = arbitrary(); }
}

/* Client Message Header to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_client_message_header(const ClientMessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->client_message_type[i]; }

  return at;
}

/* Client Message Header off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_client_message_header(ClientMessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->client_message_type[i] = wire[at++]; }

  return at;
}

/* every field of Client Message Header lies on the wire at its own offset */
static void lies_client_message_header(const ClientMessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->client_message_type[i]); }
}

/* what was read of Client Message Header is what was written, byte for byte */
static void equal_client_message_header(const ClientMessageHeader *read, const ClientMessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->client_message_type[i] == written->client_message_type[i]); }
}

/* Client Message Header: written and read back, then read and written back */
static void check_client_message_header(void) {
  ClientMessageHeader sent;
  ClientMessageHeader got;
  uint8_t wire[2];
  uint8_t again[2];

  any_client_message_header(&sent);
  assert(encode_client_message_header(&sent, wire, 0) == 2);
  lies_client_message_header(&sent, wire, 0);
  assert(decode_client_message_header(&got, wire, 0) == 2);
  equal_client_message_header(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_client_message_header(&got, wire, 0) == 2);
  assert(encode_client_message_header(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Client Login Message: 50 bytes ------------------------------------------ */

/* Sent by a client to authenticate itself immediately after establishing its control channel and receiving the 'AC' message */
typedef struct {
  uint8_t snum[4];               /* bytes 0 to 3 */
  uint8_t usernamehash[21];      /* bytes 4 to 24 */
  uint8_t userpasswordhash[21];  /* bytes 25 to 45 */
  uint8_t randomnum[4];          /* bytes 46 to 49 */
} ClientLoginMessage;

/* any Client Login Message at all: every byte one the checker chooses */
static void any_client_login_message(ClientLoginMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = arbitrary(); }
  for (size_t i = 0; i < 21; i++) { record->usernamehash[i] = arbitrary(); }
  for (size_t i = 0; i < 21; i++) { record->userpasswordhash[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->randomnum[i] = arbitrary(); }
}

/* Client Login Message to the wire: 50 bytes from at, returning where the next byte goes */
static size_t encode_client_login_message(const ClientLoginMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snum[i]; }
  for (size_t i = 0; i < 21; i++) { wire[at++] = record->usernamehash[i]; }
  for (size_t i = 0; i < 21; i++) { wire[at++] = record->userpasswordhash[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->randomnum[i]; }

  return at;
}

/* Client Login Message off the wire: 50 bytes from at, returning where the next byte lies */
static size_t decode_client_login_message(ClientLoginMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = wire[at++]; }
  for (size_t i = 0; i < 21; i++) { record->usernamehash[i] = wire[at++]; }
  for (size_t i = 0; i < 21; i++) { record->userpasswordhash[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->randomnum[i] = wire[at++]; }

  return at;
}

/* every field of Client Login Message lies on the wire at its own offset */
static void lies_client_login_message(const ClientLoginMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->snum[i]); }
  for (size_t i = 0; i < 21; i++) { assert(wire[at + 4 + i] == record->usernamehash[i]); }
  for (size_t i = 0; i < 21; i++) { assert(wire[at + 25 + i] == record->userpasswordhash[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 46 + i] == record->randomnum[i]); }
}

/* what was read of Client Login Message is what was written, byte for byte */
static void equal_client_login_message(const ClientLoginMessage *read, const ClientLoginMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->snum[i] == written->snum[i]); }
  for (size_t i = 0; i < 21; i++) { assert(read->usernamehash[i] == written->usernamehash[i]); }
  for (size_t i = 0; i < 21; i++) { assert(read->userpasswordhash[i] == written->userpasswordhash[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->randomnum[i] == written->randomnum[i]); }
}

/* Client Login Message: written and read back, then read and written back */
static void check_client_login_message(void) {
  ClientLoginMessage sent;
  ClientLoginMessage got;
  uint8_t wire[50];
  uint8_t again[50];

  any_client_login_message(&sent);
  assert(encode_client_login_message(&sent, wire, 0) == 50);
  lies_client_login_message(&sent, wire, 0);
  assert(decode_client_login_message(&got, wire, 0) == 50);
  equal_client_login_message(&got, &sent);

  for (size_t i = 0; i < 50; i++) { wire[i] = arbitrary(); }
  assert(decode_client_login_message(&got, wire, 0) == 50);
  assert(encode_client_login_message(&got, again, 0) == 50);
  for (size_t i = 0; i < 50; i++) { assert(again[i] == wire[i]); }
}

/* ---- Client Close Connection Message: 5 bytes -------------------------------- */

/* Sent by a client to terminate its control and/or data connection */
typedef struct {
  uint8_t snum[4];  /* bytes 0 to 3 */
  uint8_t channel;  /* byte 4 */
} ClientCloseConnectionMessage;

/* any Client Close Connection Message at all: every byte one the checker chooses */
static void any_client_close_connection_message(ClientCloseConnectionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = arbitrary(); }
  record->channel = arbitrary();
}

/* Client Close Connection Message to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_client_close_connection_message(const ClientCloseConnectionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snum[i]; }
  wire[at++] = record->channel;

  return at;
}

/* Client Close Connection Message off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_client_close_connection_message(ClientCloseConnectionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = wire[at++]; }
  record->channel = wire[at++];

  return at;
}

/* every field of Client Close Connection Message lies on the wire at its own offset */
static void lies_client_close_connection_message(const ClientCloseConnectionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->snum[i]); }
  assert(wire[at + 4] == record->channel);
}

/* what was read of Client Close Connection Message is what was written, byte for byte */
static void equal_client_close_connection_message(const ClientCloseConnectionMessage *read, const ClientCloseConnectionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->snum[i] == written->snum[i]); }
  assert(read->channel == written->channel);
}

/* Client Close Connection Message: written and read back, then read and written back */
static void check_client_close_connection_message(void) {
  ClientCloseConnectionMessage sent;
  ClientCloseConnectionMessage got;
  uint8_t wire[5];
  uint8_t again[5];

  any_client_close_connection_message(&sent);
  assert(encode_client_close_connection_message(&sent, wire, 0) == 5);
  lies_client_close_connection_message(&sent, wire, 0);
  assert(decode_client_close_connection_message(&got, wire, 0) == 5);
  equal_client_close_connection_message(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_client_close_connection_message(&got, wire, 0) == 5);
  assert(encode_client_close_connection_message(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Client Channel Status Message: 5 bytes ---------------------------------- */

/* Sent by a client to query the status of its control or data connection, also usable as a session keep alive */
typedef struct {
  uint8_t snum[4];  /* bytes 0 to 3 */
  uint8_t channel;  /* byte 4 */
} ClientChannelStatusMessage;

/* any Client Channel Status Message at all: every byte one the checker chooses */
static void any_client_channel_status_message(ClientChannelStatusMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = arbitrary(); }
  record->channel = arbitrary();
}

/* Client Channel Status Message to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_client_channel_status_message(const ClientChannelStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snum[i]; }
  wire[at++] = record->channel;

  return at;
}

/* Client Channel Status Message off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_client_channel_status_message(ClientChannelStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = wire[at++]; }
  record->channel = wire[at++];

  return at;
}

/* every field of Client Channel Status Message lies on the wire at its own offset */
static void lies_client_channel_status_message(const ClientChannelStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->snum[i]); }
  assert(wire[at + 4] == record->channel);
}

/* what was read of Client Channel Status Message is what was written, byte for byte */
static void equal_client_channel_status_message(const ClientChannelStatusMessage *read, const ClientChannelStatusMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->snum[i] == written->snum[i]); }
  assert(read->channel == written->channel);
}

/* Client Channel Status Message: written and read back, then read and written back */
static void check_client_channel_status_message(void) {
  ClientChannelStatusMessage sent;
  ClientChannelStatusMessage got;
  uint8_t wire[5];
  uint8_t again[5];

  any_client_channel_status_message(&sent);
  assert(encode_client_channel_status_message(&sent, wire, 0) == 5);
  lies_client_channel_status_message(&sent, wire, 0);
  assert(decode_client_channel_status_message(&got, wire, 0) == 5);
  equal_client_channel_status_message(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_client_channel_status_message(&got, wire, 0) == 5);
  assert(encode_client_channel_status_message(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Client Transmission Message: 10 bytes ----------------------------------- */

/* Sent by a client to begin or stop the dissemination of time-sensitive or relaxed data feed */
typedef struct {
  uint8_t snum[4];         /* bytes 0 to 3 */
  uint8_t state;           /* byte 4 */
  uint8_t dtype;           /* byte 5 */
  uint8_t lstpacksent[4];  /* bytes 6 to 9 */
} ClientTransmissionMessage;

/* any Client Transmission Message at all: every byte one the checker chooses */
static void any_client_transmission_message(ClientTransmissionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = arbitrary(); }
  record->state = arbitrary();
  record->dtype = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->lstpacksent[i] = arbitrary(); }
}

/* Client Transmission Message to the wire: 10 bytes from at, returning where the next byte goes */
static size_t encode_client_transmission_message(const ClientTransmissionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snum[i]; }
  wire[at++] = record->state;
  wire[at++] = record->dtype;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->lstpacksent[i]; }

  return at;
}

/* Client Transmission Message off the wire: 10 bytes from at, returning where the next byte lies */
static size_t decode_client_transmission_message(ClientTransmissionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = wire[at++]; }
  record->state = wire[at++];
  record->dtype = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->lstpacksent[i] = wire[at++]; }

  return at;
}

/* every field of Client Transmission Message lies on the wire at its own offset */
static void lies_client_transmission_message(const ClientTransmissionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->snum[i]); }
  assert(wire[at + 4] == record->state);
  assert(wire[at + 5] == record->dtype);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 6 + i] == record->lstpacksent[i]); }
}

/* what was read of Client Transmission Message is what was written, byte for byte */
static void equal_client_transmission_message(const ClientTransmissionMessage *read, const ClientTransmissionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->snum[i] == written->snum[i]); }
  assert(read->state == written->state);
  assert(read->dtype == written->dtype);
  for (size_t i = 0; i < 4; i++) { assert(read->lstpacksent[i] == written->lstpacksent[i]); }
}

/* Client Transmission Message: written and read back, then read and written back */
static void check_client_transmission_message(void) {
  ClientTransmissionMessage sent;
  ClientTransmissionMessage got;
  uint8_t wire[10];
  uint8_t again[10];

  any_client_transmission_message(&sent);
  assert(encode_client_transmission_message(&sent, wire, 0) == 10);
  lies_client_transmission_message(&sent, wire, 0);
  assert(decode_client_transmission_message(&got, wire, 0) == 10);
  equal_client_transmission_message(&got, &sent);

  for (size_t i = 0; i < 10; i++) { wire[i] = arbitrary(); }
  assert(decode_client_transmission_message(&got, wire, 0) == 10);
  assert(encode_client_transmission_message(&got, again, 0) == 10);
  for (size_t i = 0; i < 10; i++) { assert(again[i] == wire[i]); }
}

/* ---- Client Retransmission Message: 19 bytes --------------------------------- */

/* Sent by a client to begin, or to stop and purge, a retransmission */
typedef struct {
  uint8_t snum[4];     /* bytes 0 to 3 */
  uint8_t state;       /* byte 4 */
  uint8_t rid[4];      /* bytes 5 to 8 */
  uint8_t itype;       /* byte 9 */
  uint8_t rcateg;      /* byte 10 */
  uint8_t rrangeb[4];  /* bytes 11 to 14 */
  uint8_t rrangee[4];  /* bytes 15 to 18 */
} ClientRetransmissionMessage;

/* any Client Retransmission Message at all: every byte one the checker chooses */
static void any_client_retransmission_message(ClientRetransmissionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = arbitrary(); }
  record->state = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->rid[i] = arbitrary(); }
  record->itype = arbitrary();
  record->rcateg = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->rrangeb[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rrangee[i] = arbitrary(); }
}

/* Client Retransmission Message to the wire: 19 bytes from at, returning where the next byte goes */
static size_t encode_client_retransmission_message(const ClientRetransmissionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snum[i]; }
  wire[at++] = record->state;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rid[i]; }
  wire[at++] = record->itype;
  wire[at++] = record->rcateg;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rrangeb[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rrangee[i]; }

  return at;
}

/* Client Retransmission Message off the wire: 19 bytes from at, returning where the next byte lies */
static size_t decode_client_retransmission_message(ClientRetransmissionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = wire[at++]; }
  record->state = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->rid[i] = wire[at++]; }
  record->itype = wire[at++];
  record->rcateg = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->rrangeb[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rrangee[i] = wire[at++]; }

  return at;
}

/* every field of Client Retransmission Message lies on the wire at its own offset */
static void lies_client_retransmission_message(const ClientRetransmissionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->snum[i]); }
  assert(wire[at + 4] == record->state);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->rid[i]); }
  assert(wire[at + 9] == record->itype);
  assert(wire[at + 10] == record->rcateg);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 11 + i] == record->rrangeb[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 15 + i] == record->rrangee[i]); }
}

/* what was read of Client Retransmission Message is what was written, byte for byte */
static void equal_client_retransmission_message(const ClientRetransmissionMessage *read, const ClientRetransmissionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->snum[i] == written->snum[i]); }
  assert(read->state == written->state);
  for (size_t i = 0; i < 4; i++) { assert(read->rid[i] == written->rid[i]); }
  assert(read->itype == written->itype);
  assert(read->rcateg == written->rcateg);
  for (size_t i = 0; i < 4; i++) { assert(read->rrangeb[i] == written->rrangeb[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rrangee[i] == written->rrangee[i]); }
}

/* Client Retransmission Message: written and read back, then read and written back */
static void check_client_retransmission_message(void) {
  ClientRetransmissionMessage sent;
  ClientRetransmissionMessage got;
  uint8_t wire[19];
  uint8_t again[19];

  any_client_retransmission_message(&sent);
  assert(encode_client_retransmission_message(&sent, wire, 0) == 19);
  lies_client_retransmission_message(&sent, wire, 0);
  assert(decode_client_retransmission_message(&got, wire, 0) == 19);
  equal_client_retransmission_message(&got, &sent);

  for (size_t i = 0; i < 19; i++) { wire[i] = arbitrary(); }
  assert(decode_client_retransmission_message(&got, wire, 0) == 19);
  assert(encode_client_retransmission_message(&got, again, 0) == 19);
  for (size_t i = 0; i < 19; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_client_message_header();
  check_client_login_message();
  check_client_close_connection_message();
  check_client_channel_status_message();
  check_client_transmission_message();
  check_client_retransmission_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
