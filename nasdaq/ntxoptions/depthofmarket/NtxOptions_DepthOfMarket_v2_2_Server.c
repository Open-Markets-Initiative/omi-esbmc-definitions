// nasdaq/ntxoptions/depthofmarket/NtxOptions_DepthOfMarket_v2_2_Server.c
/*
 * National Association of Securities Dealers Automated Quotations (Nasdaq) Depth Of Market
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

/* ---- System Event Message: 11 bytes ------------------------------------------ */

/* The system event message type is used to signal a market or data feed handler event. */
typedef struct {
  uint8_t tracking_number[2];  /* bytes 0 to 1 */
  uint8_t timestamp[8];        /* bytes 2 to 9 */
  uint8_t event_code;          /* byte 10 */
} SystemEventMessage;

/* any System Event Message at all: every byte one the checker chooses */
static void any_system_event_message(SystemEventMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->event_code = arbitrary();
}

/* System Event Message to the wire: 11 bytes from at, returning where the next byte goes */
static size_t encode_system_event_message(const SystemEventMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->event_code;

  return at;
}

/* System Event Message off the wire: 11 bytes from at, returning where the next byte lies */
static size_t decode_system_event_message(SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->event_code = wire[at++];

  return at;
}

/* every field of System Event Message lies on the wire at its own offset */
static void lies_system_event_message(const SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  assert(wire[at + 10] == record->event_code);
}

/* what was read of System Event Message is what was written, byte for byte */
static void equal_system_event_message(const SystemEventMessage *read, const SystemEventMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->event_code == written->event_code);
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

/* ---- Derivative Directory Message: 86 bytes ---------------------------------- */

/* Derivative Directory Message for active options symbols. */
typedef struct {
  uint8_t tracking_number[2];        /* bytes 0 to 1 */
  uint8_t timestamp[8];              /* bytes 2 to 9 */
  uint8_t instrument_id[4];          /* bytes 10 to 13 */
  uint8_t security_symbol[6];        /* bytes 14 to 19 */
  uint8_t expiration_year;           /* byte 20 */
  uint8_t expiration_month;          /* byte 21 */
  uint8_t expiration_date;           /* byte 22 */
  uint8_t explicit_strike_price[4];  /* bytes 23 to 26 */
  uint8_t option_type;               /* byte 27 */
  uint8_t underlying_symbol[13];     /* bytes 28 to 40 */
  uint8_t closing_type;              /* byte 41 */
  uint8_t tradable;                  /* byte 42 */
  uint8_t mpv;                       /* byte 43 */
  uint8_t isin[12];                  /* bytes 44 to 55 */
  uint8_t tick_size_table_id[2];     /* bytes 56 to 57 */
  uint8_t price_notation;            /* byte 58 */
  uint8_t volume_notation;           /* byte 59 */
  uint8_t financial_product[2];      /* bytes 60 to 61 */
  uint8_t market_segment_id;         /* byte 62 */
  uint8_t trading_currency[3];       /* bytes 63 to 65 */
  uint8_t mic[4];                    /* bytes 66 to 69 */
  uint8_t instrument_long_name[16];  /* bytes 70 to 85 */
} DerivativeDirectoryMessage;

/* any Derivative Directory Message at all: every byte one the checker chooses */
static void any_derivative_directory_message(DerivativeDirectoryMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->security_symbol[i] = arbitrary(); }
  record->expiration_year = arbitrary();
  record->expiration_month = arbitrary();
  record->expiration_date = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->explicit_strike_price[i] = arbitrary(); }
  record->option_type = arbitrary();
  for (size_t i = 0; i < 13; i++) { record->underlying_symbol[i] = arbitrary(); }
  record->closing_type = arbitrary();
  record->tradable = arbitrary();
  record->mpv = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tick_size_table_id[i] = arbitrary(); }
  record->price_notation = arbitrary();
  record->volume_notation = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->financial_product[i] = arbitrary(); }
  record->market_segment_id = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->trading_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mic[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->instrument_long_name[i] = arbitrary(); }
}

/* Derivative Directory Message to the wire: 86 bytes from at, returning where the next byte goes */
static size_t encode_derivative_directory_message(const DerivativeDirectoryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->security_symbol[i]; }
  wire[at++] = record->expiration_year;
  wire[at++] = record->expiration_month;
  wire[at++] = record->expiration_date;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->explicit_strike_price[i]; }
  wire[at++] = record->option_type;
  for (size_t i = 0; i < 13; i++) { wire[at++] = record->underlying_symbol[i]; }
  wire[at++] = record->closing_type;
  wire[at++] = record->tradable;
  wire[at++] = record->mpv;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tick_size_table_id[i]; }
  wire[at++] = record->price_notation;
  wire[at++] = record->volume_notation;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->financial_product[i]; }
  wire[at++] = record->market_segment_id;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->trading_currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mic[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->instrument_long_name[i]; }

  return at;
}

/* Derivative Directory Message off the wire: 86 bytes from at, returning where the next byte lies */
static size_t decode_derivative_directory_message(DerivativeDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->security_symbol[i] = wire[at++]; }
  record->expiration_year = wire[at++];
  record->expiration_month = wire[at++];
  record->expiration_date = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->explicit_strike_price[i] = wire[at++]; }
  record->option_type = wire[at++];
  for (size_t i = 0; i < 13; i++) { record->underlying_symbol[i] = wire[at++]; }
  record->closing_type = wire[at++];
  record->tradable = wire[at++];
  record->mpv = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tick_size_table_id[i] = wire[at++]; }
  record->price_notation = wire[at++];
  record->volume_notation = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->financial_product[i] = wire[at++]; }
  record->market_segment_id = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->trading_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mic[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->instrument_long_name[i] = wire[at++]; }

  return at;
}

/* every field of Derivative Directory Message lies on the wire at its own offset */
static void lies_derivative_directory_message(const DerivativeDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 14 + i] == record->security_symbol[i]); }
  assert(wire[at + 20] == record->expiration_year);
  assert(wire[at + 21] == record->expiration_month);
  assert(wire[at + 22] == record->expiration_date);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->explicit_strike_price[i]); }
  assert(wire[at + 27] == record->option_type);
  for (size_t i = 0; i < 13; i++) { assert(wire[at + 28 + i] == record->underlying_symbol[i]); }
  assert(wire[at + 41] == record->closing_type);
  assert(wire[at + 42] == record->tradable);
  assert(wire[at + 43] == record->mpv);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 44 + i] == record->isin[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 56 + i] == record->tick_size_table_id[i]); }
  assert(wire[at + 58] == record->price_notation);
  assert(wire[at + 59] == record->volume_notation);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 60 + i] == record->financial_product[i]); }
  assert(wire[at + 62] == record->market_segment_id);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 63 + i] == record->trading_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 66 + i] == record->mic[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 70 + i] == record->instrument_long_name[i]); }
}

/* what was read of Derivative Directory Message is what was written, byte for byte */
static void equal_derivative_directory_message(const DerivativeDirectoryMessage *read, const DerivativeDirectoryMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->security_symbol[i] == written->security_symbol[i]); }
  assert(read->expiration_year == written->expiration_year);
  assert(read->expiration_month == written->expiration_month);
  assert(read->expiration_date == written->expiration_date);
  for (size_t i = 0; i < 4; i++) { assert(read->explicit_strike_price[i] == written->explicit_strike_price[i]); }
  assert(read->option_type == written->option_type);
  for (size_t i = 0; i < 13; i++) { assert(read->underlying_symbol[i] == written->underlying_symbol[i]); }
  assert(read->closing_type == written->closing_type);
  assert(read->tradable == written->tradable);
  assert(read->mpv == written->mpv);
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tick_size_table_id[i] == written->tick_size_table_id[i]); }
  assert(read->price_notation == written->price_notation);
  assert(read->volume_notation == written->volume_notation);
  for (size_t i = 0; i < 2; i++) { assert(read->financial_product[i] == written->financial_product[i]); }
  assert(read->market_segment_id == written->market_segment_id);
  for (size_t i = 0; i < 3; i++) { assert(read->trading_currency[i] == written->trading_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mic[i] == written->mic[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->instrument_long_name[i] == written->instrument_long_name[i]); }
}

