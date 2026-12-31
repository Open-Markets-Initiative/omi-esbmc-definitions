// athex/oasis/controlchannel/Athex_Oasis_ControlChannel_v5_1_Server.c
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

/* ---- Server Message Header: 2 bytes ------------------------------------------ */

/* Two characters opening every control message sent by the server, naming the message */
typedef struct {
  uint8_t server_message_type[2];  /* bytes 0 to 1 */
} ServerMessageHeader;

/* any Server Message Header at all: every byte one the checker chooses */
static void any_server_message_header(ServerMessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->server_message_type[i] = arbitrary(); }
}

/* Server Message Header to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_server_message_header(const ServerMessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->server_message_type[i]; }

  return at;
}

/* Server Message Header off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_server_message_header(ServerMessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->server_message_type[i] = wire[at++]; }

  return at;
}

/* every field of Server Message Header lies on the wire at its own offset */
static void lies_server_message_header(const ServerMessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->server_message_type[i]); }
}

/* what was read of Server Message Header is what was written, byte for byte */
static void equal_server_message_header(const ServerMessageHeader *read, const ServerMessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->server_message_type[i] == written->server_message_type[i]); }
}

/* Server Message Header: written and read back, then read and written back */
static void check_server_message_header(void) {
  ServerMessageHeader sent;
  ServerMessageHeader got;
  uint8_t wire[2];
  uint8_t again[2];

  any_server_message_header(&sent);
  assert(encode_server_message_header(&sent, wire, 0) == 2);
  lies_server_message_header(&sent, wire, 0);
  assert(decode_server_message_header(&got, wire, 0) == 2);
  equal_server_message_header(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_server_message_header(&got, wire, 0) == 2);
  assert(encode_server_message_header(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Server Login Message: 6 bytes ------------------------------------------- */

/* Sent by the Iocp in reply to a client's 'CL' request */
typedef struct {
  uint8_t result[2];  /* bytes 0 to 1 */
  uint8_t snum[4];    /* bytes 2 to 5 */
} ServerLoginMessage;

/* any Server Login Message at all: every byte one the checker chooses */
static void any_server_login_message(ServerLoginMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->result[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->snum[i] = arbitrary(); }
}

/* Server Login Message to the wire: 6 bytes from at, returning where the next byte goes */
static size_t encode_server_login_message(const ServerLoginMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->result[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snum[i]; }

  return at;
}

/* Server Login Message off the wire: 6 bytes from at, returning where the next byte lies */
static size_t decode_server_login_message(ServerLoginMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->result[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->snum[i] = wire[at++]; }

  return at;
}

/* every field of Server Login Message lies on the wire at its own offset */
static void lies_server_login_message(const ServerLoginMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->result[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->snum[i]); }
}

/* what was read of Server Login Message is what was written, byte for byte */
static void equal_server_login_message(const ServerLoginMessage *read, const ServerLoginMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->result[i] == written->result[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->snum[i] == written->snum[i]); }
}

/* Server Login Message: written and read back, then read and written back */
static void check_server_login_message(void) {
  ServerLoginMessage sent;
  ServerLoginMessage got;
  uint8_t wire[6];
  uint8_t again[6];

  any_server_login_message(&sent);
  assert(encode_server_login_message(&sent, wire, 0) == 6);
  lies_server_login_message(&sent, wire, 0);
  assert(decode_server_login_message(&got, wire, 0) == 6);
  equal_server_login_message(&got, &sent);

  for (size_t i = 0; i < 6; i++) { wire[i] = arbitrary(); }
  assert(decode_server_login_message(&got, wire, 0) == 6);
  assert(encode_server_login_message(&got, again, 0) == 6);
  for (size_t i = 0; i < 6; i++) { assert(again[i] == wire[i]); }
}

/* ---- Server Close Connection Message: 7 bytes -------------------------------- */

/* Sent by the Iocp in reply to a client's 'CC' request */
typedef struct {
  uint8_t result[2];  /* bytes 0 to 1 */
  uint8_t snum[4];    /* bytes 2 to 5 */
  uint8_t channel;    /* byte 6 */
} ServerCloseConnectionMessage;

/* any Server Close Connection Message at all: every byte one the checker chooses */
static void any_server_close_connection_message(ServerCloseConnectionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->result[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->snum[i] = arbitrary(); }
  record->channel = arbitrary();
}

/* Server Close Connection Message to the wire: 7 bytes from at, returning where the next byte goes */
static size_t encode_server_close_connection_message(const ServerCloseConnectionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->result[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snum[i]; }
  wire[at++] = record->channel;

  return at;
}

/* Server Close Connection Message off the wire: 7 bytes from at, returning where the next byte lies */
static size_t decode_server_close_connection_message(ServerCloseConnectionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->result[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->snum[i] = wire[at++]; }
  record->channel = wire[at++];

  return at;
}

/* every field of Server Close Connection Message lies on the wire at its own offset */
static void lies_server_close_connection_message(const ServerCloseConnectionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->result[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->snum[i]); }
  assert(wire[at + 6] == record->channel);
}

