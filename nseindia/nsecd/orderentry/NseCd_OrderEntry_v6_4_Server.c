// nseindia/nsecd/orderentry/NseCd_OrderEntry_v6_4_Server.c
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
 *   - a Composite rule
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

/* ---- St Market Status: 8 bytes ----------------------------------------------- */

/* ST_MARKET_STATUS */
typedef struct {
  uint8_t normal[2];   /* bytes 0 to 1 */
  uint8_t oddlot[2];   /* bytes 2 to 3 */
  uint8_t spot[2];     /* bytes 4 to 5 */
  uint8_t auction[2];  /* bytes 6 to 7 */
} StMarketStatus;

/* any St Market Status at all: every byte one the checker chooses */
static void any_st_market_status(StMarketStatus *record) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = arbitrary(); }
}

/* St Market Status to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_st_market_status(const StMarketStatus *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->normal[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->oddlot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->spot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->auction[i]; }

  return at;
}

/* St Market Status off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_st_market_status(StMarketStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = wire[at++]; }

  return at;
}

/* every field of St Market Status lies on the wire at its own offset */
static void lies_st_market_status(const StMarketStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->auction[i]); }
}

/* what was read of St Market Status is what was written, byte for byte */
static void equal_st_market_status(const StMarketStatus *read, const StMarketStatus *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->normal[i] == written->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->oddlot[i] == written->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->spot[i] == written->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->auction[i] == written->auction[i]); }
}

/* St Market Status: written and read back, then read and written back */
static void check_st_market_status(void) {
  StMarketStatus sent;
  StMarketStatus got;
  uint8_t wire[8];
  uint8_t again[8];

  any_st_market_status(&sent);
  assert(encode_st_market_status(&sent, wire, 0) == 8);
  lies_st_market_status(&sent, wire, 0);
  assert(decode_st_market_status(&got, wire, 0) == 8);
  equal_st_market_status(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_st_market_status(&got, wire, 0) == 8);
  assert(encode_st_market_status(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- St Ex Market Status: 8 bytes -------------------------------------------- */

/* ST_EX_MARKET_STATUS */
typedef struct {
  uint8_t normal[2];   /* bytes 0 to 1 */
  uint8_t oddlot[2];   /* bytes 2 to 3 */
  uint8_t spot[2];     /* bytes 4 to 5 */
  uint8_t auction[2];  /* bytes 6 to 7 */
} StExMarketStatus;

/* any St Ex Market Status at all: every byte one the checker chooses */
static void any_st_ex_market_status(StExMarketStatus *record) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = arbitrary(); }
}

/* St Ex Market Status to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_st_ex_market_status(const StExMarketStatus *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->normal[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->oddlot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->spot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->auction[i]; }

  return at;
}

/* St Ex Market Status off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_st_ex_market_status(StExMarketStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = wire[at++]; }

  return at;
}

/* every field of St Ex Market Status lies on the wire at its own offset */
static void lies_st_ex_market_status(const StExMarketStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->auction[i]); }
}

/* what was read of St Ex Market Status is what was written, byte for byte */
static void equal_st_ex_market_status(const StExMarketStatus *read, const StExMarketStatus *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->normal[i] == written->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->oddlot[i] == written->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->spot[i] == written->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->auction[i] == written->auction[i]); }
}

/* St Ex Market Status: written and read back, then read and written back */
static void check_st_ex_market_status(void) {
  StExMarketStatus sent;
  StExMarketStatus got;
  uint8_t wire[8];
  uint8_t again[8];

  any_st_ex_market_status(&sent);
  assert(encode_st_ex_market_status(&sent, wire, 0) == 8);
  lies_st_ex_market_status(&sent, wire, 0);
  assert(decode_st_ex_market_status(&got, wire, 0) == 8);
  equal_st_ex_market_status(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_st_ex_market_status(&got, wire, 0) == 8);
  assert(encode_st_ex_market_status(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- St Pl Market Status: 8 bytes -------------------------------------------- */

/* ST_PL_MARKET_STATUS */
typedef struct {
  uint8_t normal[2];   /* bytes 0 to 1 */
  uint8_t oddlot[2];   /* bytes 2 to 3 */
  uint8_t spot[2];     /* bytes 4 to 5 */
  uint8_t auction[2];  /* bytes 6 to 7 */
} StPlMarketStatus;

/* any St Pl Market Status at all: every byte one the checker chooses */
static void any_st_pl_market_status(StPlMarketStatus *record) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = arbitrary(); }
}

/* St Pl Market Status to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_st_pl_market_status(const StPlMarketStatus *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->normal[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->oddlot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->spot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->auction[i]; }

  return at;
}

/* St Pl Market Status off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_st_pl_market_status(StPlMarketStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = wire[at++]; }

  return at;
}

/* every field of St Pl Market Status lies on the wire at its own offset */
static void lies_st_pl_market_status(const StPlMarketStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->auction[i]); }
}

/* what was read of St Pl Market Status is what was written, byte for byte */
static void equal_st_pl_market_status(const StPlMarketStatus *read, const StPlMarketStatus *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->normal[i] == written->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->oddlot[i] == written->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->spot[i] == written->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->auction[i] == written->auction[i]); }
}

