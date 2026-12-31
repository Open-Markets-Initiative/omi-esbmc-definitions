// nasdaq/nsmequities/aggregated/NsmEquities_Aggregated_v2_0_2026.c
/*
 * National Association of Securities Dealers Automated Quotations (Nasdaq) TotalView Aggregated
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
 *   - a run counted by a field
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

/* ---- Packet Header: 20 bytes ------------------------------------------------- */

/* Itch Mold Udp 64 Packet Header */
typedef struct {
  uint8_t session[10];         /* bytes 0 to 9 */
  uint8_t sequence_number[8];  /* bytes 10 to 17 */
  uint8_t message_count[2];    /* bytes 18 to 19 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  for (size_t i = 0; i < 10; i++) { record->session[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_count[i] = arbitrary(); }
}

/* Packet Header to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->session[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_count[i]; }

  return at;
}

/* Packet Header off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { record->session[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_count[i] = wire[at++]; }

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 0 + i] == record->session[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->message_count[i]); }
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  for (size_t i = 0; i < 10; i++) { assert(read->session[i] == written->session[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_count[i] == written->message_count[i]); }
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[20];
  uint8_t again[20];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 20);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 20);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 20);
  assert(encode_packet_header(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 3 bytes ------------------------------------------------- */

/* Mold Udp 64 Message Header */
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

/* ---- System Event Message: 9 bytes ------------------------------------------- */

/* Signal a market or data feed handler event */
typedef struct {
  uint8_t tracking_number[2];  /* bytes 0 to 1 */
  uint8_t timestamp[6];        /* bytes 2 to 7 */
  uint8_t event_code;          /* byte 8 */
} SystemEventMessage;

/* any System Event Message at all: every byte one the checker chooses */
static void any_system_event_message(SystemEventMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  record->event_code = arbitrary();
}

/* System Event Message to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_system_event_message(const SystemEventMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->event_code;

  return at;
}

/* System Event Message off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_system_event_message(SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  record->event_code = wire[at++];

  return at;
}

/* every field of System Event Message lies on the wire at its own offset */
static void lies_system_event_message(const SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->event_code);
}

/* what was read of System Event Message is what was written, byte for byte */
static void equal_system_event_message(const SystemEventMessage *read, const SystemEventMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->event_code == written->event_code);
}

/* System Event Message: written and read back, then read and written back */
static void check_system_event_message(void) {
  SystemEventMessage sent;
  SystemEventMessage got;
  uint8_t wire[9];
  uint8_t again[9];

  any_system_event_message(&sent);
  assert(encode_system_event_message(&sent, wire, 0) == 9);
  lies_system_event_message(&sent, wire, 0);
  assert(decode_system_event_message(&got, wire, 0) == 9);
  equal_system_event_message(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_system_event_message(&got, wire, 0) == 9);
  assert(encode_system_event_message(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Stock Directory Message: 36 bytes --------------------------------------- */

/* Disseminates stock directory information for all active symbols in the Nasdaq execution system */
typedef struct {
  uint8_t tracking_number[2];              /* bytes 0 to 1 */
  uint8_t timestamp[6];                    /* bytes 2 to 7 */
  uint8_t stock[8];                        /* bytes 8 to 15 */
  uint8_t market_category;                 /* byte 16 */
  uint8_t financial_status_indicator;      /* byte 17 */
  uint8_t round_lot_size[4];               /* bytes 18 to 21 */
  uint8_t round_lots_only;                 /* byte 22 */
  uint8_t issue_classification;            /* byte 23 */
  uint8_t issue_sub_type[2];               /* bytes 24 to 25 */
  uint8_t authenticity;                    /* byte 26 */
  uint8_t short_sale_threshold_indicator;  /* byte 27 */
  uint8_t ipo_flag;                        /* byte 28 */
  uint8_t luld_reference_price_tier;       /* byte 29 */
  uint8_t etp_flag;                        /* byte 30 */
  uint8_t etp_leverage_factor[4];          /* bytes 31 to 34 */
  uint8_t inverse_indicator;               /* byte 35 */
} StockDirectoryMessage;

/* any Stock Directory Message at all: every byte one the checker chooses */
static void any_stock_directory_message(StockDirectoryMessage *record) {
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
}

/* Stock Directory Message to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_stock_directory_message(const StockDirectoryMessage *record, uint8_t *wire, size_t at) {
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

  return at;
}

/* Stock Directory Message off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_stock_directory_message(StockDirectoryMessage *record, const uint8_t *wire, size_t at) {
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

  return at;
}

/* every field of Stock Directory Message lies on the wire at its own offset */
static void lies_stock_directory_message(const StockDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->stock[i]); }
  assert(wire[at + 16] == record->market_category);
  assert(wire[at + 17] == record->financial_status_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->round_lot_size[i]); }
  assert(wire[at + 22] == record->round_lots_only);
  assert(wire[at + 23] == record->issue_classification);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->issue_sub_type[i]); }
  assert(wire[at + 26] == record->authenticity);
  assert(wire[at + 27] == record->short_sale_threshold_indicator);
  assert(wire[at + 28] == record->ipo_flag);
  assert(wire[at + 29] == record->luld_reference_price_tier);
  assert(wire[at + 30] == record->etp_flag);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->etp_leverage_factor[i]); }
  assert(wire[at + 35] == record->inverse_indicator);
}

