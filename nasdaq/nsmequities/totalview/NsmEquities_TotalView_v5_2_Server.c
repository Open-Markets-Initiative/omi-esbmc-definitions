// nasdaq/nsmequities/totalview/NsmEquities_TotalView_v5_2_Server.c
/*
 * National Association of Securities Dealers Automated Quotations (Nasdaq) TotalView Itch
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

/* The system event message type is used to signal a market or data feed handler event */
typedef struct {
  uint8_t stock_locate[2];     /* bytes 0 to 1 */
  uint8_t tracking_number[2];  /* bytes 2 to 3 */
  uint8_t timestamp[6];        /* bytes 4 to 9 */
  uint8_t event_code;          /* byte 10 */
} SystemEventMessage;

/* any System Event Message at all: every byte one the checker chooses */
static void any_system_event_message(SystemEventMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  record->event_code = arbitrary();
}

/* System Event Message to the wire: 11 bytes from at, returning where the next byte goes */
static size_t encode_system_event_message(const SystemEventMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->event_code;

  return at;
}

/* System Event Message off the wire: 11 bytes from at, returning where the next byte lies */
static size_t decode_system_event_message(SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  record->event_code = wire[at++];

  return at;
}

/* every field of System Event Message lies on the wire at its own offset */
static void lies_system_event_message(const SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  assert(wire[at + 10] == record->event_code);
}

/* what was read of System Event Message is what was written, byte for byte */
static void equal_system_event_message(const SystemEventMessage *read, const SystemEventMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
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

/* ---- Stock Directory Message: 39 bytes --------------------------------------- */

/* Market data redistributors should process this message to populate the Financial Status Indicator (required display field) and the Market Category (recommended display field) for NASDAQ-listed issues. */
typedef struct {
  uint8_t stock_locate[2];                 /* bytes 0 to 1 */
  uint8_t tracking_number[2];              /* bytes 2 to 3 */
  uint8_t timestamp[6];                    /* bytes 4 to 9 */
  uint8_t stock[8];                        /* bytes 10 to 17 */
  uint8_t market_category;                 /* byte 18 */
  uint8_t financial_status_indicator;      /* byte 19 */
  uint8_t round_lot_size[4];               /* bytes 20 to 23 */
  uint8_t round_lots_only;                 /* byte 24 */
  uint8_t issue_classification;            /* byte 25 */
  uint8_t issue_sub_type[2];               /* bytes 26 to 27 */
  uint8_t authenticity;                    /* byte 28 */
  uint8_t short_sale_threshold_indicator;  /* byte 29 */
  uint8_t ipo_flag;                        /* byte 30 */
  uint8_t luld_reference_price_tier;       /* byte 31 */
  uint8_t etp_flag;                        /* byte 32 */
  uint8_t etp_leverage_factor[4];          /* bytes 33 to 36 */
  uint8_t inverse_indicator;               /* byte 37 */
  uint8_t elo_flag;                        /* byte 38 */
} StockDirectoryMessage;

/* any Stock Directory Message at all: every byte one the checker chooses */
static void any_stock_directory_message(StockDirectoryMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  record->market_category = arbitrary();
  record->financial_status_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->round_lot_size[i] = arbitrary(); }
  record->round_lots_only = arbitrary();
  record->issue_classification = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->issue_sub_type[i] = arbitrary(); }
  record->authenticity = arbitrary();
  record->short_sale_threshold_indicator = arbitrary();
  record->ipo_flag = arbitrary();
  record->luld_reference_price_tier = arbitrary();
  record->etp_flag = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->etp_leverage_factor[i] = arbitrary(); }
  record->inverse_indicator = arbitrary();
  record->elo_flag = arbitrary();
}

/* Stock Directory Message to the wire: 39 bytes from at, returning where the next byte goes */
static size_t encode_stock_directory_message(const StockDirectoryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  wire[at++] = record->market_category;
  wire[at++] = record->financial_status_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->round_lot_size[i]; }
  wire[at++] = record->round_lots_only;
  wire[at++] = record->issue_classification;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->issue_sub_type[i]; }
  wire[at++] = record->authenticity;
  wire[at++] = record->short_sale_threshold_indicator;
  wire[at++] = record->ipo_flag;
  wire[at++] = record->luld_reference_price_tier;
  wire[at++] = record->etp_flag;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->etp_leverage_factor[i]; }
  wire[at++] = record->inverse_indicator;
  wire[at++] = record->elo_flag;

  return at;
}

/* Stock Directory Message off the wire: 39 bytes from at, returning where the next byte lies */
static size_t decode_stock_directory_message(StockDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  record->market_category = wire[at++];
  record->financial_status_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->round_lot_size[i] = wire[at++]; }
  record->round_lots_only = wire[at++];
  record->issue_classification = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->issue_sub_type[i] = wire[at++]; }
  record->authenticity = wire[at++];
  record->short_sale_threshold_indicator = wire[at++];
  record->ipo_flag = wire[at++];
  record->luld_reference_price_tier = wire[at++];
  record->etp_flag = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->etp_leverage_factor[i] = wire[at++]; }
  record->inverse_indicator = wire[at++];
  record->elo_flag = wire[at++];

  return at;
}

/* every field of Stock Directory Message lies on the wire at its own offset */
static void lies_stock_directory_message(const StockDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->stock[i]); }
  assert(wire[at + 18] == record->market_category);
  assert(wire[at + 19] == record->financial_status_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->round_lot_size[i]); }
  assert(wire[at + 24] == record->round_lots_only);
  assert(wire[at + 25] == record->issue_classification);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 26 + i] == record->issue_sub_type[i]); }
  assert(wire[at + 28] == record->authenticity);
  assert(wire[at + 29] == record->short_sale_threshold_indicator);
  assert(wire[at + 30] == record->ipo_flag);
  assert(wire[at + 31] == record->luld_reference_price_tier);
  assert(wire[at + 32] == record->etp_flag);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->etp_leverage_factor[i]); }
  assert(wire[at + 37] == record->inverse_indicator);
  assert(wire[at + 38] == record->elo_flag);
}

/* what was read of Stock Directory Message is what was written, byte for byte */
static void equal_stock_directory_message(const StockDirectoryMessage *read, const StockDirectoryMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  assert(read->market_category == written->market_category);
  assert(read->financial_status_indicator == written->financial_status_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->round_lot_size[i] == written->round_lot_size[i]); }
  assert(read->round_lots_only == written->round_lots_only);
  assert(read->issue_classification == written->issue_classification);
  for (size_t i = 0; i < 2; i++) { assert(read->issue_sub_type[i] == written->issue_sub_type[i]); }
  assert(read->authenticity == written->authenticity);
  assert(read->short_sale_threshold_indicator == written->short_sale_threshold_indicator);
  assert(read->ipo_flag == written->ipo_flag);
  assert(read->luld_reference_price_tier == written->luld_reference_price_tier);
  assert(read->etp_flag == written->etp_flag);
  for (size_t i = 0; i < 4; i++) { assert(read->etp_leverage_factor[i] == written->etp_leverage_factor[i]); }
  assert(read->inverse_indicator == written->inverse_indicator);
  assert(read->elo_flag == written->elo_flag);
}

/* Stock Directory Message: written and read back, then read and written back */
static void check_stock_directory_message(void) {
  StockDirectoryMessage sent;
  StockDirectoryMessage got;
  uint8_t wire[39];
  uint8_t again[39];

  any_stock_directory_message(&sent);
  assert(encode_stock_directory_message(&sent, wire, 0) == 39);
  lies_stock_directory_message(&sent, wire, 0);
  assert(decode_stock_directory_message(&got, wire, 0) == 39);
  equal_stock_directory_message(&got, &sent);

  for (size_t i = 0; i < 39; i++) { wire[i] = arbitrary(); }
  assert(decode_stock_directory_message(&got, wire, 0) == 39);
  assert(encode_stock_directory_message(&got, again, 0) == 39);
  for (size_t i = 0; i < 39; i++) { assert(again[i] == wire[i]); }
}

/* ---- Stock Trading Action Message: 24 bytes ---------------------------------- */

/* Nasdaq uses this administrative message to indicate the current trading status of a security to the trading community */
typedef struct {
  uint8_t stock_locate[2];     /* bytes 0 to 1 */
  uint8_t tracking_number[2];  /* bytes 2 to 3 */
  uint8_t timestamp[6];        /* bytes 4 to 9 */
  uint8_t stock[8];            /* bytes 10 to 17 */
  uint8_t trading_state;       /* byte 18 */
  uint8_t reserved;            /* byte 19 */
  uint8_t reason_code[4];      /* bytes 20 to 23 */
} StockTradingActionMessage;