/* St Pl Market Status: written and read back, then read and written back */
static void check_st_pl_market_status(void) {
  StPlMarketStatus sent;
  StPlMarketStatus got;
  uint8_t wire[8];
  uint8_t again[8];

  any_st_pl_market_status(&sent);
  assert(encode_st_pl_market_status(&sent, wire, 0) == 8);
  lies_st_pl_market_status(&sent, wire, 0);
  assert(decode_st_pl_market_status(&got, wire, 0) == 8);
  equal_st_pl_market_status(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_st_pl_market_status(&got, wire, 0) == 8);
  assert(encode_st_pl_market_status(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Information Out Message: 66 bytes -------------------------------- */

/* 1601 MS_SYSTEM_INFO_DATA 106 I, carried in the MS_SYSTEM_INFO_DATA structure */
typedef struct {
  StMarketStatus st_market_status;                /* bytes 0 to 7 */
  StExMarketStatus st_ex_market_status;           /* bytes 8 to 15 */
  StPlMarketStatus st_pl_market_status;           /* bytes 16 to 23 */
  uint8_t update_portfolio;                       /* byte 24 */
  uint8_t c_filler;                               /* byte 25 */
  uint8_t market_index[4];                        /* bytes 26 to 29 */
  uint8_t default_settlement_period_normal[2];    /* bytes 30 to 31 */
  uint8_t default_settlement_period_spot[2];      /* bytes 32 to 33 */
  uint8_t default_settlement_period_auction[2];   /* bytes 34 to 35 */
  uint8_t competitor_period[2];                   /* bytes 36 to 37 */
  uint8_t solicitor_period[2];                    /* bytes 38 to 39 */
  uint8_t warning_percent[2];                     /* bytes 40 to 41 */
  uint8_t volume_freeze_percent[2];               /* bytes 42 to 43 */
  uint8_t snap_quote_time[2];                     /* bytes 44 to 45 */
  uint8_t reserved_2[2];                          /* bytes 46 to 47 */
  uint8_t board_lot_quantity[4];                  /* bytes 48 to 51 */
  uint8_t tick_size[4];                           /* bytes 52 to 55 */
  uint8_t maximum_gtc_days[2];                    /* bytes 56 to 57 */
  uint8_t st_stock_eligible_indicators[2];        /* bytes 58 to 59 */
  uint8_t disclosed_quantity_percent_allowed[2];  /* bytes 60 to 61 */
  uint8_t risk_free_interest_rate[4];             /* bytes 62 to 65 */
} SystemInformationOutMessage;

/* any System Information Out Message at all: every byte one the checker chooses */
static void any_system_information_out_message(SystemInformationOutMessage *record) {
  any_st_market_status(&record->st_market_status);
  any_st_ex_market_status(&record->st_ex_market_status);
  any_st_pl_market_status(&record->st_pl_market_status);
  record->update_portfolio = arbitrary();
  record->c_filler = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->market_index[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period_normal[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period_spot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period_auction[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->competitor_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->solicitor_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->warning_percent[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->volume_freeze_percent[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->snap_quote_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->board_lot_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->tick_size[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maximum_gtc_days[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->st_stock_eligible_indicators[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->disclosed_quantity_percent_allowed[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->risk_free_interest_rate[i] = arbitrary(); }
}

/* System Information Out Message to the wire: 66 bytes from at, returning where the next byte goes */
static size_t encode_system_information_out_message(const SystemInformationOutMessage *record, uint8_t *wire, size_t at) {
  at = encode_st_market_status(&record->st_market_status, wire, at);
  at = encode_st_ex_market_status(&record->st_ex_market_status, wire, at);
  at = encode_st_pl_market_status(&record->st_pl_market_status, wire, at);
  wire[at++] = record->update_portfolio;
  wire[at++] = record->c_filler;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_index[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->default_settlement_period_normal[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->default_settlement_period_spot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->default_settlement_period_auction[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->competitor_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->solicitor_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->warning_percent[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->volume_freeze_percent[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->snap_quote_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->board_lot_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->tick_size[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maximum_gtc_days[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->st_stock_eligible_indicators[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->disclosed_quantity_percent_allowed[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->risk_free_interest_rate[i]; }

  return at;
}

/* System Information Out Message off the wire: 66 bytes from at, returning where the next byte lies */
static size_t decode_system_information_out_message(SystemInformationOutMessage *record, const uint8_t *wire, size_t at) {
  at = decode_st_market_status(&record->st_market_status, wire, at);
  at = decode_st_ex_market_status(&record->st_ex_market_status, wire, at);
  at = decode_st_pl_market_status(&record->st_pl_market_status, wire, at);
  record->update_portfolio = wire[at++];
  record->c_filler = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->market_index[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period_normal[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period_spot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period_auction[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->competitor_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->solicitor_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->warning_percent[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->volume_freeze_percent[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->snap_quote_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->board_lot_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->tick_size[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maximum_gtc_days[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->st_stock_eligible_indicators[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->disclosed_quantity_percent_allowed[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->risk_free_interest_rate[i] = wire[at++]; }

  return at;
}

/* every field of System Information Out Message lies on the wire at its own offset */
static void lies_system_information_out_message(const SystemInformationOutMessage *record, const uint8_t *wire, size_t at) {
  lies_st_market_status(&record->st_market_status, wire, at + 0);
  lies_st_ex_market_status(&record->st_ex_market_status, wire, at + 8);
  lies_st_pl_market_status(&record->st_pl_market_status, wire, at + 16);
  assert(wire[at + 24] == record->update_portfolio);
  assert(wire[at + 25] == record->c_filler);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->market_index[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->default_settlement_period_normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->default_settlement_period_spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 34 + i] == record->default_settlement_period_auction[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 36 + i] == record->competitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->solicitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 40 + i] == record->warning_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 42 + i] == record->volume_freeze_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 44 + i] == record->snap_quote_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 46 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 48 + i] == record->board_lot_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->tick_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 56 + i] == record->maximum_gtc_days[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 58 + i] == record->st_stock_eligible_indicators[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 60 + i] == record->disclosed_quantity_percent_allowed[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 62 + i] == record->risk_free_interest_rate[i]); }
}

/* what was read of System Information Out Message is what was written, byte for byte */
static void equal_system_information_out_message(const SystemInformationOutMessage *read, const SystemInformationOutMessage *written) {
  equal_st_market_status(&read->st_market_status, &written->st_market_status);
  equal_st_ex_market_status(&read->st_ex_market_status, &written->st_ex_market_status);
  equal_st_pl_market_status(&read->st_pl_market_status, &written->st_pl_market_status);
  assert(read->update_portfolio == written->update_portfolio);
  assert(read->c_filler == written->c_filler);
  for (size_t i = 0; i < 4; i++) { assert(read->market_index[i] == written->market_index[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->default_settlement_period_normal[i] == written->default_settlement_period_normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->default_settlement_period_spot[i] == written->default_settlement_period_spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->default_settlement_period_auction[i] == written->default_settlement_period_auction[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->competitor_period[i] == written->competitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->solicitor_period[i] == written->solicitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->warning_percent[i] == written->warning_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->volume_freeze_percent[i] == written->volume_freeze_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->snap_quote_time[i] == written->snap_quote_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->board_lot_quantity[i] == written->board_lot_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->tick_size[i] == written->tick_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maximum_gtc_days[i] == written->maximum_gtc_days[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->st_stock_eligible_indicators[i] == written->st_stock_eligible_indicators[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->disclosed_quantity_percent_allowed[i] == written->disclosed_quantity_percent_allowed[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->risk_free_interest_rate[i] == written->risk_free_interest_rate[i]); }
}

/* System Information Out Message: written and read back, then read and written back */
static void check_system_information_out_message(void) {
  SystemInformationOutMessage sent;
  SystemInformationOutMessage got;
  uint8_t wire[66];
  uint8_t again[66];

  any_system_information_out_message(&sent);
  assert(encode_system_information_out_message(&sent, wire, 0) == 66);
  lies_system_information_out_message(&sent, wire, 0);
  assert(decode_system_information_out_message(&got, wire, 0) == 66);
  equal_system_information_out_message(&got, &sent);

  for (size_t i = 0; i < 66; i++) { wire[i] = arbitrary(); }
  assert(decode_system_information_out_message(&got, wire, 0) == 66);
  assert(encode_system_information_out_message(&got, again, 0) == 66);
  for (size_t i = 0; i < 66; i++) { assert(again[i] == wire[i]); }
}

/* ---- Partial System Information Message: 66 bytes ---------------------------- */

/* 7321 MS_SYSTEM_INFO_DATA 106 I Confidential Currency Derivatives Trading System - Protocol for Non-Neat Front End, carried in the MS_SYSTEM_INFO_DATA structure */
typedef struct {
  StMarketStatus st_market_status;                /* bytes 0 to 7 */
  StExMarketStatus st_ex_market_status;           /* bytes 8 to 15 */
  StPlMarketStatus st_pl_market_status;           /* bytes 16 to 23 */
  uint8_t update_portfolio;                       /* byte 24 */
  uint8_t c_filler;                               /* byte 25 */
  uint8_t market_index[4];                        /* bytes 26 to 29 */
  uint8_t default_settlement_period_normal[2];    /* bytes 30 to 31 */
  uint8_t default_settlement_period_spot[2];      /* bytes 32 to 33 */
  uint8_t default_settlement_period_auction[2];   /* bytes 34 to 35 */
  uint8_t competitor_period[2];                   /* bytes 36 to 37 */
  uint8_t solicitor_period[2];                    /* bytes 38 to 39 */
  uint8_t warning_percent[2];                     /* bytes 40 to 41 */
  uint8_t volume_freeze_percent[2];               /* bytes 42 to 43 */
  uint8_t snap_quote_time[2];                     /* bytes 44 to 45 */
  uint8_t reserved_2[2];                          /* bytes 46 to 47 */
  uint8_t board_lot_quantity[4];                  /* bytes 48 to 51 */
  uint8_t tick_size[4];                           /* bytes 52 to 55 */
  uint8_t maximum_gtc_days[2];                    /* bytes 56 to 57 */
  uint8_t st_stock_eligible_indicators[2];        /* bytes 58 to 59 */
  uint8_t disclosed_quantity_percent_allowed[2];  /* bytes 60 to 61 */
  uint8_t risk_free_interest_rate[4];             /* bytes 62 to 65 */
} PartialSystemInformationMessage;

/* any Partial System Information Message at all: every byte one the checker chooses */
static void any_partial_system_information_message(PartialSystemInformationMessage *record) {
  any_st_market_status(&record->st_market_status);
  any_st_ex_market_status(&record->st_ex_market_status);
  any_st_pl_market_status(&record->st_pl_market_status);
  record->update_portfolio = arbitrary();
  record->c_filler = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->market_index[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period_normal[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period_spot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period_auction[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->competitor_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->solicitor_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->warning_percent[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->volume_freeze_percent[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->snap_quote_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->board_lot_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->tick_size[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maximum_gtc_days[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->st_stock_eligible_indicators[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->disclosed_quantity_percent_allowed[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->risk_free_interest_rate[i] = arbitrary(); }
}

/* Partial System Information Message to the wire: 66 bytes from at, returning where the next byte goes */
static size_t encode_partial_system_information_message(const PartialSystemInformationMessage *record, uint8_t *wire, size_t at) {
  at = encode_st_market_status(&record->st_market_status, wire, at);
  at = encode_st_ex_market_status(&record->st_ex_market_status, wire, at);
  at = encode_st_pl_market_status(&record->st_pl_market_status, wire, at);
  wire[at++] = record->update_portfolio;
  wire[at++] = record->c_filler;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_index[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->default_settlement_period_normal[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->default_settlement_period_spot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->default_settlement_period_auction[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->competitor_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->solicitor_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->warning_percent[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->volume_freeze_percent[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->snap_quote_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->board_lot_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->tick_size[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maximum_gtc_days[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->st_stock_eligible_indicators[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->disclosed_quantity_percent_allowed[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->risk_free_interest_rate[i]; }

  return at;
}

/* Partial System Information Message off the wire: 66 bytes from at, returning where the next byte lies */
static size_t decode_partial_system_information_message(PartialSystemInformationMessage *record, const uint8_t *wire, size_t at) {
  at = decode_st_market_status(&record->st_market_status, wire, at);
  at = decode_st_ex_market_status(&record->st_ex_market_status, wire, at);
  at = decode_st_pl_market_status(&record->st_pl_market_status, wire, at);
  record->update_portfolio = wire[at++];
  record->c_filler = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->market_index[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period_normal[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period_spot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period_auction[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->competitor_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->solicitor_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->warning_percent[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->volume_freeze_percent[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->snap_quote_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->board_lot_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->tick_size[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maximum_gtc_days[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->st_stock_eligible_indicators[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->disclosed_quantity_percent_allowed[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->risk_free_interest_rate[i] = wire[at++]; }

  return at;
}

/* every field of Partial System Information Message lies on the wire at its own offset */
static void lies_partial_system_information_message(const PartialSystemInformationMessage *record, const uint8_t *wire, size_t at) {
  lies_st_market_status(&record->st_market_status, wire, at + 0);
  lies_st_ex_market_status(&record->st_ex_market_status, wire, at + 8);
  lies_st_pl_market_status(&record->st_pl_market_status, wire, at + 16);
  assert(wire[at + 24] == record->update_portfolio);
  assert(wire[at + 25] == record->c_filler);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->market_index[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->default_settlement_period_normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->default_settlement_period_spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 34 + i] == record->default_settlement_period_auction[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 36 + i] == record->competitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->solicitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 40 + i] == record->warning_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 42 + i] == record->volume_freeze_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 44 + i] == record->snap_quote_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 46 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 48 + i] == record->board_lot_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->tick_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 56 + i] == record->maximum_gtc_days[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 58 + i] == record->st_stock_eligible_indicators[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 60 + i] == record->disclosed_quantity_percent_allowed[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 62 + i] == record->risk_free_interest_rate[i]); }
}

/* what was read of Partial System Information Message is what was written, byte for byte */
static void equal_partial_system_information_message(const PartialSystemInformationMessage *read, const PartialSystemInformationMessage *written) {
  equal_st_market_status(&read->st_market_status, &written->st_market_status);
  equal_st_ex_market_status(&read->st_ex_market_status, &written->st_ex_market_status);
  equal_st_pl_market_status(&read->st_pl_market_status, &written->st_pl_market_status);
  assert(read->update_portfolio == written->update_portfolio);
  assert(read->c_filler == written->c_filler);
  for (size_t i = 0; i < 4; i++) { assert(read->market_index[i] == written->market_index[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->default_settlement_period_normal[i] == written->default_settlement_period_normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->default_settlement_period_spot[i] == written->default_settlement_period_spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->default_settlement_period_auction[i] == written->default_settlement_period_auction[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->competitor_period[i] == written->competitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->solicitor_period[i] == written->solicitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->warning_percent[i] == written->warning_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->volume_freeze_percent[i] == written->volume_freeze_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->snap_quote_time[i] == written->snap_quote_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->board_lot_quantity[i] == written->board_lot_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->tick_size[i] == written->tick_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maximum_gtc_days[i] == written->maximum_gtc_days[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->st_stock_eligible_indicators[i] == written->st_stock_eligible_indicators[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->disclosed_quantity_percent_allowed[i] == written->disclosed_quantity_percent_allowed[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->risk_free_interest_rate[i] == written->risk_free_interest_rate[i]); }
}

/* Partial System Information Message: written and read back, then read and written back */
static void check_partial_system_information_message(void) {
  PartialSystemInformationMessage sent;
  PartialSystemInformationMessage got;
  uint8_t wire[66];
  uint8_t again[66];

  any_partial_system_information_message(&sent);
  assert(encode_partial_system_information_message(&sent, wire, 0) == 66);
  lies_partial_system_information_message(&sent, wire, 0);
  assert(decode_partial_system_information_message(&got, wire, 0) == 66);
  equal_partial_system_information_message(&got, &sent);

  for (size_t i = 0; i < 66; i++) { wire[i] = arbitrary(); }
  assert(decode_partial_system_information_message(&got, wire, 0) == 66);
  assert(encode_partial_system_information_message(&got, again, 0) == 66);
  for (size_t i = 0; i < 66; i++) { assert(again[i] == wire[i]); }
}

/* ---- Open Order Report Message: 68 bytes ------------------------------------- */

/* 1821 MS_RP_HDR 108 I, carried in the MS_RP_HDR structure */
typedef struct {
  uint8_t message_type;      /* byte 0 */
  uint8_t report_date[4];    /* bytes 1 to 4 */
  uint8_t user_type[2];      /* bytes 5 to 6 */
  uint8_t broker_id[5];      /* bytes 7 to 11 */
  uint8_t firm_name[25];     /* bytes 12 to 36 */
  uint8_t trader_number[4];  /* bytes 37 to 40 */
  uint8_t trader_name[26];   /* bytes 41 to 66 */
  uint8_t reserved_1;        /* byte 67 */
} OpenOrderReportMessage;

/* any Open Order Report Message at all: every byte one the checker chooses */
static void any_open_order_report_message(OpenOrderReportMessage *record) {
  record->message_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->report_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->user_type[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->firm_name[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trader_number[i] = arbitrary(); }
  for (size_t i = 0; i < 26; i++) { record->trader_name[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
}

/* Open Order Report Message to the wire: 68 bytes from at, returning where the next byte goes */
static size_t encode_open_order_report_message(const OpenOrderReportMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->report_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->user_type[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->broker_id[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->firm_name[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trader_number[i]; }
  for (size_t i = 0; i < 26; i++) { wire[at++] = record->trader_name[i]; }
  wire[at++] = record->reserved_1;

  return at;
}

/* Open Order Report Message off the wire: 68 bytes from at, returning where the next byte lies */
static size_t decode_open_order_report_message(OpenOrderReportMessage *record, const uint8_t *wire, size_t at) {
  record->message_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->report_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->user_type[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->firm_name[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trader_number[i] = wire[at++]; }
  for (size_t i = 0; i < 26; i++) { record->trader_name[i] = wire[at++]; }
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Open Order Report Message lies on the wire at its own offset */
static void lies_open_order_report_message(const OpenOrderReportMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->report_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 5 + i] == record->user_type[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 7 + i] == record->broker_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 12 + i] == record->firm_name[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->trader_number[i]); }
  for (size_t i = 0; i < 26; i++) { assert(wire[at + 41 + i] == record->trader_name[i]); }
  assert(wire[at + 67] == record->reserved_1);
}

/* what was read of Open Order Report Message is what was written, byte for byte */
static void equal_open_order_report_message(const OpenOrderReportMessage *read, const OpenOrderReportMessage *written) {
  assert(read->message_type == written->message_type);
  for (size_t i = 0; i < 4; i++) { assert(read->report_date[i] == written->report_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->user_type[i] == written->user_type[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->broker_id[i] == written->broker_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->firm_name[i] == written->firm_name[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trader_number[i] == written->trader_number[i]); }
  for (size_t i = 0; i < 26; i++) { assert(read->trader_name[i] == written->trader_name[i]); }
  assert(read->reserved_1 == written->reserved_1);
}

/* Open Order Report Message: written and read back, then read and written back */
static void check_open_order_report_message(void) {
  OpenOrderReportMessage sent;
  OpenOrderReportMessage got;
  uint8_t wire[68];
  uint8_t again[68];

  any_open_order_report_message(&sent);
  assert(encode_open_order_report_message(&sent, wire, 0) == 68);
  lies_open_order_report_message(&sent, wire, 0);
  assert(decode_open_order_report_message(&got, wire, 0) == 68);
  equal_open_order_report_message(&got, &sent);

  for (size_t i = 0; i < 68; i++) { wire[i] = arbitrary(); }
  assert(decode_open_order_report_message(&got, wire, 0) == 68);
  assert(encode_open_order_report_message(&got, again, 0) == 68);
  for (size_t i = 0; i < 68; i++) { assert(again[i] == wire[i]); }
}

/* ---- Spread Order Log Report Message: 68 bytes ------------------------------- */

/* 1992 MS_RP_HDR 108 I, carried in the MS_RP_HDR structure */
typedef struct {
  uint8_t message_type;      /* byte 0 */
  uint8_t report_date[4];    /* bytes 1 to 4 */
  uint8_t user_type[2];      /* bytes 5 to 6 */
  uint8_t broker_id[5];      /* bytes 7 to 11 */
  uint8_t firm_name[25];     /* bytes 12 to 36 */
  uint8_t trader_number[4];  /* bytes 37 to 40 */
  uint8_t trader_name[26];   /* bytes 41 to 66 */
  uint8_t reserved_1;        /* byte 67 */
} SpreadOrderLogReportMessage;

/* any Spread Order Log Report Message at all: every byte one the checker chooses */
static void any_spread_order_log_report_message(SpreadOrderLogReportMessage *record) {
  record->message_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->report_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->user_type[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->firm_name[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trader_number[i] = arbitrary(); }
  for (size_t i = 0; i < 26; i++) { record->trader_name[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
}

/* Spread Order Log Report Message to the wire: 68 bytes from at, returning where the next byte goes */
static size_t encode_spread_order_log_report_message(const SpreadOrderLogReportMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->report_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->user_type[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->broker_id[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->firm_name[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trader_number[i]; }
  for (size_t i = 0; i < 26; i++) { wire[at++] = record->trader_name[i]; }
  wire[at++] = record->reserved_1;

  return at;
}

/* Spread Order Log Report Message off the wire: 68 bytes from at, returning where the next byte lies */
static size_t decode_spread_order_log_report_message(SpreadOrderLogReportMessage *record, const uint8_t *wire, size_t at) {
  record->message_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->report_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->user_type[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->firm_name[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trader_number[i] = wire[at++]; }
  for (size_t i = 0; i < 26; i++) { record->trader_name[i] = wire[at++]; }
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Spread Order Log Report Message lies on the wire at its own offset */
static void lies_spread_order_log_report_message(const SpreadOrderLogReportMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->report_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 5 + i] == record->user_type[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 7 + i] == record->broker_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 12 + i] == record->firm_name[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->trader_number[i]); }
  for (size_t i = 0; i < 26; i++) { assert(wire[at + 41 + i] == record->trader_name[i]); }
  assert(wire[at + 67] == record->reserved_1);
}

/* what was read of Spread Order Log Report Message is what was written, byte for byte */
static void equal_spread_order_log_report_message(const SpreadOrderLogReportMessage *read, const SpreadOrderLogReportMessage *written) {
  assert(read->message_type == written->message_type);
  for (size_t i = 0; i < 4; i++) { assert(read->report_date[i] == written->report_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->user_type[i] == written->user_type[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->broker_id[i] == written->broker_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->firm_name[i] == written->firm_name[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trader_number[i] == written->trader_number[i]); }
  for (size_t i = 0; i < 26; i++) { assert(read->trader_name[i] == written->trader_name[i]); }
  assert(read->reserved_1 == written->reserved_1);
}

/* Spread Order Log Report Message: written and read back, then read and written back */
static void check_spread_order_log_report_message(void) {
  SpreadOrderLogReportMessage sent;
  SpreadOrderLogReportMessage got;
  uint8_t wire[68];
  uint8_t again[68];

  any_spread_order_log_report_message(&sent);
  assert(encode_spread_order_log_report_message(&sent, wire, 0) == 68);
  lies_spread_order_log_report_message(&sent, wire, 0);
  assert(decode_spread_order_log_report_message(&got, wire, 0) == 68);
  equal_spread_order_log_report_message(&got, &sent);

  for (size_t i = 0; i < 68; i++) { wire[i] = arbitrary(); }
  assert(decode_spread_order_log_report_message(&got, wire, 0) == 68);
  assert(encode_spread_order_log_report_message(&got, again, 0) == 68);
  for (size_t i = 0; i < 68; i++) { assert(again[i] == wire[i]); }
}

/* ---- Spread Trade Report Message: 68 bytes ----------------------------------- */

/* 1993 MS_RP_HDR 108 I, carried in the MS_RP_HDR structure */
typedef struct {
  uint8_t message_type;      /* byte 0 */
  uint8_t report_date[4];    /* bytes 1 to 4 */
  uint8_t user_type[2];      /* bytes 5 to 6 */
  uint8_t broker_id[5];      /* bytes 7 to 11 */
  uint8_t firm_name[25];     /* bytes 12 to 36 */
  uint8_t trader_number[4];  /* bytes 37 to 40 */
  uint8_t trader_name[26];   /* bytes 41 to 66 */
  uint8_t reserved_1;        /* byte 67 */
} SpreadTradeReportMessage;

/* any Spread Trade Report Message at all: every byte one the checker chooses */
static void any_spread_trade_report_message(SpreadTradeReportMessage *record) {
  record->message_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->report_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->user_type[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->firm_name[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trader_number[i] = arbitrary(); }
  for (size_t i = 0; i < 26; i++) { record->trader_name[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
}

/* Spread Trade Report Message to the wire: 68 bytes from at, returning where the next byte goes */
static size_t encode_spread_trade_report_message(const SpreadTradeReportMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->report_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->user_type[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->broker_id[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->firm_name[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trader_number[i]; }
  for (size_t i = 0; i < 26; i++) { wire[at++] = record->trader_name[i]; }
  wire[at++] = record->reserved_1;

  return at;
}

/* Spread Trade Report Message off the wire: 68 bytes from at, returning where the next byte lies */
static size_t decode_spread_trade_report_message(SpreadTradeReportMessage *record, const uint8_t *wire, size_t at) {
  record->message_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->report_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->user_type[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->firm_name[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trader_number[i] = wire[at++]; }
  for (size_t i = 0; i < 26; i++) { record->trader_name[i] = wire[at++]; }
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Spread Trade Report Message lies on the wire at its own offset */
static void lies_spread_trade_report_message(const SpreadTradeReportMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->report_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 5 + i] == record->user_type[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 7 + i] == record->broker_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 12 + i] == record->firm_name[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->trader_number[i]); }
  for (size_t i = 0; i < 26; i++) { assert(wire[at + 41 + i] == record->trader_name[i]); }
  assert(wire[at + 67] == record->reserved_1);
}

/* what was read of Spread Trade Report Message is what was written, byte for byte */
static void equal_spread_trade_report_message(const SpreadTradeReportMessage *read, const SpreadTradeReportMessage *written) {
  assert(read->message_type == written->message_type);
  for (size_t i = 0; i < 4; i++) { assert(read->report_date[i] == written->report_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->user_type[i] == written->user_type[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->broker_id[i] == written->broker_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->firm_name[i] == written->firm_name[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trader_number[i] == written->trader_number[i]); }
  for (size_t i = 0; i < 26; i++) { assert(read->trader_name[i] == written->trader_name[i]); }
  assert(read->reserved_1 == written->reserved_1);
}

/* Spread Trade Report Message: written and read back, then read and written back */
static void check_spread_trade_report_message(void) {
  SpreadTradeReportMessage sent;
  SpreadTradeReportMessage got;
  uint8_t wire[68];
  uint8_t again[68];

  any_spread_trade_report_message(&sent);
  assert(encode_spread_trade_report_message(&sent, wire, 0) == 68);
  lies_spread_trade_report_message(&sent, wire, 0);
  assert(decode_spread_trade_report_message(&got, wire, 0) == 68);
  equal_spread_trade_report_message(&got, &sent);

  for (size_t i = 0; i < 68; i++) { wire[i] = arbitrary(); }
  assert(decode_spread_trade_report_message(&got, wire, 0) == 68);
  assert(encode_spread_trade_report_message(&got, again, 0) == 68);
  for (size_t i = 0; i < 68; i++) { assert(again[i] == wire[i]); }
}

/* ---- Contract Desc: 28 bytes ------------------------------------------------- */

/* CONTRACT_DESC */
typedef struct {
  uint8_t instrument_name[6];  /* bytes 0 to 5 */
  uint8_t symbol[10];          /* bytes 6 to 15 */
  uint8_t expiry_date[4];      /* bytes 16 to 19 */
  uint8_t strike_price[4];     /* bytes 20 to 23 */
  uint8_t option_type[2];      /* bytes 24 to 25 */
  uint8_t ca_level[2];         /* bytes 26 to 27 */
} ContractDesc;

/* any Contract Desc at all: every byte one the checker chooses */
static void any_contract_desc(ContractDesc *record) {
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->expiry_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->option_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ca_level[i] = arbitrary(); }
}

/* Contract Desc to the wire: 28 bytes from at, returning where the next byte goes */
static size_t encode_contract_desc(const ContractDesc *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->instrument_name[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expiry_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->option_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ca_level[i]; }

  return at;
}

/* Contract Desc off the wire: 28 bytes from at, returning where the next byte lies */
static size_t decode_contract_desc(ContractDesc *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->expiry_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->option_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ca_level[i] = wire[at++]; }

  return at;
}

/* every field of Contract Desc lies on the wire at its own offset */
static void lies_contract_desc(const ContractDesc *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->instrument_name[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 6 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->expiry_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->option_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 26 + i] == record->ca_level[i]); }
}

/* what was read of Contract Desc is what was written, byte for byte */
static void equal_contract_desc(const ContractDesc *read, const ContractDesc *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->instrument_name[i] == written->instrument_name[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->expiry_date[i] == written->expiry_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->option_type[i] == written->option_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ca_level[i] == written->ca_level[i]); }
}

/* Contract Desc: written and read back, then read and written back */
static void check_contract_desc(void) {
  ContractDesc sent;
  ContractDesc got;
  uint8_t wire[28];
  uint8_t again[28];

  any_contract_desc(&sent);
  assert(encode_contract_desc(&sent, wire, 0) == 28);
  lies_contract_desc(&sent, wire, 0);
  assert(decode_contract_desc(&got, wire, 0) == 28);
  equal_contract_desc(&got, &sent);

  for (size_t i = 0; i < 28; i++) { wire[i] = arbitrary(); }
  assert(decode_contract_desc(&got, wire, 0) == 28);
  assert(encode_contract_desc(&got, again, 0) == 28);
  for (size_t i = 0; i < 28; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ms Spd Leg Info Leg 2: 80 bytes ----------------------------------------- */

/* MS_SPD_LEG_INFO Leg 2 */
typedef struct {
  uint8_t token_2[4];                    /* bytes 0 to 3 */
  ContractDesc contract_desc;            /* bytes 4 to 31 */
  uint8_t op_broker_id_2[5];             /* bytes 32 to 36 */
  uint8_t fillerx_2;                     /* byte 37 */
  uint8_t order_type_2[2];               /* bytes 38 to 39 */
  uint8_t buy_sell_2[2];                 /* bytes 40 to 41 */
  uint8_t disclosed_vol_2[4];            /* bytes 42 to 45 */
  uint8_t disclosed_vol_remaining_2[4];  /* bytes 46 to 49 */
  uint8_t total_vol_remaining_2[4];      /* bytes 50 to 53 */
  uint8_t volume_2[4];                   /* bytes 54 to 57 */
  uint8_t volume_filled_today_2[4];      /* bytes 58 to 61 */
  uint8_t price_2[4];                    /* bytes 62 to 65 */
  uint8_t trigger_price_2[4];            /* bytes 66 to 69 */
  uint8_t min_fill_aon_2[4];             /* bytes 70 to 73 */
  uint8_t st_order_flags[2];             /* bytes 74 to 75 */
  uint8_t open_close_2;                  /* byte 76 */
  uint8_t additional_order_flags;        /* byte 77 */
  uint8_t reserved_1;                    /* byte 78 */
  uint8_t filler_y;                      /* byte 79 */
} MsSpdLegInfoLeg2;

/* any Ms Spd Leg Info Leg 2 at all: every byte one the checker chooses */
static void any_ms_spd_leg_info_leg2(MsSpdLegInfoLeg2 *record) {
  for (size_t i = 0; i < 4; i++) { record->token_2[i] = arbitrary(); }
  any_contract_desc(&record->contract_desc);
  for (size_t i = 0; i < 5; i++) { record->op_broker_id_2[i] = arbitrary(); }
  record->fillerx_2 = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->order_type_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->buy_sell_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_remaining_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_vol_remaining_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume_filled_today_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trigger_price_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_fill_aon_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->st_order_flags[i] = arbitrary(); }
  record->open_close_2 = arbitrary();
  record->additional_order_flags = arbitrary();
  record->reserved_1 = arbitrary();
  record->filler_y = arbitrary();
}

/* Ms Spd Leg Info Leg 2 to the wire: 80 bytes from at, returning where the next byte goes */
static size_t encode_ms_spd_leg_info_leg2(const MsSpdLegInfoLeg2 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token_2[i]; }
  at = encode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->op_broker_id_2[i]; }
  wire[at++] = record->fillerx_2;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_type_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->buy_sell_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->disclosed_vol_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->disclosed_vol_remaining_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_vol_remaining_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume_filled_today_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trigger_price_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_fill_aon_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->st_order_flags[i]; }
  wire[at++] = record->open_close_2;
  wire[at++] = record->additional_order_flags;
  wire[at++] = record->reserved_1;
  wire[at++] = record->filler_y;

  return at;
}

/* Ms Spd Leg Info Leg 2 off the wire: 80 bytes from at, returning where the next byte lies */
static size_t decode_ms_spd_leg_info_leg2(MsSpdLegInfoLeg2 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->token_2[i] = wire[at++]; }
  at = decode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 5; i++) { record->op_broker_id_2[i] = wire[at++]; }
  record->fillerx_2 = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->order_type_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->buy_sell_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_remaining_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_vol_remaining_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume_filled_today_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trigger_price_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_fill_aon_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->st_order_flags[i] = wire[at++]; }
  record->open_close_2 = wire[at++];
  record->additional_order_flags = wire[at++];
  record->reserved_1 = wire[at++];
  record->filler_y = wire[at++];

  return at;
}

/* every field of Ms Spd Leg Info Leg 2 lies on the wire at its own offset */
static void lies_ms_spd_leg_info_leg2(const MsSpdLegInfoLeg2 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->token_2[i]); }
  lies_contract_desc(&record->contract_desc, wire, at + 4);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 32 + i] == record->op_broker_id_2[i]); }
  assert(wire[at + 37] == record->fillerx_2);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->order_type_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 40 + i] == record->buy_sell_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 42 + i] == record->disclosed_vol_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 46 + i] == record->disclosed_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 50 + i] == record->total_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 54 + i] == record->volume_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 58 + i] == record->volume_filled_today_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 62 + i] == record->price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 66 + i] == record->trigger_price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 70 + i] == record->min_fill_aon_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 74 + i] == record->st_order_flags[i]); }
  assert(wire[at + 76] == record->open_close_2);
  assert(wire[at + 77] == record->additional_order_flags);
  assert(wire[at + 78] == record->reserved_1);
  assert(wire[at + 79] == record->filler_y);
}

/* what was read of Ms Spd Leg Info Leg 2 is what was written, byte for byte */
static void equal_ms_spd_leg_info_leg2(const MsSpdLegInfoLeg2 *read, const MsSpdLegInfoLeg2 *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->token_2[i] == written->token_2[i]); }
  equal_contract_desc(&read->contract_desc, &written->contract_desc);
  for (size_t i = 0; i < 5; i++) { assert(read->op_broker_id_2[i] == written->op_broker_id_2[i]); }
  assert(read->fillerx_2 == written->fillerx_2);
  for (size_t i = 0; i < 2; i++) { assert(read->order_type_2[i] == written->order_type_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->buy_sell_2[i] == written->buy_sell_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->disclosed_vol_2[i] == written->disclosed_vol_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->disclosed_vol_remaining_2[i] == written->disclosed_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_vol_remaining_2[i] == written->total_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume_2[i] == written->volume_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume_filled_today_2[i] == written->volume_filled_today_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_2[i] == written->price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trigger_price_2[i] == written->trigger_price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_fill_aon_2[i] == written->min_fill_aon_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->st_order_flags[i] == written->st_order_flags[i]); }
  assert(read->open_close_2 == written->open_close_2);
  assert(read->additional_order_flags == written->additional_order_flags);
  assert(read->reserved_1 == written->reserved_1);
  assert(read->filler_y == written->filler_y);
}

/* Ms Spd Leg Info Leg 2: written and read back, then read and written back */
static void check_ms_spd_leg_info_leg2(void) {
  MsSpdLegInfoLeg2 sent;
  MsSpdLegInfoLeg2 got;
  uint8_t wire[80];
  uint8_t again[80];

  any_ms_spd_leg_info_leg2(&sent);
  assert(encode_ms_spd_leg_info_leg2(&sent, wire, 0) == 80);
  lies_ms_spd_leg_info_leg2(&sent, wire, 0);
  assert(decode_ms_spd_leg_info_leg2(&got, wire, 0) == 80);
  equal_ms_spd_leg_info_leg2(&got, &sent);

  for (size_t i = 0; i < 80; i++) { wire[i] = arbitrary(); }
  assert(decode_ms_spd_leg_info_leg2(&got, wire, 0) == 80);
  assert(encode_ms_spd_leg_info_leg2(&got, again, 0) == 80);
  for (size_t i = 0; i < 80; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ms Spd Leg Info Leg 3: 80 bytes ----------------------------------------- */

/* MS_SPD_LEG_INFO Leg 3 */
typedef struct {
  uint8_t token_2[4];                    /* bytes 0 to 3 */
  ContractDesc contract_desc;            /* bytes 4 to 31 */
  uint8_t op_broker_id_2[5];             /* bytes 32 to 36 */
  uint8_t fillerx_2;                     /* byte 37 */
  uint8_t order_type_2[2];               /* bytes 38 to 39 */
  uint8_t buy_sell_2[2];                 /* bytes 40 to 41 */
  uint8_t disclosed_vol_2[4];            /* bytes 42 to 45 */
  uint8_t disclosed_vol_remaining_2[4];  /* bytes 46 to 49 */
  uint8_t total_vol_remaining_2[4];      /* bytes 50 to 53 */
  uint8_t volume_2[4];                   /* bytes 54 to 57 */
  uint8_t volume_filled_today_2[4];      /* bytes 58 to 61 */
  uint8_t price_2[4];                    /* bytes 62 to 65 */
  uint8_t trigger_price_2[4];            /* bytes 66 to 69 */
  uint8_t min_fill_aon_2[4];             /* bytes 70 to 73 */
  uint8_t st_order_flags[2];             /* bytes 74 to 75 */
  uint8_t open_close_2;                  /* byte 76 */
  uint8_t additional_order_flags;        /* byte 77 */
  uint8_t reserved_1;                    /* byte 78 */
  uint8_t filler_y;                      /* byte 79 */
} MsSpdLegInfoLeg3;

/* any Ms Spd Leg Info Leg 3 at all: every byte one the checker chooses */
static void any_ms_spd_leg_info_leg3(MsSpdLegInfoLeg3 *record) {
  for (size_t i = 0; i < 4; i++) { record->token_2[i] = arbitrary(); }
  any_contract_desc(&record->contract_desc);
  for (size_t i = 0; i < 5; i++) { record->op_broker_id_2[i] = arbitrary(); }
  record->fillerx_2 = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->order_type_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->buy_sell_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_remaining_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_vol_remaining_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume_filled_today_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trigger_price_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_fill_aon_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->st_order_flags[i] = arbitrary(); }
  record->open_close_2 = arbitrary();
  record->additional_order_flags = arbitrary();
  record->reserved_1 = arbitrary();
  record->filler_y = arbitrary();
}

/* Ms Spd Leg Info Leg 3 to the wire: 80 bytes from at, returning where the next byte goes */
static size_t encode_ms_spd_leg_info_leg3(const MsSpdLegInfoLeg3 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token_2[i]; }
  at = encode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->op_broker_id_2[i]; }
  wire[at++] = record->fillerx_2;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_type_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->buy_sell_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->disclosed_vol_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->disclosed_vol_remaining_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_vol_remaining_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume_filled_today_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trigger_price_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_fill_aon_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->st_order_flags[i]; }
  wire[at++] = record->open_close_2;
  wire[at++] = record->additional_order_flags;
  wire[at++] = record->reserved_1;
  wire[at++] = record->filler_y;

  return at;
}

/* Ms Spd Leg Info Leg 3 off the wire: 80 bytes from at, returning where the next byte lies */
static size_t decode_ms_spd_leg_info_leg3(MsSpdLegInfoLeg3 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->token_2[i] = wire[at++]; }
  at = decode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 5; i++) { record->op_broker_id_2[i] = wire[at++]; }
  record->fillerx_2 = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->order_type_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->buy_sell_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_remaining_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_vol_remaining_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume_filled_today_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trigger_price_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_fill_aon_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->st_order_flags[i] = wire[at++]; }
  record->open_close_2 = wire[at++];
  record->additional_order_flags = wire[at++];
  record->reserved_1 = wire[at++];
  record->filler_y = wire[at++];

  return at;
}

/* every field of Ms Spd Leg Info Leg 3 lies on the wire at its own offset */
static void lies_ms_spd_leg_info_leg3(const MsSpdLegInfoLeg3 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->token_2[i]); }
  lies_contract_desc(&record->contract_desc, wire, at + 4);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 32 + i] == record->op_broker_id_2[i]); }
  assert(wire[at + 37] == record->fillerx_2);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->order_type_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 40 + i] == record->buy_sell_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 42 + i] == record->disclosed_vol_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 46 + i] == record->disclosed_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 50 + i] == record->total_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 54 + i] == record->volume_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 58 + i] == record->volume_filled_today_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 62 + i] == record->price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 66 + i] == record->trigger_price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 70 + i] == record->min_fill_aon_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 74 + i] == record->st_order_flags[i]); }
  assert(wire[at + 76] == record->open_close_2);
  assert(wire[at + 77] == record->additional_order_flags);
  assert(wire[at + 78] == record->reserved_1);
  assert(wire[at + 79] == record->filler_y);
}

/* what was read of Ms Spd Leg Info Leg 3 is what was written, byte for byte */
static void equal_ms_spd_leg_info_leg3(const MsSpdLegInfoLeg3 *read, const MsSpdLegInfoLeg3 *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->token_2[i] == written->token_2[i]); }
  equal_contract_desc(&read->contract_desc, &written->contract_desc);
  for (size_t i = 0; i < 5; i++) { assert(read->op_broker_id_2[i] == written->op_broker_id_2[i]); }
  assert(read->fillerx_2 == written->fillerx_2);
  for (size_t i = 0; i < 2; i++) { assert(read->order_type_2[i] == written->order_type_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->buy_sell_2[i] == written->buy_sell_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->disclosed_vol_2[i] == written->disclosed_vol_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->disclosed_vol_remaining_2[i] == written->disclosed_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_vol_remaining_2[i] == written->total_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume_2[i] == written->volume_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume_filled_today_2[i] == written->volume_filled_today_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_2[i] == written->price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trigger_price_2[i] == written->trigger_price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_fill_aon_2[i] == written->min_fill_aon_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->st_order_flags[i] == written->st_order_flags[i]); }
  assert(read->open_close_2 == written->open_close_2);
  assert(read->additional_order_flags == written->additional_order_flags);
  assert(read->reserved_1 == written->reserved_1);
  assert(read->filler_y == written->filler_y);
}

/* Ms Spd Leg Info Leg 3: written and read back, then read and written back */
static void check_ms_spd_leg_info_leg3(void) {
  MsSpdLegInfoLeg3 sent;
  MsSpdLegInfoLeg3 got;
  uint8_t wire[80];
  uint8_t again[80];

  any_ms_spd_leg_info_leg3(&sent);
  assert(encode_ms_spd_leg_info_leg3(&sent, wire, 0) == 80);
  lies_ms_spd_leg_info_leg3(&sent, wire, 0);
  assert(decode_ms_spd_leg_info_leg3(&got, wire, 0) == 80);
  equal_ms_spd_leg_info_leg3(&got, &sent);

  for (size_t i = 0; i < 80; i++) { wire[i] = arbitrary(); }
  assert(decode_ms_spd_leg_info_leg3(&got, wire, 0) == 80);
  assert(encode_ms_spd_leg_info_leg3(&got, again, 0) == 80);
  for (size_t i = 0; i < 80; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Error Message: 194 bytes ------------------------------------------ */

/* 2223 MS_TRADE_INQ_DATA 234 I, carried in the MS_TRADE_INQ_DATA structure */
typedef struct {
  uint8_t token_no[4];              /* bytes 0 to 3 */
  ContractDesc contract_desc;       /* bytes 4 to 31 */
  uint8_t fill_number[4];           /* bytes 32 to 35 */
  uint8_t fill_quantity[4];         /* bytes 36 to 39 */
  uint8_t fill_price[4];            /* bytes 40 to 43 */
  uint8_t mkt_type;                 /* byte 44 */
  uint8_t buy_open_close;           /* byte 45 */
  uint8_t reserved_4[4];            /* bytes 46 to 49 */
  uint8_t buy_broker_id[5];         /* bytes 50 to 54 */
  uint8_t sell_broker_id[5];        /* bytes 55 to 59 */
  uint8_t trader_id[4];             /* bytes 60 to 63 */
  uint8_t requested_by;             /* byte 64 */
  uint8_t sell_open_close;          /* byte 65 */
  uint8_t buy_account_number[10];   /* bytes 66 to 75 */
  uint8_t sell_account_number[10];  /* bytes 76 to 85 */
  uint8_t reserved_24[24];          /* bytes 86 to 109 */
  uint8_t reserved_2[2];            /* bytes 110 to 111 */
  uint8_t second_reserved_2[2];     /* bytes 112 to 113 */
  uint8_t buy_pan[10];              /* bytes 114 to 123 */
  uint8_t sell_pan[10];             /* bytes 124 to 133 */
  uint8_t reserved_60[60];          /* bytes 134 to 193 */
} TradeErrorMessage;

/* any Trade Error Message at all: every byte one the checker chooses */
static void any_trade_error_message(TradeErrorMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->token_no[i] = arbitrary(); }
  any_contract_desc(&record->contract_desc);
  for (size_t i = 0; i < 4; i++) { record->fill_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->fill_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->fill_price[i] = arbitrary(); }
  record->mkt_type = arbitrary();
  record->buy_open_close = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->buy_broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->sell_broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = arbitrary(); }
  record->requested_by = arbitrary();
  record->sell_open_close = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->buy_account_number[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->sell_account_number[i] = arbitrary(); }
  for (size_t i = 0; i < 24; i++) { record->reserved_24[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->second_reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->buy_pan[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->sell_pan[i] = arbitrary(); }
  for (size_t i = 0; i < 60; i++) { record->reserved_60[i] = arbitrary(); }
}

/* Trade Error Message to the wire: 194 bytes from at, returning where the next byte goes */
static size_t encode_trade_error_message(const TradeErrorMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token_no[i]; }
  at = encode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_price[i]; }
  wire[at++] = record->mkt_type;
  wire[at++] = record->buy_open_close;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->buy_broker_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->sell_broker_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trader_id[i]; }
  wire[at++] = record->requested_by;
  wire[at++] = record->sell_open_close;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->buy_account_number[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->sell_account_number[i]; }
  for (size_t i = 0; i < 24; i++) { wire[at++] = record->reserved_24[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->second_reserved_2[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->buy_pan[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->sell_pan[i]; }
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->reserved_60[i]; }

  return at;
}

/* Trade Error Message off the wire: 194 bytes from at, returning where the next byte lies */
static size_t decode_trade_error_message(TradeErrorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->token_no[i] = wire[at++]; }
  at = decode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 4; i++) { record->fill_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->fill_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->fill_price[i] = wire[at++]; }
  record->mkt_type = wire[at++];
  record->buy_open_close = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->buy_broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->sell_broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = wire[at++]; }
  record->requested_by = wire[at++];
  record->sell_open_close = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->buy_account_number[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->sell_account_number[i] = wire[at++]; }
  for (size_t i = 0; i < 24; i++) { record->reserved_24[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->second_reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->buy_pan[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->sell_pan[i] = wire[at++]; }
  for (size_t i = 0; i < 60; i++) { record->reserved_60[i] = wire[at++]; }

  return at;
}

/* every field of Trade Error Message lies on the wire at its own offset */
static void lies_trade_error_message(const TradeErrorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->token_no[i]); }
  lies_contract_desc(&record->contract_desc, wire, at + 4);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->fill_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->fill_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->fill_price[i]); }
  assert(wire[at + 44] == record->mkt_type);
  assert(wire[at + 45] == record->buy_open_close);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 46 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 50 + i] == record->buy_broker_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 55 + i] == record->sell_broker_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 60 + i] == record->trader_id[i]); }
  assert(wire[at + 64] == record->requested_by);
  assert(wire[at + 65] == record->sell_open_close);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 66 + i] == record->buy_account_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 76 + i] == record->sell_account_number[i]); }
  for (size_t i = 0; i < 24; i++) { assert(wire[at + 86 + i] == record->reserved_24[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 110 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 112 + i] == record->second_reserved_2[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 114 + i] == record->buy_pan[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 124 + i] == record->sell_pan[i]); }
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 134 + i] == record->reserved_60[i]); }
}