/* what was read of Stock Directory Message is what was written, byte for byte */
static void equal_stock_directory_message(const StockDirectoryMessage *read, const StockDirectoryMessage *written) {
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
}

/* Stock Directory Message: written and read back, then read and written back */
static void check_stock_directory_message(void) {
  StockDirectoryMessage sent;
  StockDirectoryMessage got;
  uint8_t wire[36];
  uint8_t again[36];

  any_stock_directory_message(&sent);
  assert(encode_stock_directory_message(&sent, wire, 0) == 36);
  lies_stock_directory_message(&sent, wire, 0);
  assert(decode_stock_directory_message(&got, wire, 0) == 36);
  equal_stock_directory_message(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_stock_directory_message(&got, wire, 0) == 36);
  assert(encode_stock_directory_message(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Stock Trading Action Message: 21 bytes ---------------------------------- */

/* Indicates the current trading status of a security to the trading community */
typedef struct {
  uint8_t tracking_number[2];  /* bytes 0 to 1 */
  uint8_t timestamp[6];        /* bytes 2 to 7 */
  uint8_t stock[8];            /* bytes 8 to 15 */
  uint8_t trading_state;       /* byte 16 */
  uint8_t reason[4];           /* bytes 17 to 20 */
} StockTradingActionMessage;

/* any Stock Trading Action Message at all: every byte one the checker chooses */
static void any_stock_trading_action_message(StockTradingActionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  record->trading_state = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reason[i] = arbitrary(); }
}

/* Stock Trading Action Message to the wire: 21 bytes from at, returning where the next byte goes */
static size_t encode_stock_trading_action_message(const StockTradingActionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  wire[at++] = record->trading_state;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reason[i]; }

  return at;
}

/* Stock Trading Action Message off the wire: 21 bytes from at, returning where the next byte lies */
static size_t decode_stock_trading_action_message(StockTradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  record->trading_state = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reason[i] = wire[at++]; }

  return at;
}

/* every field of Stock Trading Action Message lies on the wire at its own offset */
static void lies_stock_trading_action_message(const StockTradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->stock[i]); }
  assert(wire[at + 16] == record->trading_state);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->reason[i]); }
}

/* what was read of Stock Trading Action Message is what was written, byte for byte */
static void equal_stock_trading_action_message(const StockTradingActionMessage *read, const StockTradingActionMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  assert(read->trading_state == written->trading_state);
  for (size_t i = 0; i < 4; i++) { assert(read->reason[i] == written->reason[i]); }
}

/* Stock Trading Action Message: written and read back, then read and written back */
static void check_stock_trading_action_message(void) {
  StockTradingActionMessage sent;
  StockTradingActionMessage got;
  uint8_t wire[21];
  uint8_t again[21];

  any_stock_trading_action_message(&sent);
  assert(encode_stock_trading_action_message(&sent, wire, 0) == 21);
  lies_stock_trading_action_message(&sent, wire, 0);
  assert(decode_stock_trading_action_message(&got, wire, 0) == 21);
  equal_stock_trading_action_message(&got, &sent);

  for (size_t i = 0; i < 21; i++) { wire[i] = arbitrary(); }
  assert(decode_stock_trading_action_message(&got, wire, 0) == 21);
  assert(encode_stock_trading_action_message(&got, again, 0) == 21);
  for (size_t i = 0; i < 21; i++) { assert(again[i] == wire[i]); }
}

/* ---- Reg Sho Short Sale Price Test Restricted Indicator Message: 17 bytes ---- */

/* Indicates the Reg SHO Short Sale Price Test Restriction status for a security */
typedef struct {
  uint8_t tracking_number[2];  /* bytes 0 to 1 */
  uint8_t timestamp[6];        /* bytes 2 to 7 */
  uint8_t stock[8];            /* bytes 8 to 15 */
  uint8_t reg_sho_action;      /* byte 16 */
} RegShoShortSalePriceTestRestrictedIndicatorMessage;

/* any Reg Sho Short Sale Price Test Restricted Indicator Message at all: every byte one the checker chooses */
static void any_reg_sho_short_sale_price_test_restricted_indicator_message(RegShoShortSalePriceTestRestrictedIndicatorMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  record->reg_sho_action = arbitrary();
}