/* what was read of Server Close Connection Message is what was written, byte for byte */
static void equal_server_close_connection_message(const ServerCloseConnectionMessage *read, const ServerCloseConnectionMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->result[i] == written->result[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->snum[i] == written->snum[i]); }
  assert(read->channel == written->channel);
}

/* Server Close Connection Message: written and read back, then read and written back */
static void check_server_close_connection_message(void) {
  ServerCloseConnectionMessage sent;
  ServerCloseConnectionMessage got;
  uint8_t wire[7];
  uint8_t again[7];

  any_server_close_connection_message(&sent);
  assert(encode_server_close_connection_message(&sent, wire, 0) == 7);
  lies_server_close_connection_message(&sent, wire, 0);
  assert(decode_server_close_connection_message(&got, wire, 0) == 7);
  equal_server_close_connection_message(&got, &sent);

  for (size_t i = 0; i < 7; i++) { wire[i] = arbitrary(); }
  assert(decode_server_close_connection_message(&got, wire, 0) == 7);
  assert(encode_server_close_connection_message(&got, again, 0) == 7);
  for (size_t i = 0; i < 7; i++) { assert(again[i] == wire[i]); }
}

/* ---- Server Channel Status Message: 7 bytes ---------------------------------- */

/* Sent by the Iocp in reply to a client's 'CS' request */
typedef struct {
  uint8_t result[2];  /* bytes 0 to 1 */
  uint8_t snum[4];    /* bytes 2 to 5 */
  uint8_t channel;    /* byte 6 */
} ServerChannelStatusMessage;

/* any Server Channel Status Message at all: every byte one the checker chooses */
static void any_server_channel_status_message(ServerChannelStatusMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->result[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->snum[i] = arbitrary(); }
  record->channel = arbitrary();
}

/* Server Channel Status Message to the wire: 7 bytes from at, returning where the next byte goes */
static size_t encode_server_channel_status_message(const ServerChannelStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->result[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snum[i]; }
  wire[at++] = record->channel;

  return at;
}

/* Server Channel Status Message off the wire: 7 bytes from at, returning where the next byte lies */
static size_t decode_server_channel_status_message(ServerChannelStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->result[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->snum[i] = wire[at++]; }
  record->channel = wire[at++];

  return at;
}

/* every field of Server Channel Status Message lies on the wire at its own offset */
static void lies_server_channel_status_message(const ServerChannelStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->result[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->snum[i]); }
  assert(wire[at + 6] == record->channel);
}

/* what was read of Server Channel Status Message is what was written, byte for byte */
static void equal_server_channel_status_message(const ServerChannelStatusMessage *read, const ServerChannelStatusMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->result[i] == written->result[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->snum[i] == written->snum[i]); }
  assert(read->channel == written->channel);
}

/* Server Channel Status Message: written and read back, then read and written back */
static void check_server_channel_status_message(void) {
  ServerChannelStatusMessage sent;
  ServerChannelStatusMessage got;
  uint8_t wire[7];
  uint8_t again[7];

  any_server_channel_status_message(&sent);
  assert(encode_server_channel_status_message(&sent, wire, 0) == 7);
  lies_server_channel_status_message(&sent, wire, 0);
  assert(decode_server_channel_status_message(&got, wire, 0) == 7);
  equal_server_channel_status_message(&got, &sent);

  for (size_t i = 0; i < 7; i++) { wire[i] = arbitrary(); }
  assert(decode_server_channel_status_message(&got, wire, 0) == 7);
  assert(encode_server_channel_status_message(&got, again, 0) == 7);
  for (size_t i = 0; i < 7; i++) { assert(again[i] == wire[i]); }
}

/* ---- Server Transmission Message: 11 bytes ----------------------------------- */