/* what was read of Trade Error Message is what was written, byte for byte */
static void equal_trade_error_message(const TradeErrorMessage *read, const TradeErrorMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->token_no[i] == written->token_no[i]); }
  equal_contract_desc(&read->contract_desc, &written->contract_desc);
  for (size_t i = 0; i < 4; i++) { assert(read->fill_number[i] == written->fill_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->fill_quantity[i] == written->fill_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->fill_price[i] == written->fill_price[i]); }
  assert(read->mkt_type == written->mkt_type);
  assert(read->buy_open_close == written->buy_open_close);
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->buy_broker_id[i] == written->buy_broker_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->sell_broker_id[i] == written->sell_broker_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  assert(read->requested_by == written->requested_by);
  assert(read->sell_open_close == written->sell_open_close);
  for (size_t i = 0; i < 10; i++) { assert(read->buy_account_number[i] == written->buy_account_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->sell_account_number[i] == written->sell_account_number[i]); }
  for (size_t i = 0; i < 24; i++) { assert(read->reserved_24[i] == written->reserved_24[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->second_reserved_2[i] == written->second_reserved_2[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->buy_pan[i] == written->buy_pan[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->sell_pan[i] == written->sell_pan[i]); }
  for (size_t i = 0; i < 60; i++) { assert(read->reserved_60[i] == written->reserved_60[i]); }
}

/* Trade Error Message: written and read back, then read and written back */
static void check_trade_error_message(void) {
  TradeErrorMessage sent;
  TradeErrorMessage got;
  uint8_t wire[194];
  uint8_t again[194];

  any_trade_error_message(&sent);
  assert(encode_trade_error_message(&sent, wire, 0) == 194);
  lies_trade_error_message(&sent, wire, 0);
  assert(decode_trade_error_message(&got, wire, 0) == 194);
  equal_trade_error_message(&got, &sent);

  for (size_t i = 0; i < 194; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_error_message(&got, wire, 0) == 194);
  assert(encode_trade_error_message(&got, again, 0) == 194);
  for (size_t i = 0; i < 194; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Cancel Out Message: 194 bytes ------------------------------------- */

/* 5441 MS_TRADE_INQ_DATA 234 I, carried in the MS_TRADE_INQ_DATA structure */
typedef struct {
  uint8_t token_no[4];              /* bytes 0 to 3 */
  ContractDesc contract_desc;       /* bytes 4 to 31 */
  uint8_t fill_number[4];           /* bytes 32 to 35 */
  uint8_t fill_quantity[4];         /* bytes 36 to 39 */
  uint8_t fill_price[4];            /* bytes 40 to 43 */
  uint8_t mkt_type;                 /* byte 44 */
  uint8_t buy_open_close;           /* byte 45 */
  uint8_t reserved_4[4];            /* bytes 46 to 49 */
  uint8_t buy_broker_id[5];         /* bytes 50 to 54 */
  uint8_t sell_broker_id[5];        /* bytes 55 to 59 */
  uint8_t trader_id[4];             /* bytes 60 to 63 */
  uint8_t requested_by;             /* byte 64 */
  uint8_t sell_open_close;          /* byte 65 */
  uint8_t buy_account_number[10];   /* bytes 66 to 75 */
  uint8_t sell_account_number[10];  /* bytes 76 to 85 */
  uint8_t reserved_24[24];          /* bytes 86 to 109 */
  uint8_t reserved_2[2];            /* bytes 110 to 111 */
  uint8_t second_reserved_2[2];     /* bytes 112 to 113 */
  uint8_t buy_pan[10];              /* bytes 114 to 123 */
  uint8_t sell_pan[10];             /* bytes 124 to 133 */
  uint8_t reserved_60[60];          /* bytes 134 to 193 */
} TradeCancelOutMessage;

/* any Trade Cancel Out Message at all: every byte one the checker chooses */
static void any_trade_cancel_out_message(TradeCancelOutMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->token_no[i] = arbitrary(); }
  any_contract_desc(&record->contract_desc);
  for (size_t i = 0; i < 4; i++) { record->fill_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->fill_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->fill_price[i] = arbitrary(); }
  record->mkt_type = arbitrary();
  record->buy_open_close = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->buy_broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->sell_broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = arbitrary(); }
  record->requested_by = arbitrary();
  record->sell_open_close = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->buy_account_number[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->sell_account_number[i] = arbitrary(); }
  for (size_t i = 0; i < 24; i++) { record->reserved_24[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->second_reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->buy_pan[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->sell_pan[i] = arbitrary(); }
  for (size_t i = 0; i < 60; i++) { record->reserved_60[i] = arbitrary(); }
}

/* Trade Cancel Out Message to the wire: 194 bytes from at, returning where the next byte goes */
static size_t encode_trade_cancel_out_message(const TradeCancelOutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token_no[i]; }
  at = encode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_price[i]; }
  wire[at++] = record->mkt_type;
  wire[at++] = record->buy_open_close;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->buy_broker_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->sell_broker_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trader_id[i]; }
  wire[at++] = record->requested_by;
  wire[at++] = record->sell_open_close;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->buy_account_number[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->sell_account_number[i]; }
  for (size_t i = 0; i < 24; i++) { wire[at++] = record->reserved_24[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->second_reserved_2[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->buy_pan[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->sell_pan[i]; }
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->reserved_60[i]; }

  return at;
}

/* Trade Cancel Out Message off the wire: 194 bytes from at, returning where the next byte lies */
static size_t decode_trade_cancel_out_message(TradeCancelOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->token_no[i] = wire[at++]; }
  at = decode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 4; i++) { record->fill_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->fill_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->fill_price[i] = wire[at++]; }
  record->mkt_type = wire[at++];
  record->buy_open_close = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->buy_broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->sell_broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = wire[at++]; }
  record->requested_by = wire[at++];
  record->sell_open_close = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->buy_account_number[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->sell_account_number[i] = wire[at++]; }
  for (size_t i = 0; i < 24; i++) { record->reserved_24[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->second_reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->buy_pan[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->sell_pan[i] = wire[at++]; }
  for (size_t i = 0; i < 60; i++) { record->reserved_60[i] = wire[at++]; }

  return at;
}

/* every field of Trade Cancel Out Message lies on the wire at its own offset */
static void lies_trade_cancel_out_message(const TradeCancelOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->token_no[i]); }
  lies_contract_desc(&record->contract_desc, wire, at + 4);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->fill_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->fill_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->fill_price[i]); }
  assert(wire[at + 44] == record->mkt_type);
  assert(wire[at + 45] == record->buy_open_close);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 46 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 50 + i] == record->buy_broker_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 55 + i] == record->sell_broker_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 60 + i] == record->trader_id[i]); }
  assert(wire[at + 64] == record->requested_by);
  assert(wire[at + 65] == record->sell_open_close);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 66 + i] == record->buy_account_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 76 + i] == record->sell_account_number[i]); }
  for (size_t i = 0; i < 24; i++) { assert(wire[at + 86 + i] == record->reserved_24[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 110 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 112 + i] == record->second_reserved_2[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 114 + i] == record->buy_pan[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 124 + i] == record->sell_pan[i]); }
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 134 + i] == record->reserved_60[i]); }
}