/* Reg Sho Short Sale Price Test Restricted Indicator Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_reg_sho_short_sale_price_test_restricted_indicator_message(const RegShoShortSalePriceTestRestrictedIndicatorMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  wire[at++] = record->reg_sho_action;

  return at;
}

/* Reg Sho Short Sale Price Test Restricted Indicator Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_reg_sho_short_sale_price_test_restricted_indicator_message(RegShoShortSalePriceTestRestrictedIndicatorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  record->reg_sho_action = wire[at++];

  return at;
}

/* every field of Reg Sho Short Sale Price Test Restricted Indicator Message lies on the wire at its own offset */
static void lies_reg_sho_short_sale_price_test_restricted_indicator_message(const RegShoShortSalePriceTestRestrictedIndicatorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->stock[i]); }
  assert(wire[at + 16] == record->reg_sho_action);
}

/* what was read of Reg Sho Short Sale Price Test Restricted Indicator Message is what was written, byte for byte */
static void equal_reg_sho_short_sale_price_test_restricted_indicator_message(const RegShoShortSalePriceTestRestrictedIndicatorMessage *read, const RegShoShortSalePriceTestRestrictedIndicatorMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  assert(read->reg_sho_action == written->reg_sho_action);
}

/* Reg Sho Short Sale Price Test Restricted Indicator Message: written and read back, then read and written back */
static void check_reg_sho_short_sale_price_test_restricted_indicator_message(void) {
  RegShoShortSalePriceTestRestrictedIndicatorMessage sent;
  RegShoShortSalePriceTestRestrictedIndicatorMessage got;
  uint8_t wire[17];
  uint8_t again[17];

  any_reg_sho_short_sale_price_test_restricted_indicator_message(&sent);
  assert(encode_reg_sho_short_sale_price_test_restricted_indicator_message(&sent, wire, 0) == 17);
  lies_reg_sho_short_sale_price_test_restricted_indicator_message(&sent, wire, 0);
  assert(decode_reg_sho_short_sale_price_test_restricted_indicator_message(&got, wire, 0) == 17);
  equal_reg_sho_short_sale_price_test_restricted_indicator_message(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_reg_sho_short_sale_price_test_restricted_indicator_message(&got, wire, 0) == 17);
  assert(encode_reg_sho_short_sale_price_test_restricted_indicator_message(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Participant Position Message: 23 bytes --------------------------- */

/* Provides the Primary Market Maker status, Market Maker mode and Market Participant state for each Nasdaq market participant firm registered in an issue */
typedef struct {
  uint8_t tracking_number[2];        /* bytes 0 to 1 */
  uint8_t timestamp[6];              /* bytes 2 to 7 */
  uint8_t mpid[4];                   /* bytes 8 to 11 */
  uint8_t stock[8];                  /* bytes 12 to 19 */
  uint8_t primary_market_maker;      /* byte 20 */
  uint8_t market_maker_mode;         /* byte 21 */
  uint8_t market_participant_state;  /* byte 22 */
} MarketParticipantPositionMessage;

/* any Market Participant Position Message at all: every byte one the checker chooses */
static void any_market_participant_position_message(MarketParticipantPositionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  record->primary_market_maker = arbitrary();
  record->market_maker_mode = arbitrary();
  record->market_participant_state = arbitrary();
}

/* Market Participant Position Message to the wire: 23 bytes from at, returning where the next byte goes */
static size_t encode_market_participant_position_message(const MarketParticipantPositionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  wire[at++] = record->primary_market_maker;
  wire[at++] = record->market_maker_mode;
  wire[at++] = record->market_participant_state;

  return at;
}

/* Market Participant Position Message off the wire: 23 bytes from at, returning where the next byte lies */
static size_t decode_market_participant_position_message(MarketParticipantPositionMessage *record, const uint8_t *wire, size_t at) {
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
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->stock[i]); }
  assert(wire[at + 20] == record->primary_market_maker);
  assert(wire[at + 21] == record->market_maker_mode);
  assert(wire[at + 22] == record->market_participant_state);
}

/* what was read of Market Participant Position Message is what was written, byte for byte */
static void equal_market_participant_position_message(const MarketParticipantPositionMessage *read, const MarketParticipantPositionMessage *written) {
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
  uint8_t wire[23];
  uint8_t again[23];

  any_market_participant_position_message(&sent);
  assert(encode_market_participant_position_message(&sent, wire, 0) == 23);
  lies_market_participant_position_message(&sent, wire, 0);
  assert(decode_market_participant_position_message(&got, wire, 0) == 23);
  equal_market_participant_position_message(&got, &sent);

  for (size_t i = 0; i < 23; i++) { wire[i] = arbitrary(); }
  assert(decode_market_participant_position_message(&got, wire, 0) == 23);
  assert(encode_market_participant_position_message(&got, again, 0) == 23);
  for (size_t i = 0; i < 23; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mwcb Decline Level Message: 32 bytes ------------------------------------ */

/* Informs data recipients what the daily MWCB breach points are set to for the current trading day */
typedef struct {
  uint8_t tracking_number[2];  /* bytes 0 to 1 */
  uint8_t timestamp[6];        /* bytes 2 to 7 */
  uint8_t level_1[8];          /* bytes 8 to 15 */
  uint8_t level_2[8];          /* bytes 16 to 23 */
  uint8_t level_3[8];          /* bytes 24 to 31 */
} MwcbDeclineLevelMessage;

/* any Mwcb Decline Level Message at all: every byte one the checker chooses */
static void any_mwcb_decline_level_message(MwcbDeclineLevelMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->level_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->level_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->level_3[i] = arbitrary(); }
}

/* Mwcb Decline Level Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_mwcb_decline_level_message(const MwcbDeclineLevelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->level_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->level_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->level_3[i]; }

  return at;
}

/* Mwcb Decline Level Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_mwcb_decline_level_message(MwcbDeclineLevelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->level_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->level_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->level_3[i] = wire[at++]; }

  return at;
}

/* every field of Mwcb Decline Level Message lies on the wire at its own offset */
static void lies_mwcb_decline_level_message(const MwcbDeclineLevelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->level_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->level_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->level_3[i]); }
}