/* Sent by the Iocp in reply to a client's 'CT' request */
typedef struct {
  uint8_t result[2];       /* bytes 0 to 1 */
  uint8_t snum[4];         /* bytes 2 to 5 */
  uint8_t state;           /* byte 6 */
  uint8_t lstpacksent[4];  /* bytes 7 to 10 */
} ServerTransmissionMessage;

/* any Server Transmission Message at all: every byte one the checker chooses */
static void any_server_transmission_message(ServerTransmissionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->result[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->snum[i] = arbitrary(); }
  record->state = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->lstpacksent[i] = arbitrary(); }
}

/* Server Transmission Message to the wire: 11 bytes from at, returning where the next byte goes */
static size_t encode_server_transmission_message(const ServerTransmissionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->result[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snum[i]; }
  wire[at++] = record->state;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->lstpacksent[i]; }

  return at;
}

/* Server Transmission Message off the wire: 11 bytes from at, returning where the next byte lies */
static size_t decode_server_transmission_message(ServerTransmissionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->result[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->snum[i] = wire[at++]; }
  record->state = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->lstpacksent[i] = wire[at++]; }

  return at;
}

/* every field of Server Transmission Message lies on the wire at its own offset */
static void lies_server_transmission_message(const ServerTransmissionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->result[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->snum[i]); }
  assert(wire[at + 6] == record->state);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 7 + i] == record->lstpacksent[i]); }
}

/* what was read of Server Transmission Message is what was written, byte for byte */
static void equal_server_transmission_message(const ServerTransmissionMessage *read, const ServerTransmissionMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->result[i] == written->result[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->snum[i] == written->snum[i]); }
  assert(read->state == written->state);
  for (size_t i = 0; i < 4; i++) { assert(read->lstpacksent[i] == written->lstpacksent[i]); }
}

/* Server Transmission Message: written and read back, then read and written back */
static void check_server_transmission_message(void) {
  ServerTransmissionMessage sent;
  ServerTransmissionMessage got;
  uint8_t wire[11];
  uint8_t again[11];

  any_server_transmission_message(&sent);
  assert(encode_server_transmission_message(&sent, wire, 0) == 11);
  lies_server_transmission_message(&sent, wire, 0);
  assert(decode_server_transmission_message(&got, wire, 0) == 11);
  equal_server_transmission_message(&got, &sent);

  for (size_t i = 0; i < 11; i++) { wire[i] = arbitrary(); }
  assert(decode_server_transmission_message(&got, wire, 0) == 11);
  assert(encode_server_transmission_message(&got, again, 0) == 11);
  for (size_t i = 0; i < 11; i++) { assert(again[i] == wire[i]); }
}

/* ---- Server Retransmission Message: 19 bytes --------------------------------- */

/* Sent by the Iocp in reply to a client's 'CR' request */
typedef struct {
  uint8_t result[2];   /* bytes 0 to 1 */
  uint8_t snum[4];     /* bytes 2 to 5 */
  uint8_t state;       /* byte 6 */
  uint8_t rid[4];      /* bytes 7 to 10 */
  uint8_t rrangeb[4];  /* bytes 11 to 14 */
  uint8_t rrangee[4];  /* bytes 15 to 18 */
} ServerRetransmissionMessage;

/* any Server Retransmission Message at all: every byte one the checker chooses */
static void any_server_retransmission_message(ServerRetransmissionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->result[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->snum[i] = arbitrary(); }
  record->state = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->rid[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rrangeb[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rrangee[i] = arbitrary(); }
}

/* Server Retransmission Message to the wire: 19 bytes from at, returning where the next byte goes */
static size_t encode_server_retransmission_message(const ServerRetransmissionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->result[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snum[i]; }
  wire[at++] = record->state;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rid[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rrangeb[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rrangee[i]; }

  return at;
}

/* Server Retransmission Message off the wire: 19 bytes from at, returning where the next byte lies */
static size_t decode_server_retransmission_message(ServerRetransmissionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->result[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->snum[i] = wire[at++]; }
  record->state = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->rid[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rrangeb[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rrangee[i] = wire[at++]; }

  return at;
}

/* every field of Server Retransmission Message lies on the wire at its own offset */
static void lies_server_retransmission_message(const ServerRetransmissionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->result[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->snum[i]); }
  assert(wire[at + 6] == record->state);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 7 + i] == record->rid[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 11 + i] == record->rrangeb[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 15 + i] == record->rrangee[i]); }
}

