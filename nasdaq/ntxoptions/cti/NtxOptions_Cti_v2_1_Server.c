// nasdaq/ntxoptions/cti/NtxOptions_Cti_v2_1_Server.c
/*
 * National Association of Securities Dealers Automated Quotations (Nasdaq) Clearing Trade Interface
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

/* ---- Server Packet Header: 3 bytes ------------------------------------------- */

/* Packet header of a packet sent by the server */
typedef struct {
  uint8_t packet_length[2];    /* bytes 0 to 1 */
  uint8_t server_packet_type;  /* byte 2 */
} ServerPacketHeader;

/* any Server Packet Header at all: every byte one the checker chooses */
static void any_server_packet_header(ServerPacketHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->packet_length[i] = arbitrary(); }
  record->server_packet_type = arbitrary();
}

/* Server Packet Header to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_server_packet_header(const ServerPacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->packet_length[i]; }
  wire[at++] = record->server_packet_type;

  return at;
}

/* Server Packet Header off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_server_packet_header(ServerPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->packet_length[i] = wire[at++]; }
  record->server_packet_type = wire[at++];

  return at;
}

/* every field of Server Packet Header lies on the wire at its own offset */
static void lies_server_packet_header(const ServerPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->packet_length[i]); }
  assert(wire[at + 2] == record->server_packet_type);
}

/* what was read of Server Packet Header is what was written, byte for byte */
static void equal_server_packet_header(const ServerPacketHeader *read, const ServerPacketHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->packet_length[i] == written->packet_length[i]); }
  assert(read->server_packet_type == written->server_packet_type);
}