/* any Stock Trading Action Message at all: every byte one the checker chooses */
static void any_stock_trading_action_message(StockTradingActionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  record->trading_state = arbitrary();
  record->reserved = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reason_code[i] = arbitrary(); }
}

/* Stock Trading Action Message to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_stock_trading_action_message(const StockTradingActionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  wire[at++] = record->trading_state;
  wire[at++] = record->reserved;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reason_code[i]; }

  return at;
}

/* Stock Trading Action Message off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_stock_trading_action_message(StockTradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  record->trading_state = wire[at++];
  record->reserved = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reason_code[i] = wire[at++]; }

  return at;
}

/* every field of Stock Trading Action Message lies on the wire at its own offset */
static void lies_stock_trading_action_message(const StockTradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->stock[i]); }
  assert(wire[at + 18] == record->trading_state);
  assert(wire[at + 19] == record->reserved);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->reason_code[i]); }
}

/* what was read of Stock Trading Action Message is what was written, byte for byte */
static void equal_stock_trading_action_message(const StockTradingActionMessage *read, const StockTradingActionMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  assert(read->trading_state == written->trading_state);
  assert(read->reserved == written->reserved);
  for (size_t i = 0; i < 4; i++) { assert(read->reason_code[i] == written->reason_code[i]); }
}

/* Stock Trading Action Message: written and read back, then read and written back */
static void check_stock_trading_action_message(void) {
  StockTradingActionMessage sent;
  StockTradingActionMessage got;
  uint8_t wire[24];
  uint8_t again[24];

  any_stock_trading_action_message(&sent);
  assert(encode_stock_trading_action_message(&sent, wire, 0) == 24);
  lies_stock_trading_action_message(&sent, wire, 0);
  assert(decode_stock_trading_action_message(&got, wire, 0) == 24);
  equal_stock_trading_action_message(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_stock_trading_action_message(&got, wire, 0) == 24);
  assert(encode_stock_trading_action_message(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Reg Sho Short Sale Price Test Restricted Indicator Message: 19 bytes ---- */

/* Nasaq processes orders based on the most Reg SHO Restriction status value */
typedef struct {
  uint8_t locate_code[2];      /* bytes 0 to 1 */
  uint8_t tracking_number[2];  /* bytes 2 to 3 */
  uint8_t timestamp[6];        /* bytes 4 to 9 */
  uint8_t stock[8];            /* bytes 10 to 17 */
  uint8_t reg_sho_action;      /* byte 18 */
} RegShoShortSalePriceTestRestrictedIndicatorMessage;

/* any Reg Sho Short Sale Price Test Restricted Indicator Message at all: every byte one the checker chooses */
static void any_reg_sho_short_sale_price_test_restricted_indicator_message(RegShoShortSalePriceTestRestrictedIndicatorMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->locate_code[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  record->reg_sho_action = arbitrary();
}

/* Reg Sho Short Sale Price Test Restricted Indicator Message to the wire: 19 bytes from at, returning where the next byte goes */
static size_t encode_reg_sho_short_sale_price_test_restricted_indicator_message(const RegShoShortSalePriceTestRestrictedIndicatorMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->locate_code[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  wire[at++] = record->reg_sho_action;

  return at;
}

/* Reg Sho Short Sale Price Test Restricted Indicator Message off the wire: 19 bytes from at, returning where the next byte lies */
static size_t decode_reg_sho_short_sale_price_test_restricted_indicator_message(RegShoShortSalePriceTestRestrictedIndicatorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->locate_code[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  record->reg_sho_action = wire[at++];

  return at;
}

/* every field of Reg Sho Short Sale Price Test Restricted Indicator Message lies on the wire at its own offset */
static void lies_reg_sho_short_sale_price_test_restricted_indicator_message(const RegShoShortSalePriceTestRestrictedIndicatorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->locate_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->stock[i]); }
  assert(wire[at + 18] == record->reg_sho_action);
}

/* what was read of Reg Sho Short Sale Price Test Restricted Indicator Message is what was written, byte for byte */
static void equal_reg_sho_short_sale_price_test_restricted_indicator_message(const RegShoShortSalePriceTestRestrictedIndicatorMessage *read, const RegShoShortSalePriceTestRestrictedIndicatorMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->locate_code[i] == written->locate_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  assert(read->reg_sho_action == written->reg_sho_action);
}

/* Reg Sho Short Sale Price Test Restricted Indicator Message: written and read back, then read and written back */
static void check_reg_sho_short_sale_price_test_restricted_indicator_message(void) {
  RegShoShortSalePriceTestRestrictedIndicatorMessage sent;
  RegShoShortSalePriceTestRestrictedIndicatorMessage got;
  uint8_t wire[19];
  uint8_t again[19];

  any_reg_sho_short_sale_price_test_restricted_indicator_message(&sent);
  assert(encode_reg_sho_short_sale_price_test_restricted_indicator_message(&sent, wire, 0) == 19);
  lies_reg_sho_short_sale_price_test_restricted_indicator_message(&sent, wire, 0);
  assert(decode_reg_sho_short_sale_price_test_restricted_indicator_message(&got, wire, 0) == 19);
  equal_reg_sho_short_sale_price_test_restricted_indicator_message(&got, &sent);

  for (size_t i = 0; i < 19; i++) { wire[i] = arbitrary(); }
  assert(decode_reg_sho_short_sale_price_test_restricted_indicator_message(&got, wire, 0) == 19);
  assert(encode_reg_sho_short_sale_price_test_restricted_indicator_message(&got, again, 0) == 19);
  for (size_t i = 0; i < 19; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Participant Position Message: 25 bytes --------------------------- */

/* Nasdaq will send out this message only if Nasdaq Operations changes the status of a market participant firm in an issue */
typedef struct {
  uint8_t stock_locate[2];           /* bytes 0 to 1 */
  uint8_t tracking_number[2];        /* bytes 2 to 3 */
  uint8_t timestamp[6];              /* bytes 4 to 9 */
  uint8_t mpid[4];                   /* bytes 10 to 13 */
  uint8_t stock[8];                  /* bytes 14 to 21 */
  uint8_t primary_market_maker;      /* byte 22 */
  uint8_t market_maker_mode;         /* byte 23 */
  uint8_t market_participant_state;  /* byte 24 */
} MarketParticipantPositionMessage;

/* any Market Participant Position Message at all: every byte one the checker chooses */
static void any_market_participant_position_message(MarketParticipantPositionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  record->primary_market_maker = arbitrary();
  record->market_maker_mode = arbitrary();
  record->market_participant_state = arbitrary();
}

/* Market Participant Position Message to the wire: 25 bytes from at, returning where the next byte goes */
static size_t encode_market_participant_position_message(const MarketParticipantPositionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  wire[at++] = record->primary_market_maker;
  wire[at++] = record->market_maker_mode;
  wire[at++] = record->market_participant_state;

  return at;
}

/* Market Participant Position Message off the wire: 25 bytes from at, returning where the next byte lies */
static size_t decode_market_participant_position_message(MarketParticipantPositionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  record->primary_market_maker = wire[at++];
  record->market_maker_mode = wire[at++];
  record->market_participant_state = wire[at++];

  return at;
}

/* every field of Market Participant Position Message lies on the wire at its own offset */
static void lies_market_participant_position_message(const MarketParticipantPositionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->stock[i]); }
  assert(wire[at + 22] == record->primary_market_maker);
  assert(wire[at + 23] == record->market_maker_mode);
  assert(wire[at + 24] == record->market_participant_state);
}

/* what was read of Market Participant Position Message is what was written, byte for byte */
static void equal_market_participant_position_message(const MarketParticipantPositionMessage *read, const MarketParticipantPositionMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  assert(read->primary_market_maker == written->primary_market_maker);
  assert(read->market_maker_mode == written->market_maker_mode);
  assert(read->market_participant_state == written->market_participant_state);
}

/* Market Participant Position Message: written and read back, then read and written back */
static void check_market_participant_position_message(void) {
  MarketParticipantPositionMessage sent;
  MarketParticipantPositionMessage got;
  uint8_t wire[25];
  uint8_t again[25];

  any_market_participant_position_message(&sent);
  assert(encode_market_participant_position_message(&sent, wire, 0) == 25);
  lies_market_participant_position_message(&sent, wire, 0);
  assert(decode_market_participant_position_message(&got, wire, 0) == 25);
  equal_market_participant_position_message(&got, &sent);

  for (size_t i = 0; i < 25; i++) { wire[i] = arbitrary(); }
  assert(decode_market_participant_position_message(&got, wire, 0) == 25);
  assert(encode_market_participant_position_message(&got, again, 0) == 25);
  for (size_t i = 0; i < 25; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mwcb Decline Level Message: 34 bytes ------------------------------------ */

/* Informs data recipients what the daily MWCB breach points are set to for the current trading day. */
typedef struct {
  uint8_t stock_locate[2];     /* bytes 0 to 1 */
  uint8_t tracking_number[2];  /* bytes 2 to 3 */
  uint8_t timestamp[6];        /* bytes 4 to 9 */
  uint8_t level_1[8];          /* bytes 10 to 17 */
  uint8_t level_2[8];          /* bytes 18 to 25 */
  uint8_t level_3[8];          /* bytes 26 to 33 */
} MwcbDeclineLevelMessage;

/* any Mwcb Decline Level Message at all: every byte one the checker chooses */
static void any_mwcb_decline_level_message(MwcbDeclineLevelMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->level_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->level_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->level_3[i] = arbitrary(); }
}

/* Mwcb Decline Level Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_mwcb_decline_level_message(const MwcbDeclineLevelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->level_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->level_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->level_3[i]; }

  return at;
}

/* Mwcb Decline Level Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_mwcb_decline_level_message(MwcbDeclineLevelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->level_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->level_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->level_3[i] = wire[at++]; }

  return at;
}

/* every field of Mwcb Decline Level Message lies on the wire at its own offset */
static void lies_mwcb_decline_level_message(const MwcbDeclineLevelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->level_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->level_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->level_3[i]); }
}

/* what was read of Mwcb Decline Level Message is what was written, byte for byte */
static void equal_mwcb_decline_level_message(const MwcbDeclineLevelMessage *read, const MwcbDeclineLevelMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->level_1[i] == written->level_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->level_2[i] == written->level_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->level_3[i] == written->level_3[i]); }
}

/* Mwcb Decline Level Message: written and read back, then read and written back */
static void check_mwcb_decline_level_message(void) {
  MwcbDeclineLevelMessage sent;
  MwcbDeclineLevelMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_mwcb_decline_level_message(&sent);
  assert(encode_mwcb_decline_level_message(&sent, wire, 0) == 34);
  lies_mwcb_decline_level_message(&sent, wire, 0);
  assert(decode_mwcb_decline_level_message(&got, wire, 0) == 34);
  equal_mwcb_decline_level_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_mwcb_decline_level_message(&got, wire, 0) == 34);
  assert(encode_mwcb_decline_level_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mwcb Status Level Message: 11 bytes ------------------------------------- */

/* Informs data recipients when a MWCB has breached one of the established levels */
typedef struct {
  uint8_t stock_locate[2];     /* bytes 0 to 1 */
  uint8_t tracking_number[2];  /* bytes 2 to 3 */
  uint8_t timestamp[6];        /* bytes 4 to 9 */
  uint8_t breached_level;      /* byte 10 */
} MwcbStatusLevelMessage;

/* any Mwcb Status Level Message at all: every byte one the checker chooses */
static void any_mwcb_status_level_message(MwcbStatusLevelMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  record->breached_level = arbitrary();
}

/* Mwcb Status Level Message to the wire: 11 bytes from at, returning where the next byte goes */
static size_t encode_mwcb_status_level_message(const MwcbStatusLevelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->breached_level;

  return at;
}

/* Mwcb Status Level Message off the wire: 11 bytes from at, returning where the next byte lies */
static size_t decode_mwcb_status_level_message(MwcbStatusLevelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  record->breached_level = wire[at++];

  return at;
}

/* every field of Mwcb Status Level Message lies on the wire at its own offset */
static void lies_mwcb_status_level_message(const MwcbStatusLevelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  assert(wire[at + 10] == record->breached_level);
}

/* what was read of Mwcb Status Level Message is what was written, byte for byte */
static void equal_mwcb_status_level_message(const MwcbStatusLevelMessage *read, const MwcbStatusLevelMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->breached_level == written->breached_level);
}

/* Mwcb Status Level Message: written and read back, then read and written back */
static void check_mwcb_status_level_message(void) {
  MwcbStatusLevelMessage sent;
  MwcbStatusLevelMessage got;
  uint8_t wire[11];
  uint8_t again[11];

  any_mwcb_status_level_message(&sent);
  assert(encode_mwcb_status_level_message(&sent, wire, 0) == 11);
  lies_mwcb_status_level_message(&sent, wire, 0);
  assert(decode_mwcb_status_level_message(&got, wire, 0) == 11);
  equal_mwcb_status_level_message(&got, &sent);

  for (size_t i = 0; i < 11; i++) { wire[i] = arbitrary(); }
  assert(decode_mwcb_status_level_message(&got, wire, 0) == 11);
  assert(encode_mwcb_status_level_message(&got, again, 0) == 11);
  for (size_t i = 0; i < 11; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ipo Quoting Period Update: 27 bytes ------------------------------------- */

/* Indicates the anticipated IPO quotation release time of a security. */
typedef struct {
  uint8_t stock_locate[2];                  /* bytes 0 to 1 */
  uint8_t tracking_number[2];               /* bytes 2 to 3 */
  uint8_t timestamp[6];                     /* bytes 4 to 9 */
  uint8_t stock[8];                         /* bytes 10 to 17 */
  uint8_t ipo_quotation_release_time[4];    /* bytes 18 to 21 */
  uint8_t ipo_quotation_release_qualifier;  /* byte 22 */
  uint8_t ipo_price[4];                     /* bytes 23 to 26 */
} IpoQuotingPeriodUpdate;

/* any Ipo Quoting Period Update at all: every byte one the checker chooses */
static void any_ipo_quoting_period_update(IpoQuotingPeriodUpdate *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ipo_quotation_release_time[i] = arbitrary(); }
  record->ipo_quotation_release_qualifier = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->ipo_price[i] = arbitrary(); }
}

/* Ipo Quoting Period Update to the wire: 27 bytes from at, returning where the next byte goes */
static size_t encode_ipo_quoting_period_update(const IpoQuotingPeriodUpdate *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ipo_quotation_release_time[i]; }
  wire[at++] = record->ipo_quotation_release_qualifier;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ipo_price[i]; }

  return at;
}