/* what was read of Trade Cancel Out Message is what was written, byte for byte */
static void equal_trade_cancel_out_message(const TradeCancelOutMessage *read, const TradeCancelOutMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->token_no[i] == written->token_no[i]); }
  equal_contract_desc(&read->contract_desc, &written->contract_desc);
  for (size_t i = 0; i < 4; i++) { assert(read->fill_number[i] == written->fill_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->fill_quantity[i] == written->fill_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->fill_price[i] == written->fill_price[i]); }
  assert(read->mkt_type == written->mkt_type);
  assert(read->buy_open_close == written->buy_open_close);
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->buy_broker_id[i] == written->buy_broker_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->sell_broker_id[i] == written->sell_broker_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  assert(read->requested_by == written->requested_by);
  assert(read->sell_open_close == written->sell_open_close);
  for (size_t i = 0; i < 10; i++) { assert(read->buy_account_number[i] == written->buy_account_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->sell_account_number[i] == written->sell_account_number[i]); }
  for (size_t i = 0; i < 24; i++) { assert(read->reserved_24[i] == written->reserved_24[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->second_reserved_2[i] == written->second_reserved_2[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->buy_pan[i] == written->buy_pan[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->sell_pan[i] == written->sell_pan[i]); }
  for (size_t i = 0; i < 60; i++) { assert(read->reserved_60[i] == written->reserved_60[i]); }
}

/* Trade Cancel Out Message: written and read back, then read and written back */
static void check_trade_cancel_out_message(void) {
  TradeCancelOutMessage sent;
  TradeCancelOutMessage got;
  uint8_t wire[194];
  uint8_t again[194];

  any_trade_cancel_out_message(&sent);
  assert(encode_trade_cancel_out_message(&sent, wire, 0) == 194);
  lies_trade_cancel_out_message(&sent, wire, 0);
  assert(decode_trade_cancel_out_message(&got, wire, 0) == 194);
  equal_trade_cancel_out_message(&got, &sent);

  for (size_t i = 0; i < 194; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_cancel_out_message(&got, wire, 0) == 194);
  assert(encode_trade_cancel_out_message(&got, again, 0) == 194);
  for (size_t i = 0; i < 194; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sign Off Request Out Message: 150 bytes --------------------------------- */

/* 2321 SIGNOFF_OUT 190 I, carried in the SIGNOFF_OUT structure */
typedef struct {
  uint8_t user_id[4];         /* bytes 0 to 3 */
  uint8_t reserved_145[145];  /* bytes 4 to 148 */
  uint8_t reserved_1;         /* byte 149 */
} SignOffRequestOutMessage;

/* any Sign Off Request Out Message at all: every byte one the checker chooses */
static void any_sign_off_request_out_message(SignOffRequestOutMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  for (size_t i = 0; i < 145; i++) { record->reserved_145[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
}

/* Sign Off Request Out Message to the wire: 150 bytes from at, returning where the next byte goes */
static size_t encode_sign_off_request_out_message(const SignOffRequestOutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  for (size_t i = 0; i < 145; i++) { wire[at++] = record->reserved_145[i]; }
  wire[at++] = record->reserved_1;

  return at;
}

/* Sign Off Request Out Message off the wire: 150 bytes from at, returning where the next byte lies */
static size_t decode_sign_off_request_out_message(SignOffRequestOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  for (size_t i = 0; i < 145; i++) { record->reserved_145[i] = wire[at++]; }
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Sign Off Request Out Message lies on the wire at its own offset */
static void lies_sign_off_request_out_message(const SignOffRequestOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  for (size_t i = 0; i < 145; i++) { assert(wire[at + 4 + i] == record->reserved_145[i]); }
  assert(wire[at + 149] == record->reserved_1);
}

/* what was read of Sign Off Request Out Message is what was written, byte for byte */
static void equal_sign_off_request_out_message(const SignOffRequestOutMessage *read, const SignOffRequestOutMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  for (size_t i = 0; i < 145; i++) { assert(read->reserved_145[i] == written->reserved_145[i]); }
  assert(read->reserved_1 == written->reserved_1);
}

/* Sign Off Request Out Message: written and read back, then read and written back */
static void check_sign_off_request_out_message(void) {
  SignOffRequestOutMessage sent;
  SignOffRequestOutMessage got;
  uint8_t wire[150];
  uint8_t again[150];

  any_sign_off_request_out_message(&sent);
  assert(encode_sign_off_request_out_message(&sent, wire, 0) == 150);
  lies_sign_off_request_out_message(&sent, wire, 0);
  assert(decode_sign_off_request_out_message(&got, wire, 0) == 150);
  equal_sign_off_request_out_message(&got, &sent);

  for (size_t i = 0; i < 150; i++) { wire[i] = arbitrary(); }
  assert(decode_sign_off_request_out_message(&got, wire, 0) == 150);
  assert(encode_sign_off_request_out_message(&got, again, 0) == 150);
  for (size_t i = 0; i < 150; i++) { assert(again[i] == wire[i]); }
}

/* ---- Error Response Out Message: 142 bytes ----------------------------------- */

/* 2302 MS_ERROR_RESPONSE 182 I, carried in the MS_ERROR_RESPONSE structure */
typedef struct {
  uint8_t key[14];             /* bytes 0 to 13 */
  uint8_t error_message[128];  /* bytes 14 to 141 */
} ErrorResponseOutMessage;

/* any Error Response Out Message at all: every byte one the checker chooses */
static void any_error_response_out_message(ErrorResponseOutMessage *record) {
  for (size_t i = 0; i < 14; i++) { record->key[i] = arbitrary(); }
  for (size_t i = 0; i < 128; i++) { record->error_message[i] = arbitrary(); }
}

/* Error Response Out Message to the wire: 142 bytes from at, returning where the next byte goes */
static size_t encode_error_response_out_message(const ErrorResponseOutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->key[i]; }
  for (size_t i = 0; i < 128; i++) { wire[at++] = record->error_message[i]; }

  return at;
}

/* Error Response Out Message off the wire: 142 bytes from at, returning where the next byte lies */
static size_t decode_error_response_out_message(ErrorResponseOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 14; i++) { record->key[i] = wire[at++]; }
  for (size_t i = 0; i < 128; i++) { record->error_message[i] = wire[at++]; }

  return at;
}

/* every field of Error Response Out Message lies on the wire at its own offset */
static void lies_error_response_out_message(const ErrorResponseOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 0 + i] == record->key[i]); }
  for (size_t i = 0; i < 128; i++) { assert(wire[at + 14 + i] == record->error_message[i]); }
}

/* what was read of Error Response Out Message is what was written, byte for byte */
static void equal_error_response_out_message(const ErrorResponseOutMessage *read, const ErrorResponseOutMessage *written) {
  for (size_t i = 0; i < 14; i++) { assert(read->key[i] == written->key[i]); }
  for (size_t i = 0; i < 128; i++) { assert(read->error_message[i] == written->error_message[i]); }
}

/* Error Response Out Message: written and read back, then read and written back */
static void check_error_response_out_message(void) {
  ErrorResponseOutMessage sent;
  ErrorResponseOutMessage got;
  uint8_t wire[142];
  uint8_t again[142];

  any_error_response_out_message(&sent);
  assert(encode_error_response_out_message(&sent, wire, 0) == 142);
  lies_error_response_out_message(&sent, wire, 0);
  assert(decode_error_response_out_message(&got, wire, 0) == 142);
  equal_error_response_out_message(&got, &sent);

  for (size_t i = 0; i < 142; i++) { wire[i] = arbitrary(); }
  assert(decode_error_response_out_message(&got, wire, 0) == 142);
  assert(encode_error_response_out_message(&got, again, 0) == 142);
  for (size_t i = 0; i < 142; i++) { assert(again[i] == wire[i]); }
}

/* ---- Gr Response Message: 84 bytes ------------------------------------------- */

/* 2401 MS_GR_RESPONSE 124 I, carried in the MS_GR_RESPONSE structure */
typedef struct {
  uint8_t box_id[2];              /* bytes 0 to 1 */
  uint8_t broker_id[5];           /* bytes 2 to 6 */
  uint8_t filler;                 /* byte 7 */
  uint8_t ip_address[16];         /* bytes 8 to 23 */
  uint8_t port[4];                /* bytes 24 to 27 */
  uint8_t session_key[8];         /* bytes 28 to 35 */
  uint8_t cryptographic_key[32];  /* bytes 36 to 67 */
  uint8_t cryptographic_iv[16];   /* bytes 68 to 83 */
} GrResponseMessage;

/* any Gr Response Message at all: every byte one the checker chooses */
static void any_gr_response_message(GrResponseMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = arbitrary(); }
  record->filler = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->ip_address[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->port[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->session_key[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->cryptographic_key[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->cryptographic_iv[i] = arbitrary(); }
}

/* Gr Response Message to the wire: 84 bytes from at, returning where the next byte goes */
static size_t encode_gr_response_message(const GrResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->box_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->broker_id[i]; }
  wire[at++] = record->filler;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->ip_address[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->port[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->session_key[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->cryptographic_key[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->cryptographic_iv[i]; }

  return at;
}

/* Gr Response Message off the wire: 84 bytes from at, returning where the next byte lies */
static size_t decode_gr_response_message(GrResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = wire[at++]; }
  record->filler = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->ip_address[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->port[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->session_key[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->cryptographic_key[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->cryptographic_iv[i] = wire[at++]; }

  return at;
}

/* every field of Gr Response Message lies on the wire at its own offset */
static void lies_gr_response_message(const GrResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->box_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 2 + i] == record->broker_id[i]); }
  assert(wire[at + 7] == record->filler);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 8 + i] == record->ip_address[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->port[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->session_key[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 36 + i] == record->cryptographic_key[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 68 + i] == record->cryptographic_iv[i]); }
}

/* what was read of Gr Response Message is what was written, byte for byte */
static void equal_gr_response_message(const GrResponseMessage *read, const GrResponseMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->box_id[i] == written->box_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->broker_id[i] == written->broker_id[i]); }
  assert(read->filler == written->filler);
  for (size_t i = 0; i < 16; i++) { assert(read->ip_address[i] == written->ip_address[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->port[i] == written->port[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->session_key[i] == written->session_key[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->cryptographic_key[i] == written->cryptographic_key[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->cryptographic_iv[i] == written->cryptographic_iv[i]); }
}

/* Gr Response Message: written and read back, then read and written back */
static void check_gr_response_message(void) {
  GrResponseMessage sent;
  GrResponseMessage got;
  uint8_t wire[84];
  uint8_t again[84];

  any_gr_response_message(&sent);
  assert(encode_gr_response_message(&sent, wire, 0) == 84);
  lies_gr_response_message(&sent, wire, 0);
  assert(decode_gr_response_message(&got, wire, 0) == 84);
  equal_gr_response_message(&got, &sent);

  for (size_t i = 0; i < 84; i++) { wire[i] = arbitrary(); }
  assert(decode_gr_response_message(&got, wire, 0) == 84);
  assert(encode_gr_response_message(&got, again, 0) == 84);
  for (size_t i = 0; i < 84; i++) { assert(again[i] == wire[i]); }
}

/* ---- User Addr Unlock Confirm Out Message: 40 bytes -------------------------- */

/* User Addr Unlock Confirm Out, carried in the USER_ADDR_UNLOCK_CONFIRM_FO structure */
typedef struct {
  uint8_t user_id[4];       /* bytes 0 to 3 */
  uint8_t reserved_36[36];  /* bytes 4 to 39 */
} UserAddrUnlockConfirmOutMessage;

/* any User Addr Unlock Confirm Out Message at all: every byte one the checker chooses */
static void any_user_addr_unlock_confirm_out_message(UserAddrUnlockConfirmOutMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  for (size_t i = 0; i < 36; i++) { record->reserved_36[i] = arbitrary(); }
}

/* User Addr Unlock Confirm Out Message to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_user_addr_unlock_confirm_out_message(const UserAddrUnlockConfirmOutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  for (size_t i = 0; i < 36; i++) { wire[at++] = record->reserved_36[i]; }

  return at;
}

/* User Addr Unlock Confirm Out Message off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_user_addr_unlock_confirm_out_message(UserAddrUnlockConfirmOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  for (size_t i = 0; i < 36; i++) { record->reserved_36[i] = wire[at++]; }

  return at;
}

/* every field of User Addr Unlock Confirm Out Message lies on the wire at its own offset */
static void lies_user_addr_unlock_confirm_out_message(const UserAddrUnlockConfirmOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  for (size_t i = 0; i < 36; i++) { assert(wire[at + 4 + i] == record->reserved_36[i]); }
}

/* what was read of User Addr Unlock Confirm Out Message is what was written, byte for byte */
static void equal_user_addr_unlock_confirm_out_message(const UserAddrUnlockConfirmOutMessage *read, const UserAddrUnlockConfirmOutMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  for (size_t i = 0; i < 36; i++) { assert(read->reserved_36[i] == written->reserved_36[i]); }
}

/* User Addr Unlock Confirm Out Message: written and read back, then read and written back */
static void check_user_addr_unlock_confirm_out_message(void) {
  UserAddrUnlockConfirmOutMessage sent;
  UserAddrUnlockConfirmOutMessage got;
  uint8_t wire[40];
  uint8_t again[40];

  any_user_addr_unlock_confirm_out_message(&sent);
  assert(encode_user_addr_unlock_confirm_out_message(&sent, wire, 0) == 40);
  lies_user_addr_unlock_confirm_out_message(&sent, wire, 0);
  assert(decode_user_addr_unlock_confirm_out_message(&got, wire, 0) == 40);
  equal_user_addr_unlock_confirm_out_message(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_user_addr_unlock_confirm_out_message(&got, wire, 0) == 40);
  assert(encode_user_addr_unlock_confirm_out_message(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- User Addr Unlock Approve Out Message: 40 bytes -------------------------- */

/* User Addr Unlock Approve Out, carried in the USER_ADDR_UNLOCK_APPROVE_FO structure */
typedef struct {
  uint8_t user_id[4];       /* bytes 0 to 3 */
  uint8_t reserved_36[36];  /* bytes 4 to 39 */
} UserAddrUnlockApproveOutMessage;

/* any User Addr Unlock Approve Out Message at all: every byte one the checker chooses */
static void any_user_addr_unlock_approve_out_message(UserAddrUnlockApproveOutMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  for (size_t i = 0; i < 36; i++) { record->reserved_36[i] = arbitrary(); }
}

/* User Addr Unlock Approve Out Message to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_user_addr_unlock_approve_out_message(const UserAddrUnlockApproveOutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  for (size_t i = 0; i < 36; i++) { wire[at++] = record->reserved_36[i]; }

  return at;
}

/* User Addr Unlock Approve Out Message off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_user_addr_unlock_approve_out_message(UserAddrUnlockApproveOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  for (size_t i = 0; i < 36; i++) { record->reserved_36[i] = wire[at++]; }

  return at;
}

/* every field of User Addr Unlock Approve Out Message lies on the wire at its own offset */
static void lies_user_addr_unlock_approve_out_message(const UserAddrUnlockApproveOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  for (size_t i = 0; i < 36; i++) { assert(wire[at + 4 + i] == record->reserved_36[i]); }
}

/* what was read of User Addr Unlock Approve Out Message is what was written, byte for byte */
static void equal_user_addr_unlock_approve_out_message(const UserAddrUnlockApproveOutMessage *read, const UserAddrUnlockApproveOutMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  for (size_t i = 0; i < 36; i++) { assert(read->reserved_36[i] == written->reserved_36[i]); }
}

/* User Addr Unlock Approve Out Message: written and read back, then read and written back */
static void check_user_addr_unlock_approve_out_message(void) {
  UserAddrUnlockApproveOutMessage sent;
  UserAddrUnlockApproveOutMessage got;
  uint8_t wire[40];
  uint8_t again[40];

  any_user_addr_unlock_approve_out_message(&sent);
  assert(encode_user_addr_unlock_approve_out_message(&sent, wire, 0) == 40);
  lies_user_addr_unlock_approve_out_message(&sent, wire, 0);
  assert(decode_user_addr_unlock_approve_out_message(&got, wire, 0) == 40);
  equal_user_addr_unlock_approve_out_message(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_user_addr_unlock_approve_out_message(&got, wire, 0) == 40);
  assert(encode_user_addr_unlock_approve_out_message(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- User Addr Unlock Reject O Message: 40 bytes ----------------------------- */

/* 5484 USER_ADDR_UNLOCK_APPROVE 76 I, carried in the USER_ADDR_UNLOCK_APPROVE_FO structure */
typedef struct {
  uint8_t user_id[4];       /* bytes 0 to 3 */
  uint8_t reserved_36[36];  /* bytes 4 to 39 */
} UserAddrUnlockRejectOMessage;

/* any User Addr Unlock Reject O Message at all: every byte one the checker chooses */
static void any_user_addr_unlock_reject_o_message(UserAddrUnlockRejectOMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  for (size_t i = 0; i < 36; i++) { record->reserved_36[i] = arbitrary(); }
}

/* User Addr Unlock Reject O Message to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_user_addr_unlock_reject_o_message(const UserAddrUnlockRejectOMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  for (size_t i = 0; i < 36; i++) { wire[at++] = record->reserved_36[i]; }

  return at;
}

/* User Addr Unlock Reject O Message off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_user_addr_unlock_reject_o_message(UserAddrUnlockRejectOMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  for (size_t i = 0; i < 36; i++) { record->reserved_36[i] = wire[at++]; }

  return at;
}

/* every field of User Addr Unlock Reject O Message lies on the wire at its own offset */
static void lies_user_addr_unlock_reject_o_message(const UserAddrUnlockRejectOMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  for (size_t i = 0; i < 36; i++) { assert(wire[at + 4 + i] == record->reserved_36[i]); }
}

/* what was read of User Addr Unlock Reject O Message is what was written, byte for byte */
static void equal_user_addr_unlock_reject_o_message(const UserAddrUnlockRejectOMessage *read, const UserAddrUnlockRejectOMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  for (size_t i = 0; i < 36; i++) { assert(read->reserved_36[i] == written->reserved_36[i]); }
}

/* User Addr Unlock Reject O Message: written and read back, then read and written back */
static void check_user_addr_unlock_reject_o_message(void) {
  UserAddrUnlockRejectOMessage sent;
  UserAddrUnlockRejectOMessage got;
  uint8_t wire[40];
  uint8_t again[40];

  any_user_addr_unlock_reject_o_message(&sent);
  assert(encode_user_addr_unlock_reject_o_message(&sent, wire, 0) == 40);
  lies_user_addr_unlock_reject_o_message(&sent, wire, 0);
  assert(decode_user_addr_unlock_reject_o_message(&got, wire, 0) == 40);
  equal_user_addr_unlock_reject_o_message(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_user_addr_unlock_reject_o_message(&got, wire, 0) == 40);
  assert(encode_user_addr_unlock_reject_o_message(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Reset User Password Out Message: 18 bytes ------------------------------- */

/* 5741 RESET_USER_PASSWORD_IN_F 58 I O, carried in the RESET_USER_PASSWORD_IN_FO structure */
typedef struct {
  uint8_t user_id[4];       /* bytes 0 to 3 */
  uint8_t reserved_14[14];  /* bytes 4 to 17 */
} ResetUserPasswordOutMessage;

/* any Reset User Password Out Message at all: every byte one the checker chooses */
static void any_reset_user_password_out_message(ResetUserPasswordOutMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = arbitrary(); }
}

/* Reset User Password Out Message to the wire: 18 bytes from at, returning where the next byte goes */
static size_t encode_reset_user_password_out_message(const ResetUserPasswordOutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->reserved_14[i]; }

  return at;
}

/* Reset User Password Out Message off the wire: 18 bytes from at, returning where the next byte lies */
static size_t decode_reset_user_password_out_message(ResetUserPasswordOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = wire[at++]; }

  return at;
}

/* every field of Reset User Password Out Message lies on the wire at its own offset */
static void lies_reset_user_password_out_message(const ResetUserPasswordOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 4 + i] == record->reserved_14[i]); }
}

/* what was read of Reset User Password Out Message is what was written, byte for byte */
static void equal_reset_user_password_out_message(const ResetUserPasswordOutMessage *read, const ResetUserPasswordOutMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->reserved_14[i] == written->reserved_14[i]); }
}

/* Reset User Password Out Message: written and read back, then read and written back */
static void check_reset_user_password_out_message(void) {
  ResetUserPasswordOutMessage sent;
  ResetUserPasswordOutMessage got;
  uint8_t wire[18];
  uint8_t again[18];

  any_reset_user_password_out_message(&sent);
  assert(encode_reset_user_password_out_message(&sent, wire, 0) == 18);
  lies_reset_user_password_out_message(&sent, wire, 0);
  assert(decode_reset_user_password_out_message(&got, wire, 0) == 18);
  equal_reset_user_password_out_message(&got, &sent);

  for (size_t i = 0; i < 18; i++) { wire[i] = arbitrary(); }
  assert(decode_reset_user_password_out_message(&got, wire, 0) == 18);
  assert(encode_reset_user_password_out_message(&got, again, 0) == 18);
  for (size_t i = 0; i < 18; i++) { assert(again[i] == wire[i]); }
}

/* ---- Col User Status Change Out Message: 6 bytes ----------------------------- */

/* Col User Status Change Out, carried in the COL_USER_STATUS_CHANGE_RESP structure */
typedef struct {
  uint8_t user_id[4];    /* bytes 0 to 3 */
  uint8_t col_user_bit;  /* byte 4 */
  uint8_t reserved_1;    /* byte 5 */
} ColUserStatusChangeOutMessage;

/* any Col User Status Change Out Message at all: every byte one the checker chooses */
static void any_col_user_status_change_out_message(ColUserStatusChangeOutMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  record->col_user_bit = arbitrary();
  record->reserved_1 = arbitrary();
}

/* Col User Status Change Out Message to the wire: 6 bytes from at, returning where the next byte goes */
static size_t encode_col_user_status_change_out_message(const ColUserStatusChangeOutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  wire[at++] = record->col_user_bit;
  wire[at++] = record->reserved_1;

  return at;
}

/* Col User Status Change Out Message off the wire: 6 bytes from at, returning where the next byte lies */
static size_t decode_col_user_status_change_out_message(ColUserStatusChangeOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  record->col_user_bit = wire[at++];
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Col User Status Change Out Message lies on the wire at its own offset */
static void lies_col_user_status_change_out_message(const ColUserStatusChangeOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  assert(wire[at + 4] == record->col_user_bit);
  assert(wire[at + 5] == record->reserved_1);
}

/* what was read of Col User Status Change Out Message is what was written, byte for byte */
static void equal_col_user_status_change_out_message(const ColUserStatusChangeOutMessage *read, const ColUserStatusChangeOutMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  assert(read->col_user_bit == written->col_user_bit);
  assert(read->reserved_1 == written->reserved_1);
}

/* Col User Status Change Out Message: written and read back, then read and written back */
static void check_col_user_status_change_out_message(void) {
  ColUserStatusChangeOutMessage sent;
  ColUserStatusChangeOutMessage got;
  uint8_t wire[6];
  uint8_t again[6];

  any_col_user_status_change_out_message(&sent);
  assert(encode_col_user_status_change_out_message(&sent, wire, 0) == 6);
  lies_col_user_status_change_out_message(&sent, wire, 0);
  assert(decode_col_user_status_change_out_message(&got, wire, 0) == 6);
  equal_col_user_status_change_out_message(&got, &sent);

  for (size_t i = 0; i < 6; i++) { wire[i] = arbitrary(); }
  assert(decode_col_user_status_change_out_message(&got, wire, 0) == 6);
  assert(encode_col_user_status_change_out_message(&got, again, 0) == 6);
  for (size_t i = 0; i < 6; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bcast Cont Msg Message: 204 bytes --------------------------------------- */

/* 5294 MS_BCAST_CONT_MESSAGE 244 B, carried in the MS_BCAST_CONT_MESSAGE structure */
typedef struct {
  uint8_t stream_number[2];   /* bytes 0 to 1 */
  uint8_t status[2];          /* bytes 2 to 3 */
  uint8_t reserved_200[200];  /* bytes 4 to 203 */
} BcastContMsgMessage;

/* any Bcast Cont Msg Message at all: every byte one the checker chooses */
static void any_bcast_cont_msg_message(BcastContMsgMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stream_number[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->status[i] = arbitrary(); }
  for (size_t i = 0; i < 200; i++) { record->reserved_200[i] = arbitrary(); }
}

/* Bcast Cont Msg Message to the wire: 204 bytes from at, returning where the next byte goes */
static size_t encode_bcast_cont_msg_message(const BcastContMsgMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stream_number[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->status[i]; }
  for (size_t i = 0; i < 200; i++) { wire[at++] = record->reserved_200[i]; }

  return at;
}

/* Bcast Cont Msg Message off the wire: 204 bytes from at, returning where the next byte lies */
static size_t decode_bcast_cont_msg_message(BcastContMsgMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stream_number[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->status[i] = wire[at++]; }
  for (size_t i = 0; i < 200; i++) { record->reserved_200[i] = wire[at++]; }

  return at;
}

/* every field of Bcast Cont Msg Message lies on the wire at its own offset */
static void lies_bcast_cont_msg_message(const BcastContMsgMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stream_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->status[i]); }
  for (size_t i = 0; i < 200; i++) { assert(wire[at + 4 + i] == record->reserved_200[i]); }
}

/* what was read of Bcast Cont Msg Message is what was written, byte for byte */
static void equal_bcast_cont_msg_message(const BcastContMsgMessage *read, const BcastContMsgMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stream_number[i] == written->stream_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->status[i] == written->status[i]); }
  for (size_t i = 0; i < 200; i++) { assert(read->reserved_200[i] == written->reserved_200[i]); }
}

/* Bcast Cont Msg Message: written and read back, then read and written back */
static void check_bcast_cont_msg_message(void) {
  BcastContMsgMessage sent;
  BcastContMsgMessage got;
  uint8_t wire[204];
  uint8_t again[204];

  any_bcast_cont_msg_message(&sent);
  assert(encode_bcast_cont_msg_message(&sent, wire, 0) == 204);
  lies_bcast_cont_msg_message(&sent, wire, 0);
  assert(decode_bcast_cont_msg_message(&got, wire, 0) == 204);
  equal_bcast_cont_msg_message(&got, &sent);

  for (size_t i = 0; i < 204; i++) { wire[i] = arbitrary(); }
  assert(decode_bcast_cont_msg_message(&got, wire, 0) == 204);
  assert(encode_bcast_cont_msg_message(&got, again, 0) == 204);
  for (size_t i = 0; i < 204; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ctrl Msg To Trader Message: 250 bytes ----------------------------------- */

/* 5295 MS_TRADER_INT_MSG 290 B, carried in the MS_TRADER_INT_MSG structure */
typedef struct {
  uint8_t trader_id[4];                  /* bytes 0 to 3 */
  uint8_t action_code[3];                /* bytes 4 to 6 */
  uint8_t reserved_1;                    /* byte 7 */
  uint8_t broad_cast_message_length[2];  /* bytes 8 to 9 */
  uint8_t broad_cast_message[239];       /* bytes 10 to 248 */
  uint8_t second_reserved_1;             /* byte 249 */
} CtrlMsgToTraderMessage;

/* any Ctrl Msg To Trader Message at all: every byte one the checker chooses */
static void any_ctrl_msg_to_trader_message(CtrlMsgToTraderMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->action_code[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->broad_cast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 239; i++) { record->broad_cast_message[i] = arbitrary(); }
  record->second_reserved_1 = arbitrary();
}

/* Ctrl Msg To Trader Message to the wire: 250 bytes from at, returning where the next byte goes */
static size_t encode_ctrl_msg_to_trader_message(const CtrlMsgToTraderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trader_id[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->action_code[i]; }
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broad_cast_message_length[i]; }
  for (size_t i = 0; i < 239; i++) { wire[at++] = record->broad_cast_message[i]; }
  wire[at++] = record->second_reserved_1;

  return at;
}

/* Ctrl Msg To Trader Message off the wire: 250 bytes from at, returning where the next byte lies */
static size_t decode_ctrl_msg_to_trader_message(CtrlMsgToTraderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->action_code[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->broad_cast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 239; i++) { record->broad_cast_message[i] = wire[at++]; }
  record->second_reserved_1 = wire[at++];

  return at;
}

/* every field of Ctrl Msg To Trader Message lies on the wire at its own offset */
static void lies_ctrl_msg_to_trader_message(const CtrlMsgToTraderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->trader_id[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 4 + i] == record->action_code[i]); }
  assert(wire[at + 7] == record->reserved_1);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->broad_cast_message_length[i]); }
  for (size_t i = 0; i < 239; i++) { assert(wire[at + 10 + i] == record->broad_cast_message[i]); }
  assert(wire[at + 249] == record->second_reserved_1);
}

/* what was read of Ctrl Msg To Trader Message is what was written, byte for byte */
static void equal_ctrl_msg_to_trader_message(const CtrlMsgToTraderMessage *read, const CtrlMsgToTraderMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->action_code[i] == written->action_code[i]); }
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 2; i++) { assert(read->broad_cast_message_length[i] == written->broad_cast_message_length[i]); }
  for (size_t i = 0; i < 239; i++) { assert(read->broad_cast_message[i] == written->broad_cast_message[i]); }
  assert(read->second_reserved_1 == written->second_reserved_1);
}