/* Derivative Directory Message: written and read back, then read and written back */
static void check_derivative_directory_message(void) {
  DerivativeDirectoryMessage sent;
  DerivativeDirectoryMessage got;
  uint8_t wire[86];
  uint8_t again[86];

  any_derivative_directory_message(&sent);
  assert(encode_derivative_directory_message(&sent, wire, 0) == 86);
  lies_derivative_directory_message(&sent, wire, 0);
  assert(decode_derivative_directory_message(&got, wire, 0) == 86);
  equal_derivative_directory_message(&got, &sent);

  for (size_t i = 0; i < 86; i++) { wire[i] = arbitrary(); }
  assert(decode_derivative_directory_message(&got, wire, 0) == 86);
  assert(encode_derivative_directory_message(&got, again, 0) == 86);
  for (size_t i = 0; i < 86; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trading Action Message: 15 bytes ---------------------------------------- */

/* The options system uses this administrative message to indicate the current trading status of an option. */
typedef struct {
  uint8_t tracking_number[2];     /* bytes 0 to 1 */
  uint8_t timestamp[8];           /* bytes 2 to 9 */
  uint8_t instrument_id[4];       /* bytes 10 to 13 */
  uint8_t current_trading_state;  /* byte 14 */
} TradingActionMessage;

/* any Trading Action Message at all: every byte one the checker chooses */
static void any_trading_action_message(TradingActionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  record->current_trading_state = arbitrary();
}

/* Trading Action Message to the wire: 15 bytes from at, returning where the next byte goes */
static size_t encode_trading_action_message(const TradingActionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->current_trading_state;

  return at;
}

/* Trading Action Message off the wire: 15 bytes from at, returning where the next byte lies */
static size_t decode_trading_action_message(TradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  record->current_trading_state = wire[at++];

  return at;
}

/* every field of Trading Action Message lies on the wire at its own offset */
static void lies_trading_action_message(const TradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  assert(wire[at + 14] == record->current_trading_state);
}

/* what was read of Trading Action Message is what was written, byte for byte */
static void equal_trading_action_message(const TradingActionMessage *read, const TradingActionMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->current_trading_state == written->current_trading_state);
}

/* Trading Action Message: written and read back, then read and written back */
static void check_trading_action_message(void) {
  TradingActionMessage sent;
  TradingActionMessage got;
  uint8_t wire[15];
  uint8_t again[15];

  any_trading_action_message(&sent);
  assert(encode_trading_action_message(&sent, wire, 0) == 15);
  lies_trading_action_message(&sent, wire, 0);
  assert(decode_trading_action_message(&got, wire, 0) == 15);
  equal_trading_action_message(&got, &sent);

  for (size_t i = 0; i < 15; i++) { wire[i] = arbitrary(); }
  assert(decode_trading_action_message(&got, wire, 0) == 15);
  assert(encode_trading_action_message(&got, again, 0) == 15);
  for (size_t i = 0; i < 15; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Order Short Form Message: 30 bytes ---------------------------------- */

/* An Add Order Short Form Message indicates a new order or new quote accepted by the system. */
typedef struct {
  uint8_t tracking_number[2];         /* bytes 0 to 1 */
  uint8_t timestamp[8];               /* bytes 2 to 9 */
  uint8_t instrument_id[4];           /* bytes 10 to 13 */
  uint8_t order_reference_number[8];  /* bytes 14 to 21 */
  uint8_t market_side;                /* byte 22 */
  uint8_t order_capacity;             /* byte 23 */
  uint8_t price_short[2];             /* bytes 24 to 25 */
  uint8_t volume_short[2];            /* bytes 26 to 27 */
  uint8_t rank[2];                    /* bytes 28 to 29 */
} AddOrderShortFormMessage;

/* any Add Order Short Form Message at all: every byte one the checker chooses */
static void any_add_order_short_form_message(AddOrderShortFormMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = arbitrary(); }
  record->market_side = arbitrary();
  record->order_capacity = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->volume_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->rank[i] = arbitrary(); }
}

/* Add Order Short Form Message to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_add_order_short_form_message(const AddOrderShortFormMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_reference_number[i]; }
  wire[at++] = record->market_side;
  wire[at++] = record->order_capacity;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->volume_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->rank[i]; }

  return at;
}

/* Add Order Short Form Message off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_add_order_short_form_message(AddOrderShortFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = wire[at++]; }
  record->market_side = wire[at++];
  record->order_capacity = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->volume_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->rank[i] = wire[at++]; }

  return at;
}

/* every field of Add Order Short Form Message lies on the wire at its own offset */
static void lies_add_order_short_form_message(const AddOrderShortFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->order_reference_number[i]); }
  assert(wire[at + 22] == record->market_side);
  assert(wire[at + 23] == record->order_capacity);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 26 + i] == record->volume_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 28 + i] == record->rank[i]); }
}

/* what was read of Add Order Short Form Message is what was written, byte for byte */
static void equal_add_order_short_form_message(const AddOrderShortFormMessage *read, const AddOrderShortFormMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_reference_number[i] == written->order_reference_number[i]); }
  assert(read->market_side == written->market_side);
  assert(read->order_capacity == written->order_capacity);
  for (size_t i = 0; i < 2; i++) { assert(read->price_short[i] == written->price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->volume_short[i] == written->volume_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->rank[i] == written->rank[i]); }
}

/* Add Order Short Form Message: written and read back, then read and written back */
static void check_add_order_short_form_message(void) {
  AddOrderShortFormMessage sent;
  AddOrderShortFormMessage got;
  uint8_t wire[30];
  uint8_t again[30];

  any_add_order_short_form_message(&sent);
  assert(encode_add_order_short_form_message(&sent, wire, 0) == 30);
  lies_add_order_short_form_message(&sent, wire, 0);
  assert(decode_add_order_short_form_message(&got, wire, 0) == 30);
  equal_add_order_short_form_message(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order_short_form_message(&got, wire, 0) == 30);
  assert(encode_add_order_short_form_message(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Order Long Form Message: 34 bytes ----------------------------------- */

/* An Add Order Long Form Message indicates a new order or new quote accepted by the system. */
typedef struct {
  uint8_t tracking_number[2];         /* bytes 0 to 1 */
  uint8_t timestamp[8];               /* bytes 2 to 9 */
  uint8_t instrument_id[4];           /* bytes 10 to 13 */
  uint8_t order_reference_number[8];  /* bytes 14 to 21 */
  uint8_t market_side;                /* byte 22 */
  uint8_t order_capacity;             /* byte 23 */
  uint8_t price_long[4];              /* bytes 24 to 27 */
  uint8_t volume_long[4];             /* bytes 28 to 31 */
  uint8_t rank[2];                    /* bytes 32 to 33 */
} AddOrderLongFormMessage;

/* any Add Order Long Form Message at all: every byte one the checker chooses */
static void any_add_order_long_form_message(AddOrderLongFormMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = arbitrary(); }
  record->market_side = arbitrary();
  record->order_capacity = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume_long[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->rank[i] = arbitrary(); }
}

/* Add Order Long Form Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_add_order_long_form_message(const AddOrderLongFormMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_reference_number[i]; }
  wire[at++] = record->market_side;
  wire[at++] = record->order_capacity;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume_long[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->rank[i]; }

  return at;
}

/* Add Order Long Form Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_add_order_long_form_message(AddOrderLongFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = wire[at++]; }
  record->market_side = wire[at++];
  record->order_capacity = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume_long[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->rank[i] = wire[at++]; }

  return at;
}

/* every field of Add Order Long Form Message lies on the wire at its own offset */
static void lies_add_order_long_form_message(const AddOrderLongFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->order_reference_number[i]); }
  assert(wire[at + 22] == record->market_side);
  assert(wire[at + 23] == record->order_capacity);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->volume_long[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->rank[i]); }
}