/* Ipo Quoting Period Update off the wire: 27 bytes from at, returning where the next byte lies */
static size_t decode_ipo_quoting_period_update(IpoQuotingPeriodUpdate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ipo_quotation_release_time[i] = wire[at++]; }
  record->ipo_quotation_release_qualifier = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->ipo_price[i] = wire[at++]; }

  return at;
}

/* every field of Ipo Quoting Period Update lies on the wire at its own offset */
static void lies_ipo_quoting_period_update(const IpoQuotingPeriodUpdate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->ipo_quotation_release_time[i]); }
  assert(wire[at + 22] == record->ipo_quotation_release_qualifier);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->ipo_price[i]); }
}

/* what was read of Ipo Quoting Period Update is what was written, byte for byte */
static void equal_ipo_quoting_period_update(const IpoQuotingPeriodUpdate *read, const IpoQuotingPeriodUpdate *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ipo_quotation_release_time[i] == written->ipo_quotation_release_time[i]); }
  assert(read->ipo_quotation_release_qualifier == written->ipo_quotation_release_qualifier);
  for (size_t i = 0; i < 4; i++) { assert(read->ipo_price[i] == written->ipo_price[i]); }
}

/* Ipo Quoting Period Update: written and read back, then read and written back */
static void check_ipo_quoting_period_update(void) {
  IpoQuotingPeriodUpdate sent;
  IpoQuotingPeriodUpdate got;
  uint8_t wire[27];
  uint8_t again[27];

  any_ipo_quoting_period_update(&sent);
  assert(encode_ipo_quoting_period_update(&sent, wire, 0) == 27);
  lies_ipo_quoting_period_update(&sent, wire, 0);
  assert(decode_ipo_quoting_period_update(&got, wire, 0) == 27);
  equal_ipo_quoting_period_update(&got, &sent);

  for (size_t i = 0; i < 27; i++) { wire[i] = arbitrary(); }
  assert(decode_ipo_quoting_period_update(&got, wire, 0) == 27);
  assert(encode_ipo_quoting_period_update(&got, again, 0) == 27);
  for (size_t i = 0; i < 27; i++) { assert(again[i] == wire[i]); }
}

/* ---- Luld Auction Collar Message: 32 bytes ----------------------------------- */

/* Indicates the auction collar thresholds within which a paused security can reopen following a LULD trading pause */
typedef struct {
  uint8_t stock_locate[2];                    /* bytes 0 to 1 */
  uint8_t tracking_number[2];                 /* bytes 2 to 3 */
  uint8_t timestamp[6];                       /* bytes 4 to 9 */
  uint8_t stock[8];                           /* bytes 10 to 17 */
  uint8_t auction_collar_reference_price[4];  /* bytes 18 to 21 */
  uint8_t upper_auction_collar_price[4];      /* bytes 22 to 25 */
  uint8_t lower_auction_collar_price[4];      /* bytes 26 to 29 */
  uint8_t auction_collar_extension[2];        /* bytes 30 to 31 */
} LuldAuctionCollarMessage;