/* Ctrl Msg To Trader Message: written and read back, then read and written back */
static void check_ctrl_msg_to_trader_message(void) {
  CtrlMsgToTraderMessage sent;
  CtrlMsgToTraderMessage got;
  uint8_t wire[250];
  uint8_t again[250];

  any_ctrl_msg_to_trader_message(&sent);
  assert(encode_ctrl_msg_to_trader_message(&sent, wire, 0) == 250);
  lies_ctrl_msg_to_trader_message(&sent, wire, 0);
  assert(decode_ctrl_msg_to_trader_message(&got, wire, 0) == 250);
  equal_ctrl_msg_to_trader_message(&got, &sent);

  for (size_t i = 0; i < 250; i++) { wire[i] = arbitrary(); }
  assert(decode_ctrl_msg_to_trader_message(&got, wire, 0) == 250);
  assert(encode_ctrl_msg_to_trader_message(&got, again, 0) == 250);
  for (size_t i = 0; i < 250; i++) { assert(again[i] == wire[i]); }
}

/* ---- User Trd Mod Cxl Status Chg Out Message: 6 bytes ------------------------ */

/* 5739 USER_TRD_MOD/CXL_STATUS_CHG_RESP 46 I, carried in the USER_TRD_MOD/CXL_STATUS_CHG_RESP structure */
typedef struct {
  uint8_t user_id[4];       /* bytes 0 to 3 */
  uint8_t trd_mod_cxl_bit;  /* byte 4 */
  uint8_t reserved_1;       /* byte 5 */
} UserTrdModCxlStatusChgOutMessage;

