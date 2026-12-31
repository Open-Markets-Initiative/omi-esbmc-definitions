// koscom/mdcsrealtime/indexproduct2/Koscom_MdcsRealtime_IndexProduct2_v1_39.c
/*
 * Koscom Co., Ltd. MDCS Realtime Index Product 2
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

/* ---- Polling Data Message: 5 bytes ------------------------------------------- */

/* Polling data transmitted at one-minute intervals on every market data feed. Carries Current Time as a heartbeat. */
typedef struct {
  uint8_t current_time[4];  /* bytes 0 to 3 */
  uint8_t end_keyword;      /* byte 4 */
} PollingDataMessage;

/* any Polling Data Message at all: every byte one the checker chooses */
static void any_polling_data_message(PollingDataMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->current_time[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Polling Data Message to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_polling_data_message(const PollingDataMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->current_time[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Polling Data Message off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_polling_data_message(PollingDataMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->current_time[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Polling Data Message lies on the wire at its own offset */
static void lies_polling_data_message(const PollingDataMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->current_time[i]); }
  assert(wire[at + 4] == record->end_keyword);
}

/* what was read of Polling Data Message is what was written, byte for byte */
static void equal_polling_data_message(const PollingDataMessage *read, const PollingDataMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->current_time[i] == written->current_time[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Polling Data Message: written and read back, then read and written back */
static void check_polling_data_message(void) {
  PollingDataMessage sent;
  PollingDataMessage got;
  uint8_t wire[5];
  uint8_t again[5];

  any_polling_data_message(&sent);
  assert(encode_polling_data_message(&sent, wire, 0) == 5);
  lies_polling_data_message(&sent, wire, 0);
  assert(decode_polling_data_message(&got, wire, 0) == 5);
  equal_polling_data_message(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_polling_data_message(&got, wire, 0) == 5);
  assert(encode_polling_data_message(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Krx Index Message: 72 bytes --------------------------------------------- */

/* Krx Index real-time message. Reports current index value, change against previous day, accumulated trading volume, and accumulated trading value for one index. The Index ID field identifies which index group (KRX Index Group 1/2/3, Sector A/B, Gold Spot, or Equity Derivatives) this record belongs to. */
typedef struct {
  uint8_t index_id[6];                                 /* bytes 0 to 5 */
  uint8_t isin_code[12];                               /* bytes 6 to 17 */
  uint8_t calculation_time[6];                         /* bytes 18 to 23 */
  uint8_t index[9];                                    /* bytes 24 to 32 */
  uint8_t index_change_sign_against_the_previous_day;  /* byte 33 */
  uint8_t index_change_against_the_previous_day[9];    /* bytes 34 to 42 */
  uint8_t accumulated_trading_volume[12];              /* bytes 43 to 54 */
  uint8_t accumulated_trading_value[12];               /* bytes 55 to 66 */
  uint8_t filler_4[4];                                 /* bytes 67 to 70 */
  uint8_t end_keyword;                                 /* byte 71 */
} KrxIndexMessage;

/* any Krx Index Message at all: every byte one the checker chooses */
static void any_krx_index_message(KrxIndexMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->calculation_time[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->index[i] = arbitrary(); }
  record->index_change_sign_against_the_previous_day = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->index_change_against_the_previous_day[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->accumulated_trading_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->accumulated_trading_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Krx Index Message to the wire: 72 bytes from at, returning where the next byte goes */
static size_t encode_krx_index_message(const KrxIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin_code[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->calculation_time[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index[i]; }
  wire[at++] = record->index_change_sign_against_the_previous_day;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index_change_against_the_previous_day[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->accumulated_trading_volume[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->accumulated_trading_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Krx Index Message off the wire: 72 bytes from at, returning where the next byte lies */
static size_t decode_krx_index_message(KrxIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->calculation_time[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->index[i] = wire[at++]; }
  record->index_change_sign_against_the_previous_day = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->index_change_against_the_previous_day[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->accumulated_trading_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->accumulated_trading_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Krx Index Message lies on the wire at its own offset */
static void lies_krx_index_message(const KrxIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 6 + i] == record->isin_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->calculation_time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 24 + i] == record->index[i]); }
  assert(wire[at + 33] == record->index_change_sign_against_the_previous_day);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 34 + i] == record->index_change_against_the_previous_day[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 43 + i] == record->accumulated_trading_volume[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 55 + i] == record->accumulated_trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 67 + i] == record->filler_4[i]); }
  assert(wire[at + 71] == record->end_keyword);
}

/* what was read of Krx Index Message is what was written, byte for byte */
static void equal_krx_index_message(const KrxIndexMessage *read, const KrxIndexMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin_code[i] == written->isin_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->calculation_time[i] == written->calculation_time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->index[i] == written->index[i]); }
  assert(read->index_change_sign_against_the_previous_day == written->index_change_sign_against_the_previous_day);
  for (size_t i = 0; i < 9; i++) { assert(read->index_change_against_the_previous_day[i] == written->index_change_against_the_previous_day[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->accumulated_trading_volume[i] == written->accumulated_trading_volume[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->accumulated_trading_value[i] == written->accumulated_trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Krx Index Message: written and read back, then read and written back */
static void check_krx_index_message(void) {
  KrxIndexMessage sent;
  KrxIndexMessage got;
  uint8_t wire[72];
  uint8_t again[72];

  any_krx_index_message(&sent);
  assert(encode_krx_index_message(&sent, wire, 0) == 72);
  lies_krx_index_message(&sent, wire, 0);
  assert(decode_krx_index_message(&got, wire, 0) == 72);
  equal_krx_index_message(&got, &sent);

  for (size_t i = 0; i < 72; i++) { wire[i] = arbitrary(); }
  assert(decode_krx_index_message(&got, wire, 0) == 72);
  assert(encode_krx_index_message(&got, again, 0) == 72);
  for (size_t i = 0; i < 72; i++) { assert(again[i] == wire[i]); }
}

/* ---- Krx Estimated Index Message: 72 bytes ----------------------------------- */

/* Krx Estimated Index real-time message. Reports the estimated index value during the pre-opening simultaneous-trading window or during regular session estimation. Identical field layout to the Krx Index Message. */
typedef struct {
  uint8_t index_id[6];                                 /* bytes 0 to 5 */
  uint8_t isin_code[12];                               /* bytes 6 to 17 */
  uint8_t calculation_time[6];                         /* bytes 18 to 23 */
  uint8_t index[9];                                    /* bytes 24 to 32 */
  uint8_t index_change_sign_against_the_previous_day;  /* byte 33 */
  uint8_t index_change_against_the_previous_day[9];    /* bytes 34 to 42 */
  uint8_t accumulated_trading_volume[12];              /* bytes 43 to 54 */
  uint8_t accumulated_trading_value[12];               /* bytes 55 to 66 */
  uint8_t filler_4[4];                                 /* bytes 67 to 70 */
  uint8_t end_keyword;                                 /* byte 71 */
} KrxEstimatedIndexMessage;

/* any Krx Estimated Index Message at all: every byte one the checker chooses */
static void any_krx_estimated_index_message(KrxEstimatedIndexMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->calculation_time[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->index[i] = arbitrary(); }
  record->index_change_sign_against_the_previous_day = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->index_change_against_the_previous_day[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->accumulated_trading_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->accumulated_trading_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Krx Estimated Index Message to the wire: 72 bytes from at, returning where the next byte goes */
static size_t encode_krx_estimated_index_message(const KrxEstimatedIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin_code[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->calculation_time[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index[i]; }
  wire[at++] = record->index_change_sign_against_the_previous_day;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index_change_against_the_previous_day[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->accumulated_trading_volume[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->accumulated_trading_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Krx Estimated Index Message off the wire: 72 bytes from at, returning where the next byte lies */
static size_t decode_krx_estimated_index_message(KrxEstimatedIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->calculation_time[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->index[i] = wire[at++]; }
  record->index_change_sign_against_the_previous_day = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->index_change_against_the_previous_day[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->accumulated_trading_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->accumulated_trading_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Krx Estimated Index Message lies on the wire at its own offset */
static void lies_krx_estimated_index_message(const KrxEstimatedIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 6 + i] == record->isin_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->calculation_time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 24 + i] == record->index[i]); }
  assert(wire[at + 33] == record->index_change_sign_against_the_previous_day);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 34 + i] == record->index_change_against_the_previous_day[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 43 + i] == record->accumulated_trading_volume[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 55 + i] == record->accumulated_trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 67 + i] == record->filler_4[i]); }
  assert(wire[at + 71] == record->end_keyword);
}

/* what was read of Krx Estimated Index Message is what was written, byte for byte */
static void equal_krx_estimated_index_message(const KrxEstimatedIndexMessage *read, const KrxEstimatedIndexMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin_code[i] == written->isin_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->calculation_time[i] == written->calculation_time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->index[i] == written->index[i]); }
  assert(read->index_change_sign_against_the_previous_day == written->index_change_sign_against_the_previous_day);
  for (size_t i = 0; i < 9; i++) { assert(read->index_change_against_the_previous_day[i] == written->index_change_against_the_previous_day[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->accumulated_trading_volume[i] == written->accumulated_trading_volume[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->accumulated_trading_value[i] == written->accumulated_trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Krx Estimated Index Message: written and read back, then read and written back */
static void check_krx_estimated_index_message(void) {
  KrxEstimatedIndexMessage sent;
  KrxEstimatedIndexMessage got;
  uint8_t wire[72];
  uint8_t again[72];

  any_krx_estimated_index_message(&sent);
  assert(encode_krx_estimated_index_message(&sent, wire, 0) == 72);
  lies_krx_estimated_index_message(&sent, wire, 0);
  assert(decode_krx_estimated_index_message(&got, wire, 0) == 72);
  equal_krx_estimated_index_message(&got, &sent);

  for (size_t i = 0; i < 72; i++) { wire[i] = arbitrary(); }
  assert(decode_krx_estimated_index_message(&got, wire, 0) == 72);
  assert(encode_krx_estimated_index_message(&got, again, 0) == 72);
  for (size_t i = 0; i < 72; i++) { assert(again[i] == wire[i]); }
}

/* ---- Global Index Message: 59 bytes ------------------------------------------ */

/* Global Index real-time message. Reports the current value of a foreign index referenced by KRX (e.g. Korea-Taiwan IT Premier, Korea-China Index) in the index's native currency. */
typedef struct {
  uint8_t index_id[6];                                 /* bytes 0 to 5 */
  uint8_t isin_code[12];                               /* bytes 6 to 17 */
  uint8_t business_date[8];                            /* bytes 18 to 25 */
  uint8_t calculation_time[6];                         /* bytes 26 to 31 */
  uint8_t index[9];                                    /* bytes 32 to 40 */
  uint8_t index_change_sign_against_the_previous_day;  /* byte 41 */
  uint8_t index_change_against_the_previous_day[9];    /* bytes 42 to 50 */
  uint8_t currency_code[3];                            /* bytes 51 to 53 */
  uint8_t filler_4[4];                                 /* bytes 54 to 57 */
  uint8_t end_keyword;                                 /* byte 58 */
} GlobalIndexMessage;

/* any Global Index Message at all: every byte one the checker chooses */
static void any_global_index_message(GlobalIndexMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->business_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->calculation_time[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->index[i] = arbitrary(); }
  record->index_change_sign_against_the_previous_day = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->index_change_against_the_previous_day[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Global Index Message to the wire: 59 bytes from at, returning where the next byte goes */
static size_t encode_global_index_message(const GlobalIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->business_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->calculation_time[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index[i]; }
  wire[at++] = record->index_change_sign_against_the_previous_day;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index_change_against_the_previous_day[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Global Index Message off the wire: 59 bytes from at, returning where the next byte lies */
static size_t decode_global_index_message(GlobalIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->business_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->calculation_time[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->index[i] = wire[at++]; }
  record->index_change_sign_against_the_previous_day = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->index_change_against_the_previous_day[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Global Index Message lies on the wire at its own offset */
static void lies_global_index_message(const GlobalIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 6 + i] == record->isin_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->business_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 26 + i] == record->calculation_time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 32 + i] == record->index[i]); }
  assert(wire[at + 41] == record->index_change_sign_against_the_previous_day);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 42 + i] == record->index_change_against_the_previous_day[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 51 + i] == record->currency_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 54 + i] == record->filler_4[i]); }
  assert(wire[at + 58] == record->end_keyword);
}

/* what was read of Global Index Message is what was written, byte for byte */
static void equal_global_index_message(const GlobalIndexMessage *read, const GlobalIndexMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin_code[i] == written->isin_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->business_date[i] == written->business_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->calculation_time[i] == written->calculation_time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->index[i] == written->index[i]); }
  assert(read->index_change_sign_against_the_previous_day == written->index_change_sign_against_the_previous_day);
  for (size_t i = 0; i < 9; i++) { assert(read->index_change_against_the_previous_day[i] == written->index_change_against_the_previous_day[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency_code[i] == written->currency_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Global Index Message: written and read back, then read and written back */
static void check_global_index_message(void) {
  GlobalIndexMessage sent;
  GlobalIndexMessage got;
  uint8_t wire[59];
  uint8_t again[59];

  any_global_index_message(&sent);
  assert(encode_global_index_message(&sent, wire, 0) == 59);
  lies_global_index_message(&sent, wire, 0);
  assert(decode_global_index_message(&got, wire, 0) == 59);
  equal_global_index_message(&got, &sent);

  for (size_t i = 0; i < 59; i++) { wire[i] = arbitrary(); }
  assert(decode_global_index_message(&got, wire, 0) == 59);
  assert(encode_global_index_message(&got, again, 0) == 59);
  for (size_t i = 0; i < 59; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bond Prime Index Message: 177 bytes ------------------------------------- */

/* Bond Prime Index intraday calculation. Reports clean and total-earnings index values plus their weighted variants and average duration / convexity / yield for one Group Code and Maturity Code pair. */
typedef struct {
  uint8_t calculating_date[8];                                         /* bytes 0 to 7 */
  uint8_t calculating_time[8];                                         /* bytes 8 to 15 */
  uint8_t group_code[5];                                               /* bytes 16 to 20 */
  uint8_t maturity_code[3];                                            /* bytes 21 to 23 */
  uint8_t clean_price_index_krx[16];                                   /* bytes 24 to 39 */
  uint8_t total_earnings_index[16];                                    /* bytes 40 to 55 */
  uint8_t clean_price_index_weight[16];                                /* bytes 56 to 71 */
  uint8_t total_earnings_index_weight[16];                             /* bytes 72 to 87 */
  uint8_t weight_of_clean_index_value_for_integrity_index_weight[16];  /* bytes 88 to 103 */
  uint8_t weight_of_sum_index_value_for_integrity_index_weight[16];    /* bytes 104 to 119 */
  uint8_t average_duration[16];                                        /* bytes 120 to 135 */
  uint8_t average_convexity[16];                                       /* bytes 136 to 151 */
  uint8_t average_yld[16];                                             /* bytes 152 to 167 */
  uint8_t transmission_time[8];                                        /* bytes 168 to 175 */
  uint8_t end_keyword;                                                 /* byte 176 */
} BondPrimeIndexMessage;

/* any Bond Prime Index Message at all: every byte one the checker chooses */
static void any_bond_prime_index_message(BondPrimeIndexMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->calculating_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->calculating_time[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->group_code[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->maturity_code[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->clean_price_index_krx[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->total_earnings_index[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->clean_price_index_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->total_earnings_index_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->weight_of_clean_index_value_for_integrity_index_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->weight_of_sum_index_value_for_integrity_index_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_duration[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_convexity[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_yld[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transmission_time[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Bond Prime Index Message to the wire: 177 bytes from at, returning where the next byte goes */
static size_t encode_bond_prime_index_message(const BondPrimeIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->calculating_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->calculating_time[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->group_code[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->maturity_code[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->clean_price_index_krx[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->total_earnings_index[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->clean_price_index_weight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->total_earnings_index_weight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->weight_of_clean_index_value_for_integrity_index_weight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->weight_of_sum_index_value_for_integrity_index_weight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_duration[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_convexity[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_yld[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transmission_time[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Bond Prime Index Message off the wire: 177 bytes from at, returning where the next byte lies */
static size_t decode_bond_prime_index_message(BondPrimeIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->calculating_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->calculating_time[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->group_code[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->maturity_code[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->clean_price_index_krx[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->total_earnings_index[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->clean_price_index_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->total_earnings_index_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->weight_of_clean_index_value_for_integrity_index_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->weight_of_sum_index_value_for_integrity_index_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_duration[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_convexity[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_yld[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transmission_time[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Bond Prime Index Message lies on the wire at its own offset */
static void lies_bond_prime_index_message(const BondPrimeIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->calculating_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->calculating_time[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 16 + i] == record->group_code[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 21 + i] == record->maturity_code[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 24 + i] == record->clean_price_index_krx[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 40 + i] == record->total_earnings_index[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 56 + i] == record->clean_price_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 72 + i] == record->total_earnings_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 88 + i] == record->weight_of_clean_index_value_for_integrity_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 104 + i] == record->weight_of_sum_index_value_for_integrity_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 120 + i] == record->average_duration[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 136 + i] == record->average_convexity[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 152 + i] == record->average_yld[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 168 + i] == record->transmission_time[i]); }
  assert(wire[at + 176] == record->end_keyword);
}

/* what was read of Bond Prime Index Message is what was written, byte for byte */
static void equal_bond_prime_index_message(const BondPrimeIndexMessage *read, const BondPrimeIndexMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->calculating_date[i] == written->calculating_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->calculating_time[i] == written->calculating_time[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->group_code[i] == written->group_code[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->maturity_code[i] == written->maturity_code[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->clean_price_index_krx[i] == written->clean_price_index_krx[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->total_earnings_index[i] == written->total_earnings_index[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->clean_price_index_weight[i] == written->clean_price_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->total_earnings_index_weight[i] == written->total_earnings_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->weight_of_clean_index_value_for_integrity_index_weight[i] == written->weight_of_clean_index_value_for_integrity_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->weight_of_sum_index_value_for_integrity_index_weight[i] == written->weight_of_sum_index_value_for_integrity_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_duration[i] == written->average_duration[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_convexity[i] == written->average_convexity[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_yld[i] == written->average_yld[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transmission_time[i] == written->transmission_time[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Bond Prime Index Message: written and read back, then read and written back */
static void check_bond_prime_index_message(void) {
  BondPrimeIndexMessage sent;
  BondPrimeIndexMessage got;
  uint8_t wire[177];
  uint8_t again[177];

  any_bond_prime_index_message(&sent);
  assert(encode_bond_prime_index_message(&sent, wire, 0) == 177);
  lies_bond_prime_index_message(&sent, wire, 0);
  assert(decode_bond_prime_index_message(&got, wire, 0) == 177);
  equal_bond_prime_index_message(&got, &sent);

  for (size_t i = 0; i < 177; i++) { wire[i] = arbitrary(); }
  assert(decode_bond_prime_index_message(&got, wire, 0) == 177);
  assert(encode_bond_prime_index_message(&got, again, 0) == 177);
  for (size_t i = 0; i < 177; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bond Ktb Index Message: 114 bytes --------------------------------------- */

/* Bond KTB Index intraday calculation. Reports total profit, clean price, market price, call and zero re-investment indices, futures basis price, duration, convexity, and YTM for one KTB-based Bond Index ID. */
typedef struct {
  uint8_t bond_index_id[6];                  /* bytes 0 to 5 */
  uint8_t base_date[8];                      /* bytes 6 to 13 */
  uint8_t base_time[6];                      /* bytes 14 to 19 */
  uint8_t total_profit_index[11];            /* bytes 20 to 30 */
  uint8_t clean_price_index_ktb[11];         /* bytes 31 to 41 */
  uint8_t market_price_index_ktb[11];        /* bytes 42 to 52 */
  uint8_t call_re_investment_index_ktb[11];  /* bytes 53 to 63 */
  uint8_t zero_re_investment_index_ktb[11];  /* bytes 64 to 74 */
  uint8_t futures_basis_price[10];           /* bytes 75 to 84 */
  uint8_t duration[7];                       /* bytes 85 to 91 */
  uint8_t convexity[7];                      /* bytes 92 to 98 */
  uint8_t average_ytm[7];                    /* bytes 99 to 105 */
  uint8_t average_forward_ytm[7];            /* bytes 106 to 112 */
  uint8_t end_keyword;                       /* byte 113 */
} BondKtbIndexMessage;

/* any Bond Ktb Index Message at all: every byte one the checker chooses */
static void any_bond_ktb_index_message(BondKtbIndexMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->bond_index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->base_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->base_time[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->total_profit_index[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->clean_price_index_ktb[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->market_price_index_ktb[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->call_re_investment_index_ktb[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->zero_re_investment_index_ktb[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->futures_basis_price[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->duration[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->convexity[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->average_ytm[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->average_forward_ytm[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Bond Ktb Index Message to the wire: 114 bytes from at, returning where the next byte goes */
static size_t encode_bond_ktb_index_message(const BondKtbIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->bond_index_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->base_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->base_time[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->total_profit_index[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->clean_price_index_ktb[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->market_price_index_ktb[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->call_re_investment_index_ktb[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->zero_re_investment_index_ktb[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->futures_basis_price[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->duration[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->convexity[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->average_ytm[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->average_forward_ytm[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Bond Ktb Index Message off the wire: 114 bytes from at, returning where the next byte lies */
static size_t decode_bond_ktb_index_message(BondKtbIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->bond_index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->base_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->base_time[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->total_profit_index[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->clean_price_index_ktb[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->market_price_index_ktb[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->call_re_investment_index_ktb[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->zero_re_investment_index_ktb[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->futures_basis_price[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->duration[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->convexity[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->average_ytm[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->average_forward_ytm[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Bond Ktb Index Message lies on the wire at its own offset */
static void lies_bond_ktb_index_message(const BondKtbIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->bond_index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 6 + i] == record->base_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 14 + i] == record->base_time[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 20 + i] == record->total_profit_index[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 31 + i] == record->clean_price_index_ktb[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 42 + i] == record->market_price_index_ktb[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 53 + i] == record->call_re_investment_index_ktb[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 64 + i] == record->zero_re_investment_index_ktb[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 75 + i] == record->futures_basis_price[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 85 + i] == record->duration[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 92 + i] == record->convexity[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 99 + i] == record->average_ytm[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 106 + i] == record->average_forward_ytm[i]); }
  assert(wire[at + 113] == record->end_keyword);
}

/* what was read of Bond Ktb Index Message is what was written, byte for byte */
static void equal_bond_ktb_index_message(const BondKtbIndexMessage *read, const BondKtbIndexMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->bond_index_id[i] == written->bond_index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->base_date[i] == written->base_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->base_time[i] == written->base_time[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->total_profit_index[i] == written->total_profit_index[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->clean_price_index_ktb[i] == written->clean_price_index_ktb[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->market_price_index_ktb[i] == written->market_price_index_ktb[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->call_re_investment_index_ktb[i] == written->call_re_investment_index_ktb[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->zero_re_investment_index_ktb[i] == written->zero_re_investment_index_ktb[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->futures_basis_price[i] == written->futures_basis_price[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->duration[i] == written->duration[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->convexity[i] == written->convexity[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->average_ytm[i] == written->average_ytm[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->average_forward_ytm[i] == written->average_forward_ytm[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Bond Ktb Index Message: written and read back, then read and written back */
static void check_bond_ktb_index_message(void) {
  BondKtbIndexMessage sent;
  BondKtbIndexMessage got;
  uint8_t wire[114];
  uint8_t again[114];

  any_bond_ktb_index_message(&sent);
  assert(encode_bond_ktb_index_message(&sent, wire, 0) == 114);
  lies_bond_ktb_index_message(&sent, wire, 0);
  assert(decode_bond_ktb_index_message(&got, wire, 0) == 114);
  equal_bond_ktb_index_message(&got, &sent);

  for (size_t i = 0; i < 114; i++) { wire[i] = arbitrary(); }
  assert(decode_bond_ktb_index_message(&got, wire, 0) == 114);
  assert(encode_bond_ktb_index_message(&got, again, 0) == 114);
  for (size_t i = 0; i < 114; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bond Ktb Index Term Structure Message: 61 bytes ------------------------- */

/* Bond KTB Index TermStructure. One record per ISIN constituent of a KTB Index showing its basis price, clean price, YTM, and the Index Constituent flag. */
typedef struct {
  uint8_t bond_index_id[6];   /* bytes 0 to 5 */
  uint8_t base_date[8];       /* bytes 6 to 13 */
  uint8_t base_time[6];       /* bytes 14 to 19 */
  uint8_t isin_code[12];      /* bytes 20 to 31 */
  uint8_t basis_price[10];    /* bytes 32 to 41 */
  uint8_t clean_price[10];    /* bytes 42 to 51 */
  uint8_t average_ytm[7];     /* bytes 52 to 58 */
  uint8_t index_constituent;  /* byte 59 */
  uint8_t end_keyword;        /* byte 60 */
} BondKtbIndexTermStructureMessage;

/* any Bond Ktb Index Term Structure Message at all: every byte one the checker chooses */
static void any_bond_ktb_index_term_structure_message(BondKtbIndexTermStructureMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->bond_index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->base_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->base_time[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->basis_price[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->clean_price[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->average_ytm[i] = arbitrary(); }
  record->index_constituent = arbitrary();
  record->end_keyword = arbitrary();
}

/* Bond Ktb Index Term Structure Message to the wire: 61 bytes from at, returning where the next byte goes */
static size_t encode_bond_ktb_index_term_structure_message(const BondKtbIndexTermStructureMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->bond_index_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->base_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->base_time[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin_code[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->basis_price[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->clean_price[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->average_ytm[i]; }
  wire[at++] = record->index_constituent;
  wire[at++] = record->end_keyword;

  return at;
}

/* Bond Ktb Index Term Structure Message off the wire: 61 bytes from at, returning where the next byte lies */
static size_t decode_bond_ktb_index_term_structure_message(BondKtbIndexTermStructureMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->bond_index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->base_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->base_time[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->basis_price[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->clean_price[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->average_ytm[i] = wire[at++]; }
  record->index_constituent = wire[at++];
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Bond Ktb Index Term Structure Message lies on the wire at its own offset */
static void lies_bond_ktb_index_term_structure_message(const BondKtbIndexTermStructureMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->bond_index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 6 + i] == record->base_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 14 + i] == record->base_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 20 + i] == record->isin_code[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 32 + i] == record->basis_price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 42 + i] == record->clean_price[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 52 + i] == record->average_ytm[i]); }
  assert(wire[at + 59] == record->index_constituent);
  assert(wire[at + 60] == record->end_keyword);
}

/* what was read of Bond Ktb Index Term Structure Message is what was written, byte for byte */
static void equal_bond_ktb_index_term_structure_message(const BondKtbIndexTermStructureMessage *read, const BondKtbIndexTermStructureMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->bond_index_id[i] == written->bond_index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->base_date[i] == written->base_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->base_time[i] == written->base_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin_code[i] == written->isin_code[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->basis_price[i] == written->basis_price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->clean_price[i] == written->clean_price[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->average_ytm[i] == written->average_ytm[i]); }
  assert(read->index_constituent == written->index_constituent);
  assert(read->end_keyword == written->end_keyword);
}

/* Bond Ktb Index Term Structure Message: written and read back, then read and written back */
static void check_bond_ktb_index_term_structure_message(void) {
  BondKtbIndexTermStructureMessage sent;
  BondKtbIndexTermStructureMessage got;
  uint8_t wire[61];
  uint8_t again[61];

  any_bond_ktb_index_term_structure_message(&sent);
  assert(encode_bond_ktb_index_term_structure_message(&sent, wire, 0) == 61);
  lies_bond_ktb_index_term_structure_message(&sent, wire, 0);
  assert(decode_bond_ktb_index_term_structure_message(&got, wire, 0) == 61);
  equal_bond_ktb_index_term_structure_message(&got, &sent);

  for (size_t i = 0; i < 61; i++) { wire[i] = arbitrary(); }
  assert(decode_bond_ktb_index_term_structure_message(&got, wire, 0) == 61);
  assert(encode_bond_ktb_index_term_structure_message(&got, again, 0) == 61);
  for (size_t i = 0; i < 61; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bond Index Krx Message: 518 bytes --------------------------------------- */

/* KRX Aggregate Bond Index (AA- or higher) end-of-day index data. Reports clean-price, total-earnings, market-price, and re-investment indices, their weighted variants, integrity-index weights, average duration, convexity, yield, coupon, remaining maturity, spread, market capitalization, and accumulated cash flows for one Bond Index ID. */
typedef struct {
  uint8_t message_sequence_number[8];                                               /* bytes 0 to 7 */
  uint8_t calculating_date[8];                                                      /* bytes 8 to 15 */
  uint8_t index_id[6];                                                              /* bytes 16 to 21 */
  uint8_t clean_price_index_krx[16];                                                /* bytes 22 to 37 */
  uint8_t total_earnings_index[16];                                                 /* bytes 38 to 53 */
  uint8_t market_price_index_krx[16];                                               /* bytes 54 to 69 */
  uint8_t zero_re_investment_index_krx[16];                                         /* bytes 70 to 85 */
  uint8_t call_re_investment_index_krx[16];                                         /* bytes 86 to 101 */
  uint8_t clean_price_index_weight[16];                                             /* bytes 102 to 117 */
  uint8_t total_earnings_index_weight[16];                                          /* bytes 118 to 133 */
  uint8_t market_price_index_weight[16];                                            /* bytes 134 to 149 */
  uint8_t zero_re_investment_index_weight[16];                                      /* bytes 150 to 165 */
  uint8_t call_re_investment_index_weight[16];                                      /* bytes 166 to 181 */
  uint8_t weight_of_clean_index_value_for_integrity_index_weight[16];               /* bytes 182 to 197 */
  uint8_t weight_of_sum_index_value_for_integrity_index_weight[16];                 /* bytes 198 to 213 */
  uint8_t weight_of_zero_re_investment_index_value_for_integrity_index_weight[16];  /* bytes 214 to 229 */
  uint8_t weight_of_call_re_investment_index_value_for_integrity_index_weight[16];  /* bytes 230 to 245 */
  uint8_t average_duration[16];                                                     /* bytes 246 to 261 */
  uint8_t average_convexity[16];                                                    /* bytes 262 to 277 */
  uint8_t average_yld[16];                                                          /* bytes 278 to 293 */
  uint8_t average_coupon_price[16];                                                 /* bytes 294 to 309 */
  uint8_t average_remaining_maturity_price[16];                                     /* bytes 310 to 325 */
  uint8_t average_current_yield[16];                                                /* bytes 326 to 341 */
  uint8_t average_spread_sign;                                                      /* byte 342 */
  uint8_t average_spread[16];                                                       /* bytes 343 to 358 */
  uint8_t index_number_of_securities[8];                                            /* bytes 359 to 366 */
  uint8_t issued_amount[20];                                                        /* bytes 367 to 386 */
  uint8_t issued_amount_weight[16];                                                 /* bytes 387 to 402 */
  uint8_t index_market_capitalization[20];                                          /* bytes 403 to 422 */
  uint8_t market_capitalization_weight[16];                                         /* bytes 423 to 438 */
  uint8_t accumulated_cash[26];                                                     /* bytes 439 to 464 */
  uint8_t cash_inflow[26];                                                          /* bytes 465 to 490 */
  uint8_t reinvest_call_cash[26];                                                   /* bytes 491 to 516 */
  uint8_t end_keyword;                                                              /* byte 517 */
} BondIndexKrxMessage;

/* any Bond Index Krx Message at all: every byte one the checker chooses */
static void any_bond_index_krx_message(BondIndexKrxMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->message_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->calculating_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->clean_price_index_krx[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->total_earnings_index[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->market_price_index_krx[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->zero_re_investment_index_krx[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->call_re_investment_index_krx[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->clean_price_index_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->total_earnings_index_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->market_price_index_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->zero_re_investment_index_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->call_re_investment_index_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->weight_of_clean_index_value_for_integrity_index_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->weight_of_sum_index_value_for_integrity_index_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->weight_of_zero_re_investment_index_value_for_integrity_index_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->weight_of_call_re_investment_index_value_for_integrity_index_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_duration[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_convexity[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_yld[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_coupon_price[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_remaining_maturity_price[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_current_yield[i] = arbitrary(); }
  record->average_spread_sign = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->average_spread[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->index_number_of_securities[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->issued_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->issued_amount_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->index_market_capitalization[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->market_capitalization_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 26; i++) { record->accumulated_cash[i] = arbitrary(); }
  for (size_t i = 0; i < 26; i++) { record->cash_inflow[i] = arbitrary(); }
  for (size_t i = 0; i < 26; i++) { record->reinvest_call_cash[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Bond Index Krx Message to the wire: 518 bytes from at, returning where the next byte goes */
static size_t encode_bond_index_krx_message(const BondIndexKrxMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->message_sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->calculating_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->clean_price_index_krx[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->total_earnings_index[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->market_price_index_krx[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->zero_re_investment_index_krx[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->call_re_investment_index_krx[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->clean_price_index_weight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->total_earnings_index_weight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->market_price_index_weight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->zero_re_investment_index_weight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->call_re_investment_index_weight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->weight_of_clean_index_value_for_integrity_index_weight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->weight_of_sum_index_value_for_integrity_index_weight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->weight_of_zero_re_investment_index_value_for_integrity_index_weight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->weight_of_call_re_investment_index_value_for_integrity_index_weight[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_duration[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_convexity[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_yld[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_coupon_price[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_remaining_maturity_price[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_current_yield[i]; }
  wire[at++] = record->average_spread_sign;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_spread[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->index_number_of_securities[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->issued_amount[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->issued_amount_weight[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->index_market_capitalization[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->market_capitalization_weight[i]; }
  for (size_t i = 0; i < 26; i++) { wire[at++] = record->accumulated_cash[i]; }
  for (size_t i = 0; i < 26; i++) { wire[at++] = record->cash_inflow[i]; }
  for (size_t i = 0; i < 26; i++) { wire[at++] = record->reinvest_call_cash[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Bond Index Krx Message off the wire: 518 bytes from at, returning where the next byte lies */
static size_t decode_bond_index_krx_message(BondIndexKrxMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->message_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->calculating_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->clean_price_index_krx[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->total_earnings_index[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->market_price_index_krx[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->zero_re_investment_index_krx[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->call_re_investment_index_krx[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->clean_price_index_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->total_earnings_index_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->market_price_index_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->zero_re_investment_index_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->call_re_investment_index_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->weight_of_clean_index_value_for_integrity_index_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->weight_of_sum_index_value_for_integrity_index_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->weight_of_zero_re_investment_index_value_for_integrity_index_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->weight_of_call_re_investment_index_value_for_integrity_index_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_duration[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_convexity[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_yld[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_coupon_price[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_remaining_maturity_price[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_current_yield[i] = wire[at++]; }
  record->average_spread_sign = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->average_spread[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->index_number_of_securities[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->issued_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->issued_amount_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->index_market_capitalization[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->market_capitalization_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 26; i++) { record->accumulated_cash[i] = wire[at++]; }
  for (size_t i = 0; i < 26; i++) { record->cash_inflow[i] = wire[at++]; }
  for (size_t i = 0; i < 26; i++) { record->reinvest_call_cash[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Bond Index Krx Message lies on the wire at its own offset */
static void lies_bond_index_krx_message(const BondIndexKrxMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->message_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->calculating_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 16 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 22 + i] == record->clean_price_index_krx[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 38 + i] == record->total_earnings_index[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 54 + i] == record->market_price_index_krx[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 70 + i] == record->zero_re_investment_index_krx[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 86 + i] == record->call_re_investment_index_krx[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 102 + i] == record->clean_price_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 118 + i] == record->total_earnings_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 134 + i] == record->market_price_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 150 + i] == record->zero_re_investment_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 166 + i] == record->call_re_investment_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 182 + i] == record->weight_of_clean_index_value_for_integrity_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 198 + i] == record->weight_of_sum_index_value_for_integrity_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 214 + i] == record->weight_of_zero_re_investment_index_value_for_integrity_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 230 + i] == record->weight_of_call_re_investment_index_value_for_integrity_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 246 + i] == record->average_duration[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 262 + i] == record->average_convexity[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 278 + i] == record->average_yld[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 294 + i] == record->average_coupon_price[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 310 + i] == record->average_remaining_maturity_price[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 326 + i] == record->average_current_yield[i]); }
  assert(wire[at + 342] == record->average_spread_sign);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 343 + i] == record->average_spread[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 359 + i] == record->index_number_of_securities[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 367 + i] == record->issued_amount[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 387 + i] == record->issued_amount_weight[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 403 + i] == record->index_market_capitalization[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 423 + i] == record->market_capitalization_weight[i]); }
  for (size_t i = 0; i < 26; i++) { assert(wire[at + 439 + i] == record->accumulated_cash[i]); }
  for (size_t i = 0; i < 26; i++) { assert(wire[at + 465 + i] == record->cash_inflow[i]); }
  for (size_t i = 0; i < 26; i++) { assert(wire[at + 491 + i] == record->reinvest_call_cash[i]); }
  assert(wire[at + 517] == record->end_keyword);
}

/* what was read of Bond Index Krx Message is what was written, byte for byte */
static void equal_bond_index_krx_message(const BondIndexKrxMessage *read, const BondIndexKrxMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->message_sequence_number[i] == written->message_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->calculating_date[i] == written->calculating_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->clean_price_index_krx[i] == written->clean_price_index_krx[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->total_earnings_index[i] == written->total_earnings_index[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->market_price_index_krx[i] == written->market_price_index_krx[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->zero_re_investment_index_krx[i] == written->zero_re_investment_index_krx[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->call_re_investment_index_krx[i] == written->call_re_investment_index_krx[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->clean_price_index_weight[i] == written->clean_price_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->total_earnings_index_weight[i] == written->total_earnings_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->market_price_index_weight[i] == written->market_price_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->zero_re_investment_index_weight[i] == written->zero_re_investment_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->call_re_investment_index_weight[i] == written->call_re_investment_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->weight_of_clean_index_value_for_integrity_index_weight[i] == written->weight_of_clean_index_value_for_integrity_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->weight_of_sum_index_value_for_integrity_index_weight[i] == written->weight_of_sum_index_value_for_integrity_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->weight_of_zero_re_investment_index_value_for_integrity_index_weight[i] == written->weight_of_zero_re_investment_index_value_for_integrity_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->weight_of_call_re_investment_index_value_for_integrity_index_weight[i] == written->weight_of_call_re_investment_index_value_for_integrity_index_weight[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_duration[i] == written->average_duration[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_convexity[i] == written->average_convexity[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_yld[i] == written->average_yld[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_coupon_price[i] == written->average_coupon_price[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_remaining_maturity_price[i] == written->average_remaining_maturity_price[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_current_yield[i] == written->average_current_yield[i]); }
  assert(read->average_spread_sign == written->average_spread_sign);
  for (size_t i = 0; i < 16; i++) { assert(read->average_spread[i] == written->average_spread[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->index_number_of_securities[i] == written->index_number_of_securities[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->issued_amount[i] == written->issued_amount[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->issued_amount_weight[i] == written->issued_amount_weight[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->index_market_capitalization[i] == written->index_market_capitalization[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->market_capitalization_weight[i] == written->market_capitalization_weight[i]); }
  for (size_t i = 0; i < 26; i++) { assert(read->accumulated_cash[i] == written->accumulated_cash[i]); }
  for (size_t i = 0; i < 26; i++) { assert(read->cash_inflow[i] == written->cash_inflow[i]); }
  for (size_t i = 0; i < 26; i++) { assert(read->reinvest_call_cash[i] == written->reinvest_call_cash[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Bond Index Krx Message: written and read back, then read and written back */
static void check_bond_index_krx_message(void) {
  BondIndexKrxMessage sent;
  BondIndexKrxMessage got;
  uint8_t wire[518];
  uint8_t again[518];

  any_bond_index_krx_message(&sent);
  assert(encode_bond_index_krx_message(&sent, wire, 0) == 518);
  lies_bond_index_krx_message(&sent, wire, 0);
  assert(decode_bond_index_krx_message(&got, wire, 0) == 518);
  equal_bond_index_krx_message(&got, &sent);

  for (size_t i = 0; i < 518; i++) { wire[i] = arbitrary(); }
  assert(decode_bond_index_krx_message(&got, wire, 0) == 518);
  assert(encode_bond_index_krx_message(&got, again, 0) == 518);
  for (size_t i = 0; i < 518; i++) { assert(again[i] == wire[i]); }
}

/* ---- Foreign Partnership Index 1 Message: 39 bytes --------------------------- */

/* Real-time value of an index in partnership with foreign institutions, group 1: Korea Taiwan IT Premier Index, S&P/KRX Carbon Efficient Capped and S&P/KRX ESG Dividend Opportunities Index. */
typedef struct {
  uint8_t index_id[6];              /* bytes 0 to 5 */
  uint8_t isin_code[12];            /* bytes 6 to 17 */
  uint8_t calculation_time[6];      /* bytes 18 to 23 */
  uint8_t index[9];                 /* bytes 24 to 32 */
  uint8_t closing_price_type_code;  /* byte 33 */
  uint8_t filler_4[4];              /* bytes 34 to 37 */
  uint8_t end_keyword;              /* byte 38 */
} ForeignPartnershipIndex1Message;

/* any Foreign Partnership Index 1 Message at all: every byte one the checker chooses */
static void any_foreign_partnership_index1_message(ForeignPartnershipIndex1Message *record) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->calculation_time[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->index[i] = arbitrary(); }
  record->closing_price_type_code = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Foreign Partnership Index 1 Message to the wire: 39 bytes from at, returning where the next byte goes */
static size_t encode_foreign_partnership_index1_message(const ForeignPartnershipIndex1Message *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin_code[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->calculation_time[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index[i]; }
  wire[at++] = record->closing_price_type_code;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Foreign Partnership Index 1 Message off the wire: 39 bytes from at, returning where the next byte lies */
static size_t decode_foreign_partnership_index1_message(ForeignPartnershipIndex1Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->calculation_time[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->index[i] = wire[at++]; }
  record->closing_price_type_code = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Foreign Partnership Index 1 Message lies on the wire at its own offset */
static void lies_foreign_partnership_index1_message(const ForeignPartnershipIndex1Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 6 + i] == record->isin_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->calculation_time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 24 + i] == record->index[i]); }
  assert(wire[at + 33] == record->closing_price_type_code);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->filler_4[i]); }
  assert(wire[at + 38] == record->end_keyword);
}

/* what was read of Foreign Partnership Index 1 Message is what was written, byte for byte */
static void equal_foreign_partnership_index1_message(const ForeignPartnershipIndex1Message *read, const ForeignPartnershipIndex1Message *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin_code[i] == written->isin_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->calculation_time[i] == written->calculation_time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->index[i] == written->index[i]); }
  assert(read->closing_price_type_code == written->closing_price_type_code);
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Foreign Partnership Index 1 Message: written and read back, then read and written back */
static void check_foreign_partnership_index1_message(void) {
  ForeignPartnershipIndex1Message sent;
  ForeignPartnershipIndex1Message got;
  uint8_t wire[39];
  uint8_t again[39];

  any_foreign_partnership_index1_message(&sent);
  assert(encode_foreign_partnership_index1_message(&sent, wire, 0) == 39);
  lies_foreign_partnership_index1_message(&sent, wire, 0);
  assert(decode_foreign_partnership_index1_message(&got, wire, 0) == 39);
  equal_foreign_partnership_index1_message(&got, &sent);

  for (size_t i = 0; i < 39; i++) { wire[i] = arbitrary(); }
  assert(decode_foreign_partnership_index1_message(&got, wire, 0) == 39);
  assert(encode_foreign_partnership_index1_message(&got, again, 0) == 39);
  for (size_t i = 0; i < 39; i++) { assert(again[i] == wire[i]); }
}

/* ---- Foreign Partnership Index 2 Message: 73 bytes --------------------------- */

/* Real-time value of an index in partnership with foreign institutions, group 2: the KRX CSI Korea China indices. */
typedef struct {
  uint8_t index_id[6];                                 /* bytes 0 to 5 */
  uint8_t isin_code[12];                               /* bytes 6 to 17 */
  uint8_t calculation_time[6];                         /* bytes 18 to 23 */
  uint8_t index[9];                                    /* bytes 24 to 32 */
  uint8_t index_change_sign_against_the_previous_day;  /* byte 33 */
  uint8_t index_change_against_the_previous_day[9];    /* bytes 34 to 42 */
  uint8_t accumulated_trading_volume[12];              /* bytes 43 to 54 */
  uint8_t accumulated_trading_value[12];               /* bytes 55 to 66 */
  uint8_t closing_price_type_code;                     /* byte 67 */
  uint8_t filler_4[4];                                 /* bytes 68 to 71 */
  uint8_t end_keyword;                                 /* byte 72 */
} ForeignPartnershipIndex2Message;

/* any Foreign Partnership Index 2 Message at all: every byte one the checker chooses */
static void any_foreign_partnership_index2_message(ForeignPartnershipIndex2Message *record) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->calculation_time[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->index[i] = arbitrary(); }
  record->index_change_sign_against_the_previous_day = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->index_change_against_the_previous_day[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->accumulated_trading_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->accumulated_trading_value[i] = arbitrary(); }
  record->closing_price_type_code = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Foreign Partnership Index 2 Message to the wire: 73 bytes from at, returning where the next byte goes */
static size_t encode_foreign_partnership_index2_message(const ForeignPartnershipIndex2Message *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin_code[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->calculation_time[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index[i]; }
  wire[at++] = record->index_change_sign_against_the_previous_day;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index_change_against_the_previous_day[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->accumulated_trading_volume[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->accumulated_trading_value[i]; }
  wire[at++] = record->closing_price_type_code;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Foreign Partnership Index 2 Message off the wire: 73 bytes from at, returning where the next byte lies */
static size_t decode_foreign_partnership_index2_message(ForeignPartnershipIndex2Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->calculation_time[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->index[i] = wire[at++]; }
  record->index_change_sign_against_the_previous_day = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->index_change_against_the_previous_day[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->accumulated_trading_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->accumulated_trading_value[i] = wire[at++]; }
  record->closing_price_type_code = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Foreign Partnership Index 2 Message lies on the wire at its own offset */
static void lies_foreign_partnership_index2_message(const ForeignPartnershipIndex2Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 6 + i] == record->isin_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->calculation_time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 24 + i] == record->index[i]); }
  assert(wire[at + 33] == record->index_change_sign_against_the_previous_day);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 34 + i] == record->index_change_against_the_previous_day[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 43 + i] == record->accumulated_trading_volume[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 55 + i] == record->accumulated_trading_value[i]); }
  assert(wire[at + 67] == record->closing_price_type_code);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 68 + i] == record->filler_4[i]); }
  assert(wire[at + 72] == record->end_keyword);
}

/* what was read of Foreign Partnership Index 2 Message is what was written, byte for byte */
static void equal_foreign_partnership_index2_message(const ForeignPartnershipIndex2Message *read, const ForeignPartnershipIndex2Message *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin_code[i] == written->isin_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->calculation_time[i] == written->calculation_time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->index[i] == written->index[i]); }
  assert(read->index_change_sign_against_the_previous_day == written->index_change_sign_against_the_previous_day);
  for (size_t i = 0; i < 9; i++) { assert(read->index_change_against_the_previous_day[i] == written->index_change_against_the_previous_day[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->accumulated_trading_volume[i] == written->accumulated_trading_volume[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->accumulated_trading_value[i] == written->accumulated_trading_value[i]); }
  assert(read->closing_price_type_code == written->closing_price_type_code);
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Foreign Partnership Index 2 Message: written and read back, then read and written back */
static void check_foreign_partnership_index2_message(void) {
  ForeignPartnershipIndex2Message sent;
  ForeignPartnershipIndex2Message got;
  uint8_t wire[73];
  uint8_t again[73];

  any_foreign_partnership_index2_message(&sent);
  assert(encode_foreign_partnership_index2_message(&sent, wire, 0) == 73);
  lies_foreign_partnership_index2_message(&sent, wire, 0);
  assert(decode_foreign_partnership_index2_message(&got, wire, 0) == 73);
  equal_foreign_partnership_index2_message(&got, &sent);

  for (size_t i = 0; i < 73; i++) { wire[i] = arbitrary(); }
  assert(decode_foreign_partnership_index2_message(&got, wire, 0) == 73);
  assert(encode_foreign_partnership_index2_message(&got, again, 0) == 73);
  for (size_t i = 0; i < 73; i++) { assert(again[i] == wire[i]); }
}

/* ---- Foreign Partnership Index 1 Holiday Message: 49 bytes ------------------- */

/* Value on a KRX holiday of an index in partnership with foreign institutions, group 1. Batch data sent at 8:30 on the next business day. */
typedef struct {
  uint8_t batch_date[8];            /* bytes 0 to 7 */
  uint8_t business_date[8];         /* bytes 8 to 15 */
  uint8_t index_id[6];              /* bytes 16 to 21 */
  uint8_t isin_code[12];            /* bytes 22 to 33 */
  uint8_t index[9];                 /* bytes 34 to 42 */
  uint8_t closing_price_type_code;  /* byte 43 */
  uint8_t filler_4[4];              /* bytes 44 to 47 */
  uint8_t end_keyword;              /* byte 48 */
} ForeignPartnershipIndex1HolidayMessage;

/* any Foreign Partnership Index 1 Holiday Message at all: every byte one the checker chooses */
static void any_foreign_partnership_index1_holiday_message(ForeignPartnershipIndex1HolidayMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->batch_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->business_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->index[i] = arbitrary(); }
  record->closing_price_type_code = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Foreign Partnership Index 1 Holiday Message to the wire: 49 bytes from at, returning where the next byte goes */
static size_t encode_foreign_partnership_index1_holiday_message(const ForeignPartnershipIndex1HolidayMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->batch_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->business_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin_code[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index[i]; }
  wire[at++] = record->closing_price_type_code;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Foreign Partnership Index 1 Holiday Message off the wire: 49 bytes from at, returning where the next byte lies */
static size_t decode_foreign_partnership_index1_holiday_message(ForeignPartnershipIndex1HolidayMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->batch_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->business_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin_code[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->index[i] = wire[at++]; }
  record->closing_price_type_code = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Foreign Partnership Index 1 Holiday Message lies on the wire at its own offset */
static void lies_foreign_partnership_index1_holiday_message(const ForeignPartnershipIndex1HolidayMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->batch_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->business_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 16 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 22 + i] == record->isin_code[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 34 + i] == record->index[i]); }
  assert(wire[at + 43] == record->closing_price_type_code);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->filler_4[i]); }
  assert(wire[at + 48] == record->end_keyword);
}

/* what was read of Foreign Partnership Index 1 Holiday Message is what was written, byte for byte */
static void equal_foreign_partnership_index1_holiday_message(const ForeignPartnershipIndex1HolidayMessage *read, const ForeignPartnershipIndex1HolidayMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->batch_date[i] == written->batch_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->business_date[i] == written->business_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin_code[i] == written->isin_code[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->index[i] == written->index[i]); }
  assert(read->closing_price_type_code == written->closing_price_type_code);
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Foreign Partnership Index 1 Holiday Message: written and read back, then read and written back */
static void check_foreign_partnership_index1_holiday_message(void) {
  ForeignPartnershipIndex1HolidayMessage sent;
  ForeignPartnershipIndex1HolidayMessage got;
  uint8_t wire[49];
  uint8_t again[49];

  any_foreign_partnership_index1_holiday_message(&sent);
  assert(encode_foreign_partnership_index1_holiday_message(&sent, wire, 0) == 49);
  lies_foreign_partnership_index1_holiday_message(&sent, wire, 0);
  assert(decode_foreign_partnership_index1_holiday_message(&got, wire, 0) == 49);
  equal_foreign_partnership_index1_holiday_message(&got, &sent);

  for (size_t i = 0; i < 49; i++) { wire[i] = arbitrary(); }
  assert(decode_foreign_partnership_index1_holiday_message(&got, wire, 0) == 49);
  assert(encode_foreign_partnership_index1_holiday_message(&got, again, 0) == 49);
  for (size_t i = 0; i < 49; i++) { assert(again[i] == wire[i]); }
}

/* ---- Krx Us Treasury Bond 10 Y Index Message: 151 bytes ---------------------- */

/* KRX U.S. Treasury Bond 10Y Index, end of day. Batch data sent at 19:00:00. */
typedef struct {
  uint8_t message_sequence_number_treasury[8];   /* bytes 0 to 7 */
  uint8_t calculating_date[8];                   /* bytes 8 to 15 */
  uint8_t index_id[6];                           /* bytes 16 to 21 */
  uint8_t total_earnings_index[16];              /* bytes 22 to 37 */
  uint8_t clean_price_index[16];                 /* bytes 38 to 53 */
  uint8_t market_price_index[16];                /* bytes 54 to 69 */
  uint8_t average_duration[16];                  /* bytes 70 to 85 */
  uint8_t average_convexity[16];                 /* bytes 86 to 101 */
  uint8_t average_yld[16];                       /* bytes 102 to 117 */
  uint8_t average_coupon_price[16];              /* bytes 118 to 133 */
  uint8_t average_remaining_maturity_price[16];  /* bytes 134 to 149 */
  uint8_t end_keyword;                           /* byte 150 */
} KrxUsTreasuryBond10YIndexMessage;

/* any Krx Us Treasury Bond 10 Y Index Message at all: every byte one the checker chooses */
static void any_krx_us_treasury_bond10_y_index_message(KrxUsTreasuryBond10YIndexMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->message_sequence_number_treasury[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->calculating_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->total_earnings_index[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->clean_price_index[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->market_price_index[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_duration[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_convexity[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_yld[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_coupon_price[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->average_remaining_maturity_price[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Krx Us Treasury Bond 10 Y Index Message to the wire: 151 bytes from at, returning where the next byte goes */
static size_t encode_krx_us_treasury_bond10_y_index_message(const KrxUsTreasuryBond10YIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->message_sequence_number_treasury[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->calculating_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->total_earnings_index[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->clean_price_index[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->market_price_index[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_duration[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_convexity[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_yld[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_coupon_price[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->average_remaining_maturity_price[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Krx Us Treasury Bond 10 Y Index Message off the wire: 151 bytes from at, returning where the next byte lies */
static size_t decode_krx_us_treasury_bond10_y_index_message(KrxUsTreasuryBond10YIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->message_sequence_number_treasury[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->calculating_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->total_earnings_index[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->clean_price_index[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->market_price_index[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_duration[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_convexity[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_yld[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_coupon_price[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->average_remaining_maturity_price[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Krx Us Treasury Bond 10 Y Index Message lies on the wire at its own offset */
static void lies_krx_us_treasury_bond10_y_index_message(const KrxUsTreasuryBond10YIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->message_sequence_number_treasury[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->calculating_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 16 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 22 + i] == record->total_earnings_index[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 38 + i] == record->clean_price_index[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 54 + i] == record->market_price_index[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 70 + i] == record->average_duration[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 86 + i] == record->average_convexity[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 102 + i] == record->average_yld[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 118 + i] == record->average_coupon_price[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 134 + i] == record->average_remaining_maturity_price[i]); }
  assert(wire[at + 150] == record->end_keyword);
}

/* what was read of Krx Us Treasury Bond 10 Y Index Message is what was written, byte for byte */
static void equal_krx_us_treasury_bond10_y_index_message(const KrxUsTreasuryBond10YIndexMessage *read, const KrxUsTreasuryBond10YIndexMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->message_sequence_number_treasury[i] == written->message_sequence_number_treasury[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->calculating_date[i] == written->calculating_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->total_earnings_index[i] == written->total_earnings_index[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->clean_price_index[i] == written->clean_price_index[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->market_price_index[i] == written->market_price_index[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_duration[i] == written->average_duration[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_convexity[i] == written->average_convexity[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_yld[i] == written->average_yld[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_coupon_price[i] == written->average_coupon_price[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->average_remaining_maturity_price[i] == written->average_remaining_maturity_price[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Krx Us Treasury Bond 10 Y Index Message: written and read back, then read and written back */
static void check_krx_us_treasury_bond10_y_index_message(void) {
  KrxUsTreasuryBond10YIndexMessage sent;
  KrxUsTreasuryBond10YIndexMessage got;
  uint8_t wire[151];
  uint8_t again[151];

  any_krx_us_treasury_bond10_y_index_message(&sent);
  assert(encode_krx_us_treasury_bond10_y_index_message(&sent, wire, 0) == 151);
  lies_krx_us_treasury_bond10_y_index_message(&sent, wire, 0);
  assert(decode_krx_us_treasury_bond10_y_index_message(&got, wire, 0) == 151);
  equal_krx_us_treasury_bond10_y_index_message(&got, &sent);

  for (size_t i = 0; i < 151; i++) { wire[i] = arbitrary(); }
  assert(decode_krx_us_treasury_bond10_y_index_message(&got, wire, 0) == 151);
  assert(encode_krx_us_treasury_bond10_y_index_message(&got, again, 0) == 151);
  for (size_t i = 0; i < 151; i++) { assert(again[i] == wire[i]); }
}

/* ---- Krx Us Treasury Bond 10 Y Index Constituent Message: 685 bytes ---------- */

/* A constituent of the KRX U.S. Treasury Bond 10Y Index, end of day: the issue, and its valuation on the valuation base date and on the one before. Batch data sent at 19:00:00. */
typedef struct {
  uint8_t sequence_number[11];                     /* bytes 0 to 10 */
  uint8_t date[8];                                 /* bytes 11 to 18 */
  uint8_t index_code[12];                          /* bytes 19 to 30 */
  uint8_t index_id[6];                             /* bytes 31 to 36 */
  uint8_t index_name[80];                          /* bytes 37 to 116 */
  uint8_t index_name_in_en[80];                    /* bytes 117 to 196 */
  uint8_t issue_isin[12];                          /* bytes 197 to 208 */
  uint8_t issue_name[40];                          /* bytes 209 to 248 */
  uint8_t issuer_name[80];                         /* bytes 249 to 328 */
  uint8_t issue_date[8];                           /* bytes 329 to 336 */
  uint8_t maturity_date[8];                        /* bytes 337 to 344 */
  uint8_t remaining_expiration[22];                /* bytes 345 to 366 */
  uint8_t face_yield[14];                          /* bytes 367 to 380 */
  uint8_t interest_calculation_cycle[4];           /* bytes 381 to 384 */
  uint8_t currency_code[3];                        /* bytes 385 to 387 */
  uint8_t credit_grade[4];                         /* bytes 388 to 391 */
  uint8_t sector_class[8];                         /* bytes 392 to 399 */
  uint8_t valuation_base_date[8];                  /* bytes 400 to 407 */
  uint8_t today_clean_price[16];                   /* bytes 408 to 423 */
  uint8_t today_price[16];                         /* bytes 424 to 439 */
  uint8_t today_weight[13];                        /* bytes 440 to 452 */
  uint8_t today_ytm_market_value[13];              /* bytes 453 to 465 */
  uint8_t today_bond_accrued_interest[16];         /* bytes 466 to 481 */
  uint8_t today_occurrence_cash[26];               /* bytes 482 to 507 */
  uint8_t today_duration[17];                      /* bytes 508 to 524 */
  uint8_t today_convexity[17];                     /* bytes 525 to 541 */
  uint8_t last_valuation_base_date[8];             /* bytes 542 to 549 */
  uint8_t previous_day_clean_price[16];            /* bytes 550 to 565 */
  uint8_t previous_day_price[16];                  /* bytes 566 to 581 */
  uint8_t previous_day_weight[13];                 /* bytes 582 to 594 */
  uint8_t previous_day_ytm_market_value[13];       /* bytes 595 to 607 */
  uint8_t previous_day_bond_accrued_interest[16];  /* bytes 608 to 623 */
  uint8_t previous_day_occurrence_cash[26];        /* bytes 624 to 649 */
  uint8_t previous_day_duration[17];               /* bytes 650 to 666 */
  uint8_t previous_day_convexity[17];              /* bytes 667 to 683 */
  uint8_t end_keyword;                             /* byte 684 */
} KrxUsTreasuryBond10YIndexConstituentMessage;

/* any Krx Us Treasury Bond 10 Y Index Constituent Message at all: every byte one the checker chooses */
static void any_krx_us_treasury_bond10_y_index_constituent_message(KrxUsTreasuryBond10YIndexConstituentMessage *record) {
  for (size_t i = 0; i < 11; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->date[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->index_code[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 80; i++) { record->index_name[i] = arbitrary(); }
  for (size_t i = 0; i < 80; i++) { record->index_name_in_en[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->issue_isin[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->issue_name[i] = arbitrary(); }
  for (size_t i = 0; i < 80; i++) { record->issuer_name[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->issue_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date[i] = arbitrary(); }
  for (size_t i = 0; i < 22; i++) { record->remaining_expiration[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->face_yield[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->interest_calculation_cycle[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->credit_grade[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sector_class[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->valuation_base_date[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->today_clean_price[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->today_price[i] = arbitrary(); }
  for (size_t i = 0; i < 13; i++) { record->today_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 13; i++) { record->today_ytm_market_value[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->today_bond_accrued_interest[i] = arbitrary(); }
  for (size_t i = 0; i < 26; i++) { record->today_occurrence_cash[i] = arbitrary(); }
  for (size_t i = 0; i < 17; i++) { record->today_duration[i] = arbitrary(); }
  for (size_t i = 0; i < 17; i++) { record->today_convexity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_valuation_base_date[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->previous_day_clean_price[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->previous_day_price[i] = arbitrary(); }
  for (size_t i = 0; i < 13; i++) { record->previous_day_weight[i] = arbitrary(); }
  for (size_t i = 0; i < 13; i++) { record->previous_day_ytm_market_value[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->previous_day_bond_accrued_interest[i] = arbitrary(); }
  for (size_t i = 0; i < 26; i++) { record->previous_day_occurrence_cash[i] = arbitrary(); }
  for (size_t i = 0; i < 17; i++) { record->previous_day_duration[i] = arbitrary(); }
  for (size_t i = 0; i < 17; i++) { record->previous_day_convexity[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Krx Us Treasury Bond 10 Y Index Constituent Message to the wire: 685 bytes from at, returning where the next byte goes */
static size_t encode_krx_us_treasury_bond10_y_index_constituent_message(const KrxUsTreasuryBond10YIndexConstituentMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->date[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->index_code[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 80; i++) { wire[at++] = record->index_name[i]; }
  for (size_t i = 0; i < 80; i++) { wire[at++] = record->index_name_in_en[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->issue_isin[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->issue_name[i]; }
  for (size_t i = 0; i < 80; i++) { wire[at++] = record->issuer_name[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->issue_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date[i]; }
  for (size_t i = 0; i < 22; i++) { wire[at++] = record->remaining_expiration[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->face_yield[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->interest_calculation_cycle[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->credit_grade[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sector_class[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->valuation_base_date[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->today_clean_price[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->today_price[i]; }
  for (size_t i = 0; i < 13; i++) { wire[at++] = record->today_weight[i]; }
  for (size_t i = 0; i < 13; i++) { wire[at++] = record->today_ytm_market_value[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->today_bond_accrued_interest[i]; }
  for (size_t i = 0; i < 26; i++) { wire[at++] = record->today_occurrence_cash[i]; }
  for (size_t i = 0; i < 17; i++) { wire[at++] = record->today_duration[i]; }
  for (size_t i = 0; i < 17; i++) { wire[at++] = record->today_convexity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_valuation_base_date[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->previous_day_clean_price[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->previous_day_price[i]; }
  for (size_t i = 0; i < 13; i++) { wire[at++] = record->previous_day_weight[i]; }
  for (size_t i = 0; i < 13; i++) { wire[at++] = record->previous_day_ytm_market_value[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->previous_day_bond_accrued_interest[i]; }
  for (size_t i = 0; i < 26; i++) { wire[at++] = record->previous_day_occurrence_cash[i]; }
  for (size_t i = 0; i < 17; i++) { wire[at++] = record->previous_day_duration[i]; }
  for (size_t i = 0; i < 17; i++) { wire[at++] = record->previous_day_convexity[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Krx Us Treasury Bond 10 Y Index Constituent Message off the wire: 685 bytes from at, returning where the next byte lies */
static size_t decode_krx_us_treasury_bond10_y_index_constituent_message(KrxUsTreasuryBond10YIndexConstituentMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 11; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->date[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->index_code[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 80; i++) { record->index_name[i] = wire[at++]; }
  for (size_t i = 0; i < 80; i++) { record->index_name_in_en[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->issue_isin[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->issue_name[i] = wire[at++]; }
  for (size_t i = 0; i < 80; i++) { record->issuer_name[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->issue_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date[i] = wire[at++]; }
  for (size_t i = 0; i < 22; i++) { record->remaining_expiration[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->face_yield[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->interest_calculation_cycle[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->credit_grade[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sector_class[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->valuation_base_date[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->today_clean_price[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->today_price[i] = wire[at++]; }
  for (size_t i = 0; i < 13; i++) { record->today_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 13; i++) { record->today_ytm_market_value[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->today_bond_accrued_interest[i] = wire[at++]; }
  for (size_t i = 0; i < 26; i++) { record->today_occurrence_cash[i] = wire[at++]; }
  for (size_t i = 0; i < 17; i++) { record->today_duration[i] = wire[at++]; }
  for (size_t i = 0; i < 17; i++) { record->today_convexity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_valuation_base_date[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->previous_day_clean_price[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->previous_day_price[i] = wire[at++]; }
  for (size_t i = 0; i < 13; i++) { record->previous_day_weight[i] = wire[at++]; }
  for (size_t i = 0; i < 13; i++) { record->previous_day_ytm_market_value[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->previous_day_bond_accrued_interest[i] = wire[at++]; }
  for (size_t i = 0; i < 26; i++) { record->previous_day_occurrence_cash[i] = wire[at++]; }
  for (size_t i = 0; i < 17; i++) { record->previous_day_duration[i] = wire[at++]; }
  for (size_t i = 0; i < 17; i++) { record->previous_day_convexity[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Krx Us Treasury Bond 10 Y Index Constituent Message lies on the wire at its own offset */
static void lies_krx_us_treasury_bond10_y_index_constituent_message(const KrxUsTreasuryBond10YIndexConstituentMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 0 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 11 + i] == record->date[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 19 + i] == record->index_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 31 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 80; i++) { assert(wire[at + 37 + i] == record->index_name[i]); }
  for (size_t i = 0; i < 80; i++) { assert(wire[at + 117 + i] == record->index_name_in_en[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 197 + i] == record->issue_isin[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 209 + i] == record->issue_name[i]); }
  for (size_t i = 0; i < 80; i++) { assert(wire[at + 249 + i] == record->issuer_name[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 329 + i] == record->issue_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 337 + i] == record->maturity_date[i]); }
  for (size_t i = 0; i < 22; i++) { assert(wire[at + 345 + i] == record->remaining_expiration[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 367 + i] == record->face_yield[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 381 + i] == record->interest_calculation_cycle[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 385 + i] == record->currency_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 388 + i] == record->credit_grade[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 392 + i] == record->sector_class[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 400 + i] == record->valuation_base_date[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 408 + i] == record->today_clean_price[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 424 + i] == record->today_price[i]); }
  for (size_t i = 0; i < 13; i++) { assert(wire[at + 440 + i] == record->today_weight[i]); }
  for (size_t i = 0; i < 13; i++) { assert(wire[at + 453 + i] == record->today_ytm_market_value[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 466 + i] == record->today_bond_accrued_interest[i]); }
  for (size_t i = 0; i < 26; i++) { assert(wire[at + 482 + i] == record->today_occurrence_cash[i]); }
  for (size_t i = 0; i < 17; i++) { assert(wire[at + 508 + i] == record->today_duration[i]); }
  for (size_t i = 0; i < 17; i++) { assert(wire[at + 525 + i] == record->today_convexity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 542 + i] == record->last_valuation_base_date[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 550 + i] == record->previous_day_clean_price[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 566 + i] == record->previous_day_price[i]); }
  for (size_t i = 0; i < 13; i++) { assert(wire[at + 582 + i] == record->previous_day_weight[i]); }
  for (size_t i = 0; i < 13; i++) { assert(wire[at + 595 + i] == record->previous_day_ytm_market_value[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 608 + i] == record->previous_day_bond_accrued_interest[i]); }
  for (size_t i = 0; i < 26; i++) { assert(wire[at + 624 + i] == record->previous_day_occurrence_cash[i]); }
  for (size_t i = 0; i < 17; i++) { assert(wire[at + 650 + i] == record->previous_day_duration[i]); }
  for (size_t i = 0; i < 17; i++) { assert(wire[at + 667 + i] == record->previous_day_convexity[i]); }
  assert(wire[at + 684] == record->end_keyword);
}

/* what was read of Krx Us Treasury Bond 10 Y Index Constituent Message is what was written, byte for byte */
static void equal_krx_us_treasury_bond10_y_index_constituent_message(const KrxUsTreasuryBond10YIndexConstituentMessage *read, const KrxUsTreasuryBond10YIndexConstituentMessage *written) {
  for (size_t i = 0; i < 11; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->date[i] == written->date[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->index_code[i] == written->index_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 80; i++) { assert(read->index_name[i] == written->index_name[i]); }
  for (size_t i = 0; i < 80; i++) { assert(read->index_name_in_en[i] == written->index_name_in_en[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->issue_isin[i] == written->issue_isin[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->issue_name[i] == written->issue_name[i]); }
  for (size_t i = 0; i < 80; i++) { assert(read->issuer_name[i] == written->issuer_name[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->issue_date[i] == written->issue_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date[i] == written->maturity_date[i]); }
  for (size_t i = 0; i < 22; i++) { assert(read->remaining_expiration[i] == written->remaining_expiration[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->face_yield[i] == written->face_yield[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->interest_calculation_cycle[i] == written->interest_calculation_cycle[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency_code[i] == written->currency_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->credit_grade[i] == written->credit_grade[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sector_class[i] == written->sector_class[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->valuation_base_date[i] == written->valuation_base_date[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->today_clean_price[i] == written->today_clean_price[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->today_price[i] == written->today_price[i]); }
  for (size_t i = 0; i < 13; i++) { assert(read->today_weight[i] == written->today_weight[i]); }
  for (size_t i = 0; i < 13; i++) { assert(read->today_ytm_market_value[i] == written->today_ytm_market_value[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->today_bond_accrued_interest[i] == written->today_bond_accrued_interest[i]); }
  for (size_t i = 0; i < 26; i++) { assert(read->today_occurrence_cash[i] == written->today_occurrence_cash[i]); }
  for (size_t i = 0; i < 17; i++) { assert(read->today_duration[i] == written->today_duration[i]); }
  for (size_t i = 0; i < 17; i++) { assert(read->today_convexity[i] == written->today_convexity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_valuation_base_date[i] == written->last_valuation_base_date[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->previous_day_clean_price[i] == written->previous_day_clean_price[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->previous_day_price[i] == written->previous_day_price[i]); }
  for (size_t i = 0; i < 13; i++) { assert(read->previous_day_weight[i] == written->previous_day_weight[i]); }
  for (size_t i = 0; i < 13; i++) { assert(read->previous_day_ytm_market_value[i] == written->previous_day_ytm_market_value[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->previous_day_bond_accrued_interest[i] == written->previous_day_bond_accrued_interest[i]); }
  for (size_t i = 0; i < 26; i++) { assert(read->previous_day_occurrence_cash[i] == written->previous_day_occurrence_cash[i]); }
  for (size_t i = 0; i < 17; i++) { assert(read->previous_day_duration[i] == written->previous_day_duration[i]); }
  for (size_t i = 0; i < 17; i++) { assert(read->previous_day_convexity[i] == written->previous_day_convexity[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Krx Us Treasury Bond 10 Y Index Constituent Message: written and read back, then read and written back */
static void check_krx_us_treasury_bond10_y_index_constituent_message(void) {
  KrxUsTreasuryBond10YIndexConstituentMessage sent;
  KrxUsTreasuryBond10YIndexConstituentMessage got;
  uint8_t wire[685];
  uint8_t again[685];

  any_krx_us_treasury_bond10_y_index_constituent_message(&sent);
  assert(encode_krx_us_treasury_bond10_y_index_constituent_message(&sent, wire, 0) == 685);
  lies_krx_us_treasury_bond10_y_index_constituent_message(&sent, wire, 0);
  assert(decode_krx_us_treasury_bond10_y_index_constituent_message(&got, wire, 0) == 685);
  equal_krx_us_treasury_bond10_y_index_constituent_message(&got, &sent);

  for (size_t i = 0; i < 685; i++) { wire[i] = arbitrary(); }
  assert(decode_krx_us_treasury_bond10_y_index_constituent_message(&got, wire, 0) == 685);
  assert(encode_krx_us_treasury_bond10_y_index_constituent_message(&got, again, 0) == 685);
  for (size_t i = 0; i < 685; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_polling_data_message();
  check_krx_index_message();
  check_krx_estimated_index_message();
  check_global_index_message();
  check_bond_prime_index_message();
  check_bond_ktb_index_message();
  check_bond_ktb_index_term_structure_message();
  check_bond_index_krx_message();
  check_foreign_partnership_index1_message();
  check_foreign_partnership_index2_message();
  check_foreign_partnership_index1_holiday_message();
  check_krx_us_treasury_bond10_y_index_message();
  check_krx_us_treasury_bond10_y_index_constituent_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