/* what was read of Add Order Long Form Message is what was written, byte for byte */
static void equal_add_order_long_form_message(const AddOrderLongFormMessage *read, const AddOrderLongFormMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_reference_number[i] == written->order_reference_number[i]); }
  assert(read->market_side == written->market_side);
  assert(read->order_capacity == written->order_capacity);
  for (size_t i = 0; i < 4; i++) { assert(read->price_long[i] == written->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume_long[i] == written->volume_long[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->rank[i] == written->rank[i]); }
}

/* Add Order Long Form Message: written and read back, then read and written back */
static void check_add_order_long_form_message(void) {
  AddOrderLongFormMessage sent;
  AddOrderLongFormMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_add_order_long_form_message(&sent);
  assert(encode_add_order_long_form_message(&sent, wire, 0) == 34);
  lies_add_order_long_form_message(&sent, wire, 0);
  assert(decode_add_order_long_form_message(&got, wire, 0) == 34);
  equal_add_order_long_form_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order_long_form_message(&got, wire, 0) == 34);
  assert(encode_add_order_long_form_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Quote Short Form Message: 38 bytes ---------------------------------- */

/* An Add Quote Short Form Message indicates a new two-sided quote accepted by the system. */
typedef struct {
  uint8_t tracking_number[2];       /* bytes 0 to 1 */
  uint8_t timestamp[8];             /* bytes 2 to 9 */
  uint8_t instrument_id[4];         /* bytes 10 to 13 */
  uint8_t bid_reference_number[8];  /* bytes 14 to 21 */
  uint8_t ask_reference_number[8];  /* bytes 22 to 29 */
  uint8_t bid_price_short[2];       /* bytes 30 to 31 */
  uint8_t bid_size_short[2];        /* bytes 32 to 33 */
  uint8_t ask_price_short[2];       /* bytes 34 to 35 */
  uint8_t ask_size_short[2];        /* bytes 36 to 37 */
} AddQuoteShortFormMessage;

/* any Add Quote Short Form Message at all: every byte one the checker chooses */
static void any_add_quote_short_form_message(AddQuoteShortFormMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->bid_price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->bid_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ask_price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ask_size_short[i] = arbitrary(); }
}

/* Add Quote Short Form Message to the wire: 38 bytes from at, returning where the next byte goes */
static size_t encode_add_quote_short_form_message(const AddQuoteShortFormMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_reference_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_reference_number[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->bid_price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->bid_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ask_price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ask_size_short[i]; }

  return at;
}

/* Add Quote Short Form Message off the wire: 38 bytes from at, returning where the next byte lies */
static size_t decode_add_quote_short_form_message(AddQuoteShortFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->bid_price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->bid_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ask_price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ask_size_short[i] = wire[at++]; }

  return at;
}

/* every field of Add Quote Short Form Message lies on the wire at its own offset */
static void lies_add_quote_short_form_message(const AddQuoteShortFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->ask_reference_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->bid_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->bid_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 34 + i] == record->ask_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 36 + i] == record->ask_size_short[i]); }
}

/* what was read of Add Quote Short Form Message is what was written, byte for byte */
static void equal_add_quote_short_form_message(const AddQuoteShortFormMessage *read, const AddQuoteShortFormMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_reference_number[i] == written->bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_reference_number[i] == written->ask_reference_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->bid_price_short[i] == written->bid_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->bid_size_short[i] == written->bid_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ask_price_short[i] == written->ask_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ask_size_short[i] == written->ask_size_short[i]); }
}

/* Add Quote Short Form Message: written and read back, then read and written back */
static void check_add_quote_short_form_message(void) {
  AddQuoteShortFormMessage sent;
  AddQuoteShortFormMessage got;
  uint8_t wire[38];
  uint8_t again[38];

  any_add_quote_short_form_message(&sent);
  assert(encode_add_quote_short_form_message(&sent, wire, 0) == 38);
  lies_add_quote_short_form_message(&sent, wire, 0);
  assert(decode_add_quote_short_form_message(&got, wire, 0) == 38);
  equal_add_quote_short_form_message(&got, &sent);

  for (size_t i = 0; i < 38; i++) { wire[i] = arbitrary(); }
  assert(decode_add_quote_short_form_message(&got, wire, 0) == 38);
  assert(encode_add_quote_short_form_message(&got, again, 0) == 38);
  for (size_t i = 0; i < 38; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Quote Long Form Message: 46 bytes ----------------------------------- */

/* An Add Quote Long Form Message indicates a new two-sided quote accepted by the system. */
typedef struct {
  uint8_t tracking_number[2];       /* bytes 0 to 1 */
  uint8_t timestamp[8];             /* bytes 2 to 9 */
  uint8_t instrument_id[4];         /* bytes 10 to 13 */
  uint8_t bid_reference_number[8];  /* bytes 14 to 21 */
  uint8_t ask_reference_number[8];  /* bytes 22 to 29 */
  uint8_t bid_price_long[4];        /* bytes 30 to 33 */
  uint8_t bid_size_long[4];         /* bytes 34 to 37 */
  uint8_t ask_price_long[4];        /* bytes 38 to 41 */
  uint8_t ask_size_long[4];         /* bytes 42 to 45 */
} AddQuoteLongFormMessage;

/* any Add Quote Long Form Message at all: every byte one the checker chooses */
static void any_add_quote_long_form_message(AddQuoteLongFormMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_size_long[i] = arbitrary(); }
}

/* Add Quote Long Form Message to the wire: 46 bytes from at, returning where the next byte goes */
static size_t encode_add_quote_long_form_message(const AddQuoteLongFormMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_reference_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_reference_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_size_long[i]; }

  return at;
}

/* Add Quote Long Form Message off the wire: 46 bytes from at, returning where the next byte lies */
static size_t decode_add_quote_long_form_message(AddQuoteLongFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_size_long[i] = wire[at++]; }

  return at;
}

/* every field of Add Quote Long Form Message lies on the wire at its own offset */
static void lies_add_quote_long_form_message(const AddQuoteLongFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->ask_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->bid_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->bid_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 38 + i] == record->ask_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 42 + i] == record->ask_size_long[i]); }
}

/* what was read of Add Quote Long Form Message is what was written, byte for byte */
static void equal_add_quote_long_form_message(const AddQuoteLongFormMessage *read, const AddQuoteLongFormMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_reference_number[i] == written->bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_reference_number[i] == written->ask_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_price_long[i] == written->bid_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size_long[i] == written->bid_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_price_long[i] == written->ask_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_size_long[i] == written->ask_size_long[i]); }
}