/* any User Trd Mod Cxl Status Chg Out Message at all: every byte one the checker chooses */
static void any_user_trd_mod_cxl_status_chg_out_message(UserTrdModCxlStatusChgOutMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  record->trd_mod_cxl_bit = arbitrary();
  record->reserved_1 = arbitrary();
}

/* User Trd Mod Cxl Status Chg Out Message to the wire: 6 bytes from at, returning where the next byte goes */
static size_t encode_user_trd_mod_cxl_status_chg_out_message(const UserTrdModCxlStatusChgOutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  wire[at++] = record->trd_mod_cxl_bit;
  wire[at++] = record->reserved_1;

  return at;
}

/* User Trd Mod Cxl Status Chg Out Message off the wire: 6 bytes from at, returning where the next byte lies */
static size_t decode_user_trd_mod_cxl_status_chg_out_message(UserTrdModCxlStatusChgOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  record->trd_mod_cxl_bit = wire[at++];
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of User Trd Mod Cxl Status Chg Out Message lies on the wire at its own offset */
static void lies_user_trd_mod_cxl_status_chg_out_message(const UserTrdModCxlStatusChgOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  assert(wire[at + 4] == record->trd_mod_cxl_bit);
  assert(wire[at + 5] == record->reserved_1);
}

/* what was read of User Trd Mod Cxl Status Chg Out Message is what was written, byte for byte */
static void equal_user_trd_mod_cxl_status_chg_out_message(const UserTrdModCxlStatusChgOutMessage *read, const UserTrdModCxlStatusChgOutMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  assert(read->trd_mod_cxl_bit == written->trd_mod_cxl_bit);
  assert(read->reserved_1 == written->reserved_1);
}

/* User Trd Mod Cxl Status Chg Out Message: written and read back, then read and written back */
static void check_user_trd_mod_cxl_status_chg_out_message(void) {
  UserTrdModCxlStatusChgOutMessage sent;
  UserTrdModCxlStatusChgOutMessage got;
  uint8_t wire[6];
  uint8_t again[6];

  any_user_trd_mod_cxl_status_chg_out_message(&sent);
  assert(encode_user_trd_mod_cxl_status_chg_out_message(&sent, wire, 0) == 6);
  lies_user_trd_mod_cxl_status_chg_out_message(&sent, wire, 0);
  assert(decode_user_trd_mod_cxl_status_chg_out_message(&got, wire, 0) == 6);
  equal_user_trd_mod_cxl_status_chg_out_message(&got, &sent);

  for (size_t i = 0; i < 6; i++) { wire[i] = arbitrary(); }
  assert(decode_user_trd_mod_cxl_status_chg_out_message(&got, wire, 0) == 6);
  assert(encode_user_trd_mod_cxl_status_chg_out_message(&got, again, 0) == 6);
  for (size_t i = 0; i < 6; i++) { assert(again[i] == wire[i]); }
}

/* ---- Update Localdb Header Message: 2 bytes ---------------------------------- */

/* 7307 UPDATE_LDB_HEADER 42 I, carried in the UPDATE_LDB_HEADER structure */
typedef struct {
  uint8_t reserved_2[2];  /* bytes 0 to 1 */
} UpdateLocaldbHeaderMessage;

/* any Update Localdb Header Message at all: every byte one the checker chooses */
static void any_update_localdb_header_message(UpdateLocaldbHeaderMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
}

/* Update Localdb Header Message to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_update_localdb_header_message(const UpdateLocaldbHeaderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }

  return at;
}

/* Update Localdb Header Message off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_update_localdb_header_message(UpdateLocaldbHeaderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }

  return at;
}

/* every field of Update Localdb Header Message lies on the wire at its own offset */
static void lies_update_localdb_header_message(const UpdateLocaldbHeaderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->reserved_2[i]); }
}