/* Server Packet Header: written and read back, then read and written back */
static void check_server_packet_header(void) {
  ServerPacketHeader sent;
  ServerPacketHeader got;
  uint8_t wire[3];
  uint8_t again[3];

  any_server_packet_header(&sent);
  assert(encode_server_packet_header(&sent, wire, 0) == 3);
  lies_server_packet_header(&sent, wire, 0);
  assert(decode_server_packet_header(&got, wire, 0) == 3);
  equal_server_packet_header(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_server_packet_header(&got, wire, 0) == 3);
  assert(encode_server_packet_header(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Accepted Packet: 30 bytes ----------------------------------------- */

/* The SoupBinTCP server sends a Login Accepted Packet in response to receiving a valid Login Request from the client */
typedef struct {
  uint8_t accepted_session[10];          /* bytes 0 to 9 */
  uint8_t accepted_sequence_number[20];  /* bytes 10 to 29 */
} LoginAcceptedPacket;

/* any Login Accepted Packet at all: every byte one the checker chooses */
static void any_login_accepted_packet(LoginAcceptedPacket *record) {
  for (size_t i = 0; i < 10; i++) { record->accepted_session[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->accepted_sequence_number[i] = arbitrary(); }
}

/* Login Accepted Packet to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_login_accepted_packet(const LoginAcceptedPacket *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->accepted_session[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->accepted_sequence_number[i]; }

  return at;
}

/* Login Accepted Packet off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_login_accepted_packet(LoginAcceptedPacket *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { record->accepted_session[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->accepted_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Login Accepted Packet lies on the wire at its own offset */
static void lies_login_accepted_packet(const LoginAcceptedPacket *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 0 + i] == record->accepted_session[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 10 + i] == record->accepted_sequence_number[i]); }
}

/* what was read of Login Accepted Packet is what was written, byte for byte */
static void equal_login_accepted_packet(const LoginAcceptedPacket *read, const LoginAcceptedPacket *written) {
  for (size_t i = 0; i < 10; i++) { assert(read->accepted_session[i] == written->accepted_session[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->accepted_sequence_number[i] == written->accepted_sequence_number[i]); }
}

/* Login Accepted Packet: written and read back, then read and written back */
static void check_login_accepted_packet(void) {
  LoginAcceptedPacket sent;
  LoginAcceptedPacket got;
  uint8_t wire[30];
  uint8_t again[30];

  any_login_accepted_packet(&sent);
  assert(encode_login_accepted_packet(&sent, wire, 0) == 30);
  lies_login_accepted_packet(&sent, wire, 0);
  assert(decode_login_accepted_packet(&got, wire, 0) == 30);
  equal_login_accepted_packet(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_login_accepted_packet(&got, wire, 0) == 30);
  assert(encode_login_accepted_packet(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Rejected Packet: 1 byte ------------------------------------------- */

/* The SoupBinTCP server sends this packet in response to an invalid Login Request Packet from the client */
typedef struct {
  uint8_t reject_reason_code;  /* byte 0 */
} LoginRejectedPacket;

/* any Login Rejected Packet at all: every byte one the checker chooses */
static void any_login_rejected_packet(LoginRejectedPacket *record) {
  record->reject_reason_code = arbitrary();
}

/* Login Rejected Packet to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_login_rejected_packet(const LoginRejectedPacket *record, uint8_t *wire, size_t at) {
  wire[at++] = record->reject_reason_code;

  return at;
}

/* Login Rejected Packet off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_login_rejected_packet(LoginRejectedPacket *record, const uint8_t *wire, size_t at) {
  record->reject_reason_code = wire[at++];

  return at;
}

/* every field of Login Rejected Packet lies on the wire at its own offset */
static void lies_login_rejected_packet(const LoginRejectedPacket *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->reject_reason_code);
}

/* what was read of Login Rejected Packet is what was written, byte for byte */
static void equal_login_rejected_packet(const LoginRejectedPacket *read, const LoginRejectedPacket *written) {
  assert(read->reject_reason_code == written->reject_reason_code);
}

/* Login Rejected Packet: written and read back, then read and written back */
static void check_login_rejected_packet(void) {
  LoginRejectedPacket sent;
  LoginRejectedPacket got;
  uint8_t wire[1];
  uint8_t again[1];

  any_login_rejected_packet(&sent);
  assert(encode_login_rejected_packet(&sent, wire, 0) == 1);
  lies_login_rejected_packet(&sent, wire, 0);
  assert(decode_login_rejected_packet(&got, wire, 0) == 1);
  equal_login_rejected_packet(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_login_rejected_packet(&got, wire, 0) == 1);
  assert(encode_login_rejected_packet(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Event Message: 10 bytes ------------------------------------------ */

/* The system event message is used to signal a ring wide event. */
typedef struct {
  uint8_t seconds[4];      /* bytes 0 to 3 */
  uint8_t nanoseconds[4];  /* bytes 4 to 7 */
  uint8_t version;         /* byte 8 */
  uint8_t event_code;      /* byte 9 */
} SystemEventMessage;

/* any System Event Message at all: every byte one the checker chooses */
static void any_system_event_message(SystemEventMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  record->version = arbitrary();
  record->event_code = arbitrary();
}

/* System Event Message to the wire: 10 bytes from at, returning where the next byte goes */
static size_t encode_system_event_message(const SystemEventMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  wire[at++] = record->version;
  wire[at++] = record->event_code;

  return at;
}

/* System Event Message off the wire: 10 bytes from at, returning where the next byte lies */
static size_t decode_system_event_message(SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  record->version = wire[at++];
  record->event_code = wire[at++];

  return at;
}

/* every field of System Event Message lies on the wire at its own offset */
static void lies_system_event_message(const SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->nanoseconds[i]); }
  assert(wire[at + 8] == record->version);
  assert(wire[at + 9] == record->event_code);
}

/* what was read of System Event Message is what was written, byte for byte */
static void equal_system_event_message(const SystemEventMessage *read, const SystemEventMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seconds[i] == written->seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  assert(read->version == written->version);
  assert(read->event_code == written->event_code);
}

/* System Event Message: written and read back, then read and written back */
static void check_system_event_message(void) {
  SystemEventMessage sent;
  SystemEventMessage got;
  uint8_t wire[10];
  uint8_t again[10];

  any_system_event_message(&sent);
  assert(encode_system_event_message(&sent, wire, 0) == 10);
  lies_system_event_message(&sent, wire, 0);
  assert(decode_system_event_message(&got, wire, 0) == 10);
  equal_system_event_message(&got, &sent);

  for (size_t i = 0; i < 10; i++) { wire[i] = arbitrary(); }
  assert(decode_system_event_message(&got, wire, 0) == 10);
  assert(encode_system_event_message(&got, again, 0) == 10);
  for (size_t i = 0; i < 10; i++) { assert(again[i] == wire[i]); }
}

/* ---- Options Directory Message: 47 bytes ------------------------------------- */

/* At the start of each trading day, the exchange disseminates directory messages for all symbols trading on a given ring. Sent once per symbol, typically before the Start of System Hours System Event; intra-day updates are sent as they occur. 48 bytes. */
typedef struct {
  uint8_t seconds[4];             /* bytes 0 to 3 */
  uint8_t nanoseconds[4];         /* bytes 4 to 7 */
  uint8_t version;                /* byte 8 */
  uint8_t option_id[4];           /* bytes 9 to 12 */
  uint8_t security_symbol[5];     /* bytes 13 to 17 */
  uint8_t expiration[2];          /* bytes 18 to 19 */
  uint8_t strike_price[4];        /* bytes 20 to 23 */
  uint8_t option_kind;            /* byte 24 */
  uint8_t source;                 /* byte 25 */
  uint8_t underlying_symbol[13];  /* bytes 26 to 38 */
  uint8_t option_closing_type;    /* byte 39 */
  uint8_t tradable;               /* byte 40 */
  uint8_t mpv;                    /* byte 41 */
  uint8_t closing_only;           /* byte 42 */
  uint8_t contract_size[4];       /* bytes 43 to 46 */
} OptionsDirectoryMessage;

/* any Options Directory Message at all: every byte one the checker chooses */
static void any_options_directory_message(OptionsDirectoryMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  record->version = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->option_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->security_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expiration[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  record->option_kind = arbitrary();
  record->source = arbitrary();
  for (size_t i = 0; i < 13; i++) { record->underlying_symbol[i] = arbitrary(); }
  record->option_closing_type = arbitrary();
  record->tradable = arbitrary();
  record->mpv = arbitrary();
  record->closing_only = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->contract_size[i] = arbitrary(); }
}

/* Options Directory Message to the wire: 47 bytes from at, returning where the next byte goes */
static size_t encode_options_directory_message(const OptionsDirectoryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  wire[at++] = record->version;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->option_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->security_symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expiration[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  wire[at++] = record->option_kind;
  wire[at++] = record->source;
  for (size_t i = 0; i < 13; i++) { wire[at++] = record->underlying_symbol[i]; }
  wire[at++] = record->option_closing_type;
  wire[at++] = record->tradable;
  wire[at++] = record->mpv;
  wire[at++] = record->closing_only;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->contract_size[i]; }

  return at;
}

/* Options Directory Message off the wire: 47 bytes from at, returning where the next byte lies */
static size_t decode_options_directory_message(OptionsDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  record->version = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->option_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->security_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expiration[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  record->option_kind = wire[at++];
  record->source = wire[at++];
  for (size_t i = 0; i < 13; i++) { record->underlying_symbol[i] = wire[at++]; }
  record->option_closing_type = wire[at++];
  record->tradable = wire[at++];
  record->mpv = wire[at++];
  record->closing_only = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->contract_size[i] = wire[at++]; }

  return at;
}

/* every field of Options Directory Message lies on the wire at its own offset */
static void lies_options_directory_message(const OptionsDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->nanoseconds[i]); }
  assert(wire[at + 8] == record->version);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 9 + i] == record->option_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 13 + i] == record->security_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->expiration[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->strike_price[i]); }
  assert(wire[at + 24] == record->option_kind);
  assert(wire[at + 25] == record->source);
  for (size_t i = 0; i < 13; i++) { assert(wire[at + 26 + i] == record->underlying_symbol[i]); }
  assert(wire[at + 39] == record->option_closing_type);
  assert(wire[at + 40] == record->tradable);
  assert(wire[at + 41] == record->mpv);
  assert(wire[at + 42] == record->closing_only);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 43 + i] == record->contract_size[i]); }
}