/* Add Quote Long Form Message: written and read back, then read and written back */
static void check_add_quote_long_form_message(void) {
  AddQuoteLongFormMessage sent;
  AddQuoteLongFormMessage got;
  uint8_t wire[46];
  uint8_t again[46];

  any_add_quote_long_form_message(&sent);
  assert(encode_add_quote_long_form_message(&sent, wire, 0) == 46);
  lies_add_quote_long_form_message(&sent, wire, 0);
  assert(decode_add_quote_long_form_message(&got, wire, 0) == 46);
  equal_add_quote_long_form_message(&got, &sent);

  for (size_t i = 0; i < 46; i++) { wire[i] = arbitrary(); }
  assert(decode_add_quote_long_form_message(&got, wire, 0) == 46);
  assert(encode_add_quote_long_form_message(&got, again, 0) == 46);
  for (size_t i = 0; i < 46; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Executed Message: 38 bytes ---------------------------------------- */

/* This message is sent whenever an order on the book is executed in whole or in part. */
typedef struct {
  uint8_t tracking_number[2];   /* bytes 0 to 1 */
  uint8_t timestamp[8];         /* bytes 2 to 9 */
  uint8_t instrument_id[4];     /* bytes 10 to 13 */
  uint8_t strategy_id[4];       /* bytes 14 to 17 */
  uint8_t reference_number[8];  /* bytes 18 to 25 */
  uint8_t executed_volume[4];   /* bytes 26 to 29 */
  uint8_t cross_number[4];      /* bytes 30 to 33 */
  uint8_t match_number[4];      /* bytes 34 to 37 */
} OrderExecutedMessage;

/* any Order Executed Message at all: every byte one the checker chooses */
static void any_order_executed_message(OrderExecutedMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cross_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->match_number[i] = arbitrary(); }
}

/* Order Executed Message to the wire: 38 bytes from at, returning where the next byte goes */
static size_t encode_order_executed_message(const OrderExecutedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strategy_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reference_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_volume[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cross_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->match_number[i]; }

  return at;
}

/* Order Executed Message off the wire: 38 bytes from at, returning where the next byte lies */
static size_t decode_order_executed_message(OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cross_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->match_number[i] = wire[at++]; }

  return at;
}

/* every field of Order Executed Message lies on the wire at its own offset */
static void lies_order_executed_message(const OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->strategy_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->executed_volume[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->cross_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->match_number[i]); }
}

/* what was read of Order Executed Message is what was written, byte for byte */
static void equal_order_executed_message(const OrderExecutedMessage *read, const OrderExecutedMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strategy_id[i] == written->strategy_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reference_number[i] == written->reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_volume[i] == written->executed_volume[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cross_number[i] == written->cross_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->match_number[i] == written->match_number[i]); }
}

/* Order Executed Message: written and read back, then read and written back */
static void check_order_executed_message(void) {
  OrderExecutedMessage sent;
  OrderExecutedMessage got;
  uint8_t wire[38];
  uint8_t again[38];

  any_order_executed_message(&sent);
  assert(encode_order_executed_message(&sent, wire, 0) == 38);
  lies_order_executed_message(&sent, wire, 0);
  assert(decode_order_executed_message(&got, wire, 0) == 38);
  equal_order_executed_message(&got, &sent);

  for (size_t i = 0; i < 38; i++) { wire[i] = arbitrary(); }
  assert(decode_order_executed_message(&got, wire, 0) == 38);
  assert(encode_order_executed_message(&got, again, 0) == 38);
  for (size_t i = 0; i < 38; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Executed With Price Message: 43 bytes ----------------------------- */

/* This message is sent whenever an order on the book is executed in whole or in part at a price different from the initial display price. */
typedef struct {
  uint8_t tracking_number[2];   /* bytes 0 to 1 */
  uint8_t timestamp[8];         /* bytes 2 to 9 */
  uint8_t instrument_id[4];     /* bytes 10 to 13 */
  uint8_t strategy_id[4];       /* bytes 14 to 17 */
  uint8_t reference_number[8];  /* bytes 18 to 25 */
  uint8_t cross_number[4];      /* bytes 26 to 29 */
  uint8_t match_number[4];      /* bytes 30 to 33 */
  uint8_t printable;            /* byte 34 */
  uint8_t price_long[4];        /* bytes 35 to 38 */
  uint8_t volume_long[4];       /* bytes 39 to 42 */
} OrderExecutedWithPriceMessage;

/* any Order Executed With Price Message at all: every byte one the checker chooses */
static void any_order_executed_with_price_message(OrderExecutedWithPriceMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cross_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->match_number[i] = arbitrary(); }
  record->printable = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume_long[i] = arbitrary(); }
}

/* Order Executed With Price Message to the wire: 43 bytes from at, returning where the next byte goes */
static size_t encode_order_executed_with_price_message(const OrderExecutedWithPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strategy_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reference_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cross_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->match_number[i]; }
  wire[at++] = record->printable;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume_long[i]; }

  return at;
}

/* Order Executed With Price Message off the wire: 43 bytes from at, returning where the next byte lies */
static size_t decode_order_executed_with_price_message(OrderExecutedWithPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cross_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->match_number[i] = wire[at++]; }
  record->printable = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume_long[i] = wire[at++]; }

  return at;
}

/* every field of Order Executed With Price Message lies on the wire at its own offset */
static void lies_order_executed_with_price_message(const OrderExecutedWithPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->strategy_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->cross_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->match_number[i]); }
  assert(wire[at + 34] == record->printable);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 35 + i] == record->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 39 + i] == record->volume_long[i]); }
}

/* what was read of Order Executed With Price Message is what was written, byte for byte */
static void equal_order_executed_with_price_message(const OrderExecutedWithPriceMessage *read, const OrderExecutedWithPriceMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strategy_id[i] == written->strategy_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reference_number[i] == written->reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cross_number[i] == written->cross_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->match_number[i] == written->match_number[i]); }
  assert(read->printable == written->printable);
  for (size_t i = 0; i < 4; i++) { assert(read->price_long[i] == written->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume_long[i] == written->volume_long[i]); }
}

/* Order Executed With Price Message: written and read back, then read and written back */
static void check_order_executed_with_price_message(void) {
  OrderExecutedWithPriceMessage sent;
  OrderExecutedWithPriceMessage got;
  uint8_t wire[43];
  uint8_t again[43];

  any_order_executed_with_price_message(&sent);
  assert(encode_order_executed_with_price_message(&sent, wire, 0) == 43);
  lies_order_executed_with_price_message(&sent, wire, 0);
  assert(decode_order_executed_with_price_message(&got, wire, 0) == 43);
  equal_order_executed_with_price_message(&got, &sent);

  for (size_t i = 0; i < 43; i++) { wire[i] = arbitrary(); }
  assert(decode_order_executed_with_price_message(&got, wire, 0) == 43);
  assert(encode_order_executed_with_price_message(&got, again, 0) == 43);
  for (size_t i = 0; i < 43; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Message: 26 bytes ------------------------------------------ */

/* This message is sent whenever an order on the book is modified as a result of a partial cancellation. */
typedef struct {
  uint8_t tracking_number[2];         /* bytes 0 to 1 */
  uint8_t timestamp[8];               /* bytes 2 to 9 */
  uint8_t instrument_id[4];           /* bytes 10 to 13 */
  uint8_t order_reference_number[8];  /* bytes 14 to 21 */
  uint8_t cancelled_volume[4];        /* bytes 22 to 25 */
} OrderCancelMessage;

/* any Order Cancel Message at all: every byte one the checker chooses */
static void any_order_cancel_message(OrderCancelMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cancelled_volume[i] = arbitrary(); }
}

/* Order Cancel Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_message(const OrderCancelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_reference_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cancelled_volume[i]; }

  return at;
}

/* Order Cancel Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_message(OrderCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cancelled_volume[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Message lies on the wire at its own offset */
static void lies_order_cancel_message(const OrderCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->order_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->cancelled_volume[i]); }
}