/* what was read of Update Localdb Header Message is what was written, byte for byte */
static void equal_update_localdb_header_message(const UpdateLocaldbHeaderMessage *read, const UpdateLocaldbHeaderMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
}

/* Update Localdb Header Message: written and read back, then read and written back */
static void check_update_localdb_header_message(void) {
  UpdateLocaldbHeaderMessage sent;
  UpdateLocaldbHeaderMessage got;
  uint8_t wire[2];
  uint8_t again[2];

  any_update_localdb_header_message(&sent);
  assert(encode_update_localdb_header_message(&sent, wire, 0) == 2);
  lies_update_localdb_header_message(&sent, wire, 0);
  assert(decode_update_localdb_header_message(&got, wire, 0) == 2);
  equal_update_localdb_header_message(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_update_localdb_header_message(&got, wire, 0) == 2);
  assert(encode_update_localdb_header_message(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Update Localdb Trailer Message: 2 bytes --------------------------------- */

/* 7308 UPDATE_LDB_HEADER 42 I, carried in the UPDATE_LOCALDB_TRAILER structure */
typedef struct {
  uint8_t reserved_2[2];  /* bytes 0 to 1 */
} UpdateLocaldbTrailerMessage;

/* any Update Localdb Trailer Message at all: every byte one the checker chooses */
static void any_update_localdb_trailer_message(UpdateLocaldbTrailerMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
}

/* Update Localdb Trailer Message to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_update_localdb_trailer_message(const UpdateLocaldbTrailerMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }

  return at;
}

/* Update Localdb Trailer Message off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_update_localdb_trailer_message(UpdateLocaldbTrailerMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }

  return at;
}

/* every field of Update Localdb Trailer Message lies on the wire at its own offset */
static void lies_update_localdb_trailer_message(const UpdateLocaldbTrailerMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->reserved_2[i]); }
}

/* what was read of Update Localdb Trailer Message is what was written, byte for byte */
static void equal_update_localdb_trailer_message(const UpdateLocaldbTrailerMessage *read, const UpdateLocaldbTrailerMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
}

/* Update Localdb Trailer Message: written and read back, then read and written back */
static void check_update_localdb_trailer_message(void) {
  UpdateLocaldbTrailerMessage sent;
  UpdateLocaldbTrailerMessage got;
  uint8_t wire[2];
  uint8_t again[2];

  any_update_localdb_trailer_message(&sent);
  assert(encode_update_localdb_trailer_message(&sent, wire, 0) == 2);
  lies_update_localdb_trailer_message(&sent, wire, 0);
  assert(decode_update_localdb_trailer_message(&got, wire, 0) == 2);
  equal_update_localdb_trailer_message(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_update_localdb_trailer_message(&got, wire, 0) == 2);
  assert(encode_update_localdb_trailer_message(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Asset Details: 26 bytes ------------------------------------------------- */

/* ASSET_DETAILS */
typedef struct {
  uint8_t asset_name[10];            /* bytes 0 to 9 */
  uint8_t precision;                 /* byte 10 */
  uint8_t reserved_1;                /* byte 11 */
  uint8_t volatility[4];             /* bytes 12 to 15 */
  uint8_t token[4];                  /* bytes 16 to 19 */
  uint8_t multiplier[4];             /* bytes 20 to 23 */
  uint8_t foreign_interest_rate[2];  /* bytes 24 to 25 */
} AssetDetails;

/* any Asset Details at all: every byte one the checker chooses */
static void any_asset_details(AssetDetails *record) {
  for (size_t i = 0; i < 10; i++) { record->asset_name[i] = arbitrary(); }
  record->precision = arbitrary();
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->volatility[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->token[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->multiplier[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->foreign_interest_rate[i] = arbitrary(); }
}

/* Asset Details to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_asset_details(const AssetDetails *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->asset_name[i]; }
  wire[at++] = record->precision;
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volatility[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->multiplier[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->foreign_interest_rate[i]; }

  return at;
}

/* Asset Details off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_asset_details(AssetDetails *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { record->asset_name[i] = wire[at++]; }
  record->precision = wire[at++];
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->volatility[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->token[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->multiplier[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->foreign_interest_rate[i] = wire[at++]; }

  return at;
}

/* every field of Asset Details lies on the wire at its own offset */
static void lies_asset_details(const AssetDetails *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 0 + i] == record->asset_name[i]); }
  assert(wire[at + 10] == record->precision);
  assert(wire[at + 11] == record->reserved_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->volatility[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->token[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->multiplier[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->foreign_interest_rate[i]); }
}

/* what was read of Asset Details is what was written, byte for byte */
static void equal_asset_details(const AssetDetails *read, const AssetDetails *written) {
  for (size_t i = 0; i < 10; i++) { assert(read->asset_name[i] == written->asset_name[i]); }
  assert(read->precision == written->precision);
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 4; i++) { assert(read->volatility[i] == written->volatility[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->token[i] == written->token[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->multiplier[i] == written->multiplier[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->foreign_interest_rate[i] == written->foreign_interest_rate[i]); }
}

/* Asset Details: written and read back, then read and written back */
static void check_asset_details(void) {
  AssetDetails sent;
  AssetDetails got;
  uint8_t wire[26];
  uint8_t again[26];

  any_asset_details(&sent);
  assert(encode_asset_details(&sent, wire, 0) == 26);
  lies_asset_details(&sent, wire, 0);
  assert(decode_asset_details(&got, wire, 0) == 26);
  equal_asset_details(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_asset_details(&got, wire, 0) == 26);
  assert(encode_asset_details(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bcast Asset Mstr Chg Message: 392 bytes --------------------------------- */

/* Bcast Asset Mstr Chg, carried in the MS_DOWNLOAD_ASSET structure */
typedef struct {
  uint8_t no_of_records[2];    /* bytes 0 to 1 */
  AssetDetails asset_details;  /* bytes 2 to 27 */
  uint8_t reserved_364[364];   /* bytes 28 to 391 */
} BcastAssetMstrChgMessage;

/* any Bcast Asset Mstr Chg Message at all: every byte one the checker chooses */
static void any_bcast_asset_mstr_chg_message(BcastAssetMstrChgMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->no_of_records[i] = arbitrary(); }
  any_asset_details(&record->asset_details);
  for (size_t i = 0; i < 364; i++) { record->reserved_364[i] = arbitrary(); }
}

/* Bcast Asset Mstr Chg Message to the wire: 392 bytes from at, returning where the next byte goes */
static size_t encode_bcast_asset_mstr_chg_message(const BcastAssetMstrChgMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->no_of_records[i]; }
  at = encode_asset_details(&record->asset_details, wire, at);
  for (size_t i = 0; i < 364; i++) { wire[at++] = record->reserved_364[i]; }

  return at;
}

/* Bcast Asset Mstr Chg Message off the wire: 392 bytes from at, returning where the next byte lies */
static size_t decode_bcast_asset_mstr_chg_message(BcastAssetMstrChgMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->no_of_records[i] = wire[at++]; }
  at = decode_asset_details(&record->asset_details, wire, at);
  for (size_t i = 0; i < 364; i++) { record->reserved_364[i] = wire[at++]; }

  return at;
}

/* every field of Bcast Asset Mstr Chg Message lies on the wire at its own offset */
static void lies_bcast_asset_mstr_chg_message(const BcastAssetMstrChgMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->no_of_records[i]); }
  lies_asset_details(&record->asset_details, wire, at + 2);
  for (size_t i = 0; i < 364; i++) { assert(wire[at + 28 + i] == record->reserved_364[i]); }
}

/* what was read of Bcast Asset Mstr Chg Message is what was written, byte for byte */
static void equal_bcast_asset_mstr_chg_message(const BcastAssetMstrChgMessage *read, const BcastAssetMstrChgMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->no_of_records[i] == written->no_of_records[i]); }
  equal_asset_details(&read->asset_details, &written->asset_details);
  for (size_t i = 0; i < 364; i++) { assert(read->reserved_364[i] == written->reserved_364[i]); }
}

/* Bcast Asset Mstr Chg Message: written and read back, then read and written back */
static void check_bcast_asset_mstr_chg_message(void) {
  BcastAssetMstrChgMessage sent;
  BcastAssetMstrChgMessage got;
  uint8_t wire[392];
  uint8_t again[392];

  any_bcast_asset_mstr_chg_message(&sent);
  assert(encode_bcast_asset_mstr_chg_message(&sent, wire, 0) == 392);
  lies_bcast_asset_mstr_chg_message(&sent, wire, 0);
  assert(decode_bcast_asset_mstr_chg_message(&got, wire, 0) == 392);
  equal_bcast_asset_mstr_chg_message(&got, &sent);

  for (size_t i = 0; i < 392; i++) { wire[i] = arbitrary(); }
  assert(decode_bcast_asset_mstr_chg_message(&got, wire, 0) == 392);
  assert(encode_bcast_asset_mstr_chg_message(&got, again, 0) == 392);
  for (size_t i = 0; i < 392; i++) { assert(again[i] == wire[i]); }
}

/* ---- Box Sign On Request Out Message: 12 bytes ------------------------------- */

/* 23001 MS_BOX_SIGN_ON_REQUEST_O 54 I UT, carried in the MS_BOX_SIGN_ON_REQUEST_OUT structure */
typedef struct {
  uint8_t box_id[2];        /* bytes 0 to 1 */
  uint8_t reserved_10[10];  /* bytes 2 to 11 */
} BoxSignOnRequestOutMessage;

/* any Box Sign On Request Out Message at all: every byte one the checker chooses */
static void any_box_sign_on_request_out_message(BoxSignOnRequestOutMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* Box Sign On Request Out Message to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_box_sign_on_request_out_message(const BoxSignOnRequestOutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->box_id[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* Box Sign On Request Out Message off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_box_sign_on_request_out_message(BoxSignOnRequestOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of Box Sign On Request Out Message lies on the wire at its own offset */
static void lies_box_sign_on_request_out_message(const BoxSignOnRequestOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->box_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 2 + i] == record->reserved_10[i]); }
}

/* what was read of Box Sign On Request Out Message is what was written, byte for byte */
static void equal_box_sign_on_request_out_message(const BoxSignOnRequestOutMessage *read, const BoxSignOnRequestOutMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->box_id[i] == written->box_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* Box Sign On Request Out Message: written and read back, then read and written back */
static void check_box_sign_on_request_out_message(void) {
  BoxSignOnRequestOutMessage sent;
  BoxSignOnRequestOutMessage got;
  uint8_t wire[12];
  uint8_t again[12];

  any_box_sign_on_request_out_message(&sent);
  assert(encode_box_sign_on_request_out_message(&sent, wire, 0) == 12);
  lies_box_sign_on_request_out_message(&sent, wire, 0);
  assert(decode_box_sign_on_request_out_message(&got, wire, 0) == 12);
  equal_box_sign_on_request_out_message(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_box_sign_on_request_out_message(&got, wire, 0) == 12);
  assert(encode_box_sign_on_request_out_message(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Box Sign Off Message: 2 bytes ------------------------------------------- */

/* 20322 MS_BOX_SIGN_OFF 42 I, carried in the MS_BOX_SIGN_OFF structure */
typedef struct {
  uint8_t box_id[2];  /* bytes 0 to 1 */
} BoxSignOffMessage;

/* any Box Sign Off Message at all: every byte one the checker chooses */
static void any_box_sign_off_message(BoxSignOffMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = arbitrary(); }
}

/* Box Sign Off Message to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_box_sign_off_message(const BoxSignOffMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->box_id[i]; }

  return at;
}

/* Box Sign Off Message off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_box_sign_off_message(BoxSignOffMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = wire[at++]; }

  return at;
}

/* every field of Box Sign Off Message lies on the wire at its own offset */
static void lies_box_sign_off_message(const BoxSignOffMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->box_id[i]); }
}

/* what was read of Box Sign Off Message is what was written, byte for byte */
static void equal_box_sign_off_message(const BoxSignOffMessage *read, const BoxSignOffMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->box_id[i] == written->box_id[i]); }
}

/* Box Sign Off Message: written and read back, then read and written back */
static void check_box_sign_off_message(void) {
  BoxSignOffMessage sent;
  BoxSignOffMessage got;
  uint8_t wire[2];
  uint8_t again[2];

  any_box_sign_off_message(&sent);
  assert(encode_box_sign_off_message(&sent, wire, 0) == 2);
  lies_box_sign_off_message(&sent, wire, 0);
  assert(decode_box_sign_off_message(&got, wire, 0) == 2);
  equal_box_sign_off_message(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_box_sign_off_message(&got, wire, 0) == 2);
  assert(encode_box_sign_off_message(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Secure Box Registration Re Message: 2 bytes ----------------------------- */

/* 23008 MS_SECURE_BOX_REGISTRATI 42 I, carried in the MS_SECURE_BOX_REGISTRATION_REQUEST_IN structure */
typedef struct {
  uint8_t box_id[2];  /* bytes 0 to 1 */
} SecureBoxRegistrationReMessage;

/* any Secure Box Registration Re Message at all: every byte one the checker chooses */
static void any_secure_box_registration_re_message(SecureBoxRegistrationReMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = arbitrary(); }
}

/* Secure Box Registration Re Message to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_secure_box_registration_re_message(const SecureBoxRegistrationReMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->box_id[i]; }

  return at;
}

/* Secure Box Registration Re Message off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_secure_box_registration_re_message(SecureBoxRegistrationReMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = wire[at++]; }

  return at;
}

/* every field of Secure Box Registration Re Message lies on the wire at its own offset */
static void lies_secure_box_registration_re_message(const SecureBoxRegistrationReMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->box_id[i]); }
}

/* what was read of Secure Box Registration Re Message is what was written, byte for byte */
static void equal_secure_box_registration_re_message(const SecureBoxRegistrationReMessage *read, const SecureBoxRegistrationReMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->box_id[i] == written->box_id[i]); }
}

/* Secure Box Registration Re Message: written and read back, then read and written back */
static void check_secure_box_registration_re_message(void) {
  SecureBoxRegistrationReMessage sent;
  SecureBoxRegistrationReMessage got;
  uint8_t wire[2];
  uint8_t again[2];

  any_secure_box_registration_re_message(&sent);
  assert(encode_secure_box_registration_re_message(&sent, wire, 0) == 2);
  lies_secure_box_registration_re_message(&sent, wire, 0);
  assert(decode_secure_box_registration_re_message(&got, wire, 0) == 2);
  equal_secure_box_registration_re_message(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_secure_box_registration_re_message(&got, wire, 0) == 2);
  assert(encode_secure_box_registration_re_message(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bcast Failover Cont Msg Message: 204 bytes ------------------------------ */

/* 29024 MS_BCAST_CONT_MESSAGE 244 B/I, carried in the MS_BCAST_CONT_MESSAGE structure */
typedef struct {
  uint8_t stream_number[2];   /* bytes 0 to 1 */
  uint8_t status[2];          /* bytes 2 to 3 */
  uint8_t reserved_200[200];  /* bytes 4 to 203 */
} BcastFailoverContMsgMessage;

/* any Bcast Failover Cont Msg Message at all: every byte one the checker chooses */
static void any_bcast_failover_cont_msg_message(BcastFailoverContMsgMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->stream_number[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->status[i] = arbitrary(); }
  for (size_t i = 0; i < 200; i++) { record->reserved_200[i] = arbitrary(); }
}

/* Bcast Failover Cont Msg Message to the wire: 204 bytes from at, returning where the next byte goes */
static size_t encode_bcast_failover_cont_msg_message(const BcastFailoverContMsgMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stream_number[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->status[i]; }
  for (size_t i = 0; i < 200; i++) { wire[at++] = record->reserved_200[i]; }

  return at;
}

/* Bcast Failover Cont Msg Message off the wire: 204 bytes from at, returning where the next byte lies */
static size_t decode_bcast_failover_cont_msg_message(BcastFailoverContMsgMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->stream_number[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->status[i] = wire[at++]; }
  for (size_t i = 0; i < 200; i++) { record->reserved_200[i] = wire[at++]; }

  return at;
}

/* every field of Bcast Failover Cont Msg Message lies on the wire at its own offset */
static void lies_bcast_failover_cont_msg_message(const BcastFailoverContMsgMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->stream_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->status[i]); }
  for (size_t i = 0; i < 200; i++) { assert(wire[at + 4 + i] == record->reserved_200[i]); }
}

/* what was read of Bcast Failover Cont Msg Message is what was written, byte for byte */
static void equal_bcast_failover_cont_msg_message(const BcastFailoverContMsgMessage *read, const BcastFailoverContMsgMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->stream_number[i] == written->stream_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->status[i] == written->status[i]); }
  for (size_t i = 0; i < 200; i++) { assert(read->reserved_200[i] == written->reserved_200[i]); }
}