/* any Luld Auction Collar Message at all: every byte one the checker chooses */
static void any_luld_auction_collar_message(LuldAuctionCollarMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_collar_reference_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->upper_auction_collar_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->lower_auction_collar_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->auction_collar_extension[i] = arbitrary(); }
}

/* Luld Auction Collar Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_luld_auction_collar_message(const LuldAuctionCollarMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_collar_reference_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->upper_auction_collar_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->lower_auction_collar_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->auction_collar_extension[i]; }

  return at;
}

/* Luld Auction Collar Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_luld_auction_collar_message(LuldAuctionCollarMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_collar_reference_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->upper_auction_collar_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->lower_auction_collar_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->auction_collar_extension[i] = wire[at++]; }

  return at;
}

/* every field of Luld Auction Collar Message lies on the wire at its own offset */
static void lies_luld_auction_collar_message(const LuldAuctionCollarMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->auction_collar_reference_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->upper_auction_collar_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->lower_auction_collar_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->auction_collar_extension[i]); }
}

/* what was read of Luld Auction Collar Message is what was written, byte for byte */
static void equal_luld_auction_collar_message(const LuldAuctionCollarMessage *read, const LuldAuctionCollarMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_collar_reference_price[i] == written->auction_collar_reference_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->upper_auction_collar_price[i] == written->upper_auction_collar_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->lower_auction_collar_price[i] == written->lower_auction_collar_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->auction_collar_extension[i] == written->auction_collar_extension[i]); }
}

/* Luld Auction Collar Message: written and read back, then read and written back */
static void check_luld_auction_collar_message(void) {
  LuldAuctionCollarMessage sent;
  LuldAuctionCollarMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_luld_auction_collar_message(&sent);
  assert(encode_luld_auction_collar_message(&sent, wire, 0) == 32);
  lies_luld_auction_collar_message(&sent, wire, 0);
  assert(decode_luld_auction_collar_message(&got, wire, 0) == 32);
  equal_luld_auction_collar_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_luld_auction_collar_message(&got, wire, 0) == 32);
  assert(encode_luld_auction_collar_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Operational Halt Message: 20 bytes -------------------------------------- */

/* An Operational Halt means that there has been an interruption of service on the identified security impacting only the designated Market Center */
typedef struct {
  uint8_t stock_locate[2];          /* bytes 0 to 1 */
  uint8_t tracking_number[2];       /* bytes 2 to 3 */
  uint8_t timestamp[6];             /* bytes 4 to 9 */
  uint8_t stock[8];                 /* bytes 10 to 17 */
  uint8_t market_code;              /* byte 18 */
  uint8_t operational_halt_action;  /* byte 19 */
} OperationalHaltMessage;

/* any Operational Halt Message at all: every byte one the checker chooses */
static void any_operational_halt_message(OperationalHaltMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  record->market_code = arbitrary();
  record->operational_halt_action = arbitrary();
}

/* Operational Halt Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_operational_halt_message(const OperationalHaltMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  wire[at++] = record->market_code;
  wire[at++] = record->operational_halt_action;

  return at;
}

/* Operational Halt Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_operational_halt_message(OperationalHaltMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  record->market_code = wire[at++];
  record->operational_halt_action = wire[at++];

  return at;
}

/* every field of Operational Halt Message lies on the wire at its own offset */
static void lies_operational_halt_message(const OperationalHaltMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->stock[i]); }
  assert(wire[at + 18] == record->market_code);
  assert(wire[at + 19] == record->operational_halt_action);
}

/* what was read of Operational Halt Message is what was written, byte for byte */
static void equal_operational_halt_message(const OperationalHaltMessage *read, const OperationalHaltMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  assert(read->market_code == written->market_code);
  assert(read->operational_halt_action == written->operational_halt_action);
}

/* Operational Halt Message: written and read back, then read and written back */
static void check_operational_halt_message(void) {
  OperationalHaltMessage sent;
  OperationalHaltMessage got;
  uint8_t wire[20];
  uint8_t again[20];

  any_operational_halt_message(&sent);
  assert(encode_operational_halt_message(&sent, wire, 0) == 20);
  lies_operational_halt_message(&sent, wire, 0);
  assert(decode_operational_halt_message(&got, wire, 0) == 20);
  equal_operational_halt_message(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_operational_halt_message(&got, wire, 0) == 20);
  assert(encode_operational_halt_message(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Order No Mpid Attribution Message: 35 bytes ------------------------- */

/* This message will be generated for unattributed orders accepted by the Nasdaq system */
typedef struct {
  uint8_t stock_locate[2];            /* bytes 0 to 1 */
  uint8_t tracking_number[2];         /* bytes 2 to 3 */
  uint8_t timestamp[6];               /* bytes 4 to 9 */
  uint8_t order_reference_number[8];  /* bytes 10 to 17 */
  uint8_t buy_sell_indicator;         /* byte 18 */
  uint8_t shares[4];                  /* bytes 19 to 22 */
  uint8_t stock[8];                   /* bytes 23 to 30 */
  uint8_t price[4];                   /* bytes 31 to 34 */
} AddOrderNoMpidAttributionMessage;

/* any Add Order No Mpid Attribution Message at all: every byte one the checker chooses */
static void any_add_order_no_mpid_attribution_message(AddOrderNoMpidAttributionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = arbitrary(); }
  record->buy_sell_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->shares[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
}

/* Add Order No Mpid Attribution Message to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_add_order_no_mpid_attribution_message(const AddOrderNoMpidAttributionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_reference_number[i]; }
  wire[at++] = record->buy_sell_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->shares[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }

  return at;
}

/* Add Order No Mpid Attribution Message off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_add_order_no_mpid_attribution_message(AddOrderNoMpidAttributionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = wire[at++]; }
  record->buy_sell_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->shares[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }

  return at;
}

/* every field of Add Order No Mpid Attribution Message lies on the wire at its own offset */
static void lies_add_order_no_mpid_attribution_message(const AddOrderNoMpidAttributionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->order_reference_number[i]); }
  assert(wire[at + 18] == record->buy_sell_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 19 + i] == record->shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 23 + i] == record->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->price[i]); }
}

/* what was read of Add Order No Mpid Attribution Message is what was written, byte for byte */
static void equal_add_order_no_mpid_attribution_message(const AddOrderNoMpidAttributionMessage *read, const AddOrderNoMpidAttributionMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_reference_number[i] == written->order_reference_number[i]); }
  assert(read->buy_sell_indicator == written->buy_sell_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->shares[i] == written->shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
}

/* Add Order No Mpid Attribution Message: written and read back, then read and written back */
static void check_add_order_no_mpid_attribution_message(void) {
  AddOrderNoMpidAttributionMessage sent;
  AddOrderNoMpidAttributionMessage got;
  uint8_t wire[35];
  uint8_t again[35];

  any_add_order_no_mpid_attribution_message(&sent);
  assert(encode_add_order_no_mpid_attribution_message(&sent, wire, 0) == 35);
  lies_add_order_no_mpid_attribution_message(&sent, wire, 0);
  assert(decode_add_order_no_mpid_attribution_message(&got, wire, 0) == 35);
  equal_add_order_no_mpid_attribution_message(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order_no_mpid_attribution_message(&got, wire, 0) == 35);
  assert(encode_add_order_no_mpid_attribution_message(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- Add Order With Mpid Attribution Message: 40 bytes ----------------------- */

/* This message will be generated for attributed orders and quotations accepted by the Nasdaq system */
typedef struct {
  uint8_t stock_locate[2];            /* bytes 0 to 1 */
  uint8_t tracking_number[2];         /* bytes 2 to 3 */
  uint8_t timestamp[6];               /* bytes 4 to 9 */
  uint8_t order_reference_number[8];  /* bytes 10 to 17 */
  uint8_t buy_sell_indicator;         /* byte 18 */
  uint8_t shares[4];                  /* bytes 19 to 22 */
  uint8_t stock[8];                   /* bytes 23 to 30 */
  uint8_t price[4];                   /* bytes 31 to 34 */
  uint8_t attribution[4];             /* bytes 35 to 38 */
  uint8_t elo_flag;                   /* byte 39 */
} AddOrderWithMpidAttributionMessage;

/* any Add Order With Mpid Attribution Message at all: every byte one the checker chooses */
static void any_add_order_with_mpid_attribution_message(AddOrderWithMpidAttributionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = arbitrary(); }
  record->buy_sell_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->shares[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->attribution[i] = arbitrary(); }
  record->elo_flag = arbitrary();
}

/* Add Order With Mpid Attribution Message to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_add_order_with_mpid_attribution_message(const AddOrderWithMpidAttributionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_reference_number[i]; }
  wire[at++] = record->buy_sell_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->shares[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->attribution[i]; }
  wire[at++] = record->elo_flag;

  return at;
}

/* Add Order With Mpid Attribution Message off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_add_order_with_mpid_attribution_message(AddOrderWithMpidAttributionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = wire[at++]; }
  record->buy_sell_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->shares[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->attribution[i] = wire[at++]; }
  record->elo_flag = wire[at++];

  return at;
}

/* every field of Add Order With Mpid Attribution Message lies on the wire at its own offset */
static void lies_add_order_with_mpid_attribution_message(const AddOrderWithMpidAttributionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->order_reference_number[i]); }
  assert(wire[at + 18] == record->buy_sell_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 19 + i] == record->shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 23 + i] == record->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 35 + i] == record->attribution[i]); }
  assert(wire[at + 39] == record->elo_flag);
}