/* what was read of Mwcb Decline Level Message is what was written, byte for byte */
static void equal_mwcb_decline_level_message(const MwcbDeclineLevelMessage *read, const MwcbDeclineLevelMessage *written) {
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
  uint8_t wire[32];
  uint8_t again[32];

  any_mwcb_decline_level_message(&sent);
  assert(encode_mwcb_decline_level_message(&sent, wire, 0) == 32);
  lies_mwcb_decline_level_message(&sent, wire, 0);
  assert(decode_mwcb_decline_level_message(&got, wire, 0) == 32);
  equal_mwcb_decline_level_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_mwcb_decline_level_message(&got, wire, 0) == 32);
  assert(encode_mwcb_decline_level_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mwcb Status Message: 9 bytes -------------------------------------------- */

/* Informs data recipients when a MWCB has breached one of the established levels */
typedef struct {
  uint8_t tracking_number[2];  /* bytes 0 to 1 */
  uint8_t timestamp[6];        /* bytes 2 to 7 */
  uint8_t breached_level;      /* byte 8 */
} MwcbStatusMessage;

/* any Mwcb Status Message at all: every byte one the checker chooses */
static void any_mwcb_status_message(MwcbStatusMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  record->breached_level = arbitrary();
}

/* Mwcb Status Message to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_mwcb_status_message(const MwcbStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->breached_level;

  return at;
}

/* Mwcb Status Message off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_mwcb_status_message(MwcbStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  record->breached_level = wire[at++];

  return at;
}

/* every field of Mwcb Status Message lies on the wire at its own offset */
static void lies_mwcb_status_message(const MwcbStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->breached_level);
}

/* what was read of Mwcb Status Message is what was written, byte for byte */
static void equal_mwcb_status_message(const MwcbStatusMessage *read, const MwcbStatusMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->breached_level == written->breached_level);
}

/* Mwcb Status Message: written and read back, then read and written back */
static void check_mwcb_status_message(void) {
  MwcbStatusMessage sent;
  MwcbStatusMessage got;
  uint8_t wire[9];
  uint8_t again[9];

  any_mwcb_status_message(&sent);
  assert(encode_mwcb_status_message(&sent, wire, 0) == 9);
  lies_mwcb_status_message(&sent, wire, 0);
  assert(decode_mwcb_status_message(&got, wire, 0) == 9);
  equal_mwcb_status_message(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_mwcb_status_message(&got, wire, 0) == 9);
  assert(encode_mwcb_status_message(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ipo Quoting Period Update Message: 25 bytes ----------------------------- */

/* Indicates the anticipated IPO quotation release time of a security */
typedef struct {
  uint8_t tracking_number[2];               /* bytes 0 to 1 */
  uint8_t timestamp[6];                     /* bytes 2 to 7 */
  uint8_t stock[8];                         /* bytes 8 to 15 */
  uint8_t ipo_quotation_release_time[4];    /* bytes 16 to 19 */
  uint8_t ipo_quotation_release_qualifier;  /* byte 20 */
  uint8_t ipo_price[4];                     /* bytes 21 to 24 */
} IpoQuotingPeriodUpdateMessage;

/* any Ipo Quoting Period Update Message at all: every byte one the checker chooses */
static void any_ipo_quoting_period_update_message(IpoQuotingPeriodUpdateMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ipo_quotation_release_time[i] = arbitrary(); }
  record->ipo_quotation_release_qualifier = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->ipo_price[i] = arbitrary(); }
}

/* Ipo Quoting Period Update Message to the wire: 25 bytes from at, returning where the next byte goes */
static size_t encode_ipo_quoting_period_update_message(const IpoQuotingPeriodUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ipo_quotation_release_time[i]; }
  wire[at++] = record->ipo_quotation_release_qualifier;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ipo_price[i]; }

  return at;
}