/* Bcast Failover Cont Msg Message: written and read back, then read and written back */
static void check_bcast_failover_cont_msg_message(void) {
  BcastFailoverContMsgMessage sent;
  BcastFailoverContMsgMessage got;
  uint8_t wire[204];
  uint8_t again[204];

  any_bcast_failover_cont_msg_message(&sent);
  assert(encode_bcast_failover_cont_msg_message(&sent, wire, 0) == 204);
  lies_bcast_failover_cont_msg_message(&sent, wire, 0);
  assert(decode_bcast_failover_cont_msg_message(&got, wire, 0) == 204);
  equal_bcast_failover_cont_msg_message(&got, &sent);

  for (size_t i = 0; i < 204; i++) { wire[i] = arbitrary(); }
  assert(decode_bcast_failover_cont_msg_message(&got, wire, 0) == 204);
  assert(encode_bcast_failover_cont_msg_message(&got, again, 0) == 204);
  for (size_t i = 0; i < 204; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_message_header();
  check_st_market_status();
  check_st_ex_market_status();
  check_st_pl_market_status();
  check_system_information_out_message();
  check_partial_system_information_message();
  check_open_order_report_message();
  check_spread_order_log_report_message();
  check_spread_trade_report_message();
  check_contract_desc();
  check_ms_spd_leg_info_leg2();
  check_ms_spd_leg_info_leg3();
  check_trade_error_message();
  check_trade_cancel_out_message();
  check_sign_off_request_out_message();
  check_error_response_out_message();
  check_gr_response_message();
  check_user_addr_unlock_confirm_out_message();
  check_user_addr_unlock_approve_out_message();
  check_user_addr_unlock_reject_o_message();
  check_reset_user_password_out_message();
  check_col_user_status_change_out_message();
  check_bcast_cont_msg_message();
  check_ctrl_msg_to_trader_message();
  check_user_trd_mod_cxl_status_chg_out_message();
  check_update_localdb_header_message();
  check_update_localdb_trailer_message();
  check_asset_details();
  check_bcast_asset_mstr_chg_message();
  check_box_sign_on_request_out_message();
  check_box_sign_off_message();
  check_secure_box_registration_re_message();
  check_bcast_failover_cont_msg_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