/* what was read of Add Order With Mpid Attribution Message is what was written, byte for byte */
static void equal_add_order_with_mpid_attribution_message(const AddOrderWithMpidAttributionMessage *read, const AddOrderWithMpidAttributionMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_reference_number[i] == written->order_reference_number[i]); }
  assert(read->buy_sell_indicator == written->buy_sell_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->shares[i] == written->shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->attribution[i] == written->attribution[i]); }
  assert(read->elo_flag == written->elo_flag);
}

/* Add Order With Mpid Attribution Message: written and read back, then read and written back */
static void check_add_order_with_mpid_attribution_message(void) {
  AddOrderWithMpidAttributionMessage sent;
  AddOrderWithMpidAttributionMessage got;
  uint8_t wire[40];
  uint8_t again[40];

  any_add_order_with_mpid_attribution_message(&sent);
  assert(encode_add_order_with_mpid_attribution_message(&sent, wire, 0) == 40);
  lies_add_order_with_mpid_attribution_message(&sent, wire, 0);
  assert(decode_add_order_with_mpid_attribution_message(&got, wire, 0) == 40);
  equal_add_order_with_mpid_attribution_message(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_add_order_with_mpid_attribution_message(&got, wire, 0) == 40);
  assert(encode_add_order_with_mpid_attribution_message(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Executed Message: 30 bytes ---------------------------------------- */

/* This message is sent whenever an order on the book is executed in whole or in part */
typedef struct {
  uint8_t stock_locate[2];            /* bytes 0 to 1 */
  uint8_t tracking_number[2];         /* bytes 2 to 3 */
  uint8_t timestamp[6];               /* bytes 4 to 9 */
  uint8_t order_reference_number[8];  /* bytes 10 to 17 */
  uint8_t executed_shares[4];         /* bytes 18 to 21 */
  uint8_t match_number[8];            /* bytes 22 to 29 */
} OrderExecutedMessage;

/* any Order Executed Message at all: every byte one the checker chooses */
static void any_order_executed_message(OrderExecutedMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_shares[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = arbitrary(); }
}

/* Order Executed Message to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_order_executed_message(const OrderExecutedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_reference_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_shares[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_number[i]; }

  return at;
}

/* Order Executed Message off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_order_executed_message(OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_shares[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = wire[at++]; }

  return at;
}

/* every field of Order Executed Message lies on the wire at its own offset */
static void lies_order_executed_message(const OrderExecutedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->order_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->executed_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->match_number[i]); }
}

/* what was read of Order Executed Message is what was written, byte for byte */
static void equal_order_executed_message(const OrderExecutedMessage *read, const OrderExecutedMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_reference_number[i] == written->order_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_shares[i] == written->executed_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_number[i] == written->match_number[i]); }
}

/* Order Executed Message: written and read back, then read and written back */
static void check_order_executed_message(void) {
  OrderExecutedMessage sent;
  OrderExecutedMessage got;
  uint8_t wire[30];
  uint8_t again[30];

  any_order_executed_message(&sent);
  assert(encode_order_executed_message(&sent, wire, 0) == 30);
  lies_order_executed_message(&sent, wire, 0);
  assert(decode_order_executed_message(&got, wire, 0) == 30);
  equal_order_executed_message(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_order_executed_message(&got, wire, 0) == 30);
  assert(encode_order_executed_message(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Executed With Price Message: 35 bytes ----------------------------- */

/* This message is sent whenever an order on the book is executed in whole or in part at a price different from the initial display price */
typedef struct {
  uint8_t stock_locate[2];            /* bytes 0 to 1 */
  uint8_t tracking_number[2];         /* bytes 2 to 3 */
  uint8_t timestamp[6];               /* bytes 4 to 9 */
  uint8_t order_reference_number[8];  /* bytes 10 to 17 */
  uint8_t executed_shares[4];         /* bytes 18 to 21 */
  uint8_t match_number[8];            /* bytes 22 to 29 */
  uint8_t printable;                  /* byte 30 */
  uint8_t execution_price[4];         /* bytes 31 to 34 */
} OrderExecutedWithPriceMessage;

/* any Order Executed With Price Message at all: every byte one the checker chooses */
static void any_order_executed_with_price_message(OrderExecutedWithPriceMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_shares[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = arbitrary(); }
  record->printable = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->execution_price[i] = arbitrary(); }
}

/* Order Executed With Price Message to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_order_executed_with_price_message(const OrderExecutedWithPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_reference_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_shares[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_number[i]; }
  wire[at++] = record->printable;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_price[i]; }

  return at;
}

/* Order Executed With Price Message off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_order_executed_with_price_message(OrderExecutedWithPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_shares[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = wire[at++]; }
  record->printable = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->execution_price[i] = wire[at++]; }

  return at;
}

/* every field of Order Executed With Price Message lies on the wire at its own offset */
static void lies_order_executed_with_price_message(const OrderExecutedWithPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->order_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->executed_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->match_number[i]); }
  assert(wire[at + 30] == record->printable);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->execution_price[i]); }
}

/* what was read of Order Executed With Price Message is what was written, byte for byte */
static void equal_order_executed_with_price_message(const OrderExecutedWithPriceMessage *read, const OrderExecutedWithPriceMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_reference_number[i] == written->order_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_shares[i] == written->executed_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_number[i] == written->match_number[i]); }
  assert(read->printable == written->printable);
  for (size_t i = 0; i < 4; i++) { assert(read->execution_price[i] == written->execution_price[i]); }
}

/* Order Executed With Price Message: written and read back, then read and written back */
static void check_order_executed_with_price_message(void) {
  OrderExecutedWithPriceMessage sent;
  OrderExecutedWithPriceMessage got;
  uint8_t wire[35];
  uint8_t again[35];

  any_order_executed_with_price_message(&sent);
  assert(encode_order_executed_with_price_message(&sent, wire, 0) == 35);
  lies_order_executed_with_price_message(&sent, wire, 0);
  assert(decode_order_executed_with_price_message(&got, wire, 0) == 35);
  equal_order_executed_with_price_message(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_order_executed_with_price_message(&got, wire, 0) == 35);
  assert(encode_order_executed_with_price_message(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Message: 22 bytes ------------------------------------------ */

/* This message is sent whenever an order on the book is modified as a result of a partial cancellation */
typedef struct {
  uint8_t stock_locate[2];            /* bytes 0 to 1 */
  uint8_t tracking_number[2];         /* bytes 2 to 3 */
  uint8_t timestamp[6];               /* bytes 4 to 9 */
  uint8_t order_reference_number[8];  /* bytes 10 to 17 */
  uint8_t cancelled_shares[4];        /* bytes 18 to 21 */
} OrderCancelMessage;

/* any Order Cancel Message at all: every byte one the checker chooses */
static void any_order_cancel_message(OrderCancelMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cancelled_shares[i] = arbitrary(); }
}

/* Order Cancel Message to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_message(const OrderCancelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_reference_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cancelled_shares[i]; }

  return at;
}

/* Order Cancel Message off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_message(OrderCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cancelled_shares[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Message lies on the wire at its own offset */
static void lies_order_cancel_message(const OrderCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->order_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->cancelled_shares[i]); }
}

/* what was read of Order Cancel Message is what was written, byte for byte */
static void equal_order_cancel_message(const OrderCancelMessage *read, const OrderCancelMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_reference_number[i] == written->order_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cancelled_shares[i] == written->cancelled_shares[i]); }
}