/* Ipo Quoting Period Update Message off the wire: 25 bytes from at, returning where the next byte lies */
static size_t decode_ipo_quoting_period_update_message(IpoQuotingPeriodUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ipo_quotation_release_time[i] = wire[at++]; }
  record->ipo_quotation_release_qualifier = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->ipo_price[i] = wire[at++]; }

  return at;
}

/* every field of Ipo Quoting Period Update Message lies on the wire at its own offset */
static void lies_ipo_quoting_period_update_message(const IpoQuotingPeriodUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->ipo_quotation_release_time[i]); }
  assert(wire[at + 20] == record->ipo_quotation_release_qualifier);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 21 + i] == record->ipo_price[i]); }
}

/* what was read of Ipo Quoting Period Update Message is what was written, byte for byte */
static void equal_ipo_quoting_period_update_message(const IpoQuotingPeriodUpdateMessage *read, const IpoQuotingPeriodUpdateMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ipo_quotation_release_time[i] == written->ipo_quotation_release_time[i]); }
  assert(read->ipo_quotation_release_qualifier == written->ipo_quotation_release_qualifier);
  for (size_t i = 0; i < 4; i++) { assert(read->ipo_price[i] == written->ipo_price[i]); }
}

/* Ipo Quoting Period Update Message: written and read back, then read and written back */
static void check_ipo_quoting_period_update_message(void) {
  IpoQuotingPeriodUpdateMessage sent;
  IpoQuotingPeriodUpdateMessage got;
  uint8_t wire[25];
  uint8_t again[25];

  any_ipo_quoting_period_update_message(&sent);
  assert(encode_ipo_quoting_period_update_message(&sent, wire, 0) == 25);
  lies_ipo_quoting_period_update_message(&sent, wire, 0);
  assert(decode_ipo_quoting_period_update_message(&got, wire, 0) == 25);
  equal_ipo_quoting_period_update_message(&got, &sent);

  for (size_t i = 0; i < 25; i++) { wire[i] = arbitrary(); }
  assert(decode_ipo_quoting_period_update_message(&got, wire, 0) == 25);
  assert(encode_ipo_quoting_period_update_message(&got, again, 0) == 25);
  for (size_t i = 0; i < 25; i++) { assert(again[i] == wire[i]); }
}

/* ---- Luld Auction Collar Message: 32 bytes ----------------------------------- */

/* Indicates the auction collar thresholds within which a paused security can reopen following a LULD Trading Pause */
typedef struct {
  uint8_t tracking_number[2];                 /* bytes 0 to 1 */
  uint8_t timestamp[6];                       /* bytes 2 to 7 */
  uint8_t stock[8];                           /* bytes 8 to 15 */
  uint8_t auction_collar_reference_price[4];  /* bytes 16 to 19 */
  uint8_t upper_auction_collar_price[4];      /* bytes 20 to 23 */
  uint8_t lower_auction_collar_price[4];      /* bytes 24 to 27 */
  uint8_t auction_collar_extension[4];        /* bytes 28 to 31 */
} LuldAuctionCollarMessage;

/* any Luld Auction Collar Message at all: every byte one the checker chooses */
static void any_luld_auction_collar_message(LuldAuctionCollarMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_collar_reference_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->upper_auction_collar_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->lower_auction_collar_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_collar_extension[i] = arbitrary(); }
}

/* Luld Auction Collar Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_luld_auction_collar_message(const LuldAuctionCollarMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_collar_reference_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->upper_auction_collar_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->lower_auction_collar_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_collar_extension[i]; }

  return at;
}

/* Luld Auction Collar Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_luld_auction_collar_message(LuldAuctionCollarMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_collar_reference_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->upper_auction_collar_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->lower_auction_collar_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_collar_extension[i] = wire[at++]; }

  return at;
}

/* every field of Luld Auction Collar Message lies on the wire at its own offset */
static void lies_luld_auction_collar_message(const LuldAuctionCollarMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->auction_collar_reference_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->upper_auction_collar_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->lower_auction_collar_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->auction_collar_extension[i]); }
}

/* what was read of Luld Auction Collar Message is what was written, byte for byte */
static void equal_luld_auction_collar_message(const LuldAuctionCollarMessage *read, const LuldAuctionCollarMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_collar_reference_price[i] == written->auction_collar_reference_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->upper_auction_collar_price[i] == written->upper_auction_collar_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->lower_auction_collar_price[i] == written->lower_auction_collar_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_collar_extension[i] == written->auction_collar_extension[i]); }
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

/* ---- Operational Halt Message: 18 bytes -------------------------------------- */