/* what was read of Options Directory Message is what was written, byte for byte */
static void equal_options_directory_message(const OptionsDirectoryMessage *read, const OptionsDirectoryMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seconds[i] == written->seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  assert(read->version == written->version);
  for (size_t i = 0; i < 4; i++) { assert(read->option_id[i] == written->option_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->security_symbol[i] == written->security_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expiration[i] == written->expiration[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  assert(read->option_kind == written->option_kind);
  assert(read->source == written->source);
  for (size_t i = 0; i < 13; i++) { assert(read->underlying_symbol[i] == written->underlying_symbol[i]); }
  assert(read->option_closing_type == written->option_closing_type);
  assert(read->tradable == written->tradable);
  assert(read->mpv == written->mpv);
  assert(read->closing_only == written->closing_only);
  for (size_t i = 0; i < 4; i++) { assert(read->contract_size[i] == written->contract_size[i]); }
}

/* Options Directory Message: written and read back, then read and written back */
static void check_options_directory_message(void) {
  OptionsDirectoryMessage sent;
  OptionsDirectoryMessage got;
  uint8_t wire[47];
  uint8_t again[47];

  any_options_directory_message(&sent);
  assert(encode_options_directory_message(&sent, wire, 0) == 47);
  lies_options_directory_message(&sent, wire, 0);
  assert(decode_options_directory_message(&got, wire, 0) == 47);
  equal_options_directory_message(&got, &sent);

  for (size_t i = 0; i < 47; i++) { wire[i] = arbitrary(); }
  assert(decode_options_directory_message(&got, wire, 0) == 47);
  assert(encode_options_directory_message(&got, again, 0) == 47);
  for (size_t i = 0; i < 47; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Trading Action Message: 26 bytes ------------------------------- */

/* Indicates the current trading status of an option within the exchange. A T (Trading resumed) message is sent for all options eligible for trading at the start of system hours; a security absent from the pre-opening spin should be treated as halted. 27 bytes. */
typedef struct {
  uint8_t seconds[4];             /* bytes 0 to 3 */
  uint8_t nanoseconds[4];         /* bytes 4 to 7 */
  uint8_t version;                /* byte 8 */
  uint8_t option_id[4];           /* bytes 9 to 12 */
  uint8_t security_symbol[5];     /* bytes 13 to 17 */
  uint8_t expiration[2];          /* bytes 18 to 19 */
  uint8_t strike_price[4];        /* bytes 20 to 23 */
  uint8_t option_kind;            /* byte 24 */
  uint8_t current_trading_state;  /* byte 25 */
} SecurityTradingActionMessage;

/* any Security Trading Action Message at all: every byte one the checker chooses */
static void any_security_trading_action_message(SecurityTradingActionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  record->version = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->option_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->security_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expiration[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  record->option_kind = arbitrary();
  record->current_trading_state = arbitrary();
}

/* Security Trading Action Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_security_trading_action_message(const SecurityTradingActionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  wire[at++] = record->version;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->option_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->security_symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expiration[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  wire[at++] = record->option_kind;
  wire[at++] = record->current_trading_state;

  return at;
}

/* Security Trading Action Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_security_trading_action_message(SecurityTradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  record->version = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->option_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->security_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expiration[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  record->option_kind = wire[at++];
  record->current_trading_state = wire[at++];

  return at;
}

/* every field of Security Trading Action Message lies on the wire at its own offset */
static void lies_security_trading_action_message(const SecurityTradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->nanoseconds[i]); }
  assert(wire[at + 8] == record->version);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 9 + i] == record->option_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 13 + i] == record->security_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->expiration[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->strike_price[i]); }
  assert(wire[at + 24] == record->option_kind);
  assert(wire[at + 25] == record->current_trading_state);
}

/* what was read of Security Trading Action Message is what was written, byte for byte */
static void equal_security_trading_action_message(const SecurityTradingActionMessage *read, const SecurityTradingActionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seconds[i] == written->seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  assert(read->version == written->version);
  for (size_t i = 0; i < 4; i++) { assert(read->option_id[i] == written->option_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->security_symbol[i] == written->security_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expiration[i] == written->expiration[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  assert(read->option_kind == written->option_kind);
  assert(read->current_trading_state == written->current_trading_state);
}

/* Security Trading Action Message: written and read back, then read and written back */
static void check_security_trading_action_message(void) {
  SecurityTradingActionMessage sent;
  SecurityTradingActionMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_security_trading_action_message(&sent);
  assert(encode_security_trading_action_message(&sent, wire, 0) == 26);
  lies_security_trading_action_message(&sent, wire, 0);
  assert(decode_security_trading_action_message(&got, wire, 0) == 26);
  equal_security_trading_action_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_security_trading_action_message(&got, wire, 0) == 26);
  assert(encode_security_trading_action_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 329 bytes ------------------------------------------------ */

/* Clearing trades and trade corrections, with contra side clearing information (trade cancels too when a firm and connection block is configured for extended cancels, Transaction Type Z). 330 bytes. Contra side clearing fields carry a Contra prefix. */
typedef struct {
  uint8_t seconds[4];                             /* bytes 0 to 3 */
  uint8_t nanoseconds[4];                         /* bytes 4 to 7 */
  uint8_t version;                                /* byte 8 */
  uint8_t send_type;                              /* byte 9 */
  uint8_t option_id[4];                           /* bytes 10 to 13 */
  uint8_t underlying_symbol[13];                  /* bytes 14 to 26 */
  uint8_t security_symbol[5];                     /* bytes 27 to 31 */
  uint8_t expiration[2];                          /* bytes 32 to 33 */
  uint8_t strike_price[4];                        /* bytes 34 to 37 */
  uint8_t option_kind;                            /* byte 38 */
  uint8_t trade_flags[2];                         /* bytes 39 to 40 */
  uint8_t transaction_type;                       /* byte 41 */
  uint8_t liquidity;                              /* byte 42 */
  uint8_t trade_id[4];                            /* bytes 43 to 46 */
  uint8_t correction_number[2];                   /* bytes 47 to 48 */
  uint8_t cross_id[4];                            /* bytes 49 to 52 */
  uint8_t match_id[4];                            /* bytes 53 to 56 */
  uint8_t auction_id[4];                          /* bytes 57 to 60 */
  uint8_t auction_type;                           /* byte 61 */
  uint8_t ref_trade_id[4];                        /* bytes 62 to 65 */
  uint8_t ref_correction_number[2];               /* bytes 66 to 67 */
  uint8_t ref_match_id[4];                        /* bytes 68 to 71 */
  uint8_t execution_type;                         /* byte 72 */
  uint8_t execution_market;                       /* byte 73 */
  uint8_t trade_side;                             /* byte 74 */
  uint8_t trade_price[8];                         /* bytes 75 to 82 */
  uint8_t trade_contracts[4];                     /* bytes 83 to 86 */
  uint8_t side_changed;                           /* byte 87 */
  uint8_t strategy_id[4];                         /* bytes 88 to 91 */
  uint8_t strategy_leg[2];                        /* bytes 92 to 93 */
  uint8_t reserved_8[8];                          /* bytes 94 to 101 */
  uint8_t occ_clearing_number[4];                 /* bytes 102 to 105 */
  uint8_t give_up_occ_clearing_number[4];         /* bytes 106 to 109 */
  uint8_t exchange_clearing_number[4];            /* bytes 110 to 113 */
  uint8_t exchange_house[4];                      /* bytes 114 to 117 */
  uint8_t exchange_suffix;                        /* byte 118 */
  uint8_t capacity;                               /* byte 119 */
  uint8_t multi_account[5];                       /* bytes 120 to 124 */
  uint8_t broker[4];                              /* bytes 125 to 128 */
  uint8_t second_broker[4];                       /* bytes 129 to 132 */
  uint8_t origin_market;                          /* byte 133 */
  uint8_t account[32];                            /* bytes 134 to 165 */
  uint8_t nscc[4];                                /* bytes 166 to 169 */
  uint8_t mpid[5];                                /* bytes 170 to 174 */
  uint8_t clearing_flags[2];                      /* bytes 175 to 176 */
  uint8_t executing_broker[4];                    /* bytes 177 to 180 */
  uint8_t reserved_6[6];                          /* bytes 181 to 186 */
  uint8_t contra_occ_clearing_number[4];          /* bytes 187 to 190 */
  uint8_t contra_give_up_occ_clearing_number[4];  /* bytes 191 to 194 */
  uint8_t contra_exchange_clearing_number[4];     /* bytes 195 to 198 */
  uint8_t contra_exchange_house[4];               /* bytes 199 to 202 */
  uint8_t contra_capacity;                        /* byte 203 */
  uint8_t contra_broker[4];                       /* bytes 204 to 207 */
  uint8_t contra_second_broker[4];                /* bytes 208 to 211 */
  uint8_t contra_nscc[4];                         /* bytes 212 to 215 */
  uint8_t contra_mpid[5];                         /* bytes 216 to 220 */
  uint8_t second_reserved_8[8];                   /* bytes 221 to 228 */
  uint8_t firm[4];                                /* bytes 229 to 232 */
  uint8_t order_date[2];                          /* bytes 233 to 234 */
  uint8_t order_id[30];                           /* bytes 235 to 264 */
  uint8_t quote_id[8];                            /* bytes 265 to 272 */
  uint8_t sqf_sweep_id[8];                        /* bytes 273 to 280 */
  uint8_t open_close_indicator;                   /* byte 281 */
  uint8_t customer_strategy_leg[10];              /* bytes 282 to 291 */
  uint8_t short_sell;                             /* byte 292 */
  uint8_t principal_agent;                        /* byte 293 */
  uint8_t supplementary_id[15];                   /* bytes 294 to 308 */
  uint8_t order_indicators[2];                    /* bytes 309 to 310 */
  uint8_t origin_type;                            /* byte 311 */
  uint8_t order_size[4];                          /* bytes 312 to 315 */
  uint8_t order_price[4];                         /* bytes 316 to 319 */
  uint8_t tif;                                    /* byte 320 */
  uint8_t third_reserved_8[8];                    /* bytes 321 to 328 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  record->version = arbitrary();
  record->send_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->option_id[i] = arbitrary(); }
  for (size_t i = 0; i < 13; i++) { record->underlying_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->security_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expiration[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  record->option_kind = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->trade_flags[i] = arbitrary(); }
  record->transaction_type = arbitrary();
  record->liquidity = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->correction_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cross_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->match_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_id[i] = arbitrary(); }
  record->auction_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->ref_trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ref_correction_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ref_match_id[i] = arbitrary(); }
  record->execution_type = arbitrary();
  record->execution_market = arbitrary();
  record->trade_side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_contracts[i] = arbitrary(); }
  record->side_changed = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->strategy_leg[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->occ_clearing_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->give_up_occ_clearing_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->exchange_clearing_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->exchange_house[i] = arbitrary(); }
  record->exchange_suffix = arbitrary();
  record->capacity = arbitrary();
  for (size_t i = 0; i < 5; i++) { record->multi_account[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->broker[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->second_broker[i] = arbitrary(); }
  record->origin_market = arbitrary();
  for (size_t i = 0; i < 32; i++) { record->account[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->nscc[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->clearing_flags[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executing_broker[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->reserved_6[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->contra_occ_clearing_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->contra_give_up_occ_clearing_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->contra_exchange_clearing_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->contra_exchange_house[i] = arbitrary(); }
  record->contra_capacity = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->contra_broker[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->contra_second_broker[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->contra_nscc[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->contra_mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->firm[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->order_date[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quote_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sqf_sweep_id[i] = arbitrary(); }
  record->open_close_indicator = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->customer_strategy_leg[i] = arbitrary(); }
  record->short_sell = arbitrary();
  record->principal_agent = arbitrary();
  for (size_t i = 0; i < 15; i++) { record->supplementary_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->order_indicators[i] = arbitrary(); }
  record->origin_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_price[i] = arbitrary(); }
  record->tif = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = arbitrary(); }
}

/* Trade Message to the wire: 329 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  wire[at++] = record->version;
  wire[at++] = record->send_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->option_id[i]; }
  for (size_t i = 0; i < 13; i++) { wire[at++] = record->underlying_symbol[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->security_symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expiration[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  wire[at++] = record->option_kind;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_flags[i]; }
  wire[at++] = record->transaction_type;
  wire[at++] = record->liquidity;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->correction_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cross_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->match_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_id[i]; }
  wire[at++] = record->auction_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ref_trade_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ref_correction_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ref_match_id[i]; }
  wire[at++] = record->execution_type;
  wire[at++] = record->execution_market;
  wire[at++] = record->trade_side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_contracts[i]; }
  wire[at++] = record->side_changed;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strategy_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->strategy_leg[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->occ_clearing_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->give_up_occ_clearing_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->exchange_clearing_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->exchange_house[i]; }
  wire[at++] = record->exchange_suffix;
  wire[at++] = record->capacity;
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->multi_account[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->broker[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->second_broker[i]; }
  wire[at++] = record->origin_market;
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->account[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nscc[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->clearing_flags[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executing_broker[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->reserved_6[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->contra_occ_clearing_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->contra_give_up_occ_clearing_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->contra_exchange_clearing_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->contra_exchange_house[i]; }
  wire[at++] = record->contra_capacity;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->contra_broker[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->contra_second_broker[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->contra_nscc[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->contra_mpid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->second_reserved_8[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->firm[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_date[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quote_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sqf_sweep_id[i]; }
  wire[at++] = record->open_close_indicator;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->customer_strategy_leg[i]; }
  wire[at++] = record->short_sell;
  wire[at++] = record->principal_agent;
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->supplementary_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_indicators[i]; }
  wire[at++] = record->origin_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_price[i]; }
  wire[at++] = record->tif;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->third_reserved_8[i]; }

  return at;
}

/* Trade Message off the wire: 329 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  record->version = wire[at++];
  record->send_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->option_id[i] = wire[at++]; }
  for (size_t i = 0; i < 13; i++) { record->underlying_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->security_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expiration[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  record->option_kind = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->trade_flags[i] = wire[at++]; }
  record->transaction_type = wire[at++];
  record->liquidity = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->correction_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cross_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->match_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_id[i] = wire[at++]; }
  record->auction_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->ref_trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ref_correction_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ref_match_id[i] = wire[at++]; }
  record->execution_type = wire[at++];
  record->execution_market = wire[at++];
  record->trade_side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_contracts[i] = wire[at++]; }
  record->side_changed = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->strategy_leg[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->occ_clearing_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->give_up_occ_clearing_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->exchange_clearing_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->exchange_house[i] = wire[at++]; }
  record->exchange_suffix = wire[at++];
  record->capacity = wire[at++];
  for (size_t i = 0; i < 5; i++) { record->multi_account[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->broker[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->second_broker[i] = wire[at++]; }
  record->origin_market = wire[at++];
  for (size_t i = 0; i < 32; i++) { record->account[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->nscc[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->clearing_flags[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executing_broker[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->reserved_6[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->contra_occ_clearing_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->contra_give_up_occ_clearing_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->contra_exchange_clearing_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->contra_exchange_house[i] = wire[at++]; }
  record->contra_capacity = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->contra_broker[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->contra_second_broker[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->contra_nscc[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->contra_mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->firm[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->order_date[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quote_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sqf_sweep_id[i] = wire[at++]; }
  record->open_close_indicator = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->customer_strategy_leg[i] = wire[at++]; }
  record->short_sell = wire[at++];
  record->principal_agent = wire[at++];
  for (size_t i = 0; i < 15; i++) { record->supplementary_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->order_indicators[i] = wire[at++]; }
  record->origin_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_price[i] = wire[at++]; }
  record->tif = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = wire[at++]; }

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->nanoseconds[i]); }
  assert(wire[at + 8] == record->version);
  assert(wire[at + 9] == record->send_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->option_id[i]); }
  for (size_t i = 0; i < 13; i++) { assert(wire[at + 14 + i] == record->underlying_symbol[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 27 + i] == record->security_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->expiration[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->strike_price[i]); }
  assert(wire[at + 38] == record->option_kind);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 39 + i] == record->trade_flags[i]); }
  assert(wire[at + 41] == record->transaction_type);
  assert(wire[at + 42] == record->liquidity);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 43 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 47 + i] == record->correction_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 49 + i] == record->cross_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 53 + i] == record->match_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 57 + i] == record->auction_id[i]); }
  assert(wire[at + 61] == record->auction_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 62 + i] == record->ref_trade_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 66 + i] == record->ref_correction_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 68 + i] == record->ref_match_id[i]); }
  assert(wire[at + 72] == record->execution_type);
  assert(wire[at + 73] == record->execution_market);
  assert(wire[at + 74] == record->trade_side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 75 + i] == record->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 83 + i] == record->trade_contracts[i]); }
  assert(wire[at + 87] == record->side_changed);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 88 + i] == record->strategy_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 92 + i] == record->strategy_leg[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 94 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 102 + i] == record->occ_clearing_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 106 + i] == record->give_up_occ_clearing_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 110 + i] == record->exchange_clearing_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 114 + i] == record->exchange_house[i]); }
  assert(wire[at + 118] == record->exchange_suffix);
  assert(wire[at + 119] == record->capacity);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 120 + i] == record->multi_account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 125 + i] == record->broker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 129 + i] == record->second_broker[i]); }
  assert(wire[at + 133] == record->origin_market);
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 134 + i] == record->account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 166 + i] == record->nscc[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 170 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 175 + i] == record->clearing_flags[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 177 + i] == record->executing_broker[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 181 + i] == record->reserved_6[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 187 + i] == record->contra_occ_clearing_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 191 + i] == record->contra_give_up_occ_clearing_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 195 + i] == record->contra_exchange_clearing_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 199 + i] == record->contra_exchange_house[i]); }
  assert(wire[at + 203] == record->contra_capacity);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 204 + i] == record->contra_broker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 208 + i] == record->contra_second_broker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 212 + i] == record->contra_nscc[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 216 + i] == record->contra_mpid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 221 + i] == record->second_reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 229 + i] == record->firm[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 233 + i] == record->order_date[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 235 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 265 + i] == record->quote_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 273 + i] == record->sqf_sweep_id[i]); }
  assert(wire[at + 281] == record->open_close_indicator);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 282 + i] == record->customer_strategy_leg[i]); }
  assert(wire[at + 292] == record->short_sell);
  assert(wire[at + 293] == record->principal_agent);
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 294 + i] == record->supplementary_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 309 + i] == record->order_indicators[i]); }
  assert(wire[at + 311] == record->origin_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 312 + i] == record->order_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 316 + i] == record->order_price[i]); }
  assert(wire[at + 320] == record->tif);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 321 + i] == record->third_reserved_8[i]); }
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seconds[i] == written->seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  assert(read->version == written->version);
  assert(read->send_type == written->send_type);
  for (size_t i = 0; i < 4; i++) { assert(read->option_id[i] == written->option_id[i]); }
  for (size_t i = 0; i < 13; i++) { assert(read->underlying_symbol[i] == written->underlying_symbol[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->security_symbol[i] == written->security_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expiration[i] == written->expiration[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  assert(read->option_kind == written->option_kind);
  for (size_t i = 0; i < 2; i++) { assert(read->trade_flags[i] == written->trade_flags[i]); }
  assert(read->transaction_type == written->transaction_type);
  assert(read->liquidity == written->liquidity);
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->correction_number[i] == written->correction_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cross_id[i] == written->cross_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->match_id[i] == written->match_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_id[i] == written->auction_id[i]); }
  assert(read->auction_type == written->auction_type);
  for (size_t i = 0; i < 4; i++) { assert(read->ref_trade_id[i] == written->ref_trade_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ref_correction_number[i] == written->ref_correction_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ref_match_id[i] == written->ref_match_id[i]); }
  assert(read->execution_type == written->execution_type);
  assert(read->execution_market == written->execution_market);
  assert(read->trade_side == written->trade_side);
  for (size_t i = 0; i < 8; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_contracts[i] == written->trade_contracts[i]); }
  assert(read->side_changed == written->side_changed);
  for (size_t i = 0; i < 4; i++) { assert(read->strategy_id[i] == written->strategy_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->strategy_leg[i] == written->strategy_leg[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->occ_clearing_number[i] == written->occ_clearing_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->give_up_occ_clearing_number[i] == written->give_up_occ_clearing_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->exchange_clearing_number[i] == written->exchange_clearing_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->exchange_house[i] == written->exchange_house[i]); }
  assert(read->exchange_suffix == written->exchange_suffix);
  assert(read->capacity == written->capacity);
  for (size_t i = 0; i < 5; i++) { assert(read->multi_account[i] == written->multi_account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->broker[i] == written->broker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->second_broker[i] == written->second_broker[i]); }
  assert(read->origin_market == written->origin_market);
  for (size_t i = 0; i < 32; i++) { assert(read->account[i] == written->account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->nscc[i] == written->nscc[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->clearing_flags[i] == written->clearing_flags[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executing_broker[i] == written->executing_broker[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->reserved_6[i] == written->reserved_6[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->contra_occ_clearing_number[i] == written->contra_occ_clearing_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->contra_give_up_occ_clearing_number[i] == written->contra_give_up_occ_clearing_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->contra_exchange_clearing_number[i] == written->contra_exchange_clearing_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->contra_exchange_house[i] == written->contra_exchange_house[i]); }
  assert(read->contra_capacity == written->contra_capacity);
  for (size_t i = 0; i < 4; i++) { assert(read->contra_broker[i] == written->contra_broker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->contra_second_broker[i] == written->contra_second_broker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->contra_nscc[i] == written->contra_nscc[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->contra_mpid[i] == written->contra_mpid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->second_reserved_8[i] == written->second_reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->firm[i] == written->firm[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->order_date[i] == written->order_date[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quote_id[i] == written->quote_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sqf_sweep_id[i] == written->sqf_sweep_id[i]); }
  assert(read->open_close_indicator == written->open_close_indicator);
  for (size_t i = 0; i < 10; i++) { assert(read->customer_strategy_leg[i] == written->customer_strategy_leg[i]); }
  assert(read->short_sell == written->short_sell);
  assert(read->principal_agent == written->principal_agent);
  for (size_t i = 0; i < 15; i++) { assert(read->supplementary_id[i] == written->supplementary_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->order_indicators[i] == written->order_indicators[i]); }
  assert(read->origin_type == written->origin_type);
  for (size_t i = 0; i < 4; i++) { assert(read->order_size[i] == written->order_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_price[i] == written->order_price[i]); }
  assert(read->tif == written->tif);
  for (size_t i = 0; i < 8; i++) { assert(read->third_reserved_8[i] == written->third_reserved_8[i]); }
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[329];
  uint8_t again[329];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 329);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 329);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 329; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 329);
  assert(encode_trade_message(&got, again, 0) == 329);
  for (size_t i = 0; i < 329; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cancel Trade Message: 54 bytes ------------------------------------------ */

/* By default CTI sends trade cancels using this message; alternatively a firm and connection block can be configured to send extended cancels with all the trade information using the Trade message with Transaction Type Z. 55 bytes. */
typedef struct {
  uint8_t seconds[4];             /* bytes 0 to 3 */
  uint8_t nanoseconds[4];         /* bytes 4 to 7 */
  uint8_t version;                /* byte 8 */
  uint8_t send_type;              /* byte 9 */
  uint8_t option_id[4];           /* bytes 10 to 13 */
  uint8_t underlying_symbol[13];  /* bytes 14 to 26 */
  uint8_t security_symbol[5];     /* bytes 27 to 31 */
  uint8_t expiration[2];          /* bytes 32 to 33 */
  uint8_t strike_price[4];        /* bytes 34 to 37 */
  uint8_t option_kind;            /* byte 38 */
  uint8_t trade_id[4];            /* bytes 39 to 42 */
  uint8_t correction_number[2];   /* bytes 43 to 44 */
  uint8_t cross_id[4];            /* bytes 45 to 48 */
  uint8_t trade_side;             /* byte 49 */
  uint8_t match_id[4];            /* bytes 50 to 53 */
} CancelTradeMessage;

/* any Cancel Trade Message at all: every byte one the checker chooses */
static void any_cancel_trade_message(CancelTradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  record->version = arbitrary();
  record->send_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->option_id[i] = arbitrary(); }
  for (size_t i = 0; i < 13; i++) { record->underlying_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->security_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->expiration[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  record->option_kind = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->correction_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cross_id[i] = arbitrary(); }
  record->trade_side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->match_id[i] = arbitrary(); }
}

/* Cancel Trade Message to the wire: 54 bytes from at, returning where the next byte goes */
static size_t encode_cancel_trade_message(const CancelTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  wire[at++] = record->version;
  wire[at++] = record->send_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->option_id[i]; }
  for (size_t i = 0; i < 13; i++) { wire[at++] = record->underlying_symbol[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->security_symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->expiration[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  wire[at++] = record->option_kind;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->correction_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cross_id[i]; }
  wire[at++] = record->trade_side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->match_id[i]; }

  return at;
}

/* Cancel Trade Message off the wire: 54 bytes from at, returning where the next byte lies */
static size_t decode_cancel_trade_message(CancelTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  record->version = wire[at++];
  record->send_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->option_id[i] = wire[at++]; }
  for (size_t i = 0; i < 13; i++) { record->underlying_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->security_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->expiration[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  record->option_kind = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->correction_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cross_id[i] = wire[at++]; }
  record->trade_side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->match_id[i] = wire[at++]; }

  return at;
}

/* every field of Cancel Trade Message lies on the wire at its own offset */
static void lies_cancel_trade_message(const CancelTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->nanoseconds[i]); }
  assert(wire[at + 8] == record->version);
  assert(wire[at + 9] == record->send_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->option_id[i]); }
  for (size_t i = 0; i < 13; i++) { assert(wire[at + 14 + i] == record->underlying_symbol[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 27 + i] == record->security_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->expiration[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->strike_price[i]); }
  assert(wire[at + 38] == record->option_kind);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 39 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 43 + i] == record->correction_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 45 + i] == record->cross_id[i]); }
  assert(wire[at + 49] == record->trade_side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 50 + i] == record->match_id[i]); }
}