/* Order Cancel Message: written and read back, then read and written back */
static void check_order_cancel_message(void) {
  OrderCancelMessage sent;
  OrderCancelMessage got;
  uint8_t wire[22];
  uint8_t again[22];

  any_order_cancel_message(&sent);
  assert(encode_order_cancel_message(&sent, wire, 0) == 22);
  lies_order_cancel_message(&sent, wire, 0);
  assert(decode_order_cancel_message(&got, wire, 0) == 22);
  equal_order_cancel_message(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_message(&got, wire, 0) == 22);
  assert(encode_order_cancel_message(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Delete Message: 18 bytes ------------------------------------------ */

/* This message is sent whenever an order on the book is being cancelled */
typedef struct {
  uint8_t stock_locate[2];            /* bytes 0 to 1 */
  uint8_t tracking_number[2];         /* bytes 2 to 3 */
  uint8_t timestamp[6];               /* bytes 4 to 9 */
  uint8_t order_reference_number[8];  /* bytes 10 to 17 */
} OrderDeleteMessage;

/* any Order Delete Message at all: every byte one the checker chooses */
static void any_order_delete_message(OrderDeleteMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = arbitrary(); }
}

/* Order Delete Message to the wire: 18 bytes from at, returning where the next byte goes */
static size_t encode_order_delete_message(const OrderDeleteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_reference_number[i]; }

  return at;
}

/* Order Delete Message off the wire: 18 bytes from at, returning where the next byte lies */
static size_t decode_order_delete_message(OrderDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = wire[at++]; }

  return at;
}

/* every field of Order Delete Message lies on the wire at its own offset */
static void lies_order_delete_message(const OrderDeleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->order_reference_number[i]); }
}

/* what was read of Order Delete Message is what was written, byte for byte */
static void equal_order_delete_message(const OrderDeleteMessage *read, const OrderDeleteMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_reference_number[i] == written->order_reference_number[i]); }
}

/* Order Delete Message: written and read back, then read and written back */
static void check_order_delete_message(void) {
  OrderDeleteMessage sent;
  OrderDeleteMessage got;
  uint8_t wire[18];
  uint8_t again[18];

  any_order_delete_message(&sent);
  assert(encode_order_delete_message(&sent, wire, 0) == 18);
  lies_order_delete_message(&sent, wire, 0);
  assert(decode_order_delete_message(&got, wire, 0) == 18);
  equal_order_delete_message(&got, &sent);

  for (size_t i = 0; i < 18; i++) { wire[i] = arbitrary(); }
  assert(decode_order_delete_message(&got, wire, 0) == 18);
  assert(encode_order_delete_message(&got, again, 0) == 18);
  for (size_t i = 0; i < 18; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Replace Message: 35 bytes ----------------------------------------- */

/* This message is sent whenever an order on the book has been cancel-replaced */
typedef struct {
  uint8_t stock_locate[2];                     /* bytes 0 to 1 */
  uint8_t tracking_number[2];                  /* bytes 2 to 3 */
  uint8_t timestamp[6];                        /* bytes 4 to 9 */
  uint8_t original_order_reference_number[8];  /* bytes 10 to 17 */
  uint8_t new_order_reference_number[8];       /* bytes 18 to 25 */
  uint8_t shares[4];                           /* bytes 26 to 29 */
  uint8_t price[4];                            /* bytes 30 to 33 */
  uint8_t elo_flag;                            /* byte 34 */
} OrderReplaceMessage;

/* any Order Replace Message at all: every byte one the checker chooses */
static void any_order_replace_message(OrderReplaceMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->original_order_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->new_order_reference_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->shares[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  record->elo_flag = arbitrary();
}

/* Order Replace Message to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_order_replace_message(const OrderReplaceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->original_order_reference_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->new_order_reference_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->shares[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->elo_flag;

  return at;
}

/* Order Replace Message off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_order_replace_message(OrderReplaceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->original_order_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->new_order_reference_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->shares[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  record->elo_flag = wire[at++];

  return at;
}

/* every field of Order Replace Message lies on the wire at its own offset */
static void lies_order_replace_message(const OrderReplaceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->original_order_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->new_order_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->shares[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->price[i]); }
  assert(wire[at + 34] == record->elo_flag);
}

/* what was read of Order Replace Message is what was written, byte for byte */
static void equal_order_replace_message(const OrderReplaceMessage *read, const OrderReplaceMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->original_order_reference_number[i] == written->original_order_reference_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->new_order_reference_number[i] == written->new_order_reference_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->shares[i] == written->shares[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->elo_flag == written->elo_flag);
}

/* Order Replace Message: written and read back, then read and written back */
static void check_order_replace_message(void) {
  OrderReplaceMessage sent;
  OrderReplaceMessage got;
  uint8_t wire[35];
  uint8_t again[35];

  any_order_replace_message(&sent);
  assert(encode_order_replace_message(&sent, wire, 0) == 35);
  lies_order_replace_message(&sent, wire, 0);
  assert(decode_order_replace_message(&got, wire, 0) == 35);
  equal_order_replace_message(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_order_replace_message(&got, wire, 0) == 35);
  assert(encode_order_replace_message(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- Non Cross Trade Message: 43 bytes --------------------------------------- */

/* Trade Messages should be included in NASDAQ time-and-sales displays as well as volume and other market statistics */
typedef struct {
  uint8_t stock_locate[2];            /* bytes 0 to 1 */
  uint8_t tracking_number[2];         /* bytes 2 to 3 */
  uint8_t timestamp[6];               /* bytes 4 to 9 */
  uint8_t order_reference_number[8];  /* bytes 10 to 17 */
  uint8_t buy_sell_indicator;         /* byte 18 */
  uint8_t shares[4];                  /* bytes 19 to 22 */
  uint8_t stock[8];                   /* bytes 23 to 30 */
  uint8_t price[4];                   /* bytes 31 to 34 */
  uint8_t match_number[8];            /* bytes 35 to 42 */
} NonCrossTradeMessage;

/* any Non Cross Trade Message at all: every byte one the checker chooses */
static void any_non_cross_trade_message(NonCrossTradeMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = arbitrary(); }
  record->buy_sell_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->shares[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = arbitrary(); }
}

/* Non Cross Trade Message to the wire: 43 bytes from at, returning where the next byte goes */
static size_t encode_non_cross_trade_message(const NonCrossTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_reference_number[i]; }
  wire[at++] = record->buy_sell_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->shares[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_number[i]; }

  return at;
}

/* Non Cross Trade Message off the wire: 43 bytes from at, returning where the next byte lies */
static size_t decode_non_cross_trade_message(NonCrossTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_reference_number[i] = wire[at++]; }
  record->buy_sell_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->shares[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = wire[at++]; }

  return at;
}

/* every field of Non Cross Trade Message lies on the wire at its own offset */
static void lies_non_cross_trade_message(const NonCrossTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->order_reference_number[i]); }
  assert(wire[at + 18] == record->buy_sell_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 19 + i] == record->shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 23 + i] == record->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 35 + i] == record->match_number[i]); }
}

/* what was read of Non Cross Trade Message is what was written, byte for byte */
static void equal_non_cross_trade_message(const NonCrossTradeMessage *read, const NonCrossTradeMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_reference_number[i] == written->order_reference_number[i]); }
  assert(read->buy_sell_indicator == written->buy_sell_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->shares[i] == written->shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_number[i] == written->match_number[i]); }
}

/* Non Cross Trade Message: written and read back, then read and written back */
static void check_non_cross_trade_message(void) {
  NonCrossTradeMessage sent;
  NonCrossTradeMessage got;
  uint8_t wire[43];
  uint8_t again[43];

  any_non_cross_trade_message(&sent);
  assert(encode_non_cross_trade_message(&sent, wire, 0) == 43);
  lies_non_cross_trade_message(&sent, wire, 0);
  assert(decode_non_cross_trade_message(&got, wire, 0) == 43);
  equal_non_cross_trade_message(&got, &sent);

  for (size_t i = 0; i < 43; i++) { wire[i] = arbitrary(); }
  assert(decode_non_cross_trade_message(&got, wire, 0) == 43);
  assert(encode_non_cross_trade_message(&got, again, 0) == 43);
  for (size_t i = 0; i < 43; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cross Trade Message: 39 bytes ------------------------------------------- */

/* Cross Trade message indicates that Nasdaq has completed its cross process for a specific security */
typedef struct {
  uint8_t stock_locate[2];     /* bytes 0 to 1 */
  uint8_t tracking_number[2];  /* bytes 2 to 3 */
  uint8_t timestamp[6];        /* bytes 4 to 9 */
  uint8_t cross_shares[8];     /* bytes 10 to 17 */
  uint8_t stock[8];            /* bytes 18 to 25 */
  uint8_t cross_price[4];      /* bytes 26 to 29 */
  uint8_t match_number[8];     /* bytes 30 to 37 */
  uint8_t cross_type;          /* byte 38 */
} CrossTradeMessage;

/* any Cross Trade Message at all: every byte one the checker chooses */
static void any_cross_trade_message(CrossTradeMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cross_shares[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cross_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = arbitrary(); }
  record->cross_type = arbitrary();
}

/* Cross Trade Message to the wire: 39 bytes from at, returning where the next byte goes */
static size_t encode_cross_trade_message(const CrossTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cross_shares[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cross_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_number[i]; }
  wire[at++] = record->cross_type;

  return at;
}

/* Cross Trade Message off the wire: 39 bytes from at, returning where the next byte lies */
static size_t decode_cross_trade_message(CrossTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cross_shares[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cross_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = wire[at++]; }
  record->cross_type = wire[at++];

  return at;
}

/* every field of Cross Trade Message lies on the wire at its own offset */
static void lies_cross_trade_message(const CrossTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->cross_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->cross_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->match_number[i]); }
  assert(wire[at + 38] == record->cross_type);
}