/* Indicates the current Operational Status of a security specific to the designated Market Center */
typedef struct {
  uint8_t tracking_number[2];       /* bytes 0 to 1 */
  uint8_t timestamp[6];             /* bytes 2 to 7 */
  uint8_t stock[8];                 /* bytes 8 to 15 */
  uint8_t market_code;              /* byte 16 */
  uint8_t operational_halt_action;  /* byte 17 */
} OperationalHaltMessage;

/* any Operational Halt Message at all: every byte one the checker chooses */
static void any_operational_halt_message(OperationalHaltMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  record->market_code = arbitrary();
  record->operational_halt_action = arbitrary();
}

/* Operational Halt Message to the wire: 18 bytes from at, returning where the next byte goes */
static size_t encode_operational_halt_message(const OperationalHaltMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  wire[at++] = record->market_code;
  wire[at++] = record->operational_halt_action;

  return at;
}

/* Operational Halt Message off the wire: 18 bytes from at, returning where the next byte lies */
static size_t decode_operational_halt_message(OperationalHaltMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  record->market_code = wire[at++];
  record->operational_halt_action = wire[at++];

  return at;
}

/* every field of Operational Halt Message lies on the wire at its own offset */
static void lies_operational_halt_message(const OperationalHaltMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->stock[i]); }
  assert(wire[at + 16] == record->market_code);
  assert(wire[at + 17] == record->operational_halt_action);
}

/* what was read of Operational Halt Message is what was written, byte for byte */
static void equal_operational_halt_message(const OperationalHaltMessage *read, const OperationalHaltMessage *written) {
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
  uint8_t wire[18];
  uint8_t again[18];

  any_operational_halt_message(&sent);
  assert(encode_operational_halt_message(&sent, wire, 0) == 18);
  lies_operational_halt_message(&sent, wire, 0);
  assert(decode_operational_halt_message(&got, wire, 0) == 18);
  equal_operational_halt_message(&got, &sent);

  for (size_t i = 0; i < 18; i++) { wire[i] = arbitrary(); }
  assert(decode_operational_halt_message(&got, wire, 0) == 18);
  assert(encode_operational_halt_message(&got, again, 0) == 18);
  for (size_t i = 0; i < 18; i++) { assert(again[i] == wire[i]); }
}

/* ---- Price Level Update Message: 33 bytes ------------------------------------ */

/* Disseminated whenever the aggregated position at a price level changes */
typedef struct {
  uint8_t tracking_number[2];     /* bytes 0 to 1 */
  uint8_t timestamp[6];           /* bytes 2 to 7 */
  uint8_t market_side;            /* byte 8 */
  uint8_t participant_shares[4];  /* bytes 9 to 12 */
  uint8_t aggregate_shares[4];    /* bytes 13 to 16 */
  uint8_t stock[8];               /* bytes 17 to 24 */
  uint8_t price[4];               /* bytes 25 to 28 */
  uint8_t mpid[4];                /* bytes 29 to 32 */
} PriceLevelUpdateMessage;

/* any Price Level Update Message at all: every byte one the checker chooses */
static void any_price_level_update_message(PriceLevelUpdateMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  record->market_side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->participant_shares[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->aggregate_shares[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
}

/* Price Level Update Message to the wire: 33 bytes from at, returning where the next byte goes */
static size_t encode_price_level_update_message(const PriceLevelUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->market_side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->participant_shares[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->aggregate_shares[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }

  return at;
}

/* Price Level Update Message off the wire: 33 bytes from at, returning where the next byte lies */
static size_t decode_price_level_update_message(PriceLevelUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  record->market_side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->participant_shares[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->aggregate_shares[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }

  return at;
}

/* every field of Price Level Update Message lies on the wire at its own offset */
static void lies_price_level_update_message(const PriceLevelUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->market_side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 9 + i] == record->participant_shares[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 13 + i] == record->aggregate_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 17 + i] == record->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->mpid[i]); }
}

