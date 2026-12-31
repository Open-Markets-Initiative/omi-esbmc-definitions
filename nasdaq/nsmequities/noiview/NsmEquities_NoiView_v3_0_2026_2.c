// nasdaq/nsmequities/noiview/NsmEquities_NoiView_v3_0_2026_2.c
/*
 * National Association of Securities Dealers Automated Quotations (Nasdaq) Net Order Imbalance View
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

/* ---- System Event: 9 bytes --------------------------------------------------- */

/* Signals a market or data feed handler event */
typedef struct {
  uint8_t tracking_number[2];  /* bytes 0 to 1 */
  uint8_t timestamp[6];        /* bytes 2 to 7 */
  uint8_t event_code;          /* byte 8 */
} SystemEvent;

/* any System Event at all: every byte one the checker chooses */
static void any_system_event(SystemEvent *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  record->event_code = arbitrary();
}

/* System Event to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_system_event(const SystemEvent *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->event_code;

  return at;
}

/* System Event off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_system_event(SystemEvent *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  record->event_code = wire[at++];

  return at;
}

/* every field of System Event lies on the wire at its own offset */
static void lies_system_event(const SystemEvent *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->event_code);
}

/* what was read of System Event is what was written, byte for byte */
static void equal_system_event(const SystemEvent *read, const SystemEvent *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->event_code == written->event_code);
}

/* System Event: written and read back, then read and written back */
static void check_system_event(void) {
  SystemEvent sent;
  SystemEvent got;
  uint8_t wire[9];
  uint8_t again[9];

  any_system_event(&sent);
  assert(encode_system_event(&sent, wire, 0) == 9);
  lies_system_event(&sent, wire, 0);
  assert(decode_system_event(&got, wire, 0) == 9);
  equal_system_event(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_system_event(&got, wire, 0) == 9);
  assert(encode_system_event(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Stock Directory Message: 36 bytes --------------------------------------- */

/* Disseminates stock directory info for all active symbols at start of trading day */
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

/* Indicates the current trading status of a security */
typedef struct {
  uint8_t tracking_number[2];     /* bytes 0 to 1 */
  uint8_t timestamp[6];           /* bytes 2 to 7 */
  uint8_t stock[8];               /* bytes 8 to 15 */
  uint8_t current_trading_state;  /* byte 16 */
  uint8_t reason[4];              /* bytes 17 to 20 */
} StockTradingActionMessage;

/* any Stock Trading Action Message at all: every byte one the checker chooses */
static void any_stock_trading_action_message(StockTradingActionMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  record->current_trading_state = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reason[i] = arbitrary(); }
}

/* Stock Trading Action Message to the wire: 21 bytes from at, returning where the next byte goes */
static size_t encode_stock_trading_action_message(const StockTradingActionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  wire[at++] = record->current_trading_state;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reason[i]; }

  return at;
}

/* Stock Trading Action Message off the wire: 21 bytes from at, returning where the next byte lies */
static size_t decode_stock_trading_action_message(StockTradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  record->current_trading_state = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reason[i] = wire[at++]; }

  return at;
}

/* every field of Stock Trading Action Message lies on the wire at its own offset */
static void lies_stock_trading_action_message(const StockTradingActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->stock[i]); }
  assert(wire[at + 16] == record->current_trading_state);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->reason[i]); }
}

/* what was read of Stock Trading Action Message is what was written, byte for byte */
static void equal_stock_trading_action_message(const StockTradingActionMessage *read, const StockTradingActionMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  assert(read->current_trading_state == written->current_trading_state);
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

/* Indicates Rule 201 Reg SHO restriction status for a security */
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

/* ---- Net Order Imbalance Indicator Message: 47 bytes ------------------------- */

/* Net Order Imbalance Indicator for Opening, Closing, and Extended Trading crosses */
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

/* ---- Cross Trade Message: 37 bytes ------------------------------------------- */

/* Indicates Nasdaq has completed its cross process for a specific security */
typedef struct {
  uint8_t tracking_number[2];  /* bytes 0 to 1 */
  uint8_t timestamp[6];        /* bytes 2 to 7 */
  uint8_t shares[8];           /* bytes 8 to 15 */
  uint8_t stock[8];            /* bytes 16 to 23 */
  uint8_t cross_price[4];      /* bytes 24 to 27 */
  uint8_t match_number[8];     /* bytes 28 to 35 */
  uint8_t cross_type;          /* byte 36 */
} CrossTradeMessage;

/* any Cross Trade Message at all: every byte one the checker chooses */
static void any_cross_trade_message(CrossTradeMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->shares[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cross_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = arbitrary(); }
  record->cross_type = arbitrary();
}

/* Cross Trade Message to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_cross_trade_message(const CrossTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tracking_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->shares[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stock[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cross_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->match_number[i]; }
  wire[at++] = record->cross_type;

  return at;
}

/* Cross Trade Message off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_cross_trade_message(CrossTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->tracking_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->shares[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stock[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cross_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->match_number[i] = wire[at++]; }
  record->cross_type = wire[at++];

  return at;
}

/* every field of Cross Trade Message lies on the wire at its own offset */
static void lies_cross_trade_message(const CrossTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->cross_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->match_number[i]); }
  assert(wire[at + 36] == record->cross_type);
}

/* what was read of Cross Trade Message is what was written, byte for byte */
static void equal_cross_trade_message(const CrossTradeMessage *read, const CrossTradeMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->tracking_number[i] == written->tracking_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->shares[i] == written->shares[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stock[i] == written->stock[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cross_price[i] == written->cross_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->match_number[i] == written->match_number[i]); }
  assert(read->cross_type == written->cross_type);
}

/* Cross Trade Message: written and read back, then read and written back */
static void check_cross_trade_message(void) {
  CrossTradeMessage sent;
  CrossTradeMessage got;
  uint8_t wire[37];
  uint8_t again[37];

  any_cross_trade_message(&sent);
  assert(encode_cross_trade_message(&sent, wire, 0) == 37);
  lies_cross_trade_message(&sent, wire, 0);
  assert(decode_cross_trade_message(&got, wire, 0) == 37);
  equal_cross_trade_message(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_cross_trade_message(&got, wire, 0) == 37);
  assert(encode_cross_trade_message(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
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

/* ---- Direct Listing With Capital Raise Price Discovery Message: 45 bytes ----- */

/* Disseminated for DLCR securities once volatility test has passed */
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
  check_system_event();
  check_stock_directory_message();
  check_stock_trading_action_message();
  check_reg_sho_short_sale_price_test_restricted_indicator_message();
  check_net_order_imbalance_indicator_message();
  check_cross_trade_message();
  check_ipo_quoting_period_update_message();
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