/* what was read of Server Retransmission Message is what was written, byte for byte */
static void equal_server_retransmission_message(const ServerRetransmissionMessage *read, const ServerRetransmissionMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->result[i] == written->result[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->snum[i] == written->snum[i]); }
  assert(read->state == written->state);
  for (size_t i = 0; i < 4; i++) { assert(read->rid[i] == written->rid[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rrangeb[i] == written->rrangeb[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rrangee[i] == written->rrangee[i]); }
}

/* Server Retransmission Message: written and read back, then read and written back */
static void check_server_retransmission_message(void) {
  ServerRetransmissionMessage sent;
  ServerRetransmissionMessage got;
  uint8_t wire[19];
  uint8_t again[19];

  any_server_retransmission_message(&sent);
  assert(encode_server_retransmission_message(&sent, wire, 0) == 19);
  lies_server_retransmission_message(&sent, wire, 0);
  assert(decode_server_retransmission_message(&got, wire, 0) == 19);
  equal_server_retransmission_message(&got, &sent);

  for (size_t i = 0; i < 19; i++) { wire[i] = arbitrary(); }
  assert(decode_server_retransmission_message(&got, wire, 0) == 19);
  assert(encode_server_retransmission_message(&got, again, 0) == 19);
  for (size_t i = 0; i < 19; i++) { assert(again[i] == wire[i]); }
}

/* ---- Server Authentication Challenge Message: 8 bytes ------------------------ */

/* First message of the authentication phase, carrying the random number the client computes its password hash with */
typedef struct {
  uint8_t snum[4];     /* bytes 0 to 3 */
  uint8_t randnum[4];  /* bytes 4 to 7 */
} ServerAuthenticationChallengeMessage;

/* any Server Authentication Challenge Message at all: every byte one the checker chooses */
static void any_server_authentication_challenge_message(ServerAuthenticationChallengeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->randnum[i] = arbitrary(); }
}

/* Server Authentication Challenge Message to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_server_authentication_challenge_message(const ServerAuthenticationChallengeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snum[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->randnum[i]; }

  return at;
}

/* Server Authentication Challenge Message off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_server_authentication_challenge_message(ServerAuthenticationChallengeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->randnum[i] = wire[at++]; }

  return at;
}

/* every field of Server Authentication Challenge Message lies on the wire at its own offset */
static void lies_server_authentication_challenge_message(const ServerAuthenticationChallengeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->snum[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->randnum[i]); }
}

/* what was read of Server Authentication Challenge Message is what was written, byte for byte */
static void equal_server_authentication_challenge_message(const ServerAuthenticationChallengeMessage *read, const ServerAuthenticationChallengeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->snum[i] == written->snum[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->randnum[i] == written->randnum[i]); }
}

/* Server Authentication Challenge Message: written and read back, then read and written back */
static void check_server_authentication_challenge_message(void) {
  ServerAuthenticationChallengeMessage sent;
  ServerAuthenticationChallengeMessage got;
  uint8_t wire[8];
  uint8_t again[8];

  any_server_authentication_challenge_message(&sent);
  assert(encode_server_authentication_challenge_message(&sent, wire, 0) == 8);
  lies_server_authentication_challenge_message(&sent, wire, 0);
  assert(decode_server_authentication_challenge_message(&got, wire, 0) == 8);
  equal_server_authentication_challenge_message(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_server_authentication_challenge_message(&got, wire, 0) == 8);
  assert(encode_server_authentication_challenge_message(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Server General Error Message: 7 bytes ----------------------------------- */

/* Sent by the Iocp when a systemic or transaction error occurs */
typedef struct {
  uint8_t snum[4];     /* bytes 0 to 3 */
  uint8_t errortype;   /* byte 4 */
  uint8_t errorid[2];  /* bytes 5 to 6 */
} ServerGeneralErrorMessage;

/* any Server General Error Message at all: every byte one the checker chooses */
static void any_server_general_error_message(ServerGeneralErrorMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = arbitrary(); }
  record->errortype = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->errorid[i] = arbitrary(); }
}

/* Server General Error Message to the wire: 7 bytes from at, returning where the next byte goes */
static size_t encode_server_general_error_message(const ServerGeneralErrorMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snum[i]; }
  wire[at++] = record->errortype;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->errorid[i]; }

  return at;
}

/* Server General Error Message off the wire: 7 bytes from at, returning where the next byte lies */
static size_t decode_server_general_error_message(ServerGeneralErrorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = wire[at++]; }
  record->errortype = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->errorid[i] = wire[at++]; }

  return at;
}