/* what was read of Price Level Update Message is what was written, byte for byte */
static void equal_price_level_update_message(const PriceLevelUpdateMessage *read, const PriceLevelUpdateMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->market_side == written->market_side);
  for (size_t i = 0; i < 4; i++) { assert(read->participant_shares[i] == written->participant_shares[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->aggregate_shares[i] == written->aggregate_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
}

/* Price Level Update Message: written and read back, then read and written back */
static void check_price_level_update_message(void) {
  PriceLevelUpdateMessage sent;
  PriceLevelUpdateMessage got;
  uint8_t wire[33];
  uint8_t again[33];

  any_price_level_update_message(&sent);
  assert(encode_price_level_update_message(&sent, wire, 0) == 33);
  lies_price_level_update_message(&sent, wire, 0);
  assert(decode_price_level_update_message(&got, wire, 0) == 33);
  equal_price_level_update_message(&got, &sent);

  for (size_t i = 0; i < 33; i++) { wire[i] = arbitrary(); }
  assert(decode_price_level_update_message(&got, wire, 0) == 33);
  assert(encode_price_level_update_message(&got, again, 0) == 33);
  for (size_t i = 0; i < 33; i++) { assert(again[i] == wire[i]); }
}

/* ---- Net Order Imbalance Indicator Message: 47 bytes ------------------------- */

/* Net Order Imbalance Indicator disseminated for Opening, Closing, Halt/IPO/Pause, and Extended Trading Close crosses */
typedef struct {
  uint8_t tracking_number[2];          /* bytes 0 to 1 */
  uint8_t timestamp[6];                /* bytes 2 to 7 */
  uint8_t paired_shares[8];            /* bytes 8 to 15 */
  uint8_t imbalance_shares[8];         /* bytes 16 to 23 */
  uint8_t imbalance_direction;         /* byte 24 */
  uint8_t stock[8];                    /* bytes 25 to 32 */
  uint8_t far_price[4];                /* bytes 33 to 36 */
  uint8_t near_price[4];               /* bytes 37 to 40 */
  uint8_t current_reference_price[4];  /* bytes 41 to 44 */
  uint8_t cross_type;                  /* byte 45 */
  uint8_t price_variation_indicator;   /* byte 46 */
} NetOrderImbalanceIndicatorMessage;

/* any Net Order Imbalance Indicator Message at all: every byte one the checker chooses */
static void any_net_order_imbalance_indicator_message(NetOrderImbalanceIndicatorMessage *record) {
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

/* Net Order Imbalance Indicator Message to the wire: 47 bytes from at, returning where the next byte goes */
static size_t encode_net_order_imbalance_indicator_message(const NetOrderImbalanceIndicatorMessage *record, uint8_t *wire, size_t at) {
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

/* Net Order Imbalance Indicator Message off the wire: 47 bytes from at, returning where the next byte lies */
static size_t decode_net_order_imbalance_indicator_message(NetOrderImbalanceIndicatorMessage *record, const uint8_t *wire, size_t at) {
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
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->paired_shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->imbalance_shares[i]); }
  assert(wire[at + 24] == record->imbalance_direction);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 25 + i] == record->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->far_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->near_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 41 + i] == record->current_reference_price[i]); }
  assert(wire[at + 45] == record->cross_type);
  assert(wire[at + 46] == record->price_variation_indicator);
}

/* what was read of Net Order Imbalance Indicator Message is what was written, byte for byte */
static void equal_net_order_imbalance_indicator_message(const NetOrderImbalanceIndicatorMessage *read, const NetOrderImbalanceIndicatorMessage *written) {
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
  uint8_t wire[47];
  uint8_t again[47];

  any_net_order_imbalance_indicator_message(&sent);
  assert(encode_net_order_imbalance_indicator_message(&sent, wire, 0) == 47);
  lies_net_order_imbalance_indicator_message(&sent, wire, 0);
  assert(decode_net_order_imbalance_indicator_message(&got, wire, 0) == 47);
  equal_net_order_imbalance_indicator_message(&got, &sent);

  for (size_t i = 0; i < 47; i++) { wire[i] = arbitrary(); }
  assert(decode_net_order_imbalance_indicator_message(&got, wire, 0) == 47);
  assert(encode_net_order_imbalance_indicator_message(&got, again, 0) == 47);
  for (size_t i = 0; i < 47; i++) { assert(again[i] == wire[i]); }
}

/* ---- Retail Price Improvement Indicator Message: 17 bytes -------------------- */

/* Identifies a retail interest indication of the Bid, Ask or both for Nasdaq-listed securities */
typedef struct {
  uint8_t tracking_number[2];  /* bytes 0 to 1 */
  uint8_t timestamp[6];        /* bytes 2 to 7 */
  uint8_t stock[8];            /* bytes 8 to 15 */
  uint8_t interest_flag;       /* byte 16 */
} RetailPriceImprovementIndicatorMessage;

/* any Retail Price Improvement Indicator Message at all: every byte one the checker chooses */
static void any_retail_price_improvement_indicator_message(RetailPriceImprovementIndicatorMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  record->interest_flag = arbitrary();
}

/* Retail Price Improvement Indicator Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_retail_price_improvement_indicator_message(const RetailPriceImprovementIndicatorMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  wire[at++] = record->interest_flag;

  return at;
}

/* Retail Price Improvement Indicator Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_retail_price_improvement_indicator_message(RetailPriceImprovementIndicatorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  record->interest_flag = wire[at++];

  return at;
}

/* every field of Retail Price Improvement Indicator Message lies on the wire at its own offset */
static void lies_retail_price_improvement_indicator_message(const RetailPriceImprovementIndicatorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->stock[i]); }
  assert(wire[at + 16] == record->interest_flag);
}