/* what was read of Order Cancel Message is what was written, byte for byte */
static void equal_order_cancel_message(const OrderCancelMessage *read, const OrderCancelMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_reference_number[i] == written->order_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cancelled_volume[i] == written->cancelled_volume[i]); }
}

/* Order Cancel Message: written and read back, then read and written back */
static void check_order_cancel_message(void) {
  OrderCancelMessage sent;
  OrderCancelMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_order_cancel_message(&sent);
  assert(encode_order_cancel_message(&sent, wire, 0) == 26);
  lies_order_cancel_message(&sent, wire, 0);
  assert(decode_order_cancel_message(&got, wire, 0) == 26);
  equal_order_cancel_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_message(&got, wire, 0) == 26);
  assert(encode_order_cancel_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Replace Short Form Message: 34 bytes ------------------------------ */

/* This message is sent whenever an order on the book is replaced. */
typedef struct {
  uint8_t tracking_number[2];            /* bytes 0 to 1 */
  uint8_t timestamp[8];                  /* bytes 2 to 9 */
  uint8_t instrument_id[4];              /* bytes 10 to 13 */
  uint8_t original_reference_number[8];  /* bytes 14 to 21 */
  uint8_t new_reference_number[8];       /* bytes 22 to 29 */
  uint8_t price_short[2];                /* bytes 30 to 31 */
  uint8_t volume_short[2];               /* bytes 32 to 33 */
} OrderReplaceShortFormMessage;

/* any Order Replace Short Form Message at all: every byte one the checker chooses */
static void any_order_replace_short_form_message(OrderReplaceShortFormMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->original_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->new_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->volume_short[i] = arbitrary(); }
}

/* Order Replace Short Form Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_order_replace_short_form_message(const OrderReplaceShortFormMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->original_reference_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->new_reference_number[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->volume_short[i]; }

  return at;
}

/* Order Replace Short Form Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_order_replace_short_form_message(OrderReplaceShortFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->original_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->new_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->volume_short[i] = wire[at++]; }

  return at;
}

/* every field of Order Replace Short Form Message lies on the wire at its own offset */
static void lies_order_replace_short_form_message(const OrderReplaceShortFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->original_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->new_reference_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->volume_short[i]); }
}

/* what was read of Order Replace Short Form Message is what was written, byte for byte */
static void equal_order_replace_short_form_message(const OrderReplaceShortFormMessage *read, const OrderReplaceShortFormMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->original_reference_number[i] == written->original_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->new_reference_number[i] == written->new_reference_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->price_short[i] == written->price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->volume_short[i] == written->volume_short[i]); }
}

/* Order Replace Short Form Message: written and read back, then read and written back */
static void check_order_replace_short_form_message(void) {
  OrderReplaceShortFormMessage sent;
  OrderReplaceShortFormMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_order_replace_short_form_message(&sent);
  assert(encode_order_replace_short_form_message(&sent, wire, 0) == 34);
  lies_order_replace_short_form_message(&sent, wire, 0);
  assert(decode_order_replace_short_form_message(&got, wire, 0) == 34);
  equal_order_replace_short_form_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_order_replace_short_form_message(&got, wire, 0) == 34);
  assert(encode_order_replace_short_form_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Replace Long Form Message: 38 bytes ------------------------------- */

/* This message is sent whenever an order on the book is replaced. */
typedef struct {
  uint8_t tracking_number[2];            /* bytes 0 to 1 */
  uint8_t timestamp[8];                  /* bytes 2 to 9 */
  uint8_t instrument_id[4];              /* bytes 10 to 13 */
  uint8_t original_reference_number[8];  /* bytes 14 to 21 */
  uint8_t new_reference_number[8];       /* bytes 22 to 29 */
  uint8_t price_long[4];                 /* bytes 30 to 33 */
  uint8_t volume_long[4];                /* bytes 34 to 37 */
} OrderReplaceLongFormMessage;

/* any Order Replace Long Form Message at all: every byte one the checker chooses */
static void any_order_replace_long_form_message(OrderReplaceLongFormMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->original_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->new_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume_long[i] = arbitrary(); }
}

/* Order Replace Long Form Message to the wire: 38 bytes from at, returning where the next byte goes */
static size_t encode_order_replace_long_form_message(const OrderReplaceLongFormMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->original_reference_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->new_reference_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume_long[i]; }

  return at;
}

/* Order Replace Long Form Message off the wire: 38 bytes from at, returning where the next byte lies */
static size_t decode_order_replace_long_form_message(OrderReplaceLongFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->original_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->new_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume_long[i] = wire[at++]; }

  return at;
}

/* every field of Order Replace Long Form Message lies on the wire at its own offset */
static void lies_order_replace_long_form_message(const OrderReplaceLongFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->original_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->new_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->volume_long[i]); }
}

/* what was read of Order Replace Long Form Message is what was written, byte for byte */
static void equal_order_replace_long_form_message(const OrderReplaceLongFormMessage *read, const OrderReplaceLongFormMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->original_reference_number[i] == written->original_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->new_reference_number[i] == written->new_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_long[i] == written->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume_long[i] == written->volume_long[i]); }
}

/* Order Replace Long Form Message: written and read back, then read and written back */
static void check_order_replace_long_form_message(void) {
  OrderReplaceLongFormMessage sent;
  OrderReplaceLongFormMessage got;
  uint8_t wire[38];
  uint8_t again[38];

  any_order_replace_long_form_message(&sent);
  assert(encode_order_replace_long_form_message(&sent, wire, 0) == 38);
  lies_order_replace_long_form_message(&sent, wire, 0);
  assert(decode_order_replace_long_form_message(&got, wire, 0) == 38);
  equal_order_replace_long_form_message(&got, &sent);

  for (size_t i = 0; i < 38; i++) { wire[i] = arbitrary(); }
  assert(decode_order_replace_long_form_message(&got, wire, 0) == 38);
  assert(encode_order_replace_long_form_message(&got, again, 0) == 38);
  for (size_t i = 0; i < 38; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Delete Message: 22 bytes ------------------------------------------ */

/* This message is sent whenever an order on the book is being deleted. */
typedef struct {
  uint8_t tracking_number[2];   /* bytes 0 to 1 */
  uint8_t timestamp[8];         /* bytes 2 to 9 */
  uint8_t instrument_id[4];     /* bytes 10 to 13 */
  uint8_t reference_number[8];  /* bytes 14 to 21 */
} OrderDeleteMessage;

/* any Order Delete Message at all: every byte one the checker chooses */
static void any_order_delete_message(OrderDeleteMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reference_number[i] = arbitrary(); }
}

/* Order Delete Message to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_order_delete_message(const OrderDeleteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reference_number[i]; }

  return at;
}

/* Order Delete Message off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_order_delete_message(OrderDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reference_number[i] = wire[at++]; }

  return at;
}

/* every field of Order Delete Message lies on the wire at its own offset */
static void lies_order_delete_message(const OrderDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->reference_number[i]); }
}

/* what was read of Order Delete Message is what was written, byte for byte */
static void equal_order_delete_message(const OrderDeleteMessage *read, const OrderDeleteMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reference_number[i] == written->reference_number[i]); }
}