/* every field of Server General Error Message lies on the wire at its own offset */
static void lies_server_general_error_message(const ServerGeneralErrorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->snum[i]); }
  assert(wire[at + 4] == record->errortype);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 5 + i] == record->errorid[i]); }
}

/* what was read of Server General Error Message is what was written, byte for byte */
static void equal_server_general_error_message(const ServerGeneralErrorMessage *read, const ServerGeneralErrorMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->snum[i] == written->snum[i]); }
  assert(read->errortype == written->errortype);
  for (size_t i = 0; i < 2; i++) { assert(read->errorid[i] == written->errorid[i]); }
}

/* Server General Error Message: written and read back, then read and written back */
static void check_server_general_error_message(void) {
  ServerGeneralErrorMessage sent;
  ServerGeneralErrorMessage got;
  uint8_t wire[7];
  uint8_t again[7];

  any_server_general_error_message(&sent);
  assert(encode_server_general_error_message(&sent, wire, 0) == 7);
  lies_server_general_error_message(&sent, wire, 0);
  assert(decode_server_general_error_message(&got, wire, 0) == 7);
  equal_server_general_error_message(&got, &sent);

  for (size_t i = 0; i < 7; i++) { wire[i] = arbitrary(); }
  assert(decode_server_general_error_message(&got, wire, 0) == 7);
  assert(encode_server_general_error_message(&got, again, 0) == 7);
  for (size_t i = 0; i < 7; i++) { assert(again[i] == wire[i]); }
}

/* ---- Server General Notification Message: 11 bytes --------------------------- */

/* Sent by the Iocp when a systemic or transaction notification occurs */
typedef struct {
  uint8_t snum[4];     /* bytes 0 to 3 */
  uint8_t notiftype;   /* byte 4 */
  uint8_t notifid[2];  /* bytes 5 to 6 */
  uint8_t retrid[4];   /* bytes 7 to 10 */
} ServerGeneralNotificationMessage;

/* any Server General Notification Message at all: every byte one the checker chooses */
static void any_server_general_notification_message(ServerGeneralNotificationMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = arbitrary(); }
  record->notiftype = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->notifid[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->retrid[i] = arbitrary(); }
}

/* Server General Notification Message to the wire: 11 bytes from at, returning where the next byte goes */
static size_t encode_server_general_notification_message(const ServerGeneralNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->snum[i]; }
  wire[at++] = record->notiftype;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->notifid[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->retrid[i]; }

  return at;
}

/* Server General Notification Message off the wire: 11 bytes from at, returning where the next byte lies */
static size_t decode_server_general_notification_message(ServerGeneralNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->snum[i] = wire[at++]; }
  record->notiftype = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->notifid[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->retrid[i] = wire[at++]; }

  return at;
}

/* every field of Server General Notification Message lies on the wire at its own offset */
static void lies_server_general_notification_message(const ServerGeneralNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->snum[i]); }
  assert(wire[at + 4] == record->notiftype);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 5 + i] == record->notifid[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 7 + i] == record->retrid[i]); }
}

/* what was read of Server General Notification Message is what was written, byte for byte */
static void equal_server_general_notification_message(const ServerGeneralNotificationMessage *read, const ServerGeneralNotificationMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->snum[i] == written->snum[i]); }
  assert(read->notiftype == written->notiftype);
  for (size_t i = 0; i < 2; i++) { assert(read->notifid[i] == written->notifid[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->retrid[i] == written->retrid[i]); }
}

/* Server General Notification Message: written and read back, then read and written back */
static void check_server_general_notification_message(void) {
  ServerGeneralNotificationMessage sent;
  ServerGeneralNotificationMessage got;
  uint8_t wire[11];
  uint8_t again[11];

  any_server_general_notification_message(&sent);
  assert(encode_server_general_notification_message(&sent, wire, 0) == 11);
  lies_server_general_notification_message(&sent, wire, 0);
  assert(decode_server_general_notification_message(&got, wire, 0) == 11);
  equal_server_general_notification_message(&got, &sent);

  for (size_t i = 0; i < 11; i++) { wire[i] = arbitrary(); }
  assert(decode_server_general_notification_message(&got, wire, 0) == 11);
  assert(encode_server_general_notification_message(&got, again, 0) == 11);
  for (size_t i = 0; i < 11; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_server_message_header();
  check_server_login_message();
  check_server_close_connection_message();
  check_server_channel_status_message();
  check_server_transmission_message();
  check_server_retransmission_message();
  check_server_authentication_challenge_message();
  check_server_general_error_message();
  check_server_general_notification_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