/* what was read of Cross Trade Message is what was written, byte for byte */
static void equal_cross_trade_message(const CrossTradeMessage *read, const CrossTradeMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cross_shares[i] == written->cross_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cross_price[i] == written->cross_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_number[i] == written->match_number[i]); }
  assert(read->cross_type == written->cross_type);
}

/* Cross Trade Message: written and read back, then read and written back */
static void check_cross_trade_message(void) {
  CrossTradeMessage sent;
  CrossTradeMessage got;
  uint8_t wire[39];
  uint8_t again[39];

  any_cross_trade_message(&sent);
  assert(encode_cross_trade_message(&sent, wire, 0) == 39);
  lies_cross_trade_message(&sent, wire, 0);
  assert(decode_cross_trade_message(&got, wire, 0) == 39);
  equal_cross_trade_message(&got, &sent);

  for (size_t i = 0; i < 39; i++) { wire[i] = arbitrary(); }
  assert(decode_cross_trade_message(&got, wire, 0) == 39);
  assert(encode_cross_trade_message(&got, again, 0) == 39);
  for (size_t i = 0; i < 39; i++) { assert(again[i] == wire[i]); }
}

/* ---- Broken Trade Message: 18 bytes ------------------------------------------ */

/* The Broken Trade Message is sent whenever an execution on Nasdaq is broken */
typedef struct {
  uint8_t stock_locate[2];     /* bytes 0 to 1 */
  uint8_t tracking_number[2];  /* bytes 2 to 3 */
  uint8_t timestamp[6];        /* bytes 4 to 9 */
  uint8_t match_number[8];     /* bytes 10 to 17 */
} BrokenTradeMessage;

/* any Broken Trade Message at all: every byte one the checker chooses */
static void any_broken_trade_message(BrokenTradeMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = arbitrary(); }
}

/* Broken Trade Message to the wire: 18 bytes from at, returning where the next byte goes */
static size_t encode_broken_trade_message(const BrokenTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_number[i]; }

  return at;
}

/* Broken Trade Message off the wire: 18 bytes from at, returning where the next byte lies */
static size_t decode_broken_trade_message(BrokenTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = wire[at++]; }

  return at;
}

/* every field of Broken Trade Message lies on the wire at its own offset */
static void lies_broken_trade_message(const BrokenTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->match_number[i]); }
}

/* what was read of Broken Trade Message is what was written, byte for byte */
static void equal_broken_trade_message(const BrokenTradeMessage *read, const BrokenTradeMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_number[i] == written->match_number[i]); }
}

/* Broken Trade Message: written and read back, then read and written back */
static void check_broken_trade_message(void) {
  BrokenTradeMessage sent;
  BrokenTradeMessage got;
  uint8_t wire[18];
  uint8_t again[18];

  any_broken_trade_message(&sent);
  assert(encode_broken_trade_message(&sent, wire, 0) == 18);
  lies_broken_trade_message(&sent, wire, 0);
  assert(decode_broken_trade_message(&got, wire, 0) == 18);
  equal_broken_trade_message(&got, &sent);

  for (size_t i = 0; i < 18; i++) { wire[i] = arbitrary(); }
  assert(decode_broken_trade_message(&got, wire, 0) == 18);
  assert(encode_broken_trade_message(&got, again, 0) == 18);
  for (size_t i = 0; i < 18; i++) { assert(again[i] == wire[i]); }
}

/* ---- Net Order Imbalance Indicator Message: 49 bytes ------------------------- */

/* NASDAQ disseminates NOII data */
typedef struct {
  uint8_t stock_locate[2];             /* bytes 0 to 1 */
  uint8_t tracking_number[2];          /* bytes 2 to 3 */
  uint8_t timestamp[6];                /* bytes 4 to 9 */
  uint8_t paired_shares[8];            /* bytes 10 to 17 */
  uint8_t imbalance_shares[8];         /* bytes 18 to 25 */
  uint8_t imbalance_direction;         /* byte 26 */
  uint8_t stock[8];                    /* bytes 27 to 34 */
  uint8_t far_price[4];                /* bytes 35 to 38 */
  uint8_t near_price[4];               /* bytes 39 to 42 */
  uint8_t current_reference_price[4];  /* bytes 43 to 46 */
  uint8_t cross_type;                  /* byte 47 */
  uint8_t price_variation_indicator;   /* byte 48 */
} NetOrderImbalanceIndicatorMessage;

/* any Net Order Imbalance Indicator Message at all: every byte one the checker chooses */
static void any_net_order_imbalance_indicator_message(NetOrderImbalanceIndicatorMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->paired_shares[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->imbalance_shares[i] = arbitrary(); }
  record->imbalance_direction = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->far_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->near_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->current_reference_price[i] = arbitrary(); }
  record->cross_type = arbitrary();
  record->price_variation_indicator = arbitrary();
}

/* Net Order Imbalance Indicator Message to the wire: 49 bytes from at, returning where the next byte goes */
static size_t encode_net_order_imbalance_indicator_message(const NetOrderImbalanceIndicatorMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->paired_shares[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->imbalance_shares[i]; }
  wire[at++] = record->imbalance_direction;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->far_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->near_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->current_reference_price[i]; }
  wire[at++] = record->cross_type;
  wire[at++] = record->price_variation_indicator;

  return at;
}

/* Net Order Imbalance Indicator Message off the wire: 49 bytes from at, returning where the next byte lies */
static size_t decode_net_order_imbalance_indicator_message(NetOrderImbalanceIndicatorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->paired_shares[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->imbalance_shares[i] = wire[at++]; }
  record->imbalance_direction = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->far_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->near_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->current_reference_price[i] = wire[at++]; }
  record->cross_type = wire[at++];
  record->price_variation_indicator = wire[at++];

  return at;
}

/* every field of Net Order Imbalance Indicator Message lies on the wire at its own offset */
static void lies_net_order_imbalance_indicator_message(const NetOrderImbalanceIndicatorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->paired_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->imbalance_shares[i]); }
  assert(wire[at + 26] == record->imbalance_direction);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 27 + i] == record->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 35 + i] == record->far_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 39 + i] == record->near_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 43 + i] == record->current_reference_price[i]); }
  assert(wire[at + 47] == record->cross_type);
  assert(wire[at + 48] == record->price_variation_indicator);
}

/* what was read of Net Order Imbalance Indicator Message is what was written, byte for byte */
static void equal_net_order_imbalance_indicator_message(const NetOrderImbalanceIndicatorMessage *read, const NetOrderImbalanceIndicatorMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->paired_shares[i] == written->paired_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->imbalance_shares[i] == written->imbalance_shares[i]); }
  assert(read->imbalance_direction == written->imbalance_direction);
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->far_price[i] == written->far_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->near_price[i] == written->near_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->current_reference_price[i] == written->current_reference_price[i]); }
  assert(read->cross_type == written->cross_type);
  assert(read->price_variation_indicator == written->price_variation_indicator);
}

/* Net Order Imbalance Indicator Message: written and read back, then read and written back */
static void check_net_order_imbalance_indicator_message(void) {
  NetOrderImbalanceIndicatorMessage sent;
  NetOrderImbalanceIndicatorMessage got;
  uint8_t wire[49];
  uint8_t again[49];

  any_net_order_imbalance_indicator_message(&sent);
  assert(encode_net_order_imbalance_indicator_message(&sent, wire, 0) == 49);
  lies_net_order_imbalance_indicator_message(&sent, wire, 0);
  assert(decode_net_order_imbalance_indicator_message(&got, wire, 0) == 49);
  equal_net_order_imbalance_indicator_message(&got, &sent);

  for (size_t i = 0; i < 49; i++) { wire[i] = arbitrary(); }
  assert(decode_net_order_imbalance_indicator_message(&got, wire, 0) == 49);
  assert(encode_net_order_imbalance_indicator_message(&got, again, 0) == 49);
  for (size_t i = 0; i < 49; i++) { assert(again[i] == wire[i]); }
}

/* ---- Retail Price Improvement Indicator Message: 19 bytes -------------------- */