/* Order Delete Message: written and read back, then read and written back */
static void check_order_delete_message(void) {
  OrderDeleteMessage sent;
  OrderDeleteMessage got;
  uint8_t wire[22];
  uint8_t again[22];

  any_order_delete_message(&sent);
  assert(encode_order_delete_message(&sent, wire, 0) == 22);
  lies_order_delete_message(&sent, wire, 0);
  assert(decode_order_delete_message(&got, wire, 0) == 22);
  equal_order_delete_message(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_order_delete_message(&got, wire, 0) == 22);
  assert(encode_order_delete_message(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Change Message: 31 bytes ------------------------------------------ */

/* This message is sent whenever an order is being updated for price and (or) contracts. */
typedef struct {
  uint8_t tracking_number[2];   /* bytes 0 to 1 */
  uint8_t timestamp[8];         /* bytes 2 to 9 */
  uint8_t instrument_id[4];     /* bytes 10 to 13 */
  uint8_t reference_number[8];  /* bytes 14 to 21 */
  uint8_t change_reason;        /* byte 22 */
  uint8_t price_long[4];        /* bytes 23 to 26 */
  uint8_t volume_long[4];       /* bytes 27 to 30 */
} OrderChangeMessage;

/* any Order Change Message at all: every byte one the checker chooses */
static void any_order_change_message(OrderChangeMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reference_number[i] = arbitrary(); }
  record->change_reason = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume_long[i] = arbitrary(); }
}

/* Order Change Message to the wire: 31 bytes from at, returning where the next byte goes */
static size_t encode_order_change_message(const OrderChangeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reference_number[i]; }
  wire[at++] = record->change_reason;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume_long[i]; }

  return at;
}

/* Order Change Message off the wire: 31 bytes from at, returning where the next byte lies */
static size_t decode_order_change_message(OrderChangeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reference_number[i] = wire[at++]; }
  record->change_reason = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume_long[i] = wire[at++]; }

  return at;
}

/* every field of Order Change Message lies on the wire at its own offset */
static void lies_order_change_message(const OrderChangeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->reference_number[i]); }
  assert(wire[at + 22] == record->change_reason);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 27 + i] == record->volume_long[i]); }
}

/* what was read of Order Change Message is what was written, byte for byte */
static void equal_order_change_message(const OrderChangeMessage *read, const OrderChangeMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reference_number[i] == written->reference_number[i]); }
  assert(read->change_reason == written->change_reason);
  for (size_t i = 0; i < 4; i++) { assert(read->price_long[i] == written->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume_long[i] == written->volume_long[i]); }
}

/* Order Change Message: written and read back, then read and written back */
static void check_order_change_message(void) {
  OrderChangeMessage sent;
  OrderChangeMessage got;
  uint8_t wire[31];
  uint8_t again[31];

  any_order_change_message(&sent);
  assert(encode_order_change_message(&sent, wire, 0) == 31);
  lies_order_change_message(&sent, wire, 0);
  assert(decode_order_change_message(&got, wire, 0) == 31);
  equal_order_change_message(&got, &sent);

  for (size_t i = 0; i < 31; i++) { wire[i] = arbitrary(); }
  assert(decode_order_change_message(&got, wire, 0) == 31);
  assert(encode_order_change_message(&got, again, 0) == 31);
  for (size_t i = 0; i < 31; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Replace Short Form Message: 54 bytes ------------------------------ */

/* This message is sent whenever a quote on the book is replaced. */
typedef struct {
  uint8_t tracking_number[2];                /* bytes 0 to 1 */
  uint8_t timestamp[8];                      /* bytes 2 to 9 */
  uint8_t instrument_id[4];                  /* bytes 10 to 13 */
  uint8_t original_bid_reference_number[8];  /* bytes 14 to 21 */
  uint8_t bid_reference_number[8];           /* bytes 22 to 29 */
  uint8_t original_ask_reference_number[8];  /* bytes 30 to 37 */
  uint8_t ask_reference_number[8];           /* bytes 38 to 45 */
  uint8_t bid_price_short[2];                /* bytes 46 to 47 */
  uint8_t bid_size_short[2];                 /* bytes 48 to 49 */
  uint8_t ask_price_short[2];                /* bytes 50 to 51 */
  uint8_t ask_size_short[2];                 /* bytes 52 to 53 */
} QuoteReplaceShortFormMessage;

/* any Quote Replace Short Form Message at all: every byte one the checker chooses */
static void any_quote_replace_short_form_message(QuoteReplaceShortFormMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->original_bid_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->original_ask_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->bid_price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->bid_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ask_price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ask_size_short[i] = arbitrary(); }
}

/* Quote Replace Short Form Message to the wire: 54 bytes from at, returning where the next byte goes */
static size_t encode_quote_replace_short_form_message(const QuoteReplaceShortFormMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->original_bid_reference_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_reference_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->original_ask_reference_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_reference_number[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->bid_price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->bid_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ask_price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ask_size_short[i]; }

  return at;
}

/* Quote Replace Short Form Message off the wire: 54 bytes from at, returning where the next byte lies */
static size_t decode_quote_replace_short_form_message(QuoteReplaceShortFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->original_bid_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->original_ask_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->bid_price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->bid_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ask_price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ask_size_short[i] = wire[at++]; }

  return at;
}

/* every field of Quote Replace Short Form Message lies on the wire at its own offset */
static void lies_quote_replace_short_form_message(const QuoteReplaceShortFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->original_bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->original_ask_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->ask_reference_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 46 + i] == record->bid_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 48 + i] == record->bid_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 50 + i] == record->ask_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 52 + i] == record->ask_size_short[i]); }
}

/* what was read of Quote Replace Short Form Message is what was written, byte for byte */
static void equal_quote_replace_short_form_message(const QuoteReplaceShortFormMessage *read, const QuoteReplaceShortFormMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->original_bid_reference_number[i] == written->original_bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_reference_number[i] == written->bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->original_ask_reference_number[i] == written->original_ask_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_reference_number[i] == written->ask_reference_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->bid_price_short[i] == written->bid_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->bid_size_short[i] == written->bid_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ask_price_short[i] == written->ask_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ask_size_short[i] == written->ask_size_short[i]); }
}

/* Quote Replace Short Form Message: written and read back, then read and written back */
static void check_quote_replace_short_form_message(void) {
  QuoteReplaceShortFormMessage sent;
  QuoteReplaceShortFormMessage got;
  uint8_t wire[54];
  uint8_t again[54];

  any_quote_replace_short_form_message(&sent);
  assert(encode_quote_replace_short_form_message(&sent, wire, 0) == 54);
  lies_quote_replace_short_form_message(&sent, wire, 0);
  assert(decode_quote_replace_short_form_message(&got, wire, 0) == 54);
  equal_quote_replace_short_form_message(&got, &sent);

  for (size_t i = 0; i < 54; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_replace_short_form_message(&got, wire, 0) == 54);
  assert(encode_quote_replace_short_form_message(&got, again, 0) == 54);
  for (size_t i = 0; i < 54; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Replace Long Form Message: 62 bytes ------------------------------- */

/* This message is sent whenever a quote on the book is replaced. */
typedef struct {
  uint8_t tracking_number[2];                /* bytes 0 to 1 */
  uint8_t timestamp[8];                      /* bytes 2 to 9 */
  uint8_t instrument_id[4];                  /* bytes 10 to 13 */
  uint8_t original_bid_reference_number[8];  /* bytes 14 to 21 */
  uint8_t bid_reference_number[8];           /* bytes 22 to 29 */
  uint8_t original_ask_reference_number[8];  /* bytes 30 to 37 */
  uint8_t ask_reference_number[8];           /* bytes 38 to 45 */
  uint8_t bid_price_long[4];                 /* bytes 46 to 49 */
  uint8_t bid_size_long[4];                  /* bytes 50 to 53 */
  uint8_t ask_price_long[4];                 /* bytes 54 to 57 */
  uint8_t ask_size_long[4];                  /* bytes 58 to 61 */
} QuoteReplaceLongFormMessage;

/* any Quote Replace Long Form Message at all: every byte one the checker chooses */
static void any_quote_replace_long_form_message(QuoteReplaceLongFormMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->original_bid_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->original_ask_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_size_long[i] = arbitrary(); }
}

/* Quote Replace Long Form Message to the wire: 62 bytes from at, returning where the next byte goes */
static size_t encode_quote_replace_long_form_message(const QuoteReplaceLongFormMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->original_bid_reference_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_reference_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->original_ask_reference_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_reference_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_size_long[i]; }

  return at;
}