/* what was read of Retail Price Improvement Indicator Message is what was written, byte for byte */
static void equal_retail_price_improvement_indicator_message(const RetailPriceImprovementIndicatorMessage *read, const RetailPriceImprovementIndicatorMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  assert(read->interest_flag == written->interest_flag);
}

/* Retail Price Improvement Indicator Message: written and read back, then read and written back */
static void check_retail_price_improvement_indicator_message(void) {
  RetailPriceImprovementIndicatorMessage sent;
  RetailPriceImprovementIndicatorMessage got;
  uint8_t wire[17];
  uint8_t again[17];

  any_retail_price_improvement_indicator_message(&sent);
  assert(encode_retail_price_improvement_indicator_message(&sent, wire, 0) == 17);
  lies_retail_price_improvement_indicator_message(&sent, wire, 0);
  assert(decode_retail_price_improvement_indicator_message(&got, wire, 0) == 17);
  equal_retail_price_improvement_indicator_message(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_retail_price_improvement_indicator_message(&got, wire, 0) == 17);
  assert(encode_retail_price_improvement_indicator_message(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- Direct Listing With Capital Raise Price Discovery Message: 45 bytes ----- */

/* Disseminated only for Direct Listing with Capital Raise securities once per second after the DLCR volatility test has successfully passed */
typedef struct {
  uint8_t tracking_number[2];           /* bytes 0 to 1 */
  uint8_t timestamp[6];                 /* bytes 2 to 7 */
  uint8_t stock[8];                     /* bytes 8 to 15 */
  uint8_t open_eligibility_status;      /* byte 16 */
  uint8_t minimum_allowable_price[4];   /* bytes 17 to 20 */
  uint8_t maximum_allowable_price[4];   /* bytes 21 to 24 */
  uint8_t near_execution_price[4];      /* bytes 25 to 28 */
  uint8_t near_execution_time[8];       /* bytes 29 to 36 */
  uint8_t lower_price_range_collar[4];  /* bytes 37 to 40 */
  uint8_t upper_price_range_collar[4];  /* bytes 41 to 44 */
} DirectListingWithCapitalRaisePriceDiscoveryMessage;

/* any Direct Listing With Capital Raise Price Discovery Message at all: every byte one the checker chooses */
static void any_direct_listing_with_capital_raise_price_discovery_message(DirectListingWithCapitalRaisePriceDiscoveryMessage *record) {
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

/* Direct Listing With Capital Raise Price Discovery Message to the wire: 45 bytes from at, returning where the next byte goes */
static size_t encode_direct_listing_with_capital_raise_price_discovery_message(const DirectListingWithCapitalRaisePriceDiscoveryMessage *record, uint8_t *wire, size_t at) {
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

/* Direct Listing With Capital Raise Price Discovery Message off the wire: 45 bytes from at, returning where the next byte lies */
static size_t decode_direct_listing_with_capital_raise_price_discovery_message(DirectListingWithCapitalRaisePriceDiscoveryMessage *record, const uint8_t *wire, size_t at) {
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
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->stock[i]); }
  assert(wire[at + 16] == record->open_eligibility_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->minimum_allowable_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 21 + i] == record->maximum_allowable_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->near_execution_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->near_execution_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->lower_price_range_collar[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 41 + i] == record->upper_price_range_collar[i]); }
}

/* what was read of Direct Listing With Capital Raise Price Discovery Message is what was written, byte for byte */
static void equal_direct_listing_with_capital_raise_price_discovery_message(const DirectListingWithCapitalRaisePriceDiscoveryMessage *read, const DirectListingWithCapitalRaisePriceDiscoveryMessage *written) {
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
  uint8_t wire[45];
  uint8_t again[45];

  any_direct_listing_with_capital_raise_price_discovery_message(&sent);
  assert(encode_direct_listing_with_capital_raise_price_discovery_message(&sent, wire, 0) == 45);
  lies_direct_listing_with_capital_raise_price_discovery_message(&sent, wire, 0);
  assert(decode_direct_listing_with_capital_raise_price_discovery_message(&got, wire, 0) == 45);
  equal_direct_listing_with_capital_raise_price_discovery_message(&got, &sent);

  for (size_t i = 0; i < 45; i++) { wire[i] = arbitrary(); }
  assert(decode_direct_listing_with_capital_raise_price_discovery_message(&got, wire, 0) == 45);
  assert(encode_direct_listing_with_capital_raise_price_discovery_message(&got, again, 0) == 45);
  for (size_t i = 0; i < 45; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_system_event_message();
  check_stock_directory_message();
  check_stock_trading_action_message();
  check_reg_sho_short_sale_price_test_restricted_indicator_message();
  check_market_participant_position_message();
  check_mwcb_decline_level_message();
  check_mwcb_status_message();
  check_ipo_quoting_period_update_message();
  check_luld_auction_collar_message();
  check_operational_halt_message();
  check_price_level_update_message();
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