/* what was read of Cancel Trade Message is what was written, byte for byte */
static void equal_cancel_trade_message(const CancelTradeMessage *read, const CancelTradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seconds[i] == written->seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  assert(read->version == written->version);
  assert(read->send_type == written->send_type);
  for (size_t i = 0; i < 4; i++) { assert(read->option_id[i] == written->option_id[i]); }
  for (size_t i = 0; i < 13; i++) { assert(read->underlying_symbol[i] == written->underlying_symbol[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->security_symbol[i] == written->security_symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->expiration[i] == written->expiration[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  assert(read->option_kind == written->option_kind);
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->correction_number[i] == written->correction_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cross_id[i] == written->cross_id[i]); }
  assert(read->trade_side == written->trade_side);
  for (size_t i = 0; i < 4; i++) { assert(read->match_id[i] == written->match_id[i]); }
}

/* Cancel Trade Message: written and read back, then read and written back */
static void check_cancel_trade_message(void) {
  CancelTradeMessage sent;
  CancelTradeMessage got;
  uint8_t wire[54];
  uint8_t again[54];

  any_cancel_trade_message(&sent);
  assert(encode_cancel_trade_message(&sent, wire, 0) == 54);
  lies_cancel_trade_message(&sent, wire, 0);
  assert(decode_cancel_trade_message(&got, wire, 0) == 54);
  equal_cancel_trade_message(&got, &sent);

  for (size_t i = 0; i < 54; i++) { wire[i] = arbitrary(); }
  assert(decode_cancel_trade_message(&got, wire, 0) == 54);
  assert(encode_cancel_trade_message(&got, again, 0) == 54);
  for (size_t i = 0; i < 54; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_server_packet_header();
  check_login_accepted_packet();
  check_login_rejected_packet();
  check_system_event_message();
  check_options_directory_message();
  check_security_trading_action_message();
  check_trade_message();
  check_cancel_trade_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