/* Quote Replace Long Form Message off the wire: 62 bytes from at, returning where the next byte lies */
static size_t decode_quote_replace_long_form_message(QuoteReplaceLongFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->original_bid_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->original_ask_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_size_long[i] = wire[at++]; }

  return at;
}

/* every field of Quote Replace Long Form Message lies on the wire at its own offset */
static void lies_quote_replace_long_form_message(const QuoteReplaceLongFormMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->original_bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->original_ask_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->ask_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 46 + i] == record->bid_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 50 + i] == record->bid_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 54 + i] == record->ask_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 58 + i] == record->ask_size_long[i]); }
}

/* what was read of Quote Replace Long Form Message is what was written, byte for byte */
static void equal_quote_replace_long_form_message(const QuoteReplaceLongFormMessage *read, const QuoteReplaceLongFormMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->original_bid_reference_number[i] == written->original_bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_reference_number[i] == written->bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->original_ask_reference_number[i] == written->original_ask_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_reference_number[i] == written->ask_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_price_long[i] == written->bid_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size_long[i] == written->bid_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_price_long[i] == written->ask_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_size_long[i] == written->ask_size_long[i]); }
}

/* Quote Replace Long Form Message: written and read back, then read and written back */
static void check_quote_replace_long_form_message(void) {
  QuoteReplaceLongFormMessage sent;
  QuoteReplaceLongFormMessage got;
  uint8_t wire[62];
  uint8_t again[62];

  any_quote_replace_long_form_message(&sent);
  assert(encode_quote_replace_long_form_message(&sent, wire, 0) == 62);
  lies_quote_replace_long_form_message(&sent, wire, 0);
  assert(decode_quote_replace_long_form_message(&got, wire, 0) == 62);
  equal_quote_replace_long_form_message(&got, &sent);

  for (size_t i = 0; i < 62; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_replace_long_form_message(&got, wire, 0) == 62);
  assert(encode_quote_replace_long_form_message(&got, again, 0) == 62);
  for (size_t i = 0; i < 62; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Delete Message: 30 bytes ------------------------------------------ */

/* This message is sent whenever a quote on the book is being deleted. */
typedef struct {
  uint8_t tracking_number[2];       /* bytes 0 to 1 */
  uint8_t timestamp[8];             /* bytes 2 to 9 */
  uint8_t instrument_id[4];         /* bytes 10 to 13 */
  uint8_t bid_reference_number[8];  /* bytes 14 to 21 */
  uint8_t ask_reference_number[8];  /* bytes 22 to 29 */
} QuoteDeleteMessage;

/* any Quote Delete Message at all: every byte one the checker chooses */
static void any_quote_delete_message(QuoteDeleteMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_reference_number[i] = arbitrary(); }
}

/* Quote Delete Message to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_quote_delete_message(const QuoteDeleteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_reference_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_reference_number[i]; }

  return at;
}

/* Quote Delete Message off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_quote_delete_message(QuoteDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_reference_number[i] = wire[at++]; }

  return at;
}

/* every field of Quote Delete Message lies on the wire at its own offset */
static void lies_quote_delete_message(const QuoteDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->ask_reference_number[i]); }
}

/* what was read of Quote Delete Message is what was written, byte for byte */
static void equal_quote_delete_message(const QuoteDeleteMessage *read, const QuoteDeleteMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_reference_number[i] == written->bid_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_reference_number[i] == written->ask_reference_number[i]); }
}

/* Quote Delete Message: written and read back, then read and written back */
static void check_quote_delete_message(void) {
  QuoteDeleteMessage sent;
  QuoteDeleteMessage got;
  uint8_t wire[30];
  uint8_t again[30];

  any_quote_delete_message(&sent);
  assert(encode_quote_delete_message(&sent, wire, 0) == 30);
  lies_quote_delete_message(&sent, wire, 0);
  assert(decode_quote_delete_message(&got, wire, 0) == 30);
  equal_quote_delete_message(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_delete_message(&got, wire, 0) == 30);
  assert(encode_quote_delete_message(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 37 bytes ------------------------------------------------- */

/* The Trade Message is designed to provide execution details for the normal different types of trades. */
typedef struct {
  uint8_t tracking_number[2];  /* bytes 0 to 1 */
  uint8_t timestamp[8];        /* bytes 2 to 9 */
  uint8_t instrument_id[4];    /* bytes 10 to 13 */
  uint8_t cross_number[4];     /* bytes 14 to 17 */
  uint8_t match_number[4];     /* bytes 18 to 21 */
  uint8_t strategy_id[4];      /* bytes 22 to 25 */
  uint8_t cross_type;          /* byte 26 */
  uint8_t price_long[4];       /* bytes 27 to 30 */
  uint8_t volume_long[4];      /* bytes 31 to 34 */
  uint8_t printable;           /* byte 35 */
  uint8_t trade_type;          /* byte 36 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cross_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->match_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = arbitrary(); }
  record->cross_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume_long[i] = arbitrary(); }
  record->printable = arbitrary();
  record->trade_type = arbitrary();
}

/* Trade Message to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cross_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->match_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strategy_id[i]; }
  wire[at++] = record->cross_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume_long[i]; }
  wire[at++] = record->printable;
  wire[at++] = record->trade_type;

  return at;
}

/* Trade Message off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cross_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->match_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = wire[at++]; }
  record->cross_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume_long[i] = wire[at++]; }
  record->printable = wire[at++];
  record->trade_type = wire[at++];

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->cross_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->match_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->strategy_id[i]); }
  assert(wire[at + 26] == record->cross_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 27 + i] == record->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->volume_long[i]); }
  assert(wire[at + 35] == record->printable);
  assert(wire[at + 36] == record->trade_type);
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cross_number[i] == written->cross_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->match_number[i] == written->match_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strategy_id[i] == written->strategy_id[i]); }
  assert(read->cross_type == written->cross_type);
  for (size_t i = 0; i < 4; i++) { assert(read->price_long[i] == written->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume_long[i] == written->volume_long[i]); }
  assert(read->printable == written->printable);
  assert(read->trade_type == written->trade_type);
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[37];
  uint8_t again[37];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 37);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 37);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 37);
  assert(encode_trade_message(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
}

/* ---- Net Order Imbalance Message: 49 bytes ----------------------------------- */

/* This message is used to announce opening and re-opening auctions. */
typedef struct {
  uint8_t tracking_number[2];       /* bytes 0 to 1 */
  uint8_t timestamp[8];             /* bytes 2 to 9 */
  uint8_t instrument_id[4];         /* bytes 10 to 13 */
  uint8_t auction_id[4];            /* bytes 14 to 17 */
  uint8_t auction_type;             /* byte 18 */
  uint8_t paired_quantity[4];       /* bytes 19 to 22 */
  uint8_t imbalance_direction;      /* byte 23 */
  uint8_t imbalance_price[4];       /* bytes 24 to 27 */
  uint8_t imbalance_volume[4];      /* bytes 28 to 31 */
  uint8_t customer_firm_indicator;  /* byte 32 */
  uint8_t best_bid_price[4];        /* bytes 33 to 36 */
  uint8_t best_bid_quantity[4];     /* bytes 37 to 40 */
  uint8_t best_ask_price[4];        /* bytes 41 to 44 */
  uint8_t best_ask_quantity[4];     /* bytes 45 to 48 */
} NetOrderImbalanceMessage;

/* any Net Order Imbalance Message at all: every byte one the checker chooses */
static void any_net_order_imbalance_message(NetOrderImbalanceMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_id[i] = arbitrary(); }
  record->auction_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->paired_quantity[i] = arbitrary(); }
  record->imbalance_direction = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->imbalance_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->imbalance_volume[i] = arbitrary(); }
  record->customer_firm_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->best_bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_bid_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_ask_quantity[i] = arbitrary(); }
}