/* Identifies a retail interest indication of the Bid, Ask or both the Bid and Ask for NASDAQ-listed securities. */
typedef struct {
  uint8_t stock_locate[2];     /* bytes 0 to 1 */
  uint8_t tracking_number[2];  /* bytes 2 to 3 */
  uint8_t timestamp[6];        /* bytes 4 to 9 */
  uint8_t stock[8];            /* bytes 10 to 17 */
  uint8_t interest_flag;       /* byte 18 */
} RetailPriceImprovementIndicatorMessage;

/* any Retail Price Improvement Indicator Message at all: every byte one the checker chooses */
static void any_retail_price_improvement_indicator_message(RetailPriceImprovementIndicatorMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  record->interest_flag = arbitrary();
}

/* Retail Price Improvement Indicator Message to the wire: 19 bytes from at, returning where the next byte goes */
static size_t encode_retail_price_improvement_indicator_message(const RetailPriceImprovementIndicatorMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  wire[at++] = record->interest_flag;

  return at;
}

/* Retail Price Improvement Indicator Message off the wire: 19 bytes from at, returning where the next byte lies */
static size_t decode_retail_price_improvement_indicator_message(RetailPriceImprovementIndicatorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  record->interest_flag = wire[at++];

  return at;
}

/* every field of Retail Price Improvement Indicator Message lies on the wire at its own offset */
static void lies_retail_price_improvement_indicator_message(const RetailPriceImprovementIndicatorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->stock[i]); }
  assert(wire[at + 18] == record->interest_flag);
}

/* what was read of Retail Price Improvement Indicator Message is what was written, byte for byte */
static void equal_retail_price_improvement_indicator_message(const RetailPriceImprovementIndicatorMessage *read, const RetailPriceImprovementIndicatorMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  assert(read->interest_flag == written->interest_flag);
}

/* Retail Price Improvement Indicator Message: written and read back, then read and written back */
static void check_retail_price_improvement_indicator_message(void) {
  RetailPriceImprovementIndicatorMessage sent;
  RetailPriceImprovementIndicatorMessage got;
  uint8_t wire[19];
  uint8_t again[19];

  any_retail_price_improvement_indicator_message(&sent);
  assert(encode_retail_price_improvement_indicator_message(&sent, wire, 0) == 19);
  lies_retail_price_improvement_indicator_message(&sent, wire, 0);
  assert(decode_retail_price_improvement_indicator_message(&got, wire, 0) == 19);
  equal_retail_price_improvement_indicator_message(&got, &sent);

  for (size_t i = 0; i < 19; i++) { wire[i] = arbitrary(); }
  assert(decode_retail_price_improvement_indicator_message(&got, wire, 0) == 19);
  assert(encode_retail_price_improvement_indicator_message(&got, again, 0) == 19);
  for (size_t i = 0; i < 19; i++) { assert(again[i] == wire[i]); }
}

/* ---- Direct Listing With Capital Raise Price Discovery Message: 47 bytes ----- */

/* This message is disseminated only for Direct Listing with Capital Raise (DLCR) securities */
typedef struct {
  uint8_t stock_locate[2];              /* bytes 0 to 1 */
  uint8_t tracking_number[2];           /* bytes 2 to 3 */
  uint8_t timestamp[6];                 /* bytes 4 to 9 */
  uint8_t stock[8];                     /* bytes 10 to 17 */
  uint8_t open_eligibility_status;      /* byte 18 */
  uint8_t minimum_allowable_price[4];   /* bytes 19 to 22 */
  uint8_t maximum_allowable_price[4];   /* bytes 23 to 26 */
  uint8_t near_execution_price[4];      /* bytes 27 to 30 */
  uint8_t near_execution_time[8];       /* bytes 31 to 38 */
  uint8_t lower_price_range_collar[4];  /* bytes 39 to 42 */
  uint8_t upper_price_range_collar[4];  /* bytes 43 to 46 */
} DirectListingWithCapitalRaisePriceDiscoveryMessage;

/* any Direct Listing With Capital Raise Price Discovery Message at all: every byte one the checker chooses */
static void any_direct_listing_with_capital_raise_price_discovery_message(DirectListingWithCapitalRaisePriceDiscoveryMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  record->open_eligibility_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->minimum_allowable_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->maximum_allowable_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->near_execution_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->near_execution_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->lower_price_range_collar[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->upper_price_range_collar[i] = arbitrary(); }
}

/* Direct Listing With Capital Raise Price Discovery Message to the wire: 47 bytes from at, returning where the next byte goes */
static size_t encode_direct_listing_with_capital_raise_price_discovery_message(const DirectListingWithCapitalRaisePriceDiscoveryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stock_locate[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  wire[at++] = record->open_eligibility_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->minimum_allowable_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->maximum_allowable_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->near_execution_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->near_execution_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->lower_price_range_collar[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->upper_price_range_collar[i]; }

  return at;
}

/* Direct Listing With Capital Raise Price Discovery Message off the wire: 47 bytes from at, returning where the next byte lies */
static size_t decode_direct_listing_with_capital_raise_price_discovery_message(DirectListingWithCapitalRaisePriceDiscoveryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stock_locate[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  record->open_eligibility_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->minimum_allowable_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->maximum_allowable_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->near_execution_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->near_execution_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->lower_price_range_collar[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->upper_price_range_collar[i] = wire[at++]; }

  return at;
}

/* every field of Direct Listing With Capital Raise Price Discovery Message lies on the wire at its own offset */
static void lies_direct_listing_with_capital_raise_price_discovery_message(const DirectListingWithCapitalRaisePriceDiscoveryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->stock[i]); }
  assert(wire[at + 18] == record->open_eligibility_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 19 + i] == record->minimum_allowable_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->maximum_allowable_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 27 + i] == record->near_execution_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 31 + i] == record->near_execution_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 39 + i] == record->lower_price_range_collar[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 43 + i] == record->upper_price_range_collar[i]); }
}

/* what was read of Direct Listing With Capital Raise Price Discovery Message is what was written, byte for byte */
static void equal_direct_listing_with_capital_raise_price_discovery_message(const DirectListingWithCapitalRaisePriceDiscoveryMessage *read, const DirectListingWithCapitalRaisePriceDiscoveryMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stock_locate[i] == written->stock_locate[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  assert(read->open_eligibility_status == written->open_eligibility_status);
  for (size_t i = 0; i < 4; i++) { assert(read->minimum_allowable_price[i] == written->minimum_allowable_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->maximum_allowable_price[i] == written->maximum_allowable_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->near_execution_price[i] == written->near_execution_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->near_execution_time[i] == written->near_execution_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->lower_price_range_collar[i] == written->lower_price_range_collar[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->upper_price_range_collar[i] == written->upper_price_range_collar[i]); }
}

/* Direct Listing With Capital Raise Price Discovery Message: written and read back, then read and written back */
static void check_direct_listing_with_capital_raise_price_discovery_message(void) {
  DirectListingWithCapitalRaisePriceDiscoveryMessage sent;
  DirectListingWithCapitalRaisePriceDiscoveryMessage got;
  uint8_t wire[47];
  uint8_t again[47];

  any_direct_listing_with_capital_raise_price_discovery_message(&sent);
  assert(encode_direct_listing_with_capital_raise_price_discovery_message(&sent, wire, 0) == 47);
  lies_direct_listing_with_capital_raise_price_discovery_message(&sent, wire, 0);
  assert(decode_direct_listing_with_capital_raise_price_discovery_message(&got, wire, 0) == 47);
  equal_direct_listing_with_capital_raise_price_discovery_message(&got, &sent);

  for (size_t i = 0; i < 47; i++) { wire[i] = arbitrary(); }
  assert(decode_direct_listing_with_capital_raise_price_discovery_message(&got, wire, 0) == 47);
  assert(encode_direct_listing_with_capital_raise_price_discovery_message(&got, again, 0) == 47);
  for (size_t i = 0; i < 47; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_server_packet_header();
  check_login_accepted_packet();
  check_login_rejected_packet();
  check_system_event_message();
  check_stock_directory_message();
  check_stock_trading_action_message();
  check_reg_sho_short_sale_price_test_restricted_indicator_message();
  check_market_participant_position_message();
  check_mwcb_decline_level_message();
  check_mwcb_status_level_message();
  check_ipo_quoting_period_update();
  check_luld_auction_collar_message();
  check_operational_halt_message();
  check_add_order_no_mpid_attribution_message();
  check_add_order_with_mpid_attribution_message();
  check_order_executed_message();
  check_order_executed_with_price_message();
  check_order_cancel_message();
  check_order_delete_message();
  check_order_replace_message();
  check_non_cross_trade_message();
  check_cross_trade_message();
  check_broken_trade_message();
  check_net_order_imbalance_indicator_message();
  check_retail_price_improvement_indicator_message();
  check_direct_listing_with_capital_raise_price_discovery_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