/* Net Order Imbalance Message to the wire: 49 bytes from at, returning where the next byte goes */
static size_t encode_net_order_imbalance_message(const NetOrderImbalanceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_id[i]; }
  wire[at++] = record->auction_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->paired_quantity[i]; }
  wire[at++] = record->imbalance_direction;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->imbalance_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->imbalance_volume[i]; }
  wire[at++] = record->customer_firm_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_bid_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_ask_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_ask_quantity[i]; }

  return at;
}

/* Net Order Imbalance Message off the wire: 49 bytes from at, returning where the next byte lies */
static size_t decode_net_order_imbalance_message(NetOrderImbalanceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_id[i] = wire[at++]; }
  record->auction_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->paired_quantity[i] = wire[at++]; }
  record->imbalance_direction = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->imbalance_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->imbalance_volume[i] = wire[at++]; }
  record->customer_firm_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->best_bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_bid_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_ask_quantity[i] = wire[at++]; }

  return at;
}

/* every field of Net Order Imbalance Message lies on the wire at its own offset */
static void lies_net_order_imbalance_message(const NetOrderImbalanceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->auction_id[i]); }
  assert(wire[at + 18] == record->auction_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 19 + i] == record->paired_quantity[i]); }
  assert(wire[at + 23] == record->imbalance_direction);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->imbalance_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->imbalance_volume[i]); }
  assert(wire[at + 32] == record->customer_firm_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->best_bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->best_bid_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 41 + i] == record->best_ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 45 + i] == record->best_ask_quantity[i]); }
}

/* what was read of Net Order Imbalance Message is what was written, byte for byte */
static void equal_net_order_imbalance_message(const NetOrderImbalanceMessage *read, const NetOrderImbalanceMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_id[i] == written->auction_id[i]); }
  assert(read->auction_type == written->auction_type);
  for (size_t i = 0; i < 4; i++) { assert(read->paired_quantity[i] == written->paired_quantity[i]); }
  assert(read->imbalance_direction == written->imbalance_direction);
  for (size_t i = 0; i < 4; i++) { assert(read->imbalance_price[i] == written->imbalance_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->imbalance_volume[i] == written->imbalance_volume[i]); }
  assert(read->customer_firm_indicator == written->customer_firm_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->best_bid_price[i] == written->best_bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_bid_quantity[i] == written->best_bid_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_ask_price[i] == written->best_ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_ask_quantity[i] == written->best_ask_quantity[i]); }
}

/* Net Order Imbalance Message: written and read back, then read and written back */
static void check_net_order_imbalance_message(void) {
  NetOrderImbalanceMessage sent;
  NetOrderImbalanceMessage got;
  uint8_t wire[49];
  uint8_t again[49];

  any_net_order_imbalance_message(&sent);
  assert(encode_net_order_imbalance_message(&sent, wire, 0) == 49);
  lies_net_order_imbalance_message(&sent, wire, 0);
  assert(decode_net_order_imbalance_message(&got, wire, 0) == 49);
  equal_net_order_imbalance_message(&got, &sent);

  for (size_t i = 0; i < 49; i++) { wire[i] = arbitrary(); }
  assert(decode_net_order_imbalance_message(&got, wire, 0) == 49);
  assert(encode_net_order_imbalance_message(&got, again, 0) == 49);
  for (size_t i = 0; i < 49; i++) { assert(again[i] == wire[i]); }
}

/* ---- End Of Replay Sequence Message: 20 bytes -------------------------------- */

/* The End of Replay Sequence message reflects the sequence number at the time replay of existing messages is complete. */
typedef struct {
  uint8_t end_of_replay_sequence_number[20];  /* bytes 0 to 19 */
} EndOfReplaySequenceMessage;

/* any End Of Replay Sequence Message at all: every byte one the checker chooses */
static void any_end_of_replay_sequence_message(EndOfReplaySequenceMessage *record) {
  for (size_t i = 0; i < 20; i++) { record->end_of_replay_sequence_number[i] = arbitrary(); }
}

/* End Of Replay Sequence Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_end_of_replay_sequence_message(const EndOfReplaySequenceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->end_of_replay_sequence_number[i]; }

  return at;
}

/* End Of Replay Sequence Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_end_of_replay_sequence_message(EndOfReplaySequenceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->end_of_replay_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of End Of Replay Sequence Message lies on the wire at its own offset */
static void lies_end_of_replay_sequence_message(const EndOfReplaySequenceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->end_of_replay_sequence_number[i]); }
}

/* what was read of End Of Replay Sequence Message is what was written, byte for byte */
static void equal_end_of_replay_sequence_message(const EndOfReplaySequenceMessage *read, const EndOfReplaySequenceMessage *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->end_of_replay_sequence_number[i] == written->end_of_replay_sequence_number[i]); }
}

/* End Of Replay Sequence Message: written and read back, then read and written back */
static void check_end_of_replay_sequence_message(void) {
  EndOfReplaySequenceMessage sent;
  EndOfReplaySequenceMessage got;
  uint8_t wire[20];
  uint8_t again[20];

  any_end_of_replay_sequence_message(&sent);
  assert(encode_end_of_replay_sequence_message(&sent, wire, 0) == 20);
  lies_end_of_replay_sequence_message(&sent, wire, 0);
  assert(decode_end_of_replay_sequence_message(&got, wire, 0) == 20);
  equal_end_of_replay_sequence_message(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_end_of_replay_sequence_message(&got, wire, 0) == 20);
  assert(encode_end_of_replay_sequence_message(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_server_packet_header();
  check_login_accepted_packet();
  check_login_rejected_packet();
  check_system_event_message();
  check_derivative_directory_message();
  check_trading_action_message();
  check_add_order_short_form_message();
  check_add_order_long_form_message();
  check_add_quote_short_form_message();
  check_add_quote_long_form_message();
  check_order_executed_message();
  check_order_executed_with_price_message();
  check_order_cancel_message();
  check_order_replace_short_form_message();
  check_order_replace_long_form_message();
  check_order_delete_message();
  check_order_change_message();
  check_quote_replace_short_form_message();
  check_quote_replace_long_form_message();
  check_quote_delete_message();
  check_trade_message();
  check_net_order_imbalance_message();
  check_end_of_replay_sequence_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
