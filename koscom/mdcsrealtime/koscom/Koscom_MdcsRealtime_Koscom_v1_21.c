// koscom/mdcsrealtime/koscom/Koscom_MdcsRealtime_Koscom_v1_21.c
/*
 * Koscom Co., Ltd. MDCS Realtime Koscom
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
 *   - a run of a stated number of entries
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

/* ---- K Otc Issue Closing Message: 35 bytes ----------------------------------- */

/* K-OTC Issue Closing. Reports closing price and the quotation category per ISIN. */
typedef struct {
  uint8_t isin[12];            /* bytes 0 to 11 */
  uint8_t data_seq_number[8];  /* bytes 12 to 19 */
  uint8_t closing_price[9];    /* bytes 20 to 28 */
  uint8_t quotation_category;  /* byte 29 */
  uint8_t filler_4[4];         /* bytes 30 to 33 */
  uint8_t end_keyword;         /* byte 34 */
} KOtcIssueClosingMessage;

/* any K Otc Issue Closing Message at all: every byte one the checker chooses */
static void any_k_otc_issue_closing_message(KOtcIssueClosingMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->closing_price[i] = arbitrary(); }
  record->quotation_category = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* K Otc Issue Closing Message to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_k_otc_issue_closing_message(const KOtcIssueClosingMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->data_seq_number[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->closing_price[i]; }
  wire[at++] = record->quotation_category;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* K Otc Issue Closing Message off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_k_otc_issue_closing_message(KOtcIssueClosingMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->closing_price[i] = wire[at++]; }
  record->quotation_category = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of K Otc Issue Closing Message lies on the wire at its own offset */
static void lies_k_otc_issue_closing_message(const KOtcIssueClosingMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->data_seq_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 20 + i] == record->closing_price[i]); }
  assert(wire[at + 29] == record->quotation_category);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->filler_4[i]); }
  assert(wire[at + 34] == record->end_keyword);
}

/* what was read of K Otc Issue Closing Message is what was written, byte for byte */
static void equal_k_otc_issue_closing_message(const KOtcIssueClosingMessage *read, const KOtcIssueClosingMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->data_seq_number[i] == written->data_seq_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->closing_price[i] == written->closing_price[i]); }
  assert(read->quotation_category == written->quotation_category);
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* K Otc Issue Closing Message: written and read back, then read and written back */
static void check_k_otc_issue_closing_message(void) {
  KOtcIssueClosingMessage sent;
  KOtcIssueClosingMessage got;
  uint8_t wire[35];
  uint8_t again[35];

  any_k_otc_issue_closing_message(&sent);
  assert(encode_k_otc_issue_closing_message(&sent, wire, 0) == 35);
  lies_k_otc_issue_closing_message(&sent, wire, 0);
  assert(decode_k_otc_issue_closing_message(&got, wire, 0) == 35);
  equal_k_otc_issue_closing_message(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_k_otc_issue_closing_message(&got, wire, 0) == 35);
  assert(encode_k_otc_issue_closing_message(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- K Otc Market Operation Message: 25 bytes -------------------------------- */

/* K-OTC Market Operation. Trading halt / lift-after-halt events with reason code. */
typedef struct {
  uint8_t isin[12];            /* bytes 0 to 11 */
  uint8_t data_seq_number[8];  /* bytes 12 to 19 */
  uint8_t type;                /* byte 20 */
  uint8_t reason[2];           /* bytes 21 to 22 */
  uint8_t filler_1;            /* byte 23 */
  uint8_t end_keyword;         /* byte 24 */
} KOtcMarketOperationMessage;

/* any K Otc Market Operation Message at all: every byte one the checker chooses */
static void any_k_otc_market_operation_message(KOtcMarketOperationMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = arbitrary(); }
  record->type = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->reason[i] = arbitrary(); }
  record->filler_1 = arbitrary();
  record->end_keyword = arbitrary();
}

/* K Otc Market Operation Message to the wire: 25 bytes from at, returning where the next byte goes */
static size_t encode_k_otc_market_operation_message(const KOtcMarketOperationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->data_seq_number[i]; }
  wire[at++] = record->type;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reason[i]; }
  wire[at++] = record->filler_1;
  wire[at++] = record->end_keyword;

  return at;
}

/* K Otc Market Operation Message off the wire: 25 bytes from at, returning where the next byte lies */
static size_t decode_k_otc_market_operation_message(KOtcMarketOperationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = wire[at++]; }
  record->type = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->reason[i] = wire[at++]; }
  record->filler_1 = wire[at++];
  record->end_keyword = wire[at++];

  return at;
}

/* every field of K Otc Market Operation Message lies on the wire at its own offset */
static void lies_k_otc_market_operation_message(const KOtcMarketOperationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->data_seq_number[i]); }
  assert(wire[at + 20] == record->type);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 21 + i] == record->reason[i]); }
  assert(wire[at + 23] == record->filler_1);
  assert(wire[at + 24] == record->end_keyword);
}

/* what was read of K Otc Market Operation Message is what was written, byte for byte */
static void equal_k_otc_market_operation_message(const KOtcMarketOperationMessage *read, const KOtcMarketOperationMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->data_seq_number[i] == written->data_seq_number[i]); }
  assert(read->type == written->type);
  for (size_t i = 0; i < 2; i++) { assert(read->reason[i] == written->reason[i]); }
  assert(read->filler_1 == written->filler_1);
  assert(read->end_keyword == written->end_keyword);
}

/* K Otc Market Operation Message: written and read back, then read and written back */
static void check_k_otc_market_operation_message(void) {
  KOtcMarketOperationMessage sent;
  KOtcMarketOperationMessage got;
  uint8_t wire[25];
  uint8_t again[25];

  any_k_otc_market_operation_message(&sent);
  assert(encode_k_otc_market_operation_message(&sent, wire, 0) == 25);
  lies_k_otc_market_operation_message(&sent, wire, 0);
  assert(decode_k_otc_market_operation_message(&got, wire, 0) == 25);
  equal_k_otc_market_operation_message(&got, &sent);

  for (size_t i = 0; i < 25; i++) { wire[i] = arbitrary(); }
  assert(decode_k_otc_market_operation_message(&got, wire, 0) == 25);
  assert(encode_k_otc_market_operation_message(&got, again, 0) == 25);
  for (size_t i = 0; i < 25; i++) { assert(again[i] == wire[i]); }
}

/* ---- K Otc Market Action Message: 95 bytes ----------------------------------- */

/* K-OTC Market Action. Basis price and upper/lower limit price changes. */
typedef struct {
  uint8_t isin_nullable[12];                   /* bytes 0 to 11 */
  uint8_t data_type[2];                        /* bytes 12 to 13 */
  uint8_t change_date[8];                      /* bytes 14 to 21 */
  uint8_t change_time[8];                      /* bytes 22 to 29 */
  uint8_t basis_price_before_action[9];        /* bytes 30 to 38 */
  uint8_t upper_limit_price_before_action[9];  /* bytes 39 to 47 */
  uint8_t lower_limit_price_before_action[9];  /* bytes 48 to 56 */
  uint8_t basis_price_after_action[9];         /* bytes 57 to 65 */
  uint8_t upper_limit_price_after_action[9];   /* bytes 66 to 74 */
  uint8_t lower_limit_price_after_action[9];   /* bytes 75 to 83 */
  uint8_t filler_10[10];                       /* bytes 84 to 93 */
  uint8_t end_keyword;                         /* byte 94 */
} KOtcMarketActionMessage;

/* any K Otc Market Action Message at all: every byte one the checker chooses */
static void any_k_otc_market_action_message(KOtcMarketActionMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin_nullable[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->data_type[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->change_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->change_time[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->basis_price_before_action[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->upper_limit_price_before_action[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->lower_limit_price_before_action[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->basis_price_after_action[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->upper_limit_price_after_action[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->lower_limit_price_after_action[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->filler_10[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* K Otc Market Action Message to the wire: 95 bytes from at, returning where the next byte goes */
static size_t encode_k_otc_market_action_message(const KOtcMarketActionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin_nullable[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->data_type[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->change_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->change_time[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->basis_price_before_action[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->upper_limit_price_before_action[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->lower_limit_price_before_action[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->basis_price_after_action[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->upper_limit_price_after_action[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->lower_limit_price_after_action[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->filler_10[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* K Otc Market Action Message off the wire: 95 bytes from at, returning where the next byte lies */
static size_t decode_k_otc_market_action_message(KOtcMarketActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin_nullable[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->data_type[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->change_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->change_time[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->basis_price_before_action[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->upper_limit_price_before_action[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->lower_limit_price_before_action[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->basis_price_after_action[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->upper_limit_price_after_action[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->lower_limit_price_after_action[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->filler_10[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of K Otc Market Action Message lies on the wire at its own offset */
static void lies_k_otc_market_action_message(const KOtcMarketActionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin_nullable[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->data_type[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->change_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->change_time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 30 + i] == record->basis_price_before_action[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 39 + i] == record->upper_limit_price_before_action[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 48 + i] == record->lower_limit_price_before_action[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 57 + i] == record->basis_price_after_action[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 66 + i] == record->upper_limit_price_after_action[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 75 + i] == record->lower_limit_price_after_action[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 84 + i] == record->filler_10[i]); }
  assert(wire[at + 94] == record->end_keyword);
}

/* what was read of K Otc Market Action Message is what was written, byte for byte */
static void equal_k_otc_market_action_message(const KOtcMarketActionMessage *read, const KOtcMarketActionMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin_nullable[i] == written->isin_nullable[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->data_type[i] == written->data_type[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->change_date[i] == written->change_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->change_time[i] == written->change_time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->basis_price_before_action[i] == written->basis_price_before_action[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->upper_limit_price_before_action[i] == written->upper_limit_price_before_action[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->lower_limit_price_before_action[i] == written->lower_limit_price_before_action[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->basis_price_after_action[i] == written->basis_price_after_action[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->upper_limit_price_after_action[i] == written->upper_limit_price_after_action[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->lower_limit_price_after_action[i] == written->lower_limit_price_after_action[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->filler_10[i] == written->filler_10[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* K Otc Market Action Message: written and read back, then read and written back */
static void check_k_otc_market_action_message(void) {
  KOtcMarketActionMessage sent;
  KOtcMarketActionMessage got;
  uint8_t wire[95];
  uint8_t again[95];

  any_k_otc_market_action_message(&sent);
  assert(encode_k_otc_market_action_message(&sent, wire, 0) == 95);
  lies_k_otc_market_action_message(&sent, wire, 0);
  assert(decode_k_otc_market_action_message(&got, wire, 0) == 95);
  equal_k_otc_market_action_message(&got, &sent);

  for (size_t i = 0; i < 95; i++) { wire[i] = arbitrary(); }
  assert(decode_k_otc_market_action_message(&got, wire, 0) == 95);
  assert(encode_k_otc_market_action_message(&got, again, 0) == 95);
  for (size_t i = 0; i < 95; i++) { assert(again[i] == wire[i]); }
}

/* ---- K Otc Quote Message: 195 bytes ------------------------------------------ */

/* K-OTC Quote. Bid/ask quote with remaining quantity at the best price. */
typedef struct {
  uint8_t isin[12];                                                /* bytes 0 to 11 */
  uint8_t data_seq_number[8];                                      /* bytes 12 to 19 */
  uint8_t process_type;                                            /* byte 20 */
  uint8_t quote_number[6];                                         /* bytes 21 to 26 */
  uint8_t original_quote_number[6];                                /* bytes 27 to 32 */
  uint8_t original_quote_price[9];                                 /* bytes 33 to 41 */
  uint8_t bidask_type;                                             /* byte 42 */
  uint8_t price[9];                                                /* bytes 43 to 51 */
  uint8_t quantity[10];                                            /* bytes 52 to 61 */
  uint8_t subscription_time[6];                                    /* bytes 62 to 67 */
  uint8_t total_remaining_quantity_of_ask[10];                     /* bytes 68 to 77 */
  uint8_t total_remaining_quantity_of_bid[10];                     /* bytes 78 to 87 */
  uint8_t ask_best_order[9];                                       /* bytes 88 to 96 */
  uint8_t remaining_quantity_of_ask_best_order[10];                /* bytes 97 to 106 */
  uint8_t bid_best_order[9];                                       /* bytes 107 to 115 */
  uint8_t remaining_quantity_of_bid_best_order[10];                /* bytes 116 to 125 */
  uint8_t price_compare_remaining_quantity_of_order[10];           /* bytes 126 to 135 */
  uint8_t original_price_compare_remaining_quantity_of_order[10];  /* bytes 136 to 145 */
  uint8_t securities_company_number[3];                            /* bytes 146 to 148 */
  uint8_t branch_name[12];                                         /* bytes 149 to 160 */
  uint8_t filler_33[33];                                           /* bytes 161 to 193 */
  uint8_t end_keyword;                                             /* byte 194 */
} KOtcQuoteMessage;

/* any K Otc Quote Message at all: every byte one the checker chooses */
static void any_k_otc_quote_message(KOtcQuoteMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = arbitrary(); }
  record->process_type = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->quote_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->original_quote_number[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->original_quote_price[i] = arbitrary(); }
  record->bidask_type = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->subscription_time[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->total_remaining_quantity_of_ask[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->total_remaining_quantity_of_bid[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->ask_best_order[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->remaining_quantity_of_ask_best_order[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->bid_best_order[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->remaining_quantity_of_bid_best_order[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->price_compare_remaining_quantity_of_order[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->original_price_compare_remaining_quantity_of_order[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->securities_company_number[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->branch_name[i] = arbitrary(); }
  for (size_t i = 0; i < 33; i++) { record->filler_33[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* K Otc Quote Message to the wire: 195 bytes from at, returning where the next byte goes */
static size_t encode_k_otc_quote_message(const KOtcQuoteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->data_seq_number[i]; }
  wire[at++] = record->process_type;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->quote_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->original_quote_number[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->original_quote_price[i]; }
  wire[at++] = record->bidask_type;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->subscription_time[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->total_remaining_quantity_of_ask[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->total_remaining_quantity_of_bid[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->ask_best_order[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->remaining_quantity_of_ask_best_order[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->bid_best_order[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->remaining_quantity_of_bid_best_order[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->price_compare_remaining_quantity_of_order[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->original_price_compare_remaining_quantity_of_order[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->securities_company_number[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->branch_name[i]; }
  for (size_t i = 0; i < 33; i++) { wire[at++] = record->filler_33[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* K Otc Quote Message off the wire: 195 bytes from at, returning where the next byte lies */
static size_t decode_k_otc_quote_message(KOtcQuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = wire[at++]; }
  record->process_type = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->quote_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->original_quote_number[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->original_quote_price[i] = wire[at++]; }
  record->bidask_type = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->subscription_time[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->total_remaining_quantity_of_ask[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->total_remaining_quantity_of_bid[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->ask_best_order[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->remaining_quantity_of_ask_best_order[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->bid_best_order[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->remaining_quantity_of_bid_best_order[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->price_compare_remaining_quantity_of_order[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->original_price_compare_remaining_quantity_of_order[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->securities_company_number[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->branch_name[i] = wire[at++]; }
  for (size_t i = 0; i < 33; i++) { record->filler_33[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of K Otc Quote Message lies on the wire at its own offset */
static void lies_k_otc_quote_message(const KOtcQuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->data_seq_number[i]); }
  assert(wire[at + 20] == record->process_type);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 21 + i] == record->quote_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 27 + i] == record->original_quote_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 33 + i] == record->original_quote_price[i]); }
  assert(wire[at + 42] == record->bidask_type);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 43 + i] == record->price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 52 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 62 + i] == record->subscription_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 68 + i] == record->total_remaining_quantity_of_ask[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 78 + i] == record->total_remaining_quantity_of_bid[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 88 + i] == record->ask_best_order[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 97 + i] == record->remaining_quantity_of_ask_best_order[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 107 + i] == record->bid_best_order[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 116 + i] == record->remaining_quantity_of_bid_best_order[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 126 + i] == record->price_compare_remaining_quantity_of_order[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 136 + i] == record->original_price_compare_remaining_quantity_of_order[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 146 + i] == record->securities_company_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 149 + i] == record->branch_name[i]); }
  for (size_t i = 0; i < 33; i++) { assert(wire[at + 161 + i] == record->filler_33[i]); }
  assert(wire[at + 194] == record->end_keyword);
}

/* what was read of K Otc Quote Message is what was written, byte for byte */
static void equal_k_otc_quote_message(const KOtcQuoteMessage *read, const KOtcQuoteMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->data_seq_number[i] == written->data_seq_number[i]); }
  assert(read->process_type == written->process_type);
  for (size_t i = 0; i < 6; i++) { assert(read->quote_number[i] == written->quote_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->original_quote_number[i] == written->original_quote_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->original_quote_price[i] == written->original_quote_price[i]); }
  assert(read->bidask_type == written->bidask_type);
  for (size_t i = 0; i < 9; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->subscription_time[i] == written->subscription_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->total_remaining_quantity_of_ask[i] == written->total_remaining_quantity_of_ask[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->total_remaining_quantity_of_bid[i] == written->total_remaining_quantity_of_bid[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->ask_best_order[i] == written->ask_best_order[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->remaining_quantity_of_ask_best_order[i] == written->remaining_quantity_of_ask_best_order[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->bid_best_order[i] == written->bid_best_order[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->remaining_quantity_of_bid_best_order[i] == written->remaining_quantity_of_bid_best_order[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->price_compare_remaining_quantity_of_order[i] == written->price_compare_remaining_quantity_of_order[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->original_price_compare_remaining_quantity_of_order[i] == written->original_price_compare_remaining_quantity_of_order[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->securities_company_number[i] == written->securities_company_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->branch_name[i] == written->branch_name[i]); }
  for (size_t i = 0; i < 33; i++) { assert(read->filler_33[i] == written->filler_33[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* K Otc Quote Message: written and read back, then read and written back */
static void check_k_otc_quote_message(void) {
  KOtcQuoteMessage sent;
  KOtcQuoteMessage got;
  uint8_t wire[195];
  uint8_t again[195];

  any_k_otc_quote_message(&sent);
  assert(encode_k_otc_quote_message(&sent, wire, 0) == 195);
  lies_k_otc_quote_message(&sent, wire, 0);
  assert(decode_k_otc_quote_message(&got, wire, 0) == 195);
  equal_k_otc_quote_message(&got, &sent);

  for (size_t i = 0; i < 195; i++) { wire[i] = arbitrary(); }
  assert(decode_k_otc_quote_message(&got, wire, 0) == 195);
  assert(encode_k_otc_quote_message(&got, again, 0) == 195);
  for (size_t i = 0; i < 195; i++) { assert(again[i] == wire[i]); }
}

/* ---- K Otc Order Filled Message: 245 bytes ----------------------------------- */

/* K-OTC Order Filled. Trade prints with running totals, high/low, weighted average price, and previous-day comparison. */
typedef struct {
  uint8_t isin[12];                                             /* bytes 0 to 11 */
  uint8_t data_seq_number[8];                                   /* bytes 12 to 19 */
  uint8_t trading_number[6];                                    /* bytes 20 to 25 */
  uint8_t trading_price[9];                                     /* bytes 26 to 34 */
  uint8_t trading_volume_short[10];                             /* bytes 35 to 44 */
  uint8_t trading_time[6];                                      /* bytes 45 to 50 */
  uint8_t ask_quote_number[6];                                  /* bytes 51 to 56 */
  uint8_t bid_quote_number[6];                                  /* bytes 57 to 62 */
  uint8_t high_price[9];                                        /* bytes 63 to 71 */
  uint8_t low_price[9];                                         /* bytes 72 to 80 */
  uint8_t weighted_average_stock_price[9];                      /* bytes 81 to 89 */
  uint8_t total_trading_accumulated_volume[12];                 /* bytes 90 to 101 */
  uint8_t total_trading_accumulated_value[14];                  /* bytes 102 to 115 */
  uint8_t total_remaining_quantity_of_ask[10];                  /* bytes 116 to 125 */
  uint8_t total_remaining_quantity_of_bid[10];                  /* bytes 126 to 135 */
  uint8_t best_ask_order[9];                                    /* bytes 136 to 144 */
  uint8_t remaining_quantity_of_best_ask_order[10];             /* bytes 145 to 154 */
  uint8_t best_bid_order[9];                                    /* bytes 155 to 163 */
  uint8_t remaining_quantity_of_best_bid_order[10];             /* bytes 164 to 173 */
  uint8_t compared_to_previous_day_type;                        /* byte 174 */
  uint8_t compared_to_previous_day[9];                          /* bytes 175 to 183 */
  uint8_t trading_price_compare_remaining_quantity_of_ask[10];  /* bytes 184 to 193 */
  uint8_t trading_price_compare_remaining_quantity_of_bid[10];  /* bytes 194 to 203 */
  uint8_t filler_40[40];                                        /* bytes 204 to 243 */
  uint8_t end_keyword;                                          /* byte 244 */
} KOtcOrderFilledMessage;

/* any K Otc Order Filled Message at all: every byte one the checker chooses */
static void any_k_otc_order_filled_message(KOtcOrderFilledMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->trading_number[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->trading_price[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->trading_volume_short[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->trading_time[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->ask_quote_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->bid_quote_number[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->weighted_average_stock_price[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->total_trading_accumulated_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->total_trading_accumulated_value[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->total_remaining_quantity_of_ask[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->total_remaining_quantity_of_bid[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->best_ask_order[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->remaining_quantity_of_best_ask_order[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->best_bid_order[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->remaining_quantity_of_best_bid_order[i] = arbitrary(); }
  record->compared_to_previous_day_type = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->compared_to_previous_day[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->trading_price_compare_remaining_quantity_of_ask[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->trading_price_compare_remaining_quantity_of_bid[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->filler_40[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* K Otc Order Filled Message to the wire: 245 bytes from at, returning where the next byte goes */
static size_t encode_k_otc_order_filled_message(const KOtcOrderFilledMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->data_seq_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->trading_number[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->trading_price[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->trading_volume_short[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->trading_time[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->ask_quote_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->bid_quote_number[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->high_price[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->low_price[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->weighted_average_stock_price[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->total_trading_accumulated_volume[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->total_trading_accumulated_value[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->total_remaining_quantity_of_ask[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->total_remaining_quantity_of_bid[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->best_ask_order[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->remaining_quantity_of_best_ask_order[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->best_bid_order[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->remaining_quantity_of_best_bid_order[i]; }
  wire[at++] = record->compared_to_previous_day_type;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->compared_to_previous_day[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->trading_price_compare_remaining_quantity_of_ask[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->trading_price_compare_remaining_quantity_of_bid[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->filler_40[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* K Otc Order Filled Message off the wire: 245 bytes from at, returning where the next byte lies */
static size_t decode_k_otc_order_filled_message(KOtcOrderFilledMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->trading_number[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->trading_price[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->trading_volume_short[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->trading_time[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->ask_quote_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->bid_quote_number[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->weighted_average_stock_price[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->total_trading_accumulated_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->total_trading_accumulated_value[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->total_remaining_quantity_of_ask[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->total_remaining_quantity_of_bid[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->best_ask_order[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->remaining_quantity_of_best_ask_order[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->best_bid_order[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->remaining_quantity_of_best_bid_order[i] = wire[at++]; }
  record->compared_to_previous_day_type = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->compared_to_previous_day[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->trading_price_compare_remaining_quantity_of_ask[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->trading_price_compare_remaining_quantity_of_bid[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->filler_40[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of K Otc Order Filled Message lies on the wire at its own offset */
static void lies_k_otc_order_filled_message(const KOtcOrderFilledMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->data_seq_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 20 + i] == record->trading_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 26 + i] == record->trading_price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 35 + i] == record->trading_volume_short[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 45 + i] == record->trading_time[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 51 + i] == record->ask_quote_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 57 + i] == record->bid_quote_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 63 + i] == record->high_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 72 + i] == record->low_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 81 + i] == record->weighted_average_stock_price[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 90 + i] == record->total_trading_accumulated_volume[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 102 + i] == record->total_trading_accumulated_value[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 116 + i] == record->total_remaining_quantity_of_ask[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 126 + i] == record->total_remaining_quantity_of_bid[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 136 + i] == record->best_ask_order[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 145 + i] == record->remaining_quantity_of_best_ask_order[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 155 + i] == record->best_bid_order[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 164 + i] == record->remaining_quantity_of_best_bid_order[i]); }
  assert(wire[at + 174] == record->compared_to_previous_day_type);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 175 + i] == record->compared_to_previous_day[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 184 + i] == record->trading_price_compare_remaining_quantity_of_ask[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 194 + i] == record->trading_price_compare_remaining_quantity_of_bid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 204 + i] == record->filler_40[i]); }
  assert(wire[at + 244] == record->end_keyword);
}

/* what was read of K Otc Order Filled Message is what was written, byte for byte */
static void equal_k_otc_order_filled_message(const KOtcOrderFilledMessage *read, const KOtcOrderFilledMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->data_seq_number[i] == written->data_seq_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->trading_number[i] == written->trading_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->trading_price[i] == written->trading_price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->trading_volume_short[i] == written->trading_volume_short[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->trading_time[i] == written->trading_time[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->ask_quote_number[i] == written->ask_quote_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->bid_quote_number[i] == written->bid_quote_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->high_price[i] == written->high_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->low_price[i] == written->low_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->weighted_average_stock_price[i] == written->weighted_average_stock_price[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->total_trading_accumulated_volume[i] == written->total_trading_accumulated_volume[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->total_trading_accumulated_value[i] == written->total_trading_accumulated_value[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->total_remaining_quantity_of_ask[i] == written->total_remaining_quantity_of_ask[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->total_remaining_quantity_of_bid[i] == written->total_remaining_quantity_of_bid[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->best_ask_order[i] == written->best_ask_order[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->remaining_quantity_of_best_ask_order[i] == written->remaining_quantity_of_best_ask_order[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->best_bid_order[i] == written->best_bid_order[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->remaining_quantity_of_best_bid_order[i] == written->remaining_quantity_of_best_bid_order[i]); }
  assert(read->compared_to_previous_day_type == written->compared_to_previous_day_type);
  for (size_t i = 0; i < 9; i++) { assert(read->compared_to_previous_day[i] == written->compared_to_previous_day[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->trading_price_compare_remaining_quantity_of_ask[i] == written->trading_price_compare_remaining_quantity_of_ask[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->trading_price_compare_remaining_quantity_of_bid[i] == written->trading_price_compare_remaining_quantity_of_bid[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->filler_40[i] == written->filler_40[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* K Otc Order Filled Message: written and read back, then read and written back */
static void check_k_otc_order_filled_message(void) {
  KOtcOrderFilledMessage sent;
  KOtcOrderFilledMessage got;
  uint8_t wire[245];
  uint8_t again[245];

  any_k_otc_order_filled_message(&sent);
  assert(encode_k_otc_order_filled_message(&sent, wire, 0) == 245);
  lies_k_otc_order_filled_message(&sent, wire, 0);
  assert(decode_k_otc_order_filled_message(&got, wire, 0) == 245);
  equal_k_otc_order_filled_message(&got, &sent);

  for (size_t i = 0; i < 245; i++) { wire[i] = arbitrary(); }
  assert(decode_k_otc_order_filled_message(&got, wire, 0) == 245);
  assert(encode_k_otc_order_filled_message(&got, again, 0) == 245);
  for (size_t i = 0; i < 245; i++) { assert(again[i] == wire[i]); }
}

/* ---- K Otc Issue Batch Message: 895 bytes ------------------------------------ */

/* K-OTC issue batch, one record per issue. */
typedef struct {
  uint8_t issue_code[12];                                                                    /* bytes 0 to 11 */
  uint8_t seq_number[8];                                                                     /* bytes 12 to 19 */
  uint8_t shorten_code[9];                                                                   /* bytes 20 to 28 */
  uint8_t process_date[8];                                                                   /* bytes 29 to 36 */
  uint8_t korean_issue_name[80];                                                             /* bytes 37 to 116 */
  uint8_t shorten_english_name[40];                                                          /* bytes 117 to 156 */
  uint8_t english_issuename[80];                                                             /* bytes 157 to 236 */
  uint8_t issue_nameshorten_korean_name[40];                                                 /* bytes 237 to 276 */
  uint8_t issue_seq_number[5];                                                               /* bytes 277 to 281 */
  uint8_t issue_type;                                                                        /* byte 282 */
  uint8_t small_or_medium_middle_standing_enterprise_category_article_94_of_the_inc_uidxp0;  /* byte 283 */
  uint8_t standard_industry_business_code[7];                                                /* bytes 284 to 290 */
  uint8_t trading_basis_price[9];                                                            /* bytes 291 to 299 */
  uint8_t previous_closing_price[9];                                                         /* bytes 300 to 308 */
  uint8_t previous_weighted_average_stockprice[9];                                           /* bytes 309 to 317 */
  uint8_t issued_securities_number[15];                                                      /* bytes 318 to 332 */
  uint8_t par_value[9];                                                                      /* bytes 333 to 341 */
  uint8_t accounting_closing_month[2];                                                       /* bytes 342 to 343 */
  uint8_t accounting_closing_type;                                                           /* byte 344 */
  uint8_t per[6];                                                                            /* bytes 345 to 350 */
  uint8_t eps[9];                                                                            /* bytes 351 to 359 */
  uint8_t trading_halt_yn;                                                                   /* byte 360 */
  uint8_t trading_halt_reason[2];                                                            /* bytes 361 to 362 */
  uint8_t off_type;                                                                          /* byte 363 */
  uint8_t registered_applicant[40];                                                          /* bytes 364 to 403 */
  uint8_t trading_start_date[8];                                                             /* bytes 404 to 411 */
  uint8_t lift_category;                                                                     /* byte 412 */
  uint8_t mid_year_highest_price[9];                                                         /* bytes 413 to 421 */
  uint8_t mid_year_lowest_price[9];                                                          /* bytes 422 to 430 */
  uint8_t mid_year_highest_date[4];                                                          /* bytes 431 to 434 */
  uint8_t mid_year_lowest_date[4];                                                           /* bytes 435 to 438 */
  uint8_t year_accumulation_trading_quantity[17];                                            /* bytes 439 to 455 */
  uint8_t year_accumulation_trading_amount[18];                                              /* bytes 456 to 473 */
  uint8_t public_offering_type;                                                              /* byte 474 */
  uint8_t public_offering_price[9];                                                          /* bytes 475 to 483 */
  uint8_t section_type;                                                                      /* byte 484 */
  uint8_t exchange_delisting_history;                                                        /* byte 485 */
  uint8_t previous_trading_amount[14];                                                       /* bytes 486 to 499 */
  uint8_t upper_limit_price[9];                                                              /* bytes 500 to 508 */
  uint8_t lower_limit_price[9];                                                              /* bytes 509 to 517 */
  uint8_t unfaithful_disclosure;                                                             /* byte 518 */
  uint8_t unfaithful_disclosure_designated_date_1[8];                                        /* bytes 519 to 526 */
  uint8_t unfaithful_disclosure_expiry_date_1[8];                                            /* bytes 527 to 534 */
  uint8_t unfaithful_disclosure_designated_date_2[8];                                        /* bytes 535 to 542 */
  uint8_t unfaithful_disclosure_expiry_date_2[8];                                            /* bytes 543 to 550 */
  uint8_t unfaithful_disclosure_designated_date_3[8];                                        /* bytes 551 to 558 */
  uint8_t unfaithful_disclosure_expiry_date_3[8];                                            /* bytes 559 to 566 */
  uint8_t unfaithful_disclosure_designated_date_4[8];                                        /* bytes 567 to 574 */
  uint8_t unfaithful_disclosure_expiry_date_4[8];                                            /* bytes 575 to 582 */
  uint8_t unfaithful_disclosure_designated_date_5[8];                                        /* bytes 583 to 590 */
  uint8_t unfaithful_disclosure_expiry_date_5[8];                                            /* bytes 591 to 598 */
  uint8_t investment_warning_yn;                                                             /* byte 599 */
  uint8_t investment_warning_reason_code_1[2];                                               /* bytes 600 to 601 */
  uint8_t investment_warning_designation_date_1[8];                                          /* bytes 602 to 609 */
  uint8_t investment_warning_reason_code_2[2];                                               /* bytes 610 to 611 */
  uint8_t investment_warning_designation_date_2[8];                                          /* bytes 612 to 619 */
  uint8_t investment_warning_reason_code_3[2];                                               /* bytes 620 to 621 */
  uint8_t investment_warning_designation_date_3[8];                                          /* bytes 622 to 629 */
  uint8_t investment_warning_reason_code_4[2];                                               /* bytes 630 to 631 */
  uint8_t investment_warning_designation_date_4[8];                                          /* bytes 632 to 639 */
  uint8_t investment_warning_reason_code_5[2];                                               /* bytes 640 to 641 */
  uint8_t investment_warning_designation_date_5[8];                                          /* bytes 642 to 649 */
  uint8_t investment_warning_reason_code_6[2];                                               /* bytes 650 to 651 */
  uint8_t investment_warning_designation_date_6[8];                                          /* bytes 652 to 659 */
  uint8_t investment_warning_reason_code_7[2];                                               /* bytes 660 to 661 */
  uint8_t investment_warning_designation_date_7[8];                                          /* bytes 662 to 669 */
  uint8_t investment_warning_reason_code_8[2];                                               /* bytes 670 to 671 */
  uint8_t investment_warning_designation_date_8[8];                                          /* bytes 672 to 679 */
  uint8_t investment_warning_reason_code_9[2];                                               /* bytes 680 to 681 */
  uint8_t investment_warning_designation_date_9[8];                                          /* bytes 682 to 689 */
  uint8_t investment_warning_reason_code_10[2];                                              /* bytes 690 to 691 */
  uint8_t investment_warning_designation_date_10[8];                                         /* bytes 692 to 699 */
  uint8_t investment_warning_reason_code_11[2];                                              /* bytes 700 to 701 */
  uint8_t investment_warning_designation_date_11[8];                                         /* bytes 702 to 709 */
  uint8_t investment_warning_reason_code_12[2];                                              /* bytes 710 to 711 */
  uint8_t investment_warning_designation_date_12[8];                                         /* bytes 712 to 719 */
  uint8_t investment_warning_reason_code_13[2];                                              /* bytes 720 to 721 */
  uint8_t investment_warning_designation_date_13[8];                                         /* bytes 722 to 729 */
  uint8_t investment_warning_reason_code_14[2];                                              /* bytes 730 to 731 */
  uint8_t investment_warning_designation_date_14[8];                                         /* bytes 732 to 739 */
  uint8_t investment_warning_reason_code_15[2];                                              /* bytes 740 to 741 */
  uint8_t investment_warning_designation_date_15[8];                                         /* bytes 742 to 749 */
  uint8_t filler_1;                                                                          /* byte 750 */
  uint8_t market_capitalization_scale;                                                       /* byte 751 */
  uint8_t index_business_large[2];                                                           /* bytes 752 to 753 */
  uint8_t index_business_medium[2];                                                          /* bytes 754 to 755 */
  uint8_t index_business_small[3];                                                           /* bytes 756 to 758 */
  uint8_t venture_category;                                                                  /* byte 759 */
  uint8_t quotation_category;                                                                /* byte 760 */
  uint8_t clear_off_allowance;                                                               /* byte 761 */
  uint8_t market_alert_type_code[2];                                                         /* bytes 762 to 763 */
  uint8_t filler_130[130];                                                                   /* bytes 764 to 893 */
  uint8_t end_keyword;                                                                       /* byte 894 */
} KOtcIssueBatchMessage;

/* any K Otc Issue Batch Message at all: every byte one the checker chooses */
static void any_k_otc_issue_batch_message(KOtcIssueBatchMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->issue_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->shorten_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->process_date[i] = arbitrary(); }
  for (size_t i = 0; i < 80; i++) { record->korean_issue_name[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->shorten_english_name[i] = arbitrary(); }
  for (size_t i = 0; i < 80; i++) { record->english_issuename[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->issue_nameshorten_korean_name[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->issue_seq_number[i] = arbitrary(); }
  record->issue_type = arbitrary();
  record->small_or_medium_middle_standing_enterprise_category_article_94_of_the_inc_uidxp0 = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->standard_industry_business_code[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->trading_basis_price[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->previous_closing_price[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->previous_weighted_average_stockprice[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->issued_securities_number[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->par_value[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->accounting_closing_month[i] = arbitrary(); }
  record->accounting_closing_type = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->per[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->eps[i] = arbitrary(); }
  record->trading_halt_yn = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->trading_halt_reason[i] = arbitrary(); }
  record->off_type = arbitrary();
  for (size_t i = 0; i < 40; i++) { record->registered_applicant[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trading_start_date[i] = arbitrary(); }
  record->lift_category = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->mid_year_highest_price[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->mid_year_lowest_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mid_year_highest_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mid_year_lowest_date[i] = arbitrary(); }
  for (size_t i = 0; i < 17; i++) { record->year_accumulation_trading_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->year_accumulation_trading_amount[i] = arbitrary(); }
  record->public_offering_type = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->public_offering_price[i] = arbitrary(); }
  record->section_type = arbitrary();
  record->exchange_delisting_history = arbitrary();
  for (size_t i = 0; i < 14; i++) { record->previous_trading_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->upper_limit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->lower_limit_price[i] = arbitrary(); }
  record->unfaithful_disclosure = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_designated_date_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_expiry_date_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_designated_date_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_expiry_date_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_designated_date_3[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_expiry_date_3[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_designated_date_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_expiry_date_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_designated_date_5[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_expiry_date_5[i] = arbitrary(); }
  record->investment_warning_yn = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_1[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_3[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_3[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_4[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_5[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_5[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_6[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_6[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_7[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_7[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_8[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_9[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_9[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_10[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_10[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_11[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_11[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_12[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_12[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_13[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_13[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_14[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_14[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_15[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_15[i] = arbitrary(); }
  record->filler_1 = arbitrary();
  record->market_capitalization_scale = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->index_business_large[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->index_business_medium[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->index_business_small[i] = arbitrary(); }
  record->venture_category = arbitrary();
  record->quotation_category = arbitrary();
  record->clear_off_allowance = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->market_alert_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 130; i++) { record->filler_130[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* K Otc Issue Batch Message to the wire: 895 bytes from at, returning where the next byte goes */
static size_t encode_k_otc_issue_batch_message(const KOtcIssueBatchMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->issue_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->seq_number[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->shorten_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->process_date[i]; }
  for (size_t i = 0; i < 80; i++) { wire[at++] = record->korean_issue_name[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->shorten_english_name[i]; }
  for (size_t i = 0; i < 80; i++) { wire[at++] = record->english_issuename[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->issue_nameshorten_korean_name[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->issue_seq_number[i]; }
  wire[at++] = record->issue_type;
  wire[at++] = record->small_or_medium_middle_standing_enterprise_category_article_94_of_the_inc_uidxp0;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->standard_industry_business_code[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->trading_basis_price[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->previous_closing_price[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->previous_weighted_average_stockprice[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->issued_securities_number[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->par_value[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->accounting_closing_month[i]; }
  wire[at++] = record->accounting_closing_type;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->per[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->eps[i]; }
  wire[at++] = record->trading_halt_yn;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_halt_reason[i]; }
  wire[at++] = record->off_type;
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->registered_applicant[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_start_date[i]; }
  wire[at++] = record->lift_category;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->mid_year_highest_price[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->mid_year_lowest_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mid_year_highest_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mid_year_lowest_date[i]; }
  for (size_t i = 0; i < 17; i++) { wire[at++] = record->year_accumulation_trading_quantity[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->year_accumulation_trading_amount[i]; }
  wire[at++] = record->public_offering_type;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->public_offering_price[i]; }
  wire[at++] = record->section_type;
  wire[at++] = record->exchange_delisting_history;
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->previous_trading_amount[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->upper_limit_price[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->lower_limit_price[i]; }
  wire[at++] = record->unfaithful_disclosure;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->unfaithful_disclosure_designated_date_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->unfaithful_disclosure_expiry_date_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->unfaithful_disclosure_designated_date_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->unfaithful_disclosure_expiry_date_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->unfaithful_disclosure_designated_date_3[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->unfaithful_disclosure_expiry_date_3[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->unfaithful_disclosure_designated_date_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->unfaithful_disclosure_expiry_date_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->unfaithful_disclosure_designated_date_5[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->unfaithful_disclosure_expiry_date_5[i]; }
  wire[at++] = record->investment_warning_yn;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_1[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_3[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_3[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_4[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_5[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_5[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_6[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_6[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_7[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_7[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_8[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_9[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_9[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_10[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_10[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_11[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_11[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_12[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_12[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_13[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_13[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_14[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_14[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->investment_warning_reason_code_15[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->investment_warning_designation_date_15[i]; }
  wire[at++] = record->filler_1;
  wire[at++] = record->market_capitalization_scale;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->index_business_large[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->index_business_medium[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->index_business_small[i]; }
  wire[at++] = record->venture_category;
  wire[at++] = record->quotation_category;
  wire[at++] = record->clear_off_allowance;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_alert_type_code[i]; }
  for (size_t i = 0; i < 130; i++) { wire[at++] = record->filler_130[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* K Otc Issue Batch Message off the wire: 895 bytes from at, returning where the next byte lies */
static size_t decode_k_otc_issue_batch_message(KOtcIssueBatchMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->issue_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->shorten_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->process_date[i] = wire[at++]; }
  for (size_t i = 0; i < 80; i++) { record->korean_issue_name[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->shorten_english_name[i] = wire[at++]; }
  for (size_t i = 0; i < 80; i++) { record->english_issuename[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->issue_nameshorten_korean_name[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->issue_seq_number[i] = wire[at++]; }
  record->issue_type = wire[at++];
  record->small_or_medium_middle_standing_enterprise_category_article_94_of_the_inc_uidxp0 = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->standard_industry_business_code[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->trading_basis_price[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->previous_closing_price[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->previous_weighted_average_stockprice[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->issued_securities_number[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->par_value[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->accounting_closing_month[i] = wire[at++]; }
  record->accounting_closing_type = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->per[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->eps[i] = wire[at++]; }
  record->trading_halt_yn = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->trading_halt_reason[i] = wire[at++]; }
  record->off_type = wire[at++];
  for (size_t i = 0; i < 40; i++) { record->registered_applicant[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trading_start_date[i] = wire[at++]; }
  record->lift_category = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->mid_year_highest_price[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->mid_year_lowest_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mid_year_highest_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mid_year_lowest_date[i] = wire[at++]; }
  for (size_t i = 0; i < 17; i++) { record->year_accumulation_trading_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->year_accumulation_trading_amount[i] = wire[at++]; }
  record->public_offering_type = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->public_offering_price[i] = wire[at++]; }
  record->section_type = wire[at++];
  record->exchange_delisting_history = wire[at++];
  for (size_t i = 0; i < 14; i++) { record->previous_trading_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->upper_limit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->lower_limit_price[i] = wire[at++]; }
  record->unfaithful_disclosure = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_designated_date_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_expiry_date_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_designated_date_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_expiry_date_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_designated_date_3[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_expiry_date_3[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_designated_date_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_expiry_date_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_designated_date_5[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->unfaithful_disclosure_expiry_date_5[i] = wire[at++]; }
  record->investment_warning_yn = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_1[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_3[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_3[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_4[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_5[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_5[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_6[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_6[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_7[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_7[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_8[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_9[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_9[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_10[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_10[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_11[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_11[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_12[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_12[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_13[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_13[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_14[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_14[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->investment_warning_reason_code_15[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->investment_warning_designation_date_15[i] = wire[at++]; }
  record->filler_1 = wire[at++];
  record->market_capitalization_scale = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->index_business_large[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->index_business_medium[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->index_business_small[i] = wire[at++]; }
  record->venture_category = wire[at++];
  record->quotation_category = wire[at++];
  record->clear_off_allowance = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->market_alert_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 130; i++) { record->filler_130[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of K Otc Issue Batch Message lies on the wire at its own offset */
static void lies_k_otc_issue_batch_message(const KOtcIssueBatchMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->issue_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->seq_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 20 + i] == record->shorten_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->process_date[i]); }
  for (size_t i = 0; i < 80; i++) { assert(wire[at + 37 + i] == record->korean_issue_name[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 117 + i] == record->shorten_english_name[i]); }
  for (size_t i = 0; i < 80; i++) { assert(wire[at + 157 + i] == record->english_issuename[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 237 + i] == record->issue_nameshorten_korean_name[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 277 + i] == record->issue_seq_number[i]); }
  assert(wire[at + 282] == record->issue_type);
  assert(wire[at + 283] == record->small_or_medium_middle_standing_enterprise_category_article_94_of_the_inc_uidxp0);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 284 + i] == record->standard_industry_business_code[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 291 + i] == record->trading_basis_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 300 + i] == record->previous_closing_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 309 + i] == record->previous_weighted_average_stockprice[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 318 + i] == record->issued_securities_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 333 + i] == record->par_value[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 342 + i] == record->accounting_closing_month[i]); }
  assert(wire[at + 344] == record->accounting_closing_type);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 345 + i] == record->per[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 351 + i] == record->eps[i]); }
  assert(wire[at + 360] == record->trading_halt_yn);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 361 + i] == record->trading_halt_reason[i]); }
  assert(wire[at + 363] == record->off_type);
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 364 + i] == record->registered_applicant[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 404 + i] == record->trading_start_date[i]); }
  assert(wire[at + 412] == record->lift_category);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 413 + i] == record->mid_year_highest_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 422 + i] == record->mid_year_lowest_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 431 + i] == record->mid_year_highest_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 435 + i] == record->mid_year_lowest_date[i]); }
  for (size_t i = 0; i < 17; i++) { assert(wire[at + 439 + i] == record->year_accumulation_trading_quantity[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 456 + i] == record->year_accumulation_trading_amount[i]); }
  assert(wire[at + 474] == record->public_offering_type);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 475 + i] == record->public_offering_price[i]); }
  assert(wire[at + 484] == record->section_type);
  assert(wire[at + 485] == record->exchange_delisting_history);
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 486 + i] == record->previous_trading_amount[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 500 + i] == record->upper_limit_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 509 + i] == record->lower_limit_price[i]); }
  assert(wire[at + 518] == record->unfaithful_disclosure);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 519 + i] == record->unfaithful_disclosure_designated_date_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 527 + i] == record->unfaithful_disclosure_expiry_date_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 535 + i] == record->unfaithful_disclosure_designated_date_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 543 + i] == record->unfaithful_disclosure_expiry_date_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 551 + i] == record->unfaithful_disclosure_designated_date_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 559 + i] == record->unfaithful_disclosure_expiry_date_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 567 + i] == record->unfaithful_disclosure_designated_date_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 575 + i] == record->unfaithful_disclosure_expiry_date_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 583 + i] == record->unfaithful_disclosure_designated_date_5[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 591 + i] == record->unfaithful_disclosure_expiry_date_5[i]); }
  assert(wire[at + 599] == record->investment_warning_yn);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 600 + i] == record->investment_warning_reason_code_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 602 + i] == record->investment_warning_designation_date_1[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 610 + i] == record->investment_warning_reason_code_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 612 + i] == record->investment_warning_designation_date_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 620 + i] == record->investment_warning_reason_code_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 622 + i] == record->investment_warning_designation_date_3[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 630 + i] == record->investment_warning_reason_code_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 632 + i] == record->investment_warning_designation_date_4[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 640 + i] == record->investment_warning_reason_code_5[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 642 + i] == record->investment_warning_designation_date_5[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 650 + i] == record->investment_warning_reason_code_6[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 652 + i] == record->investment_warning_designation_date_6[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 660 + i] == record->investment_warning_reason_code_7[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 662 + i] == record->investment_warning_designation_date_7[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 670 + i] == record->investment_warning_reason_code_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 672 + i] == record->investment_warning_designation_date_8[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 680 + i] == record->investment_warning_reason_code_9[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 682 + i] == record->investment_warning_designation_date_9[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 690 + i] == record->investment_warning_reason_code_10[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 692 + i] == record->investment_warning_designation_date_10[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 700 + i] == record->investment_warning_reason_code_11[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 702 + i] == record->investment_warning_designation_date_11[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 710 + i] == record->investment_warning_reason_code_12[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 712 + i] == record->investment_warning_designation_date_12[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 720 + i] == record->investment_warning_reason_code_13[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 722 + i] == record->investment_warning_designation_date_13[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 730 + i] == record->investment_warning_reason_code_14[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 732 + i] == record->investment_warning_designation_date_14[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 740 + i] == record->investment_warning_reason_code_15[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 742 + i] == record->investment_warning_designation_date_15[i]); }
  assert(wire[at + 750] == record->filler_1);
  assert(wire[at + 751] == record->market_capitalization_scale);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 752 + i] == record->index_business_large[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 754 + i] == record->index_business_medium[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 756 + i] == record->index_business_small[i]); }
  assert(wire[at + 759] == record->venture_category);
  assert(wire[at + 760] == record->quotation_category);
  assert(wire[at + 761] == record->clear_off_allowance);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 762 + i] == record->market_alert_type_code[i]); }
  for (size_t i = 0; i < 130; i++) { assert(wire[at + 764 + i] == record->filler_130[i]); }
  assert(wire[at + 894] == record->end_keyword);
}

/* what was read of K Otc Issue Batch Message is what was written, byte for byte */
static void equal_k_otc_issue_batch_message(const KOtcIssueBatchMessage *read, const KOtcIssueBatchMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->issue_code[i] == written->issue_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->seq_number[i] == written->seq_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->shorten_code[i] == written->shorten_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->process_date[i] == written->process_date[i]); }
  for (size_t i = 0; i < 80; i++) { assert(read->korean_issue_name[i] == written->korean_issue_name[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->shorten_english_name[i] == written->shorten_english_name[i]); }
  for (size_t i = 0; i < 80; i++) { assert(read->english_issuename[i] == written->english_issuename[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->issue_nameshorten_korean_name[i] == written->issue_nameshorten_korean_name[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->issue_seq_number[i] == written->issue_seq_number[i]); }
  assert(read->issue_type == written->issue_type);
  assert(read->small_or_medium_middle_standing_enterprise_category_article_94_of_the_inc_uidxp0 == written->small_or_medium_middle_standing_enterprise_category_article_94_of_the_inc_uidxp0);
  for (size_t i = 0; i < 7; i++) { assert(read->standard_industry_business_code[i] == written->standard_industry_business_code[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->trading_basis_price[i] == written->trading_basis_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->previous_closing_price[i] == written->previous_closing_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->previous_weighted_average_stockprice[i] == written->previous_weighted_average_stockprice[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->issued_securities_number[i] == written->issued_securities_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->par_value[i] == written->par_value[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->accounting_closing_month[i] == written->accounting_closing_month[i]); }
  assert(read->accounting_closing_type == written->accounting_closing_type);
  for (size_t i = 0; i < 6; i++) { assert(read->per[i] == written->per[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->eps[i] == written->eps[i]); }
  assert(read->trading_halt_yn == written->trading_halt_yn);
  for (size_t i = 0; i < 2; i++) { assert(read->trading_halt_reason[i] == written->trading_halt_reason[i]); }
  assert(read->off_type == written->off_type);
  for (size_t i = 0; i < 40; i++) { assert(read->registered_applicant[i] == written->registered_applicant[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trading_start_date[i] == written->trading_start_date[i]); }
  assert(read->lift_category == written->lift_category);
  for (size_t i = 0; i < 9; i++) { assert(read->mid_year_highest_price[i] == written->mid_year_highest_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->mid_year_lowest_price[i] == written->mid_year_lowest_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mid_year_highest_date[i] == written->mid_year_highest_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mid_year_lowest_date[i] == written->mid_year_lowest_date[i]); }
  for (size_t i = 0; i < 17; i++) { assert(read->year_accumulation_trading_quantity[i] == written->year_accumulation_trading_quantity[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->year_accumulation_trading_amount[i] == written->year_accumulation_trading_amount[i]); }
  assert(read->public_offering_type == written->public_offering_type);
  for (size_t i = 0; i < 9; i++) { assert(read->public_offering_price[i] == written->public_offering_price[i]); }
  assert(read->section_type == written->section_type);
  assert(read->exchange_delisting_history == written->exchange_delisting_history);
  for (size_t i = 0; i < 14; i++) { assert(read->previous_trading_amount[i] == written->previous_trading_amount[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->upper_limit_price[i] == written->upper_limit_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->lower_limit_price[i] == written->lower_limit_price[i]); }
  assert(read->unfaithful_disclosure == written->unfaithful_disclosure);
  for (size_t i = 0; i < 8; i++) { assert(read->unfaithful_disclosure_designated_date_1[i] == written->unfaithful_disclosure_designated_date_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->unfaithful_disclosure_expiry_date_1[i] == written->unfaithful_disclosure_expiry_date_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->unfaithful_disclosure_designated_date_2[i] == written->unfaithful_disclosure_designated_date_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->unfaithful_disclosure_expiry_date_2[i] == written->unfaithful_disclosure_expiry_date_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->unfaithful_disclosure_designated_date_3[i] == written->unfaithful_disclosure_designated_date_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->unfaithful_disclosure_expiry_date_3[i] == written->unfaithful_disclosure_expiry_date_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->unfaithful_disclosure_designated_date_4[i] == written->unfaithful_disclosure_designated_date_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->unfaithful_disclosure_expiry_date_4[i] == written->unfaithful_disclosure_expiry_date_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->unfaithful_disclosure_designated_date_5[i] == written->unfaithful_disclosure_designated_date_5[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->unfaithful_disclosure_expiry_date_5[i] == written->unfaithful_disclosure_expiry_date_5[i]); }
  assert(read->investment_warning_yn == written->investment_warning_yn);
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_1[i] == written->investment_warning_reason_code_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_1[i] == written->investment_warning_designation_date_1[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_2[i] == written->investment_warning_reason_code_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_2[i] == written->investment_warning_designation_date_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_3[i] == written->investment_warning_reason_code_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_3[i] == written->investment_warning_designation_date_3[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_4[i] == written->investment_warning_reason_code_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_4[i] == written->investment_warning_designation_date_4[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_5[i] == written->investment_warning_reason_code_5[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_5[i] == written->investment_warning_designation_date_5[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_6[i] == written->investment_warning_reason_code_6[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_6[i] == written->investment_warning_designation_date_6[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_7[i] == written->investment_warning_reason_code_7[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_7[i] == written->investment_warning_designation_date_7[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_8[i] == written->investment_warning_reason_code_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_8[i] == written->investment_warning_designation_date_8[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_9[i] == written->investment_warning_reason_code_9[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_9[i] == written->investment_warning_designation_date_9[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_10[i] == written->investment_warning_reason_code_10[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_10[i] == written->investment_warning_designation_date_10[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_11[i] == written->investment_warning_reason_code_11[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_11[i] == written->investment_warning_designation_date_11[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_12[i] == written->investment_warning_reason_code_12[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_12[i] == written->investment_warning_designation_date_12[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_13[i] == written->investment_warning_reason_code_13[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_13[i] == written->investment_warning_designation_date_13[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_14[i] == written->investment_warning_reason_code_14[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_14[i] == written->investment_warning_designation_date_14[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->investment_warning_reason_code_15[i] == written->investment_warning_reason_code_15[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->investment_warning_designation_date_15[i] == written->investment_warning_designation_date_15[i]); }
  assert(read->filler_1 == written->filler_1);
  assert(read->market_capitalization_scale == written->market_capitalization_scale);
  for (size_t i = 0; i < 2; i++) { assert(read->index_business_large[i] == written->index_business_large[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->index_business_medium[i] == written->index_business_medium[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->index_business_small[i] == written->index_business_small[i]); }
  assert(read->venture_category == written->venture_category);
  assert(read->quotation_category == written->quotation_category);
  assert(read->clear_off_allowance == written->clear_off_allowance);
  for (size_t i = 0; i < 2; i++) { assert(read->market_alert_type_code[i] == written->market_alert_type_code[i]); }
  for (size_t i = 0; i < 130; i++) { assert(read->filler_130[i] == written->filler_130[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* K Otc Issue Batch Message: written and read back, then read and written back */
static void check_k_otc_issue_batch_message(void) {
  KOtcIssueBatchMessage sent;
  KOtcIssueBatchMessage got;
  uint8_t wire[895];
  uint8_t again[895];

  any_k_otc_issue_batch_message(&sent);
  assert(encode_k_otc_issue_batch_message(&sent, wire, 0) == 895);
  lies_k_otc_issue_batch_message(&sent, wire, 0);
  assert(decode_k_otc_issue_batch_message(&got, wire, 0) == 895);
  equal_k_otc_issue_batch_message(&got, &sent);

  for (size_t i = 0; i < 895; i++) { wire[i] = arbitrary(); }
  assert(decode_k_otc_issue_batch_message(&got, wire, 0) == 895);
  assert(encode_k_otc_issue_batch_message(&got, again, 0) == 895);
  for (size_t i = 0; i < 895; i++) { assert(again[i] == wire[i]); }
}

/* ---- K Otc Public Disclosure Batch Message: 1361 bytes ----------------------- */

/* K-OTC public disclosure, batch. */
typedef struct {
  uint8_t isin[12];                                    /* bytes 0 to 11 */
  uint8_t public_information_isin[6];                  /* bytes 12 to 17 */
  uint8_t public_information_total_page_seq_index[5];  /* bytes 18 to 22 */
  uint8_t public_information_per_page_isin[5];         /* bytes 23 to 27 */
  uint8_t public_information_date[8];                  /* bytes 28 to 35 */
  uint8_t transmission_date[8];                        /* bytes 36 to 43 */
  uint8_t announcement_market_category;                /* byte 44 */
  uint8_t type_name[40];                               /* bytes 45 to 84 */
  uint8_t process;                                     /* byte 85 */
  uint8_t disclosure_reason[5];                        /* bytes 86 to 90 */
  uint8_t korean_english_category;                     /* byte 91 */
  uint8_t announcement_title[264];                     /* bytes 92 to 355 */
  uint8_t announcement_detail[1000];                   /* bytes 356 to 1355 */
  uint8_t listing_status;                              /* byte 1356 */
  uint8_t announcement_contents_listed_status;         /* byte 1357 */
  uint8_t security_code_number[2];                     /* bytes 1358 to 1359 */
  uint8_t end_keyword;                                 /* byte 1360 */
} KOtcPublicDisclosureBatchMessage;

/* any K Otc Public Disclosure Batch Message at all: every byte one the checker chooses */
static void any_k_otc_public_disclosure_batch_message(KOtcPublicDisclosureBatchMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->public_information_isin[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->public_information_total_page_seq_index[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->public_information_per_page_isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->public_information_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transmission_date[i] = arbitrary(); }
  record->announcement_market_category = arbitrary();
  for (size_t i = 0; i < 40; i++) { record->type_name[i] = arbitrary(); }
  record->process = arbitrary();
  for (size_t i = 0; i < 5; i++) { record->disclosure_reason[i] = arbitrary(); }
  record->korean_english_category = arbitrary();
  for (size_t i = 0; i < 264; i++) { record->announcement_title[i] = arbitrary(); }
  for (size_t i = 0; i < 1000; i++) { record->announcement_detail[i] = arbitrary(); }
  record->listing_status = arbitrary();
  record->announcement_contents_listed_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->security_code_number[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* K Otc Public Disclosure Batch Message to the wire: 1361 bytes from at, returning where the next byte goes */
static size_t encode_k_otc_public_disclosure_batch_message(const KOtcPublicDisclosureBatchMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->public_information_isin[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->public_information_total_page_seq_index[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->public_information_per_page_isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->public_information_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transmission_date[i]; }
  wire[at++] = record->announcement_market_category;
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->type_name[i]; }
  wire[at++] = record->process;
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->disclosure_reason[i]; }
  wire[at++] = record->korean_english_category;
  for (size_t i = 0; i < 264; i++) { wire[at++] = record->announcement_title[i]; }
  for (size_t i = 0; i < 1000; i++) { wire[at++] = record->announcement_detail[i]; }
  wire[at++] = record->listing_status;
  wire[at++] = record->announcement_contents_listed_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_code_number[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* K Otc Public Disclosure Batch Message off the wire: 1361 bytes from at, returning where the next byte lies */
static size_t decode_k_otc_public_disclosure_batch_message(KOtcPublicDisclosureBatchMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->public_information_isin[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->public_information_total_page_seq_index[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->public_information_per_page_isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->public_information_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transmission_date[i] = wire[at++]; }
  record->announcement_market_category = wire[at++];
  for (size_t i = 0; i < 40; i++) { record->type_name[i] = wire[at++]; }
  record->process = wire[at++];
  for (size_t i = 0; i < 5; i++) { record->disclosure_reason[i] = wire[at++]; }
  record->korean_english_category = wire[at++];
  for (size_t i = 0; i < 264; i++) { record->announcement_title[i] = wire[at++]; }
  for (size_t i = 0; i < 1000; i++) { record->announcement_detail[i] = wire[at++]; }
  record->listing_status = wire[at++];
  record->announcement_contents_listed_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->security_code_number[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of K Otc Public Disclosure Batch Message lies on the wire at its own offset */
static void lies_k_otc_public_disclosure_batch_message(const KOtcPublicDisclosureBatchMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 12 + i] == record->public_information_isin[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 18 + i] == record->public_information_total_page_seq_index[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 23 + i] == record->public_information_per_page_isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->public_information_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->transmission_date[i]); }
  assert(wire[at + 44] == record->announcement_market_category);
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 45 + i] == record->type_name[i]); }
  assert(wire[at + 85] == record->process);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 86 + i] == record->disclosure_reason[i]); }
  assert(wire[at + 91] == record->korean_english_category);
  for (size_t i = 0; i < 264; i++) { assert(wire[at + 92 + i] == record->announcement_title[i]); }
  for (size_t i = 0; i < 1000; i++) { assert(wire[at + 356 + i] == record->announcement_detail[i]); }
  assert(wire[at + 1356] == record->listing_status);
  assert(wire[at + 1357] == record->announcement_contents_listed_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 1358 + i] == record->security_code_number[i]); }
  assert(wire[at + 1360] == record->end_keyword);
}

/* what was read of K Otc Public Disclosure Batch Message is what was written, byte for byte */
static void equal_k_otc_public_disclosure_batch_message(const KOtcPublicDisclosureBatchMessage *read, const KOtcPublicDisclosureBatchMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->public_information_isin[i] == written->public_information_isin[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->public_information_total_page_seq_index[i] == written->public_information_total_page_seq_index[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->public_information_per_page_isin[i] == written->public_information_per_page_isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->public_information_date[i] == written->public_information_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transmission_date[i] == written->transmission_date[i]); }
  assert(read->announcement_market_category == written->announcement_market_category);
  for (size_t i = 0; i < 40; i++) { assert(read->type_name[i] == written->type_name[i]); }
  assert(read->process == written->process);
  for (size_t i = 0; i < 5; i++) { assert(read->disclosure_reason[i] == written->disclosure_reason[i]); }
  assert(read->korean_english_category == written->korean_english_category);
  for (size_t i = 0; i < 264; i++) { assert(read->announcement_title[i] == written->announcement_title[i]); }
  for (size_t i = 0; i < 1000; i++) { assert(read->announcement_detail[i] == written->announcement_detail[i]); }
  assert(read->listing_status == written->listing_status);
  assert(read->announcement_contents_listed_status == written->announcement_contents_listed_status);
  for (size_t i = 0; i < 2; i++) { assert(read->security_code_number[i] == written->security_code_number[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* K Otc Public Disclosure Batch Message: written and read back, then read and written back */
static void check_k_otc_public_disclosure_batch_message(void) {
  KOtcPublicDisclosureBatchMessage sent;
  KOtcPublicDisclosureBatchMessage got;
  uint8_t wire[1361];
  uint8_t again[1361];

  any_k_otc_public_disclosure_batch_message(&sent);
  assert(encode_k_otc_public_disclosure_batch_message(&sent, wire, 0) == 1361);
  lies_k_otc_public_disclosure_batch_message(&sent, wire, 0);
  assert(decode_k_otc_public_disclosure_batch_message(&got, wire, 0) == 1361);
  equal_k_otc_public_disclosure_batch_message(&got, &sent);

  for (size_t i = 0; i < 1361; i++) { wire[i] = arbitrary(); }
  assert(decode_k_otc_public_disclosure_batch_message(&got, wire, 0) == 1361);
  assert(encode_k_otc_public_disclosure_batch_message(&got, again, 0) == 1361);
  for (size_t i = 0; i < 1361; i++) { assert(again[i] == wire[i]); }
}

/* ---- K Otc Public Disclosure Message: 1361 bytes ----------------------------- */

/* K-OTC public disclosure, real-time. */
typedef struct {
  uint8_t isin[12];                                    /* bytes 0 to 11 */
  uint8_t public_information_isin[6];                  /* bytes 12 to 17 */
  uint8_t public_information_total_page_seq_index[5];  /* bytes 18 to 22 */
  uint8_t public_information_per_page_isin[5];         /* bytes 23 to 27 */
  uint8_t public_information_date[8];                  /* bytes 28 to 35 */
  uint8_t transmission_date[8];                        /* bytes 36 to 43 */
  uint8_t announcement_market_category;                /* byte 44 */
  uint8_t type_name[40];                               /* bytes 45 to 84 */
  uint8_t process;                                     /* byte 85 */
  uint8_t disclosure_reason[5];                        /* bytes 86 to 90 */
  uint8_t korean_english_category;                     /* byte 91 */
  uint8_t announcement_title[264];                     /* bytes 92 to 355 */
  uint8_t announcement_detail[1000];                   /* bytes 356 to 1355 */
  uint8_t listing_status;                              /* byte 1356 */
  uint8_t announcement_contents_listed_status;         /* byte 1357 */
  uint8_t security_code_number[2];                     /* bytes 1358 to 1359 */
  uint8_t end_keyword;                                 /* byte 1360 */
} KOtcPublicDisclosureMessage;

/* any K Otc Public Disclosure Message at all: every byte one the checker chooses */
static void any_k_otc_public_disclosure_message(KOtcPublicDisclosureMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->public_information_isin[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->public_information_total_page_seq_index[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->public_information_per_page_isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->public_information_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transmission_date[i] = arbitrary(); }
  record->announcement_market_category = arbitrary();
  for (size_t i = 0; i < 40; i++) { record->type_name[i] = arbitrary(); }
  record->process = arbitrary();
  for (size_t i = 0; i < 5; i++) { record->disclosure_reason[i] = arbitrary(); }
  record->korean_english_category = arbitrary();
  for (size_t i = 0; i < 264; i++) { record->announcement_title[i] = arbitrary(); }
  for (size_t i = 0; i < 1000; i++) { record->announcement_detail[i] = arbitrary(); }
  record->listing_status = arbitrary();
  record->announcement_contents_listed_status = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->security_code_number[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* K Otc Public Disclosure Message to the wire: 1361 bytes from at, returning where the next byte goes */
static size_t encode_k_otc_public_disclosure_message(const KOtcPublicDisclosureMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->public_information_isin[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->public_information_total_page_seq_index[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->public_information_per_page_isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->public_information_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transmission_date[i]; }
  wire[at++] = record->announcement_market_category;
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->type_name[i]; }
  wire[at++] = record->process;
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->disclosure_reason[i]; }
  wire[at++] = record->korean_english_category;
  for (size_t i = 0; i < 264; i++) { wire[at++] = record->announcement_title[i]; }
  for (size_t i = 0; i < 1000; i++) { wire[at++] = record->announcement_detail[i]; }
  wire[at++] = record->listing_status;
  wire[at++] = record->announcement_contents_listed_status;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_code_number[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* K Otc Public Disclosure Message off the wire: 1361 bytes from at, returning where the next byte lies */
static size_t decode_k_otc_public_disclosure_message(KOtcPublicDisclosureMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->public_information_isin[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->public_information_total_page_seq_index[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->public_information_per_page_isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->public_information_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transmission_date[i] = wire[at++]; }
  record->announcement_market_category = wire[at++];
  for (size_t i = 0; i < 40; i++) { record->type_name[i] = wire[at++]; }
  record->process = wire[at++];
  for (size_t i = 0; i < 5; i++) { record->disclosure_reason[i] = wire[at++]; }
  record->korean_english_category = wire[at++];
  for (size_t i = 0; i < 264; i++) { record->announcement_title[i] = wire[at++]; }
  for (size_t i = 0; i < 1000; i++) { record->announcement_detail[i] = wire[at++]; }
  record->listing_status = wire[at++];
  record->announcement_contents_listed_status = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->security_code_number[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of K Otc Public Disclosure Message lies on the wire at its own offset */
static void lies_k_otc_public_disclosure_message(const KOtcPublicDisclosureMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 12 + i] == record->public_information_isin[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 18 + i] == record->public_information_total_page_seq_index[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 23 + i] == record->public_information_per_page_isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->public_information_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->transmission_date[i]); }
  assert(wire[at + 44] == record->announcement_market_category);
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 45 + i] == record->type_name[i]); }
  assert(wire[at + 85] == record->process);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 86 + i] == record->disclosure_reason[i]); }
  assert(wire[at + 91] == record->korean_english_category);
  for (size_t i = 0; i < 264; i++) { assert(wire[at + 92 + i] == record->announcement_title[i]); }
  for (size_t i = 0; i < 1000; i++) { assert(wire[at + 356 + i] == record->announcement_detail[i]); }
  assert(wire[at + 1356] == record->listing_status);
  assert(wire[at + 1357] == record->announcement_contents_listed_status);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 1358 + i] == record->security_code_number[i]); }
  assert(wire[at + 1360] == record->end_keyword);
}

/* what was read of K Otc Public Disclosure Message is what was written, byte for byte */
static void equal_k_otc_public_disclosure_message(const KOtcPublicDisclosureMessage *read, const KOtcPublicDisclosureMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->public_information_isin[i] == written->public_information_isin[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->public_information_total_page_seq_index[i] == written->public_information_total_page_seq_index[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->public_information_per_page_isin[i] == written->public_information_per_page_isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->public_information_date[i] == written->public_information_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transmission_date[i] == written->transmission_date[i]); }
  assert(read->announcement_market_category == written->announcement_market_category);
  for (size_t i = 0; i < 40; i++) { assert(read->type_name[i] == written->type_name[i]); }
  assert(read->process == written->process);
  for (size_t i = 0; i < 5; i++) { assert(read->disclosure_reason[i] == written->disclosure_reason[i]); }
  assert(read->korean_english_category == written->korean_english_category);
  for (size_t i = 0; i < 264; i++) { assert(read->announcement_title[i] == written->announcement_title[i]); }
  for (size_t i = 0; i < 1000; i++) { assert(read->announcement_detail[i] == written->announcement_detail[i]); }
  assert(read->listing_status == written->listing_status);
  assert(read->announcement_contents_listed_status == written->announcement_contents_listed_status);
  for (size_t i = 0; i < 2; i++) { assert(read->security_code_number[i] == written->security_code_number[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* K Otc Public Disclosure Message: written and read back, then read and written back */
static void check_k_otc_public_disclosure_message(void) {
  KOtcPublicDisclosureMessage sent;
  KOtcPublicDisclosureMessage got;
  uint8_t wire[1361];
  uint8_t again[1361];

  any_k_otc_public_disclosure_message(&sent);
  assert(encode_k_otc_public_disclosure_message(&sent, wire, 0) == 1361);
  lies_k_otc_public_disclosure_message(&sent, wire, 0);
  assert(decode_k_otc_public_disclosure_message(&got, wire, 0) == 1361);
  equal_k_otc_public_disclosure_message(&got, &sent);

  for (size_t i = 0; i < 1361; i++) { wire[i] = arbitrary(); }
  assert(decode_k_otc_public_disclosure_message(&got, wire, 0) == 1361);
  assert(encode_k_otc_public_disclosure_message(&got, again, 0) == 1361);
  for (size_t i = 0; i < 1361; i++) { assert(again[i] == wire[i]); }
}

/* ---- Otc Bond Traded Info Message: 105 bytes --------------------------------- */

/* OTC Bond Traded Information. Reports today's or prior-day trading history with volume, pretax unit price, yield, settlement date, and FX category. */
typedef struct {
  uint8_t isin[12];                         /* bytes 0 to 11 */
  uint8_t subcategory[2];                   /* bytes 12 to 13 */
  uint8_t trading_date[8];                  /* bytes 14 to 21 */
  uint8_t registered_time[6];               /* bytes 22 to 27 */
  uint8_t process_category;                 /* byte 28 */
  uint8_t registered_number[8];             /* bytes 29 to 36 */
  uint8_t originally_registered_number[8];  /* bytes 37 to 44 */
  uint8_t trading_type_category;            /* byte 45 */
  uint8_t volume[16];                       /* bytes 46 to 61 */
  uint8_t pretax_unit_price[8];             /* bytes 62 to 69 */
  uint8_t pretax_yield[8];                  /* bytes 70 to 77 */
  uint8_t settlement_date_otc[8];           /* bytes 78 to 85 */
  uint8_t market_base_rate[8];              /* bytes 86 to 93 */
  uint8_t fx_category;                      /* byte 94 */
  uint8_t based_fx[8];                      /* bytes 95 to 102 */
  uint8_t trading_category;                 /* byte 103 */
  uint8_t end_keyword;                      /* byte 104 */
} OtcBondTradedInfoMessage;

/* any Otc Bond Traded Info Message at all: every byte one the checker chooses */
static void any_otc_bond_traded_info_message(OtcBondTradedInfoMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->subcategory[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->registered_time[i] = arbitrary(); }
  record->process_category = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->registered_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->originally_registered_number[i] = arbitrary(); }
  record->trading_type_category = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->volume[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->pretax_unit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->pretax_yield[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->settlement_date_otc[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->market_base_rate[i] = arbitrary(); }
  record->fx_category = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->based_fx[i] = arbitrary(); }
  record->trading_category = arbitrary();
  record->end_keyword = arbitrary();
}

/* Otc Bond Traded Info Message to the wire: 105 bytes from at, returning where the next byte goes */
static size_t encode_otc_bond_traded_info_message(const OtcBondTradedInfoMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->subcategory[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->registered_time[i]; }
  wire[at++] = record->process_category;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->registered_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->originally_registered_number[i]; }
  wire[at++] = record->trading_type_category;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->volume[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->pretax_unit_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->pretax_yield[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_date_otc[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->market_base_rate[i]; }
  wire[at++] = record->fx_category;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->based_fx[i]; }
  wire[at++] = record->trading_category;
  wire[at++] = record->end_keyword;

  return at;
}

/* Otc Bond Traded Info Message off the wire: 105 bytes from at, returning where the next byte lies */
static size_t decode_otc_bond_traded_info_message(OtcBondTradedInfoMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->subcategory[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->registered_time[i] = wire[at++]; }
  record->process_category = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->registered_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->originally_registered_number[i] = wire[at++]; }
  record->trading_type_category = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->volume[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->pretax_unit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->pretax_yield[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->settlement_date_otc[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->market_base_rate[i] = wire[at++]; }
  record->fx_category = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->based_fx[i] = wire[at++]; }
  record->trading_category = wire[at++];
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Otc Bond Traded Info Message lies on the wire at its own offset */
static void lies_otc_bond_traded_info_message(const OtcBondTradedInfoMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->subcategory[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 22 + i] == record->registered_time[i]); }
  assert(wire[at + 28] == record->process_category);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->registered_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 37 + i] == record->originally_registered_number[i]); }
  assert(wire[at + 45] == record->trading_type_category);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 46 + i] == record->volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 62 + i] == record->pretax_unit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 70 + i] == record->pretax_yield[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 78 + i] == record->settlement_date_otc[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 86 + i] == record->market_base_rate[i]); }
  assert(wire[at + 94] == record->fx_category);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 95 + i] == record->based_fx[i]); }
  assert(wire[at + 103] == record->trading_category);
  assert(wire[at + 104] == record->end_keyword);
}

/* what was read of Otc Bond Traded Info Message is what was written, byte for byte */
static void equal_otc_bond_traded_info_message(const OtcBondTradedInfoMessage *read, const OtcBondTradedInfoMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->subcategory[i] == written->subcategory[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->registered_time[i] == written->registered_time[i]); }
  assert(read->process_category == written->process_category);
  for (size_t i = 0; i < 8; i++) { assert(read->registered_number[i] == written->registered_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->originally_registered_number[i] == written->originally_registered_number[i]); }
  assert(read->trading_type_category == written->trading_type_category);
  for (size_t i = 0; i < 16; i++) { assert(read->volume[i] == written->volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->pretax_unit_price[i] == written->pretax_unit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->pretax_yield[i] == written->pretax_yield[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_date_otc[i] == written->settlement_date_otc[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->market_base_rate[i] == written->market_base_rate[i]); }
  assert(read->fx_category == written->fx_category);
  for (size_t i = 0; i < 8; i++) { assert(read->based_fx[i] == written->based_fx[i]); }
  assert(read->trading_category == written->trading_category);
  assert(read->end_keyword == written->end_keyword);
}

/* Otc Bond Traded Info Message: written and read back, then read and written back */
static void check_otc_bond_traded_info_message(void) {
  OtcBondTradedInfoMessage sent;
  OtcBondTradedInfoMessage got;
  uint8_t wire[105];
  uint8_t again[105];

  any_otc_bond_traded_info_message(&sent);
  assert(encode_otc_bond_traded_info_message(&sent, wire, 0) == 105);
  lies_otc_bond_traded_info_message(&sent, wire, 0);
  assert(decode_otc_bond_traded_info_message(&got, wire, 0) == 105);
  equal_otc_bond_traded_info_message(&got, &sent);

  for (size_t i = 0; i < 105; i++) { wire[i] = arbitrary(); }
  assert(decode_otc_bond_traded_info_message(&got, wire, 0) == 105);
  assert(encode_otc_bond_traded_info_message(&got, again, 0) == 105);
  for (size_t i = 0; i < 105; i++) { assert(again[i] == wire[i]); }
}

/* ---- Otc Bond Trades Per Institution Message: 105 bytes ---------------------- */

/* OTC Bond trade aggregates per institution. Reports bid and ask yields and trading volumes/values per institution code and bond type. */
typedef struct {
  uint8_t data_process_category;               /* byte 0 */
  uint8_t date[8];                             /* bytes 1 to 8 */
  uint8_t institution_code[4];                 /* bytes 9 to 12 */
  uint8_t bond_type_code[4];                   /* bytes 13 to 16 */
  uint8_t ask_yield_institution[8];            /* bytes 17 to 24 */
  uint8_t ask_trading_volume_institution[15];  /* bytes 25 to 39 */
  uint8_t ask_trading_value_institution[15];   /* bytes 40 to 54 */
  uint8_t bid_yield_institution[8];            /* bytes 55 to 62 */
  uint8_t bid_trading_volume_institution[15];  /* bytes 63 to 77 */
  uint8_t bid_trading_value_institution[15];   /* bytes 78 to 92 */
  uint8_t filler_11[11];                       /* bytes 93 to 103 */
  uint8_t end_keyword;                         /* byte 104 */
} OtcBondTradesPerInstitutionMessage;

/* any Otc Bond Trades Per Institution Message at all: every byte one the checker chooses */
static void any_otc_bond_trades_per_institution_message(OtcBondTradesPerInstitutionMessage *record) {
  record->data_process_category = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->institution_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bond_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_yield_institution[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->ask_trading_volume_institution[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->ask_trading_value_institution[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_yield_institution[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->bid_trading_volume_institution[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->bid_trading_value_institution[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->filler_11[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Otc Bond Trades Per Institution Message to the wire: 105 bytes from at, returning where the next byte goes */
static size_t encode_otc_bond_trades_per_institution_message(const OtcBondTradesPerInstitutionMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->data_process_category;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->institution_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bond_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_yield_institution[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->ask_trading_volume_institution[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->ask_trading_value_institution[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_yield_institution[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->bid_trading_volume_institution[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->bid_trading_value_institution[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->filler_11[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Otc Bond Trades Per Institution Message off the wire: 105 bytes from at, returning where the next byte lies */
static size_t decode_otc_bond_trades_per_institution_message(OtcBondTradesPerInstitutionMessage *record, const uint8_t *wire, size_t at) {
  record->data_process_category = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->institution_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bond_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_yield_institution[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->ask_trading_volume_institution[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->ask_trading_value_institution[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_yield_institution[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->bid_trading_volume_institution[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->bid_trading_value_institution[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->filler_11[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Otc Bond Trades Per Institution Message lies on the wire at its own offset */
static void lies_otc_bond_trades_per_institution_message(const OtcBondTradesPerInstitutionMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->data_process_category);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 1 + i] == record->date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 9 + i] == record->institution_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 13 + i] == record->bond_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 17 + i] == record->ask_yield_institution[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 25 + i] == record->ask_trading_volume_institution[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 40 + i] == record->ask_trading_value_institution[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 55 + i] == record->bid_yield_institution[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 63 + i] == record->bid_trading_volume_institution[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 78 + i] == record->bid_trading_value_institution[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 93 + i] == record->filler_11[i]); }
  assert(wire[at + 104] == record->end_keyword);
}

/* what was read of Otc Bond Trades Per Institution Message is what was written, byte for byte */
static void equal_otc_bond_trades_per_institution_message(const OtcBondTradesPerInstitutionMessage *read, const OtcBondTradesPerInstitutionMessage *written) {
  assert(read->data_process_category == written->data_process_category);
  for (size_t i = 0; i < 8; i++) { assert(read->date[i] == written->date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->institution_code[i] == written->institution_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bond_type_code[i] == written->bond_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_yield_institution[i] == written->ask_yield_institution[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->ask_trading_volume_institution[i] == written->ask_trading_volume_institution[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->ask_trading_value_institution[i] == written->ask_trading_value_institution[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_yield_institution[i] == written->bid_yield_institution[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->bid_trading_volume_institution[i] == written->bid_trading_volume_institution[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->bid_trading_value_institution[i] == written->bid_trading_value_institution[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->filler_11[i] == written->filler_11[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Otc Bond Trades Per Institution Message: written and read back, then read and written back */
static void check_otc_bond_trades_per_institution_message(void) {
  OtcBondTradesPerInstitutionMessage sent;
  OtcBondTradesPerInstitutionMessage got;
  uint8_t wire[105];
  uint8_t again[105];

  any_otc_bond_trades_per_institution_message(&sent);
  assert(encode_otc_bond_trades_per_institution_message(&sent, wire, 0) == 105);
  lies_otc_bond_trades_per_institution_message(&sent, wire, 0);
  assert(decode_otc_bond_trades_per_institution_message(&got, wire, 0) == 105);
  equal_otc_bond_trades_per_institution_message(&got, &sent);

  for (size_t i = 0; i < 105; i++) { wire[i] = arbitrary(); }
  assert(decode_otc_bond_trades_per_institution_message(&got, wire, 0) == 105);
  assert(encode_otc_bond_trades_per_institution_message(&got, again, 0) == 105);
  for (size_t i = 0; i < 105; i++) { assert(again[i] == wire[i]); }
}

/* ---- Otc Bond Types Per Investor Message: 135 bytes -------------------------- */

/* OTC Bond trade aggregates per investor category. Bid/ask yields and trading volumes/values per ISIN and investor category. */
typedef struct {
  uint8_t isin[12];                         /* bytes 0 to 11 */
  uint8_t sequence_number[8];               /* bytes 12 to 19 */
  uint8_t trading_date[8];                  /* bytes 20 to 27 */
  uint8_t investor_category[4];             /* bytes 28 to 31 */
  uint8_t ask_yield_investor[10];           /* bytes 32 to 41 */
  uint8_t bid_yield_investor[10];           /* bytes 42 to 51 */
  uint8_t ask_trading_volume_investor[20];  /* bytes 52 to 71 */
  uint8_t bid_trading_volume_investor[20];  /* bytes 72 to 91 */
  uint8_t ask_trading_value_investor[20];   /* bytes 92 to 111 */
  uint8_t bid_trading_value_investor[20];   /* bytes 112 to 131 */
  uint8_t filler_2[2];                      /* bytes 132 to 133 */
  uint8_t end_keyword;                      /* byte 134 */
} OtcBondTypesPerInvestorMessage;

/* any Otc Bond Types Per Investor Message at all: every byte one the checker chooses */
static void any_otc_bond_types_per_investor_message(OtcBondTypesPerInvestorMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->investor_category[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->ask_yield_investor[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->bid_yield_investor[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->ask_trading_volume_investor[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->bid_trading_volume_investor[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->ask_trading_value_investor[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->bid_trading_value_investor[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Otc Bond Types Per Investor Message to the wire: 135 bytes from at, returning where the next byte goes */
static size_t encode_otc_bond_types_per_investor_message(const OtcBondTypesPerInvestorMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->investor_category[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->ask_yield_investor[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->bid_yield_investor[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->ask_trading_volume_investor[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->bid_trading_volume_investor[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->ask_trading_value_investor[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->bid_trading_value_investor[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Otc Bond Types Per Investor Message off the wire: 135 bytes from at, returning where the next byte lies */
static size_t decode_otc_bond_types_per_investor_message(OtcBondTypesPerInvestorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->investor_category[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->ask_yield_investor[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->bid_yield_investor[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->ask_trading_volume_investor[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->bid_trading_volume_investor[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->ask_trading_value_investor[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->bid_trading_value_investor[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Otc Bond Types Per Investor Message lies on the wire at its own offset */
static void lies_otc_bond_types_per_investor_message(const OtcBondTypesPerInvestorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->investor_category[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 32 + i] == record->ask_yield_investor[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 42 + i] == record->bid_yield_investor[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 52 + i] == record->ask_trading_volume_investor[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 72 + i] == record->bid_trading_volume_investor[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 92 + i] == record->ask_trading_value_investor[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 112 + i] == record->bid_trading_value_investor[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 132 + i] == record->filler_2[i]); }
  assert(wire[at + 134] == record->end_keyword);
}

/* what was read of Otc Bond Types Per Investor Message is what was written, byte for byte */
static void equal_otc_bond_types_per_investor_message(const OtcBondTypesPerInvestorMessage *read, const OtcBondTypesPerInvestorMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->investor_category[i] == written->investor_category[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->ask_yield_investor[i] == written->ask_yield_investor[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->bid_yield_investor[i] == written->bid_yield_investor[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->ask_trading_volume_investor[i] == written->ask_trading_volume_investor[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->bid_trading_volume_investor[i] == written->bid_trading_volume_investor[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->ask_trading_value_investor[i] == written->ask_trading_value_investor[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->bid_trading_value_investor[i] == written->bid_trading_value_investor[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Otc Bond Types Per Investor Message: written and read back, then read and written back */
static void check_otc_bond_types_per_investor_message(void) {
  OtcBondTypesPerInvestorMessage sent;
  OtcBondTypesPerInvestorMessage got;
  uint8_t wire[135];
  uint8_t again[135];

  any_otc_bond_types_per_investor_message(&sent);
  assert(encode_otc_bond_types_per_investor_message(&sent, wire, 0) == 135);
  lies_otc_bond_types_per_investor_message(&sent, wire, 0);
  assert(decode_otc_bond_types_per_investor_message(&got, wire, 0) == 135);
  equal_otc_bond_types_per_investor_message(&got, &sent);

  for (size_t i = 0; i < 135; i++) { wire[i] = arbitrary(); }
  assert(decode_otc_bond_types_per_investor_message(&got, wire, 0) == 135);
  assert(encode_otc_bond_types_per_investor_message(&got, again, 0) == 135);
  for (size_t i = 0; i < 135; i++) { assert(again[i] == wire[i]); }
}

/* ---- K Bond Message: 145 bytes ----------------------------------------------- */

/* K-BOND dissemination. Quotes and trades with profit rate or price, contract category, settlement date, and replacement order details. */
typedef struct {
  uint8_t isin[12];                         /* bytes 0 to 11 */
  uint8_t data_small_category[2];           /* bytes 12 to 13 */
  uint8_t data_source_type;                 /* byte 14 */
  uint8_t sequence_number[8];               /* bytes 15 to 22 */
  uint8_t original_sequence_number[8];      /* bytes 23 to 30 */
  uint8_t replacement_type;                 /* byte 31 */
  uint8_t previous_isin_of_replacement[8];  /* bytes 32 to 39 */
  uint8_t input_date[8];                    /* bytes 40 to 47 */
  uint8_t quotes_offer_time[6];             /* bytes 48 to 53 */
  uint8_t bond_type_name[40];               /* bytes 54 to 93 */
  uint8_t change_category;                  /* byte 94 */
  uint8_t market_data_type;                 /* byte 95 */
  uint8_t profit_rate_quotes_trading[8];    /* bytes 96 to 103 */
  uint8_t price_quotes_trading[8];          /* bytes 104 to 111 */
  uint8_t contract_category;                /* byte 112 */
  uint8_t quotes_amount[16];                /* bytes 113 to 128 */
  uint8_t contract_date[2];                 /* bytes 129 to 130 */
  uint8_t settlement_date_k_bond[2];        /* bytes 131 to 132 */
  uint8_t filler_11[11];                    /* bytes 133 to 143 */
  uint8_t end_keyword;                      /* byte 144 */
} KBondMessage;

/* any K Bond Message at all: every byte one the checker chooses */
static void any_k_bond_message(KBondMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->data_small_category[i] = arbitrary(); }
  record->data_source_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->original_sequence_number[i] = arbitrary(); }
  record->replacement_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->previous_isin_of_replacement[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->input_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->quotes_offer_time[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->bond_type_name[i] = arbitrary(); }
  record->change_category = arbitrary();
  record->market_data_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->profit_rate_quotes_trading[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_quotes_trading[i] = arbitrary(); }
  record->contract_category = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->quotes_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->contract_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->settlement_date_k_bond[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->filler_11[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* K Bond Message to the wire: 145 bytes from at, returning where the next byte goes */
static size_t encode_k_bond_message(const KBondMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->data_small_category[i]; }
  wire[at++] = record->data_source_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->original_sequence_number[i]; }
  wire[at++] = record->replacement_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->previous_isin_of_replacement[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->input_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->quotes_offer_time[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->bond_type_name[i]; }
  wire[at++] = record->change_category;
  wire[at++] = record->market_data_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->profit_rate_quotes_trading[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_quotes_trading[i]; }
  wire[at++] = record->contract_category;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->quotes_amount[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->contract_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->settlement_date_k_bond[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->filler_11[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* K Bond Message off the wire: 145 bytes from at, returning where the next byte lies */
static size_t decode_k_bond_message(KBondMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->data_small_category[i] = wire[at++]; }
  record->data_source_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->original_sequence_number[i] = wire[at++]; }
  record->replacement_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->previous_isin_of_replacement[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->input_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->quotes_offer_time[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->bond_type_name[i] = wire[at++]; }
  record->change_category = wire[at++];
  record->market_data_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->profit_rate_quotes_trading[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_quotes_trading[i] = wire[at++]; }
  record->contract_category = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->quotes_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->contract_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->settlement_date_k_bond[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->filler_11[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of K Bond Message lies on the wire at its own offset */
static void lies_k_bond_message(const KBondMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->data_small_category[i]); }
  assert(wire[at + 14] == record->data_source_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 15 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 23 + i] == record->original_sequence_number[i]); }
  assert(wire[at + 31] == record->replacement_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->previous_isin_of_replacement[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->input_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 48 + i] == record->quotes_offer_time[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 54 + i] == record->bond_type_name[i]); }
  assert(wire[at + 94] == record->change_category);
  assert(wire[at + 95] == record->market_data_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 96 + i] == record->profit_rate_quotes_trading[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 104 + i] == record->price_quotes_trading[i]); }
  assert(wire[at + 112] == record->contract_category);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 113 + i] == record->quotes_amount[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 129 + i] == record->contract_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 131 + i] == record->settlement_date_k_bond[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 133 + i] == record->filler_11[i]); }
  assert(wire[at + 144] == record->end_keyword);
}

/* what was read of K Bond Message is what was written, byte for byte */
static void equal_k_bond_message(const KBondMessage *read, const KBondMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->data_small_category[i] == written->data_small_category[i]); }
  assert(read->data_source_type == written->data_source_type);
  for (size_t i = 0; i < 8; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->original_sequence_number[i] == written->original_sequence_number[i]); }
  assert(read->replacement_type == written->replacement_type);
  for (size_t i = 0; i < 8; i++) { assert(read->previous_isin_of_replacement[i] == written->previous_isin_of_replacement[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->input_date[i] == written->input_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->quotes_offer_time[i] == written->quotes_offer_time[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->bond_type_name[i] == written->bond_type_name[i]); }
  assert(read->change_category == written->change_category);
  assert(read->market_data_type == written->market_data_type);
  for (size_t i = 0; i < 8; i++) { assert(read->profit_rate_quotes_trading[i] == written->profit_rate_quotes_trading[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_quotes_trading[i] == written->price_quotes_trading[i]); }
  assert(read->contract_category == written->contract_category);
  for (size_t i = 0; i < 16; i++) { assert(read->quotes_amount[i] == written->quotes_amount[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->contract_date[i] == written->contract_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->settlement_date_k_bond[i] == written->settlement_date_k_bond[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->filler_11[i] == written->filler_11[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* K Bond Message: written and read back, then read and written back */
static void check_k_bond_message(void) {
  KBondMessage sent;
  KBondMessage got;
  uint8_t wire[145];
  uint8_t again[145];

  any_k_bond_message(&sent);
  assert(encode_k_bond_message(&sent, wire, 0) == 145);
  lies_k_bond_message(&sent, wire, 0);
  assert(decode_k_bond_message(&got, wire, 0) == 145);
  equal_k_bond_message(&got, &sent);

  for (size_t i = 0; i < 145; i++) { wire[i] = arbitrary(); }
  assert(decode_k_bond_message(&got, wire, 0) == 145);
  assert(encode_k_bond_message(&got, again, 0) == 145);
  for (size_t i = 0; i < 145; i++) { assert(again[i] == wire[i]); }
}

/* ---- Otc Bond Final Quotes Yield Message: 495 bytes -------------------------- */

/* OTC bond final quotes yield. */
typedef struct {
  uint8_t filler_12[12];                /* bytes 0 to 11 */
  uint8_t subcategory[2];               /* bytes 12 to 13 */
  uint8_t disclosure_date[8];           /* bytes 14 to 21 */
  uint8_t disclosed_time[6];            /* bytes 22 to 27 */
  uint8_t process_category;             /* byte 28 */
  uint8_t entry_number[4];              /* bytes 29 to 32 */
  uint8_t disclosure_type_category[2];  /* bytes 33 to 34 */
  uint8_t disclosure_issue_code[4];     /* bytes 35 to 38 */
  uint8_t yield[9];                     /* bytes 39 to 47 */
  uint8_t filler_446[446];              /* bytes 48 to 493 */
  uint8_t end_keyword;                  /* byte 494 */
} OtcBondFinalQuotesYieldMessage;

/* any Otc Bond Final Quotes Yield Message at all: every byte one the checker chooses */
static void any_otc_bond_final_quotes_yield_message(OtcBondFinalQuotesYieldMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->filler_12[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->subcategory[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->disclosure_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->disclosed_time[i] = arbitrary(); }
  record->process_category = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->entry_number[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->disclosure_type_category[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->disclosure_issue_code[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->yield[i] = arbitrary(); }
  for (size_t i = 0; i < 446; i++) { record->filler_446[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Otc Bond Final Quotes Yield Message to the wire: 495 bytes from at, returning where the next byte goes */
static size_t encode_otc_bond_final_quotes_yield_message(const OtcBondFinalQuotesYieldMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->filler_12[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->subcategory[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->disclosure_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->disclosed_time[i]; }
  wire[at++] = record->process_category;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->entry_number[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->disclosure_type_category[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->disclosure_issue_code[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->yield[i]; }
  for (size_t i = 0; i < 446; i++) { wire[at++] = record->filler_446[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Otc Bond Final Quotes Yield Message off the wire: 495 bytes from at, returning where the next byte lies */
static size_t decode_otc_bond_final_quotes_yield_message(OtcBondFinalQuotesYieldMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->filler_12[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->subcategory[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->disclosure_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->disclosed_time[i] = wire[at++]; }
  record->process_category = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->entry_number[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->disclosure_type_category[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->disclosure_issue_code[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->yield[i] = wire[at++]; }
  for (size_t i = 0; i < 446; i++) { record->filler_446[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Otc Bond Final Quotes Yield Message lies on the wire at its own offset */
static void lies_otc_bond_final_quotes_yield_message(const OtcBondFinalQuotesYieldMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->filler_12[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->subcategory[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->disclosure_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 22 + i] == record->disclosed_time[i]); }
  assert(wire[at + 28] == record->process_category);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->entry_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 33 + i] == record->disclosure_type_category[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 35 + i] == record->disclosure_issue_code[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 39 + i] == record->yield[i]); }
  for (size_t i = 0; i < 446; i++) { assert(wire[at + 48 + i] == record->filler_446[i]); }
  assert(wire[at + 494] == record->end_keyword);
}

/* what was read of Otc Bond Final Quotes Yield Message is what was written, byte for byte */
static void equal_otc_bond_final_quotes_yield_message(const OtcBondFinalQuotesYieldMessage *read, const OtcBondFinalQuotesYieldMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->filler_12[i] == written->filler_12[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->subcategory[i] == written->subcategory[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->disclosure_date[i] == written->disclosure_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->disclosed_time[i] == written->disclosed_time[i]); }
  assert(read->process_category == written->process_category);
  for (size_t i = 0; i < 4; i++) { assert(read->entry_number[i] == written->entry_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->disclosure_type_category[i] == written->disclosure_type_category[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->disclosure_issue_code[i] == written->disclosure_issue_code[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->yield[i] == written->yield[i]); }
  for (size_t i = 0; i < 446; i++) { assert(read->filler_446[i] == written->filler_446[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Otc Bond Final Quotes Yield Message: written and read back, then read and written back */
static void check_otc_bond_final_quotes_yield_message(void) {
  OtcBondFinalQuotesYieldMessage sent;
  OtcBondFinalQuotesYieldMessage got;
  uint8_t wire[495];
  uint8_t again[495];

  any_otc_bond_final_quotes_yield_message(&sent);
  assert(encode_otc_bond_final_quotes_yield_message(&sent, wire, 0) == 495);
  lies_otc_bond_final_quotes_yield_message(&sent, wire, 0);
  assert(decode_otc_bond_final_quotes_yield_message(&got, wire, 0) == 495);
  equal_otc_bond_final_quotes_yield_message(&got, &sent);

  for (size_t i = 0; i < 495; i++) { wire[i] = arbitrary(); }
  assert(decode_otc_bond_final_quotes_yield_message(&got, wire, 0) == 495);
  assert(encode_otc_bond_final_quotes_yield_message(&got, again, 0) == 495);
  for (size_t i = 0; i < 495; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mkf Index Message: 72 bytes --------------------------------------------- */

/* MKF Index real-time message. Reports current index value, sign and magnitude of change against the previous day, and accumulated trading volume and value for one MKF index identifier. */
typedef struct {
  uint8_t index_id[6];              /* bytes 0 to 5 */
  uint8_t isin[12];                 /* bytes 6 to 17 */
  uint8_t time[6];                  /* bytes 18 to 23 */
  uint8_t index[9];                 /* bytes 24 to 32 */
  uint8_t sign;                     /* byte 33 */
  uint8_t comparison[9];            /* bytes 34 to 42 */
  uint8_t trading_volume_long[12];  /* bytes 43 to 54 */
  uint8_t trading_value[12];        /* bytes 55 to 66 */
  uint8_t filler_4[4];              /* bytes 67 to 70 */
  uint8_t end_keyword;              /* byte 71 */
} MkfIndexMessage;

/* any Mkf Index Message at all: every byte one the checker chooses */
static void any_mkf_index_message(MkfIndexMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->index[i] = arbitrary(); }
  record->sign = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->comparison[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->trading_volume_long[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->trading_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Mkf Index Message to the wire: 72 bytes from at, returning where the next byte goes */
static size_t encode_mkf_index_message(const MkfIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index[i]; }
  wire[at++] = record->sign;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->comparison[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->trading_volume_long[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->trading_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Mkf Index Message off the wire: 72 bytes from at, returning where the next byte lies */
static size_t decode_mkf_index_message(MkfIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->index[i] = wire[at++]; }
  record->sign = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->comparison[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->trading_volume_long[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->trading_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Mkf Index Message lies on the wire at its own offset */
static void lies_mkf_index_message(const MkfIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 6 + i] == record->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 24 + i] == record->index[i]); }
  assert(wire[at + 33] == record->sign);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 34 + i] == record->comparison[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 43 + i] == record->trading_volume_long[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 55 + i] == record->trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 67 + i] == record->filler_4[i]); }
  assert(wire[at + 71] == record->end_keyword);
}

/* what was read of Mkf Index Message is what was written, byte for byte */
static void equal_mkf_index_message(const MkfIndexMessage *read, const MkfIndexMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->index[i] == written->index[i]); }
  assert(read->sign == written->sign);
  for (size_t i = 0; i < 9; i++) { assert(read->comparison[i] == written->comparison[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->trading_volume_long[i] == written->trading_volume_long[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->trading_value[i] == written->trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Mkf Index Message: written and read back, then read and written back */
static void check_mkf_index_message(void) {
  MkfIndexMessage sent;
  MkfIndexMessage got;
  uint8_t wire[72];
  uint8_t again[72];

  any_mkf_index_message(&sent);
  assert(encode_mkf_index_message(&sent, wire, 0) == 72);
  lies_mkf_index_message(&sent, wire, 0);
  assert(decode_mkf_index_message(&got, wire, 0) == 72);
  equal_mkf_index_message(&got, &sent);

  for (size_t i = 0; i < 72; i++) { wire[i] = arbitrary(); }
  assert(decode_mkf_index_message(&got, wire, 0) == 72);
  assert(encode_mkf_index_message(&got, again, 0) == 72);
  for (size_t i = 0; i < 72; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mkf Index Jpy Message: 72 bytes ----------------------------------------- */

/* MKF Index real-time message with the Japanese Yen exchange rate reflected. Identical field layout to the Mkf Index Message. */
typedef struct {
  uint8_t index_id[6];              /* bytes 0 to 5 */
  uint8_t isin[12];                 /* bytes 6 to 17 */
  uint8_t time[6];                  /* bytes 18 to 23 */
  uint8_t index[9];                 /* bytes 24 to 32 */
  uint8_t sign;                     /* byte 33 */
  uint8_t comparison[9];            /* bytes 34 to 42 */
  uint8_t trading_volume_long[12];  /* bytes 43 to 54 */
  uint8_t trading_value[12];        /* bytes 55 to 66 */
  uint8_t filler_4[4];              /* bytes 67 to 70 */
  uint8_t end_keyword;              /* byte 71 */
} MkfIndexJpyMessage;

/* any Mkf Index Jpy Message at all: every byte one the checker chooses */
static void any_mkf_index_jpy_message(MkfIndexJpyMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->index[i] = arbitrary(); }
  record->sign = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->comparison[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->trading_volume_long[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->trading_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Mkf Index Jpy Message to the wire: 72 bytes from at, returning where the next byte goes */
static size_t encode_mkf_index_jpy_message(const MkfIndexJpyMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index[i]; }
  wire[at++] = record->sign;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->comparison[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->trading_volume_long[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->trading_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Mkf Index Jpy Message off the wire: 72 bytes from at, returning where the next byte lies */
static size_t decode_mkf_index_jpy_message(MkfIndexJpyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->index[i] = wire[at++]; }
  record->sign = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->comparison[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->trading_volume_long[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->trading_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Mkf Index Jpy Message lies on the wire at its own offset */
static void lies_mkf_index_jpy_message(const MkfIndexJpyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 6 + i] == record->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 24 + i] == record->index[i]); }
  assert(wire[at + 33] == record->sign);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 34 + i] == record->comparison[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 43 + i] == record->trading_volume_long[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 55 + i] == record->trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 67 + i] == record->filler_4[i]); }
  assert(wire[at + 71] == record->end_keyword);
}

/* what was read of Mkf Index Jpy Message is what was written, byte for byte */
static void equal_mkf_index_jpy_message(const MkfIndexJpyMessage *read, const MkfIndexJpyMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->index[i] == written->index[i]); }
  assert(read->sign == written->sign);
  for (size_t i = 0; i < 9; i++) { assert(read->comparison[i] == written->comparison[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->trading_volume_long[i] == written->trading_volume_long[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->trading_value[i] == written->trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Mkf Index Jpy Message: written and read back, then read and written back */
static void check_mkf_index_jpy_message(void) {
  MkfIndexJpyMessage sent;
  MkfIndexJpyMessage got;
  uint8_t wire[72];
  uint8_t again[72];

  any_mkf_index_jpy_message(&sent);
  assert(encode_mkf_index_jpy_message(&sent, wire, 0) == 72);
  lies_mkf_index_jpy_message(&sent, wire, 0);
  assert(decode_mkf_index_jpy_message(&got, wire, 0) == 72);
  equal_mkf_index_jpy_message(&got, &sent);

  for (size_t i = 0; i < 72; i++) { wire[i] = arbitrary(); }
  assert(decode_mkf_index_jpy_message(&got, wire, 0) == 72);
  assert(encode_mkf_index_jpy_message(&got, again, 0) == 72);
  for (size_t i = 0; i < 72; i++) { assert(again[i] == wire[i]); }
}

/* ---- Wisefn Index Message: 72 bytes ------------------------------------------ */

/* WISEfn equity index real-time message. Identical field layout to the Mkf Index Message. */
typedef struct {
  uint8_t index_id[6];              /* bytes 0 to 5 */
  uint8_t isin[12];                 /* bytes 6 to 17 */
  uint8_t time[6];                  /* bytes 18 to 23 */
  uint8_t index[9];                 /* bytes 24 to 32 */
  uint8_t sign;                     /* byte 33 */
  uint8_t comparison[9];            /* bytes 34 to 42 */
  uint8_t trading_volume_long[12];  /* bytes 43 to 54 */
  uint8_t trading_value[12];        /* bytes 55 to 66 */
  uint8_t filler_4[4];              /* bytes 67 to 70 */
  uint8_t end_keyword;              /* byte 71 */
} WisefnIndexMessage;

/* any Wisefn Index Message at all: every byte one the checker chooses */
static void any_wisefn_index_message(WisefnIndexMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->index[i] = arbitrary(); }
  record->sign = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->comparison[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->trading_volume_long[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->trading_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Wisefn Index Message to the wire: 72 bytes from at, returning where the next byte goes */
static size_t encode_wisefn_index_message(const WisefnIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index[i]; }
  wire[at++] = record->sign;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->comparison[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->trading_volume_long[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->trading_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Wisefn Index Message off the wire: 72 bytes from at, returning where the next byte lies */
static size_t decode_wisefn_index_message(WisefnIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->index[i] = wire[at++]; }
  record->sign = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->comparison[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->trading_volume_long[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->trading_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Wisefn Index Message lies on the wire at its own offset */
static void lies_wisefn_index_message(const WisefnIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 6 + i] == record->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 24 + i] == record->index[i]); }
  assert(wire[at + 33] == record->sign);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 34 + i] == record->comparison[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 43 + i] == record->trading_volume_long[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 55 + i] == record->trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 67 + i] == record->filler_4[i]); }
  assert(wire[at + 71] == record->end_keyword);
}

/* what was read of Wisefn Index Message is what was written, byte for byte */
static void equal_wisefn_index_message(const WisefnIndexMessage *read, const WisefnIndexMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->index[i] == written->index[i]); }
  assert(read->sign == written->sign);
  for (size_t i = 0; i < 9; i++) { assert(read->comparison[i] == written->comparison[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->trading_volume_long[i] == written->trading_volume_long[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->trading_value[i] == written->trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Wisefn Index Message: written and read back, then read and written back */
static void check_wisefn_index_message(void) {
  WisefnIndexMessage sent;
  WisefnIndexMessage got;
  uint8_t wire[72];
  uint8_t again[72];

  any_wisefn_index_message(&sent);
  assert(encode_wisefn_index_message(&sent, wire, 0) == 72);
  lies_wisefn_index_message(&sent, wire, 0);
  assert(decode_wisefn_index_message(&got, wire, 0) == 72);
  equal_wisefn_index_message(&got, &sent);

  for (size_t i = 0; i < 72; i++) { wire[i] = arbitrary(); }
  assert(decode_wisefn_index_message(&got, wire, 0) == 72);
  assert(encode_wisefn_index_message(&got, again, 0) == 72);
  for (size_t i = 0; i < 72; i++) { assert(again[i] == wire[i]); }
}

/* ---- Kis Index Message: 72 bytes --------------------------------------------- */

/* KIS equity index real-time message. Identical field layout to the Mkf Index Message. */
typedef struct {
  uint8_t index_id[6];              /* bytes 0 to 5 */
  uint8_t isin[12];                 /* bytes 6 to 17 */
  uint8_t time[6];                  /* bytes 18 to 23 */
  uint8_t index[9];                 /* bytes 24 to 32 */
  uint8_t sign;                     /* byte 33 */
  uint8_t comparison[9];            /* bytes 34 to 42 */
  uint8_t trading_volume_long[12];  /* bytes 43 to 54 */
  uint8_t trading_value[12];        /* bytes 55 to 66 */
  uint8_t filler_4[4];              /* bytes 67 to 70 */
  uint8_t end_keyword;              /* byte 71 */
} KisIndexMessage;

/* any Kis Index Message at all: every byte one the checker chooses */
static void any_kis_index_message(KisIndexMessage *record) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->index[i] = arbitrary(); }
  record->sign = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->comparison[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->trading_volume_long[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->trading_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Kis Index Message to the wire: 72 bytes from at, returning where the next byte goes */
static size_t encode_kis_index_message(const KisIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->index[i]; }
  wire[at++] = record->sign;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->comparison[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->trading_volume_long[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->trading_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Kis Index Message off the wire: 72 bytes from at, returning where the next byte lies */
static size_t decode_kis_index_message(KisIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->index[i] = wire[at++]; }
  record->sign = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->comparison[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->trading_volume_long[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->trading_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Kis Index Message lies on the wire at its own offset */
static void lies_kis_index_message(const KisIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 6 + i] == record->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 24 + i] == record->index[i]); }
  assert(wire[at + 33] == record->sign);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 34 + i] == record->comparison[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 43 + i] == record->trading_volume_long[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 55 + i] == record->trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 67 + i] == record->filler_4[i]); }
  assert(wire[at + 71] == record->end_keyword);
}

/* what was read of Kis Index Message is what was written, byte for byte */
static void equal_kis_index_message(const KisIndexMessage *read, const KisIndexMessage *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->index[i] == written->index[i]); }
  assert(read->sign == written->sign);
  for (size_t i = 0; i < 9; i++) { assert(read->comparison[i] == written->comparison[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->trading_volume_long[i] == written->trading_volume_long[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->trading_value[i] == written->trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Kis Index Message: written and read back, then read and written back */
static void check_kis_index_message(void) {
  KisIndexMessage sent;
  KisIndexMessage got;
  uint8_t wire[72];
  uint8_t again[72];

  any_kis_index_message(&sent);
  assert(encode_kis_index_message(&sent, wire, 0) == 72);
  lies_kis_index_message(&sent, wire, 0);
  assert(decode_kis_index_message(&got, wire, 0) == 72);
  equal_kis_index_message(&got, &sent);

  for (size_t i = 0; i < 72; i++) { wire[i] = arbitrary(); }
  assert(decode_kis_index_message(&got, wire, 0) == 72);
  assert(encode_kis_index_message(&got, again, 0) == 72);
  for (size_t i = 0; i < 72; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mkf Bond Index Message: 109 bytes --------------------------------------- */

/* MKF Bond Index real-time message. Carries total profit / clean price / market price / call and zero re-investment indices, futures basis price, duration, convexity, and YTM for one bond index identifier. */
typedef struct {
  uint8_t filler_4[4];                   /* bytes 0 to 3 */
  uint8_t index_id[6];                   /* bytes 4 to 9 */
  uint8_t standard_date[8];              /* bytes 10 to 17 */
  uint8_t standard_time[6];              /* bytes 18 to 23 */
  uint8_t total_profit_index[10];        /* bytes 24 to 33 */
  uint8_t clean_price_index[10];         /* bytes 34 to 43 */
  uint8_t market_price_index[10];        /* bytes 44 to 53 */
  uint8_t call_re_investment_index[10];  /* bytes 54 to 63 */
  uint8_t zero_re_investment_index[10];  /* bytes 64 to 73 */
  uint8_t futures_basis_price[9];        /* bytes 74 to 82 */
  uint8_t average_duration_nullable[6];  /* bytes 83 to 88 */
  uint8_t average_convexity[6];          /* bytes 89 to 94 */
  uint8_t average_ytm[6];                /* bytes 95 to 100 */
  uint8_t average_forward_ytm[6];        /* bytes 101 to 106 */
  uint8_t filler_1;                      /* byte 107 */
  uint8_t end_keyword;                   /* byte 108 */
} MkfBondIndexMessage;

/* any Mkf Bond Index Message at all: every byte one the checker chooses */
static void any_mkf_bond_index_message(MkfBondIndexMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->standard_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->standard_time[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->total_profit_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->clean_price_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->market_price_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->call_re_investment_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->zero_re_investment_index[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->futures_basis_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_duration_nullable[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_convexity[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_ytm[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_forward_ytm[i] = arbitrary(); }
  record->filler_1 = arbitrary();
  record->end_keyword = arbitrary();
}

/* Mkf Bond Index Message to the wire: 109 bytes from at, returning where the next byte goes */
static size_t encode_mkf_bond_index_message(const MkfBondIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->standard_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->standard_time[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->total_profit_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->clean_price_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->market_price_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->call_re_investment_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->zero_re_investment_index[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->futures_basis_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_duration_nullable[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_convexity[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_ytm[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_forward_ytm[i]; }
  wire[at++] = record->filler_1;
  wire[at++] = record->end_keyword;

  return at;
}

/* Mkf Bond Index Message off the wire: 109 bytes from at, returning where the next byte lies */
static size_t decode_mkf_bond_index_message(MkfBondIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->standard_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->standard_time[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->total_profit_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->clean_price_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->market_price_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->call_re_investment_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->zero_re_investment_index[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->futures_basis_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_duration_nullable[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_convexity[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_ytm[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_forward_ytm[i] = wire[at++]; }
  record->filler_1 = wire[at++];
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Mkf Bond Index Message lies on the wire at its own offset */
static void lies_mkf_bond_index_message(const MkfBondIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->filler_4[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->standard_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->standard_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 24 + i] == record->total_profit_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 34 + i] == record->clean_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 44 + i] == record->market_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 54 + i] == record->call_re_investment_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 64 + i] == record->zero_re_investment_index[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 74 + i] == record->futures_basis_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 83 + i] == record->average_duration_nullable[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 89 + i] == record->average_convexity[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 95 + i] == record->average_ytm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 101 + i] == record->average_forward_ytm[i]); }
  assert(wire[at + 107] == record->filler_1);
  assert(wire[at + 108] == record->end_keyword);
}

/* what was read of Mkf Bond Index Message is what was written, byte for byte */
static void equal_mkf_bond_index_message(const MkfBondIndexMessage *read, const MkfBondIndexMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->standard_date[i] == written->standard_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->standard_time[i] == written->standard_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->total_profit_index[i] == written->total_profit_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->clean_price_index[i] == written->clean_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->market_price_index[i] == written->market_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->call_re_investment_index[i] == written->call_re_investment_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->zero_re_investment_index[i] == written->zero_re_investment_index[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->futures_basis_price[i] == written->futures_basis_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_duration_nullable[i] == written->average_duration_nullable[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_convexity[i] == written->average_convexity[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_ytm[i] == written->average_ytm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_forward_ytm[i] == written->average_forward_ytm[i]); }
  assert(read->filler_1 == written->filler_1);
  assert(read->end_keyword == written->end_keyword);
}

/* Mkf Bond Index Message: written and read back, then read and written back */
static void check_mkf_bond_index_message(void) {
  MkfBondIndexMessage sent;
  MkfBondIndexMessage got;
  uint8_t wire[109];
  uint8_t again[109];

  any_mkf_bond_index_message(&sent);
  assert(encode_mkf_bond_index_message(&sent, wire, 0) == 109);
  lies_mkf_bond_index_message(&sent, wire, 0);
  assert(decode_mkf_bond_index_message(&got, wire, 0) == 109);
  equal_mkf_bond_index_message(&got, &sent);

  for (size_t i = 0; i < 109; i++) { wire[i] = arbitrary(); }
  assert(decode_mkf_bond_index_message(&got, wire, 0) == 109);
  assert(encode_mkf_bond_index_message(&got, again, 0) == 109);
  for (size_t i = 0; i < 109; i++) { assert(again[i] == wire[i]); }
}

/* ---- Kis Bond Index Message: 109 bytes --------------------------------------- */

/* KIS Bond Index real-time message. Identical field layout to the Mkf Bond Index Message. */
typedef struct {
  uint8_t filler_4[4];                   /* bytes 0 to 3 */
  uint8_t index_id[6];                   /* bytes 4 to 9 */
  uint8_t standard_date[8];              /* bytes 10 to 17 */
  uint8_t standard_time[6];              /* bytes 18 to 23 */
  uint8_t total_profit_index[10];        /* bytes 24 to 33 */
  uint8_t clean_price_index[10];         /* bytes 34 to 43 */
  uint8_t market_price_index[10];        /* bytes 44 to 53 */
  uint8_t call_re_investment_index[10];  /* bytes 54 to 63 */
  uint8_t zero_re_investment_index[10];  /* bytes 64 to 73 */
  uint8_t futures_basis_price[9];        /* bytes 74 to 82 */
  uint8_t average_duration[6];           /* bytes 83 to 88 */
  uint8_t average_convexity[6];          /* bytes 89 to 94 */
  uint8_t average_ytm[6];                /* bytes 95 to 100 */
  uint8_t average_forward_ytm[6];        /* bytes 101 to 106 */
  uint8_t filler_1;                      /* byte 107 */
  uint8_t end_keyword;                   /* byte 108 */
} KisBondIndexMessage;

/* any Kis Bond Index Message at all: every byte one the checker chooses */
static void any_kis_bond_index_message(KisBondIndexMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->standard_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->standard_time[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->total_profit_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->clean_price_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->market_price_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->call_re_investment_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->zero_re_investment_index[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->futures_basis_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_duration[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_convexity[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_ytm[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_forward_ytm[i] = arbitrary(); }
  record->filler_1 = arbitrary();
  record->end_keyword = arbitrary();
}

/* Kis Bond Index Message to the wire: 109 bytes from at, returning where the next byte goes */
static size_t encode_kis_bond_index_message(const KisBondIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->standard_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->standard_time[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->total_profit_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->clean_price_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->market_price_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->call_re_investment_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->zero_re_investment_index[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->futures_basis_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_duration[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_convexity[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_ytm[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_forward_ytm[i]; }
  wire[at++] = record->filler_1;
  wire[at++] = record->end_keyword;

  return at;
}

/* Kis Bond Index Message off the wire: 109 bytes from at, returning where the next byte lies */
static size_t decode_kis_bond_index_message(KisBondIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->standard_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->standard_time[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->total_profit_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->clean_price_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->market_price_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->call_re_investment_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->zero_re_investment_index[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->futures_basis_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_duration[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_convexity[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_ytm[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_forward_ytm[i] = wire[at++]; }
  record->filler_1 = wire[at++];
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Kis Bond Index Message lies on the wire at its own offset */
static void lies_kis_bond_index_message(const KisBondIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->filler_4[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->standard_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->standard_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 24 + i] == record->total_profit_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 34 + i] == record->clean_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 44 + i] == record->market_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 54 + i] == record->call_re_investment_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 64 + i] == record->zero_re_investment_index[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 74 + i] == record->futures_basis_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 83 + i] == record->average_duration[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 89 + i] == record->average_convexity[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 95 + i] == record->average_ytm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 101 + i] == record->average_forward_ytm[i]); }
  assert(wire[at + 107] == record->filler_1);
  assert(wire[at + 108] == record->end_keyword);
}

/* what was read of Kis Bond Index Message is what was written, byte for byte */
static void equal_kis_bond_index_message(const KisBondIndexMessage *read, const KisBondIndexMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->standard_date[i] == written->standard_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->standard_time[i] == written->standard_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->total_profit_index[i] == written->total_profit_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->clean_price_index[i] == written->clean_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->market_price_index[i] == written->market_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->call_re_investment_index[i] == written->call_re_investment_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->zero_re_investment_index[i] == written->zero_re_investment_index[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->futures_basis_price[i] == written->futures_basis_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_duration[i] == written->average_duration[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_convexity[i] == written->average_convexity[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_ytm[i] == written->average_ytm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_forward_ytm[i] == written->average_forward_ytm[i]); }
  assert(read->filler_1 == written->filler_1);
  assert(read->end_keyword == written->end_keyword);
}

/* Kis Bond Index Message: written and read back, then read and written back */
static void check_kis_bond_index_message(void) {
  KisBondIndexMessage sent;
  KisBondIndexMessage got;
  uint8_t wire[109];
  uint8_t again[109];

  any_kis_bond_index_message(&sent);
  assert(encode_kis_bond_index_message(&sent, wire, 0) == 109);
  lies_kis_bond_index_message(&sent, wire, 0);
  assert(decode_kis_bond_index_message(&got, wire, 0) == 109);
  equal_kis_bond_index_message(&got, &sent);

  for (size_t i = 0; i < 109; i++) { wire[i] = arbitrary(); }
  assert(decode_kis_bond_index_message(&got, wire, 0) == 109);
  assert(encode_kis_bond_index_message(&got, again, 0) == 109);
  for (size_t i = 0; i < 109; i++) { assert(again[i] == wire[i]); }
}

/* ---- Kebi Bond Index Message: 109 bytes -------------------------------------- */

/* KEBI Bond Index real-time message. Identical field layout to the Mkf Bond Index Message. */
typedef struct {
  uint8_t filler_4[4];                   /* bytes 0 to 3 */
  uint8_t index_id[6];                   /* bytes 4 to 9 */
  uint8_t standard_date[8];              /* bytes 10 to 17 */
  uint8_t standard_time[6];              /* bytes 18 to 23 */
  uint8_t total_profit_index[10];        /* bytes 24 to 33 */
  uint8_t clean_price_index[10];         /* bytes 34 to 43 */
  uint8_t market_price_index[10];        /* bytes 44 to 53 */
  uint8_t call_re_investment_index[10];  /* bytes 54 to 63 */
  uint8_t zero_re_investment_index[10];  /* bytes 64 to 73 */
  uint8_t futures_basis_price[9];        /* bytes 74 to 82 */
  uint8_t average_duration_nullable[6];  /* bytes 83 to 88 */
  uint8_t average_convexity[6];          /* bytes 89 to 94 */
  uint8_t average_ytm[6];                /* bytes 95 to 100 */
  uint8_t average_forward_ytm[6];        /* bytes 101 to 106 */
  uint8_t filler_1;                      /* byte 107 */
  uint8_t end_keyword;                   /* byte 108 */
} KebiBondIndexMessage;

/* any Kebi Bond Index Message at all: every byte one the checker chooses */
static void any_kebi_bond_index_message(KebiBondIndexMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->standard_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->standard_time[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->total_profit_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->clean_price_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->market_price_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->call_re_investment_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->zero_re_investment_index[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->futures_basis_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_duration_nullable[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_convexity[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_ytm[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_forward_ytm[i] = arbitrary(); }
  record->filler_1 = arbitrary();
  record->end_keyword = arbitrary();
}

/* Kebi Bond Index Message to the wire: 109 bytes from at, returning where the next byte goes */
static size_t encode_kebi_bond_index_message(const KebiBondIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->standard_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->standard_time[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->total_profit_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->clean_price_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->market_price_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->call_re_investment_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->zero_re_investment_index[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->futures_basis_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_duration_nullable[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_convexity[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_ytm[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_forward_ytm[i]; }
  wire[at++] = record->filler_1;
  wire[at++] = record->end_keyword;

  return at;
}

/* Kebi Bond Index Message off the wire: 109 bytes from at, returning where the next byte lies */
static size_t decode_kebi_bond_index_message(KebiBondIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->standard_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->standard_time[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->total_profit_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->clean_price_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->market_price_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->call_re_investment_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->zero_re_investment_index[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->futures_basis_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_duration_nullable[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_convexity[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_ytm[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_forward_ytm[i] = wire[at++]; }
  record->filler_1 = wire[at++];
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Kebi Bond Index Message lies on the wire at its own offset */
static void lies_kebi_bond_index_message(const KebiBondIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->filler_4[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->standard_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->standard_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 24 + i] == record->total_profit_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 34 + i] == record->clean_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 44 + i] == record->market_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 54 + i] == record->call_re_investment_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 64 + i] == record->zero_re_investment_index[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 74 + i] == record->futures_basis_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 83 + i] == record->average_duration_nullable[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 89 + i] == record->average_convexity[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 95 + i] == record->average_ytm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 101 + i] == record->average_forward_ytm[i]); }
  assert(wire[at + 107] == record->filler_1);
  assert(wire[at + 108] == record->end_keyword);
}

/* what was read of Kebi Bond Index Message is what was written, byte for byte */
static void equal_kebi_bond_index_message(const KebiBondIndexMessage *read, const KebiBondIndexMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->standard_date[i] == written->standard_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->standard_time[i] == written->standard_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->total_profit_index[i] == written->total_profit_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->clean_price_index[i] == written->clean_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->market_price_index[i] == written->market_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->call_re_investment_index[i] == written->call_re_investment_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->zero_re_investment_index[i] == written->zero_re_investment_index[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->futures_basis_price[i] == written->futures_basis_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_duration_nullable[i] == written->average_duration_nullable[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_convexity[i] == written->average_convexity[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_ytm[i] == written->average_ytm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_forward_ytm[i] == written->average_forward_ytm[i]); }
  assert(read->filler_1 == written->filler_1);
  assert(read->end_keyword == written->end_keyword);
}

/* Kebi Bond Index Message: written and read back, then read and written back */
static void check_kebi_bond_index_message(void) {
  KebiBondIndexMessage sent;
  KebiBondIndexMessage got;
  uint8_t wire[109];
  uint8_t again[109];

  any_kebi_bond_index_message(&sent);
  assert(encode_kebi_bond_index_message(&sent, wire, 0) == 109);
  lies_kebi_bond_index_message(&sent, wire, 0);
  assert(decode_kebi_bond_index_message(&got, wire, 0) == 109);
  equal_kebi_bond_index_message(&got, &sent);

  for (size_t i = 0; i < 109; i++) { wire[i] = arbitrary(); }
  assert(decode_kebi_bond_index_message(&got, wire, 0) == 109);
  assert(encode_kebi_bond_index_message(&got, again, 0) == 109);
  for (size_t i = 0; i < 109; i++) { assert(again[i] == wire[i]); }
}

/* ---- Kabi Bond Index Message: 109 bytes -------------------------------------- */

/* KABI Bond Index real-time message. Same field layout as the Mkf Bond Index Message; KABI uses standard 100 rather than 10,000 for the various indices. */
typedef struct {
  uint8_t filler_4[4];                      /* bytes 0 to 3 */
  uint8_t index_id[6];                      /* bytes 4 to 9 */
  uint8_t standard_date[8];                 /* bytes 10 to 17 */
  uint8_t standard_time[6];                 /* bytes 18 to 23 */
  uint8_t total_profit_index[10];           /* bytes 24 to 33 */
  uint8_t clean_price_index[10];            /* bytes 34 to 43 */
  uint8_t market_price_index[10];           /* bytes 44 to 53 */
  uint8_t call_re_investment_index[10];     /* bytes 54 to 63 */
  uint8_t zero_re_investment_index[10];     /* bytes 64 to 73 */
  uint8_t futures_basis_price_nullable[9];  /* bytes 74 to 82 */
  uint8_t average_duration[6];              /* bytes 83 to 88 */
  uint8_t average_convexity[6];             /* bytes 89 to 94 */
  uint8_t average_ytm[6];                   /* bytes 95 to 100 */
  uint8_t average_forward_ytm_nullable[6];  /* bytes 101 to 106 */
  uint8_t filler_1;                         /* byte 107 */
  uint8_t end_keyword;                      /* byte 108 */
} KabiBondIndexMessage;

/* any Kabi Bond Index Message at all: every byte one the checker chooses */
static void any_kabi_bond_index_message(KabiBondIndexMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->standard_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->standard_time[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->total_profit_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->clean_price_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->market_price_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->call_re_investment_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->zero_re_investment_index[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->futures_basis_price_nullable[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_duration[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_convexity[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_ytm[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_forward_ytm_nullable[i] = arbitrary(); }
  record->filler_1 = arbitrary();
  record->end_keyword = arbitrary();
}

/* Kabi Bond Index Message to the wire: 109 bytes from at, returning where the next byte goes */
static size_t encode_kabi_bond_index_message(const KabiBondIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->standard_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->standard_time[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->total_profit_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->clean_price_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->market_price_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->call_re_investment_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->zero_re_investment_index[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->futures_basis_price_nullable[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_duration[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_convexity[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_ytm[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_forward_ytm_nullable[i]; }
  wire[at++] = record->filler_1;
  wire[at++] = record->end_keyword;

  return at;
}

/* Kabi Bond Index Message off the wire: 109 bytes from at, returning where the next byte lies */
static size_t decode_kabi_bond_index_message(KabiBondIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->standard_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->standard_time[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->total_profit_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->clean_price_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->market_price_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->call_re_investment_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->zero_re_investment_index[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->futures_basis_price_nullable[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_duration[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_convexity[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_ytm[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_forward_ytm_nullable[i] = wire[at++]; }
  record->filler_1 = wire[at++];
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Kabi Bond Index Message lies on the wire at its own offset */
static void lies_kabi_bond_index_message(const KabiBondIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->filler_4[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->standard_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->standard_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 24 + i] == record->total_profit_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 34 + i] == record->clean_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 44 + i] == record->market_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 54 + i] == record->call_re_investment_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 64 + i] == record->zero_re_investment_index[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 74 + i] == record->futures_basis_price_nullable[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 83 + i] == record->average_duration[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 89 + i] == record->average_convexity[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 95 + i] == record->average_ytm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 101 + i] == record->average_forward_ytm_nullable[i]); }
  assert(wire[at + 107] == record->filler_1);
  assert(wire[at + 108] == record->end_keyword);
}

/* what was read of Kabi Bond Index Message is what was written, byte for byte */
static void equal_kabi_bond_index_message(const KabiBondIndexMessage *read, const KabiBondIndexMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->standard_date[i] == written->standard_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->standard_time[i] == written->standard_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->total_profit_index[i] == written->total_profit_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->clean_price_index[i] == written->clean_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->market_price_index[i] == written->market_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->call_re_investment_index[i] == written->call_re_investment_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->zero_re_investment_index[i] == written->zero_re_investment_index[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->futures_basis_price_nullable[i] == written->futures_basis_price_nullable[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_duration[i] == written->average_duration[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_convexity[i] == written->average_convexity[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_ytm[i] == written->average_ytm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_forward_ytm_nullable[i] == written->average_forward_ytm_nullable[i]); }
  assert(read->filler_1 == written->filler_1);
  assert(read->end_keyword == written->end_keyword);
}

/* Kabi Bond Index Message: written and read back, then read and written back */
static void check_kabi_bond_index_message(void) {
  KabiBondIndexMessage sent;
  KabiBondIndexMessage got;
  uint8_t wire[109];
  uint8_t again[109];

  any_kabi_bond_index_message(&sent);
  assert(encode_kabi_bond_index_message(&sent, wire, 0) == 109);
  lies_kabi_bond_index_message(&sent, wire, 0);
  assert(decode_kabi_bond_index_message(&got, wire, 0) == 109);
  equal_kabi_bond_index_message(&got, &sent);

  for (size_t i = 0; i < 109; i++) { wire[i] = arbitrary(); }
  assert(decode_kabi_bond_index_message(&got, wire, 0) == 109);
  assert(encode_kabi_bond_index_message(&got, again, 0) == 109);
  for (size_t i = 0; i < 109; i++) { assert(again[i] == wire[i]); }
}

/* ---- Nicepni Bond Index Message: 109 bytes ----------------------------------- */

/* NicePNI Bond Index real-time message. Identical field layout to the Mkf Bond Index Message. */
typedef struct {
  uint8_t filler_4[4];                   /* bytes 0 to 3 */
  uint8_t index_id[6];                   /* bytes 4 to 9 */
  uint8_t standard_date[8];              /* bytes 10 to 17 */
  uint8_t standard_time[6];              /* bytes 18 to 23 */
  uint8_t total_profit_index[10];        /* bytes 24 to 33 */
  uint8_t clean_price_index[10];         /* bytes 34 to 43 */
  uint8_t market_price_index[10];        /* bytes 44 to 53 */
  uint8_t call_re_investment_index[10];  /* bytes 54 to 63 */
  uint8_t zero_re_investment_index[10];  /* bytes 64 to 73 */
  uint8_t futures_basis_price[9];        /* bytes 74 to 82 */
  uint8_t average_duration_nullable[6];  /* bytes 83 to 88 */
  uint8_t average_convexity[6];          /* bytes 89 to 94 */
  uint8_t average_ytm[6];                /* bytes 95 to 100 */
  uint8_t average_forward_ytm[6];        /* bytes 101 to 106 */
  uint8_t filler_1;                      /* byte 107 */
  uint8_t end_keyword;                   /* byte 108 */
} NicepniBondIndexMessage;

/* any Nicepni Bond Index Message at all: every byte one the checker chooses */
static void any_nicepni_bond_index_message(NicepniBondIndexMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->standard_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->standard_time[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->total_profit_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->clean_price_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->market_price_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->call_re_investment_index[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->zero_re_investment_index[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->futures_basis_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_duration_nullable[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_convexity[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_ytm[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->average_forward_ytm[i] = arbitrary(); }
  record->filler_1 = arbitrary();
  record->end_keyword = arbitrary();
}

/* Nicepni Bond Index Message to the wire: 109 bytes from at, returning where the next byte goes */
static size_t encode_nicepni_bond_index_message(const NicepniBondIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->index_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->standard_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->standard_time[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->total_profit_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->clean_price_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->market_price_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->call_re_investment_index[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->zero_re_investment_index[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->futures_basis_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_duration_nullable[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_convexity[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_ytm[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->average_forward_ytm[i]; }
  wire[at++] = record->filler_1;
  wire[at++] = record->end_keyword;

  return at;
}

/* Nicepni Bond Index Message off the wire: 109 bytes from at, returning where the next byte lies */
static size_t decode_nicepni_bond_index_message(NicepniBondIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->index_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->standard_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->standard_time[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->total_profit_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->clean_price_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->market_price_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->call_re_investment_index[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->zero_re_investment_index[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->futures_basis_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_duration_nullable[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_convexity[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_ytm[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->average_forward_ytm[i] = wire[at++]; }
  record->filler_1 = wire[at++];
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Nicepni Bond Index Message lies on the wire at its own offset */
static void lies_nicepni_bond_index_message(const NicepniBondIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->filler_4[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 4 + i] == record->index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->standard_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->standard_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 24 + i] == record->total_profit_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 34 + i] == record->clean_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 44 + i] == record->market_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 54 + i] == record->call_re_investment_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 64 + i] == record->zero_re_investment_index[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 74 + i] == record->futures_basis_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 83 + i] == record->average_duration_nullable[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 89 + i] == record->average_convexity[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 95 + i] == record->average_ytm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 101 + i] == record->average_forward_ytm[i]); }
  assert(wire[at + 107] == record->filler_1);
  assert(wire[at + 108] == record->end_keyword);
}

/* what was read of Nicepni Bond Index Message is what was written, byte for byte */
static void equal_nicepni_bond_index_message(const NicepniBondIndexMessage *read, const NicepniBondIndexMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->index_id[i] == written->index_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->standard_date[i] == written->standard_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->standard_time[i] == written->standard_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->total_profit_index[i] == written->total_profit_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->clean_price_index[i] == written->clean_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->market_price_index[i] == written->market_price_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->call_re_investment_index[i] == written->call_re_investment_index[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->zero_re_investment_index[i] == written->zero_re_investment_index[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->futures_basis_price[i] == written->futures_basis_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_duration_nullable[i] == written->average_duration_nullable[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_convexity[i] == written->average_convexity[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_ytm[i] == written->average_ytm[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->average_forward_ytm[i] == written->average_forward_ytm[i]); }
  assert(read->filler_1 == written->filler_1);
  assert(read->end_keyword == written->end_keyword);
}

/* Nicepni Bond Index Message: written and read back, then read and written back */
static void check_nicepni_bond_index_message(void) {
  NicepniBondIndexMessage sent;
  NicepniBondIndexMessage got;
  uint8_t wire[109];
  uint8_t again[109];

  any_nicepni_bond_index_message(&sent);
  assert(encode_nicepni_bond_index_message(&sent, wire, 0) == 109);
  lies_nicepni_bond_index_message(&sent, wire, 0);
  assert(decode_nicepni_bond_index_message(&got, wire, 0) == 109);
  equal_nicepni_bond_index_message(&got, &sent);

  for (size_t i = 0; i < 109; i++) { wire[i] = arbitrary(); }
  assert(decode_nicepni_bond_index_message(&got, wire, 0) == 109);
  assert(encode_nicepni_bond_index_message(&got, again, 0) == 109);
  for (size_t i = 0; i < 109; i++) { assert(again[i] == wire[i]); }
}

/* ---- Domestic Etf Inav Message: 65 bytes ------------------------------------- */

/* Domestic ETF intraday NAV (1-second interval). Carries previous-day and during-market/final NAV per ETF ISIN. */
typedef struct {
  uint8_t isin[12];                   /* bytes 0 to 11 */
  uint8_t time[6];                    /* bytes 12 to 17 */
  uint8_t previous_nav[9];            /* bytes 18 to 26 */
  uint8_t during_marketfinal_nav[9];  /* bytes 27 to 35 */
  uint8_t filler_28[28];              /* bytes 36 to 63 */
  uint8_t end_keyword;                /* byte 64 */
} DomesticEtfInavMessage;

/* any Domestic Etf Inav Message at all: every byte one the checker chooses */
static void any_domestic_etf_inav_message(DomesticEtfInavMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->previous_nav[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->during_marketfinal_nav[i] = arbitrary(); }
  for (size_t i = 0; i < 28; i++) { record->filler_28[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Domestic Etf Inav Message to the wire: 65 bytes from at, returning where the next byte goes */
static size_t encode_domestic_etf_inav_message(const DomesticEtfInavMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->previous_nav[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->during_marketfinal_nav[i]; }
  for (size_t i = 0; i < 28; i++) { wire[at++] = record->filler_28[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Domestic Etf Inav Message off the wire: 65 bytes from at, returning where the next byte lies */
static size_t decode_domestic_etf_inav_message(DomesticEtfInavMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->previous_nav[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->during_marketfinal_nav[i] = wire[at++]; }
  for (size_t i = 0; i < 28; i++) { record->filler_28[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Domestic Etf Inav Message lies on the wire at its own offset */
static void lies_domestic_etf_inav_message(const DomesticEtfInavMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 12 + i] == record->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 18 + i] == record->previous_nav[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 27 + i] == record->during_marketfinal_nav[i]); }
  for (size_t i = 0; i < 28; i++) { assert(wire[at + 36 + i] == record->filler_28[i]); }
  assert(wire[at + 64] == record->end_keyword);
}

/* what was read of Domestic Etf Inav Message is what was written, byte for byte */
static void equal_domestic_etf_inav_message(const DomesticEtfInavMessage *read, const DomesticEtfInavMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->previous_nav[i] == written->previous_nav[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->during_marketfinal_nav[i] == written->during_marketfinal_nav[i]); }
  for (size_t i = 0; i < 28; i++) { assert(read->filler_28[i] == written->filler_28[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Domestic Etf Inav Message: written and read back, then read and written back */
static void check_domestic_etf_inav_message(void) {
  DomesticEtfInavMessage sent;
  DomesticEtfInavMessage got;
  uint8_t wire[65];
  uint8_t again[65];

  any_domestic_etf_inav_message(&sent);
  assert(encode_domestic_etf_inav_message(&sent, wire, 0) == 65);
  lies_domestic_etf_inav_message(&sent, wire, 0);
  assert(decode_domestic_etf_inav_message(&got, wire, 0) == 65);
  equal_domestic_etf_inav_message(&got, &sent);

  for (size_t i = 0; i < 65; i++) { wire[i] = arbitrary(); }
  assert(decode_domestic_etf_inav_message(&got, wire, 0) == 65);
  assert(encode_domestic_etf_inav_message(&got, again, 0) == 65);
  for (size_t i = 0; i < 65; i++) { assert(again[i] == wire[i]); }
}

/* ---- Domestic Etf Estimated Inav Message: 45 bytes --------------------------- */

/* Domestic ETF Estimated iNAV. Carries previous-day and during-market/final estimated NAV. */
typedef struct {
  uint8_t isin[12];                          /* bytes 0 to 11 */
  uint8_t time[6];                           /* bytes 12 to 17 */
  uint8_t previous_nav[9];                   /* bytes 18 to 26 */
  uint8_t during_marketfinal_market_nav[9];  /* bytes 27 to 35 */
  uint8_t filler_8[8];                       /* bytes 36 to 43 */
  uint8_t end_keyword;                       /* byte 44 */
} DomesticEtfEstimatedInavMessage;

/* any Domestic Etf Estimated Inav Message at all: every byte one the checker chooses */
static void any_domestic_etf_estimated_inav_message(DomesticEtfEstimatedInavMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->previous_nav[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->during_marketfinal_market_nav[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->filler_8[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Domestic Etf Estimated Inav Message to the wire: 45 bytes from at, returning where the next byte goes */
static size_t encode_domestic_etf_estimated_inav_message(const DomesticEtfEstimatedInavMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->previous_nav[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->during_marketfinal_market_nav[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->filler_8[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Domestic Etf Estimated Inav Message off the wire: 45 bytes from at, returning where the next byte lies */
static size_t decode_domestic_etf_estimated_inav_message(DomesticEtfEstimatedInavMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->previous_nav[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->during_marketfinal_market_nav[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->filler_8[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Domestic Etf Estimated Inav Message lies on the wire at its own offset */
static void lies_domestic_etf_estimated_inav_message(const DomesticEtfEstimatedInavMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 12 + i] == record->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 18 + i] == record->previous_nav[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 27 + i] == record->during_marketfinal_market_nav[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->filler_8[i]); }
  assert(wire[at + 44] == record->end_keyword);
}

/* what was read of Domestic Etf Estimated Inav Message is what was written, byte for byte */
static void equal_domestic_etf_estimated_inav_message(const DomesticEtfEstimatedInavMessage *read, const DomesticEtfEstimatedInavMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->previous_nav[i] == written->previous_nav[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->during_marketfinal_market_nav[i] == written->during_marketfinal_market_nav[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->filler_8[i] == written->filler_8[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Domestic Etf Estimated Inav Message: written and read back, then read and written back */
static void check_domestic_etf_estimated_inav_message(void) {
  DomesticEtfEstimatedInavMessage sent;
  DomesticEtfEstimatedInavMessage got;
  uint8_t wire[45];
  uint8_t again[45];

  any_domestic_etf_estimated_inav_message(&sent);
  assert(encode_domestic_etf_estimated_inav_message(&sent, wire, 0) == 45);
  lies_domestic_etf_estimated_inav_message(&sent, wire, 0);
  assert(decode_domestic_etf_estimated_inav_message(&got, wire, 0) == 45);
  equal_domestic_etf_estimated_inav_message(&got, &sent);

  for (size_t i = 0; i < 45; i++) { wire[i] = arbitrary(); }
  assert(decode_domestic_etf_estimated_inav_message(&got, wire, 0) == 45);
  assert(encode_domestic_etf_estimated_inav_message(&got, again, 0) == 45);
  for (size_t i = 0; i < 45; i++) { assert(again[i] == wire[i]); }
}

/* ---- Global Etf Inav Message: 65 bytes --------------------------------------- */

/* Global ETF intraday NAV per ETF ISIN. */
typedef struct {
  uint8_t isin[12];                   /* bytes 0 to 11 */
  uint8_t time[6];                    /* bytes 12 to 17 */
  uint8_t previous_nav[9];            /* bytes 18 to 26 */
  uint8_t during_marketfinal_nav[9];  /* bytes 27 to 35 */
  uint8_t filler_28[28];              /* bytes 36 to 63 */
  uint8_t end_keyword;                /* byte 64 */
} GlobalEtfInavMessage;

/* any Global Etf Inav Message at all: every byte one the checker chooses */
static void any_global_etf_inav_message(GlobalEtfInavMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->previous_nav[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->during_marketfinal_nav[i] = arbitrary(); }
  for (size_t i = 0; i < 28; i++) { record->filler_28[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Global Etf Inav Message to the wire: 65 bytes from at, returning where the next byte goes */
static size_t encode_global_etf_inav_message(const GlobalEtfInavMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->previous_nav[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->during_marketfinal_nav[i]; }
  for (size_t i = 0; i < 28; i++) { wire[at++] = record->filler_28[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Global Etf Inav Message off the wire: 65 bytes from at, returning where the next byte lies */
static size_t decode_global_etf_inav_message(GlobalEtfInavMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->previous_nav[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->during_marketfinal_nav[i] = wire[at++]; }
  for (size_t i = 0; i < 28; i++) { record->filler_28[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Global Etf Inav Message lies on the wire at its own offset */
static void lies_global_etf_inav_message(const GlobalEtfInavMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 12 + i] == record->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 18 + i] == record->previous_nav[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 27 + i] == record->during_marketfinal_nav[i]); }
  for (size_t i = 0; i < 28; i++) { assert(wire[at + 36 + i] == record->filler_28[i]); }
  assert(wire[at + 64] == record->end_keyword);
}

/* what was read of Global Etf Inav Message is what was written, byte for byte */
static void equal_global_etf_inav_message(const GlobalEtfInavMessage *read, const GlobalEtfInavMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->previous_nav[i] == written->previous_nav[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->during_marketfinal_nav[i] == written->during_marketfinal_nav[i]); }
  for (size_t i = 0; i < 28; i++) { assert(read->filler_28[i] == written->filler_28[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Global Etf Inav Message: written and read back, then read and written back */
static void check_global_etf_inav_message(void) {
  GlobalEtfInavMessage sent;
  GlobalEtfInavMessage got;
  uint8_t wire[65];
  uint8_t again[65];

  any_global_etf_inav_message(&sent);
  assert(encode_global_etf_inav_message(&sent, wire, 0) == 65);
  lies_global_etf_inav_message(&sent, wire, 0);
  assert(decode_global_etf_inav_message(&got, wire, 0) == 65);
  equal_global_etf_inav_message(&got, &sent);

  for (size_t i = 0; i < 65; i++) { wire[i] = arbitrary(); }
  assert(decode_global_etf_inav_message(&got, wire, 0) == 65);
  assert(encode_global_etf_inav_message(&got, again, 0) == 65);
  for (size_t i = 0; i < 65; i++) { assert(again[i] == wire[i]); }
}

/* ---- Etf Tracking Error Message: 55 bytes ------------------------------------ */

/* ETF tracking error and signed disparate ratio per ETF. */
typedef struct {
  uint8_t isin[12];              /* bytes 0 to 11 */
  uint8_t seq_number[8];         /* bytes 12 to 19 */
  uint8_t date[8];               /* bytes 20 to 27 */
  uint8_t tracking_error[9];     /* bytes 28 to 36 */
  uint8_t disparate_ratio_sign;  /* byte 37 */
  uint8_t disparate_ratio[9];    /* bytes 38 to 46 */
  uint8_t filler_7[7];           /* bytes 47 to 53 */
  uint8_t end_keyword;           /* byte 54 */
} EtfTrackingErrorMessage;

/* any Etf Tracking Error Message at all: every byte one the checker chooses */
static void any_etf_tracking_error_message(EtfTrackingErrorMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->date[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->tracking_error[i] = arbitrary(); }
  record->disparate_ratio_sign = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->disparate_ratio[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->filler_7[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Etf Tracking Error Message to the wire: 55 bytes from at, returning where the next byte goes */
static size_t encode_etf_tracking_error_message(const EtfTrackingErrorMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->seq_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->date[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->tracking_error[i]; }
  wire[at++] = record->disparate_ratio_sign;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->disparate_ratio[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->filler_7[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Etf Tracking Error Message off the wire: 55 bytes from at, returning where the next byte lies */
static size_t decode_etf_tracking_error_message(EtfTrackingErrorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->date[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->tracking_error[i] = wire[at++]; }
  record->disparate_ratio_sign = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->disparate_ratio[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->filler_7[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Etf Tracking Error Message lies on the wire at its own offset */
static void lies_etf_tracking_error_message(const EtfTrackingErrorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->date[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 28 + i] == record->tracking_error[i]); }
  assert(wire[at + 37] == record->disparate_ratio_sign);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 38 + i] == record->disparate_ratio[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 47 + i] == record->filler_7[i]); }
  assert(wire[at + 54] == record->end_keyword);
}

/* what was read of Etf Tracking Error Message is what was written, byte for byte */
static void equal_etf_tracking_error_message(const EtfTrackingErrorMessage *read, const EtfTrackingErrorMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->seq_number[i] == written->seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->date[i] == written->date[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->tracking_error[i] == written->tracking_error[i]); }
  assert(read->disparate_ratio_sign == written->disparate_ratio_sign);
  for (size_t i = 0; i < 9; i++) { assert(read->disparate_ratio[i] == written->disparate_ratio[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->filler_7[i] == written->filler_7[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Etf Tracking Error Message: written and read back, then read and written back */
static void check_etf_tracking_error_message(void) {
  EtfTrackingErrorMessage sent;
  EtfTrackingErrorMessage got;
  uint8_t wire[55];
  uint8_t again[55];

  any_etf_tracking_error_message(&sent);
  assert(encode_etf_tracking_error_message(&sent, wire, 0) == 55);
  lies_etf_tracking_error_message(&sent, wire, 0);
  assert(decode_etf_tracking_error_message(&got, wire, 0) == 55);
  equal_etf_tracking_error_message(&got, &sent);

  for (size_t i = 0; i < 55; i++) { wire[i] = arbitrary(); }
  assert(decode_etf_tracking_error_message(&got, wire, 0) == 55);
  assert(encode_etf_tracking_error_message(&got, again, 0) == 55);
  for (size_t i = 0; i < 55; i++) { assert(again[i] == wire[i]); }
}

/* ---- Global Etf Tracking Error Message: 55 bytes ----------------------------- */

/* Global ETF tracking error and signed disparate ratio. */
typedef struct {
  uint8_t isin[12];              /* bytes 0 to 11 */
  uint8_t seq_number[8];         /* bytes 12 to 19 */
  uint8_t date[8];               /* bytes 20 to 27 */
  uint8_t tracking_error[9];     /* bytes 28 to 36 */
  uint8_t disparate_ratio_sign;  /* byte 37 */
  uint8_t disparate_ratio[9];    /* bytes 38 to 46 */
  uint8_t filler_7[7];           /* bytes 47 to 53 */
  uint8_t end_keyword;           /* byte 54 */
} GlobalEtfTrackingErrorMessage;

/* any Global Etf Tracking Error Message at all: every byte one the checker chooses */
static void any_global_etf_tracking_error_message(GlobalEtfTrackingErrorMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->date[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->tracking_error[i] = arbitrary(); }
  record->disparate_ratio_sign = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->disparate_ratio[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->filler_7[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Global Etf Tracking Error Message to the wire: 55 bytes from at, returning where the next byte goes */
static size_t encode_global_etf_tracking_error_message(const GlobalEtfTrackingErrorMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->seq_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->date[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->tracking_error[i]; }
  wire[at++] = record->disparate_ratio_sign;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->disparate_ratio[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->filler_7[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Global Etf Tracking Error Message off the wire: 55 bytes from at, returning where the next byte lies */
static size_t decode_global_etf_tracking_error_message(GlobalEtfTrackingErrorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->date[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->tracking_error[i] = wire[at++]; }
  record->disparate_ratio_sign = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->disparate_ratio[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->filler_7[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Global Etf Tracking Error Message lies on the wire at its own offset */
static void lies_global_etf_tracking_error_message(const GlobalEtfTrackingErrorMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->date[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 28 + i] == record->tracking_error[i]); }
  assert(wire[at + 37] == record->disparate_ratio_sign);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 38 + i] == record->disparate_ratio[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 47 + i] == record->filler_7[i]); }
  assert(wire[at + 54] == record->end_keyword);
}

/* what was read of Global Etf Tracking Error Message is what was written, byte for byte */
static void equal_global_etf_tracking_error_message(const GlobalEtfTrackingErrorMessage *read, const GlobalEtfTrackingErrorMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->seq_number[i] == written->seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->date[i] == written->date[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->tracking_error[i] == written->tracking_error[i]); }
  assert(read->disparate_ratio_sign == written->disparate_ratio_sign);
  for (size_t i = 0; i < 9; i++) { assert(read->disparate_ratio[i] == written->disparate_ratio[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->filler_7[i] == written->filler_7[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Global Etf Tracking Error Message: written and read back, then read and written back */
static void check_global_etf_tracking_error_message(void) {
  GlobalEtfTrackingErrorMessage sent;
  GlobalEtfTrackingErrorMessage got;
  uint8_t wire[55];
  uint8_t again[55];

  any_global_etf_tracking_error_message(&sent);
  assert(encode_global_etf_tracking_error_message(&sent, wire, 0) == 55);
  lies_global_etf_tracking_error_message(&sent, wire, 0);
  assert(decode_global_etf_tracking_error_message(&got, wire, 0) == 55);
  equal_global_etf_tracking_error_message(&got, &sent);

  for (size_t i = 0; i < 55; i++) { wire[i] = arbitrary(); }
  assert(decode_global_etf_tracking_error_message(&got, wire, 0) == 55);
  assert(encode_global_etf_tracking_error_message(&got, again, 0) == 55);
  for (size_t i = 0; i < 55; i++) { assert(again[i] == wire[i]); }
}

/* ---- Etp Pdf Message: 155 bytes ---------------------------------------------- */

/* ETP Portfolio Deposit File. One record per composition issue: unit share, market type, issue name, par value, appraised value, profit distribution basis date. */
typedef struct {
  uint8_t isin[12];                                                                            /* bytes 0 to 11 */
  uint8_t data_seq_number[8];                                                                  /* bytes 12 to 19 */
  uint8_t date[8];                                                                             /* bytes 20 to 27 */
  uint8_t office_consignment_companys_registration_number[3];                                  /* bytes 28 to 30 */
  uint8_t composition_issue_number[4];                                                         /* bytes 31 to 34 */
  uint8_t composition_issue_code[12];                                                          /* bytes 35 to 46 */
  uint8_t c_u_unit_share_number_of_contract_k_r_w_cash_u_s_d_cash_converted_amount_k_r_w[18];  /* bytes 47 to 64 */
  uint8_t composition_issue_market_type;                                                       /* byte 65 */
  uint8_t composition_issue_name[40];                                                          /* bytes 66 to 105 */
  uint8_t par_value_amount_cash_amount_converted_amount_krw[18];                               /* bytes 106 to 123 */
  uint8_t profit_distribution_basis_date[8];                                                   /* bytes 124 to 131 */
  uint8_t appraised_value[18];                                                                 /* bytes 132 to 149 */
  uint8_t filler_4[4];                                                                         /* bytes 150 to 153 */
  uint8_t end_keyword;                                                                         /* byte 154 */
} EtpPdfMessage;

/* any Etp Pdf Message at all: every byte one the checker chooses */
static void any_etp_pdf_message(EtpPdfMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->date[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->office_consignment_companys_registration_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->composition_issue_number[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->composition_issue_code[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->c_u_unit_share_number_of_contract_k_r_w_cash_u_s_d_cash_converted_amount_k_r_w[i] = arbitrary(); }
  record->composition_issue_market_type = arbitrary();
  for (size_t i = 0; i < 40; i++) { record->composition_issue_name[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->par_value_amount_cash_amount_converted_amount_krw[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->profit_distribution_basis_date[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->appraised_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Etp Pdf Message to the wire: 155 bytes from at, returning where the next byte goes */
static size_t encode_etp_pdf_message(const EtpPdfMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->data_seq_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->date[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->office_consignment_companys_registration_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->composition_issue_number[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->composition_issue_code[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->c_u_unit_share_number_of_contract_k_r_w_cash_u_s_d_cash_converted_amount_k_r_w[i]; }
  wire[at++] = record->composition_issue_market_type;
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->composition_issue_name[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->par_value_amount_cash_amount_converted_amount_krw[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->profit_distribution_basis_date[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->appraised_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->filler_4[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Etp Pdf Message off the wire: 155 bytes from at, returning where the next byte lies */
static size_t decode_etp_pdf_message(EtpPdfMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->date[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->office_consignment_companys_registration_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->composition_issue_number[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->composition_issue_code[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->c_u_unit_share_number_of_contract_k_r_w_cash_u_s_d_cash_converted_amount_k_r_w[i] = wire[at++]; }
  record->composition_issue_market_type = wire[at++];
  for (size_t i = 0; i < 40; i++) { record->composition_issue_name[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->par_value_amount_cash_amount_converted_amount_krw[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->profit_distribution_basis_date[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->appraised_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->filler_4[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Etp Pdf Message lies on the wire at its own offset */
static void lies_etp_pdf_message(const EtpPdfMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->data_seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 28 + i] == record->office_consignment_companys_registration_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->composition_issue_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 35 + i] == record->composition_issue_code[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 47 + i] == record->c_u_unit_share_number_of_contract_k_r_w_cash_u_s_d_cash_converted_amount_k_r_w[i]); }
  assert(wire[at + 65] == record->composition_issue_market_type);
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 66 + i] == record->composition_issue_name[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 106 + i] == record->par_value_amount_cash_amount_converted_amount_krw[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 124 + i] == record->profit_distribution_basis_date[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 132 + i] == record->appraised_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 150 + i] == record->filler_4[i]); }
  assert(wire[at + 154] == record->end_keyword);
}

/* what was read of Etp Pdf Message is what was written, byte for byte */
static void equal_etp_pdf_message(const EtpPdfMessage *read, const EtpPdfMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->data_seq_number[i] == written->data_seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->date[i] == written->date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->office_consignment_companys_registration_number[i] == written->office_consignment_companys_registration_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->composition_issue_number[i] == written->composition_issue_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->composition_issue_code[i] == written->composition_issue_code[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->c_u_unit_share_number_of_contract_k_r_w_cash_u_s_d_cash_converted_amount_k_r_w[i] == written->c_u_unit_share_number_of_contract_k_r_w_cash_u_s_d_cash_converted_amount_k_r_w[i]); }
  assert(read->composition_issue_market_type == written->composition_issue_market_type);
  for (size_t i = 0; i < 40; i++) { assert(read->composition_issue_name[i] == written->composition_issue_name[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->par_value_amount_cash_amount_converted_amount_krw[i] == written->par_value_amount_cash_amount_converted_amount_krw[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->profit_distribution_basis_date[i] == written->profit_distribution_basis_date[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->appraised_value[i] == written->appraised_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->filler_4[i] == written->filler_4[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Etp Pdf Message: written and read back, then read and written back */
static void check_etp_pdf_message(void) {
  EtpPdfMessage sent;
  EtpPdfMessage got;
  uint8_t wire[155];
  uint8_t again[155];

  any_etp_pdf_message(&sent);
  assert(encode_etp_pdf_message(&sent, wire, 0) == 155);
  lies_etp_pdf_message(&sent, wire, 0);
  assert(decode_etp_pdf_message(&got, wire, 0) == 155);
  equal_etp_pdf_message(&got, &sent);

  for (size_t i = 0; i < 155; i++) { wire[i] = arbitrary(); }
  assert(decode_etp_pdf_message(&got, wire, 0) == 155);
  assert(encode_etp_pdf_message(&got, again, 0) == 155);
  for (size_t i = 0; i < 155; i++) { assert(again[i] == wire[i]); }
}

/* ---- Etp Operator Information Message: 125 bytes ----------------------------- */

/* ETP/BDC operator information. Office consignment company, operator code, and abbreviated names in Korean and English. */
typedef struct {
  uint8_t isin[12];                                            /* bytes 0 to 11 */
  uint8_t seq_number[8];                                       /* bytes 12 to 19 */
  uint8_t office_consignment_companys_registration_number[3];  /* bytes 20 to 22 */
  uint8_t operator_code[6];                                    /* bytes 23 to 28 */
  uint8_t operator_abbreviated_name_korean[50];                /* bytes 29 to 78 */
  uint8_t operator_abbreviated_name_english[40];               /* bytes 79 to 118 */
  uint8_t filler_5[5];                                         /* bytes 119 to 123 */
  uint8_t end_keyword;                                         /* byte 124 */
} EtpOperatorInformationMessage;

/* any Etp Operator Information Message at all: every byte one the checker chooses */
static void any_etp_operator_information_message(EtpOperatorInformationMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->office_consignment_companys_registration_number[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->operator_code[i] = arbitrary(); }
  for (size_t i = 0; i < 50; i++) { record->operator_abbreviated_name_korean[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->operator_abbreviated_name_english[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Etp Operator Information Message to the wire: 125 bytes from at, returning where the next byte goes */
static size_t encode_etp_operator_information_message(const EtpOperatorInformationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->seq_number[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->office_consignment_companys_registration_number[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->operator_code[i]; }
  for (size_t i = 0; i < 50; i++) { wire[at++] = record->operator_abbreviated_name_korean[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->operator_abbreviated_name_english[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->filler_5[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Etp Operator Information Message off the wire: 125 bytes from at, returning where the next byte lies */
static size_t decode_etp_operator_information_message(EtpOperatorInformationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->office_consignment_companys_registration_number[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->operator_code[i] = wire[at++]; }
  for (size_t i = 0; i < 50; i++) { record->operator_abbreviated_name_korean[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->operator_abbreviated_name_english[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Etp Operator Information Message lies on the wire at its own offset */
static void lies_etp_operator_information_message(const EtpOperatorInformationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->seq_number[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 20 + i] == record->office_consignment_companys_registration_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 23 + i] == record->operator_code[i]); }
  for (size_t i = 0; i < 50; i++) { assert(wire[at + 29 + i] == record->operator_abbreviated_name_korean[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 79 + i] == record->operator_abbreviated_name_english[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 119 + i] == record->filler_5[i]); }
  assert(wire[at + 124] == record->end_keyword);
}

/* what was read of Etp Operator Information Message is what was written, byte for byte */
static void equal_etp_operator_information_message(const EtpOperatorInformationMessage *read, const EtpOperatorInformationMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->seq_number[i] == written->seq_number[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->office_consignment_companys_registration_number[i] == written->office_consignment_companys_registration_number[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->operator_code[i] == written->operator_code[i]); }
  for (size_t i = 0; i < 50; i++) { assert(read->operator_abbreviated_name_korean[i] == written->operator_abbreviated_name_korean[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->operator_abbreviated_name_english[i] == written->operator_abbreviated_name_english[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->filler_5[i] == written->filler_5[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Etp Operator Information Message: written and read back, then read and written back */
static void check_etp_operator_information_message(void) {
  EtpOperatorInformationMessage sent;
  EtpOperatorInformationMessage got;
  uint8_t wire[125];
  uint8_t again[125];

  any_etp_operator_information_message(&sent);
  assert(encode_etp_operator_information_message(&sent, wire, 0) == 125);
  lies_etp_operator_information_message(&sent, wire, 0);
  assert(decode_etp_operator_information_message(&got, wire, 0) == 125);
  equal_etp_operator_information_message(&got, &sent);

  for (size_t i = 0; i < 125; i++) { wire[i] = arbitrary(); }
  assert(decode_etp_operator_information_message(&got, wire, 0) == 125);
  assert(encode_etp_operator_information_message(&got, again, 0) == 125);
  for (size_t i = 0; i < 125; i++) { assert(again[i] == wire[i]); }
}

/* ---- Etp Transfer Agent Batch Message: 245 bytes ----------------------------- */

/* ETP/BDC transfer agent batch data. */
typedef struct {
  uint8_t isin[12];                                                                     /* bytes 0 to 11 */
  uint8_t data_seq_number[8];                                                           /* bytes 12 to 19 */
  uint8_t filler_10[10];                                                                /* bytes 20 to 29 */
  uint8_t etf_flow_net_asset_total_amount[15];                                          /* bytes 30 to 44 */
  uint8_t etf_foreign_net_asset_value_amount[15];                                       /* bytes 45 to 59 */
  uint8_t etf_net_asset_value_amount[9];                                                /* bytes 60 to 68 */
  uint8_t etf_foreign_flow_net_asset_total_amount[15];                                  /* bytes 69 to 83 */
  uint8_t etf_foreign_net_asset_total[15];                                              /* bytes 84 to 98 */
  uint8_t etf_foreign_final_net_asset_value[9];                                         /* bytes 99 to 107 */
  uint8_t etf_cu_quantity[8];                                                           /* bytes 108 to 115 */
  uint8_t previous_days_tax_base_nav[9];                                                /* bytes 116 to 124 */
  uint8_t previous_days_tax_base_nav_before_dividend[9];                                /* bytes 125 to 133 */
  uint8_t previous_days_cash_dividend_amount[12];                                       /* bytes 134 to 145 */
  uint8_t tax_base_nav_as_of_the_day_before_the_previous_day[9];                        /* bytes 146 to 154 */
  uint8_t previous_days_non_taxable_base_price_for_overseas_stocks[9];                  /* bytes 155 to 163 */
  uint8_t previous_days_non_taxable_base_price_before_dividend_for_overseas_stocks[9];  /* bytes 164 to 172 */
  uint8_t day_before_previous_days_non_taxable_base_price_for_overseas_stocks[9];       /* bytes 173 to 181 */
  uint8_t number_of_free_floating_etf_shares[16];                                       /* bytes 182 to 197 */
  uint8_t filler_46[46];                                                                /* bytes 198 to 243 */
  uint8_t end_keyword;                                                                  /* byte 244 */
} EtpTransferAgentBatchMessage;

/* any Etp Transfer Agent Batch Message at all: every byte one the checker chooses */
static void any_etp_transfer_agent_batch_message(EtpTransferAgentBatchMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->filler_10[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->etf_flow_net_asset_total_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->etf_foreign_net_asset_value_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->etf_net_asset_value_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->etf_foreign_flow_net_asset_total_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->etf_foreign_net_asset_total[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->etf_foreign_final_net_asset_value[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->etf_cu_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->previous_days_tax_base_nav[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->previous_days_tax_base_nav_before_dividend[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->previous_days_cash_dividend_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->tax_base_nav_as_of_the_day_before_the_previous_day[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->previous_days_non_taxable_base_price_for_overseas_stocks[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->previous_days_non_taxable_base_price_before_dividend_for_overseas_stocks[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->day_before_previous_days_non_taxable_base_price_for_overseas_stocks[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->number_of_free_floating_etf_shares[i] = arbitrary(); }
  for (size_t i = 0; i < 46; i++) { record->filler_46[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Etp Transfer Agent Batch Message to the wire: 245 bytes from at, returning where the next byte goes */
static size_t encode_etp_transfer_agent_batch_message(const EtpTransferAgentBatchMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->data_seq_number[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->filler_10[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->etf_flow_net_asset_total_amount[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->etf_foreign_net_asset_value_amount[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->etf_net_asset_value_amount[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->etf_foreign_flow_net_asset_total_amount[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->etf_foreign_net_asset_total[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->etf_foreign_final_net_asset_value[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->etf_cu_quantity[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->previous_days_tax_base_nav[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->previous_days_tax_base_nav_before_dividend[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->previous_days_cash_dividend_amount[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->tax_base_nav_as_of_the_day_before_the_previous_day[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->previous_days_non_taxable_base_price_for_overseas_stocks[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->previous_days_non_taxable_base_price_before_dividend_for_overseas_stocks[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->day_before_previous_days_non_taxable_base_price_for_overseas_stocks[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->number_of_free_floating_etf_shares[i]; }
  for (size_t i = 0; i < 46; i++) { wire[at++] = record->filler_46[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Etp Transfer Agent Batch Message off the wire: 245 bytes from at, returning where the next byte lies */
static size_t decode_etp_transfer_agent_batch_message(EtpTransferAgentBatchMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->filler_10[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->etf_flow_net_asset_total_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->etf_foreign_net_asset_value_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->etf_net_asset_value_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->etf_foreign_flow_net_asset_total_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->etf_foreign_net_asset_total[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->etf_foreign_final_net_asset_value[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->etf_cu_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->previous_days_tax_base_nav[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->previous_days_tax_base_nav_before_dividend[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->previous_days_cash_dividend_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->tax_base_nav_as_of_the_day_before_the_previous_day[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->previous_days_non_taxable_base_price_for_overseas_stocks[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->previous_days_non_taxable_base_price_before_dividend_for_overseas_stocks[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->day_before_previous_days_non_taxable_base_price_for_overseas_stocks[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->number_of_free_floating_etf_shares[i] = wire[at++]; }
  for (size_t i = 0; i < 46; i++) { record->filler_46[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Etp Transfer Agent Batch Message lies on the wire at its own offset */
static void lies_etp_transfer_agent_batch_message(const EtpTransferAgentBatchMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->data_seq_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 20 + i] == record->filler_10[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 30 + i] == record->etf_flow_net_asset_total_amount[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 45 + i] == record->etf_foreign_net_asset_value_amount[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 60 + i] == record->etf_net_asset_value_amount[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 69 + i] == record->etf_foreign_flow_net_asset_total_amount[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 84 + i] == record->etf_foreign_net_asset_total[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 99 + i] == record->etf_foreign_final_net_asset_value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 108 + i] == record->etf_cu_quantity[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 116 + i] == record->previous_days_tax_base_nav[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 125 + i] == record->previous_days_tax_base_nav_before_dividend[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 134 + i] == record->previous_days_cash_dividend_amount[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 146 + i] == record->tax_base_nav_as_of_the_day_before_the_previous_day[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 155 + i] == record->previous_days_non_taxable_base_price_for_overseas_stocks[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 164 + i] == record->previous_days_non_taxable_base_price_before_dividend_for_overseas_stocks[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 173 + i] == record->day_before_previous_days_non_taxable_base_price_for_overseas_stocks[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 182 + i] == record->number_of_free_floating_etf_shares[i]); }
  for (size_t i = 0; i < 46; i++) { assert(wire[at + 198 + i] == record->filler_46[i]); }
  assert(wire[at + 244] == record->end_keyword);
}

/* what was read of Etp Transfer Agent Batch Message is what was written, byte for byte */
static void equal_etp_transfer_agent_batch_message(const EtpTransferAgentBatchMessage *read, const EtpTransferAgentBatchMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->data_seq_number[i] == written->data_seq_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->filler_10[i] == written->filler_10[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->etf_flow_net_asset_total_amount[i] == written->etf_flow_net_asset_total_amount[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->etf_foreign_net_asset_value_amount[i] == written->etf_foreign_net_asset_value_amount[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->etf_net_asset_value_amount[i] == written->etf_net_asset_value_amount[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->etf_foreign_flow_net_asset_total_amount[i] == written->etf_foreign_flow_net_asset_total_amount[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->etf_foreign_net_asset_total[i] == written->etf_foreign_net_asset_total[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->etf_foreign_final_net_asset_value[i] == written->etf_foreign_final_net_asset_value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->etf_cu_quantity[i] == written->etf_cu_quantity[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->previous_days_tax_base_nav[i] == written->previous_days_tax_base_nav[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->previous_days_tax_base_nav_before_dividend[i] == written->previous_days_tax_base_nav_before_dividend[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->previous_days_cash_dividend_amount[i] == written->previous_days_cash_dividend_amount[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->tax_base_nav_as_of_the_day_before_the_previous_day[i] == written->tax_base_nav_as_of_the_day_before_the_previous_day[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->previous_days_non_taxable_base_price_for_overseas_stocks[i] == written->previous_days_non_taxable_base_price_for_overseas_stocks[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->previous_days_non_taxable_base_price_before_dividend_for_overseas_stocks[i] == written->previous_days_non_taxable_base_price_before_dividend_for_overseas_stocks[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->day_before_previous_days_non_taxable_base_price_for_overseas_stocks[i] == written->day_before_previous_days_non_taxable_base_price_for_overseas_stocks[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->number_of_free_floating_etf_shares[i] == written->number_of_free_floating_etf_shares[i]); }
  for (size_t i = 0; i < 46; i++) { assert(read->filler_46[i] == written->filler_46[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Etp Transfer Agent Batch Message: written and read back, then read and written back */
static void check_etp_transfer_agent_batch_message(void) {
  EtpTransferAgentBatchMessage sent;
  EtpTransferAgentBatchMessage got;
  uint8_t wire[245];
  uint8_t again[245];

  any_etp_transfer_agent_batch_message(&sent);
  assert(encode_etp_transfer_agent_batch_message(&sent, wire, 0) == 245);
  lies_etp_transfer_agent_batch_message(&sent, wire, 0);
  assert(decode_etp_transfer_agent_batch_message(&got, wire, 0) == 245);
  equal_etp_transfer_agent_batch_message(&got, &sent);

  for (size_t i = 0; i < 245; i++) { wire[i] = arbitrary(); }
  assert(decode_etp_transfer_agent_batch_message(&got, wire, 0) == 245);
  assert(encode_etp_transfer_agent_batch_message(&got, again, 0) == 245);
  for (size_t i = 0; i < 245; i++) { assert(again[i] == wire[i]); }
}

/* ---- Etf Risk Appraisement Message: 195 bytes -------------------------------- */

/* Synthetic ETF risk appraisement daily trading data. */
typedef struct {
  uint8_t isin[12];                                            /* bytes 0 to 11 */
  uint8_t data_seq_number[8];                                  /* bytes 12 to 19 */
  uint8_t date[8];                                             /* bytes 20 to 27 */
  uint8_t office_consignment_companys_registration_number[3];  /* bytes 28 to 30 */
  uint8_t name_of_counterparty[50];                            /* bytes 31 to 80 */
  uint8_t otc_derivatives_type;                                /* byte 81 */
  uint8_t net_assets_amount[15];                               /* bytes 82 to 96 */
  uint8_t total_danger_exposure_amount[15];                    /* bytes 97 to 111 */
  uint8_t security_appraisal_amount[15];                       /* bytes 112 to 126 */
  uint8_t security_rate[7];                                    /* bytes 127 to 133 */
  uint8_t risk_appraisal_amount[15];                           /* bytes 134 to 148 */
  uint8_t risk_appraisal_amount_rate[7];                       /* bytes 149 to 155 */
  uint8_t filler_38[38];                                       /* bytes 156 to 193 */
  uint8_t end_keyword;                                         /* byte 194 */
} EtfRiskAppraisementMessage;

/* any Etf Risk Appraisement Message at all: every byte one the checker chooses */
static void any_etf_risk_appraisement_message(EtfRiskAppraisementMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->date[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->office_consignment_companys_registration_number[i] = arbitrary(); }
  for (size_t i = 0; i < 50; i++) { record->name_of_counterparty[i] = arbitrary(); }
  record->otc_derivatives_type = arbitrary();
  for (size_t i = 0; i < 15; i++) { record->net_assets_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->total_danger_exposure_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->security_appraisal_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->security_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->risk_appraisal_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->risk_appraisal_amount_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 38; i++) { record->filler_38[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Etf Risk Appraisement Message to the wire: 195 bytes from at, returning where the next byte goes */
static size_t encode_etf_risk_appraisement_message(const EtfRiskAppraisementMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->data_seq_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->date[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->office_consignment_companys_registration_number[i]; }
  for (size_t i = 0; i < 50; i++) { wire[at++] = record->name_of_counterparty[i]; }
  wire[at++] = record->otc_derivatives_type;
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->net_assets_amount[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->total_danger_exposure_amount[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->security_appraisal_amount[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->security_rate[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->risk_appraisal_amount[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->risk_appraisal_amount_rate[i]; }
  for (size_t i = 0; i < 38; i++) { wire[at++] = record->filler_38[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Etf Risk Appraisement Message off the wire: 195 bytes from at, returning where the next byte lies */
static size_t decode_etf_risk_appraisement_message(EtfRiskAppraisementMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->date[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->office_consignment_companys_registration_number[i] = wire[at++]; }
  for (size_t i = 0; i < 50; i++) { record->name_of_counterparty[i] = wire[at++]; }
  record->otc_derivatives_type = wire[at++];
  for (size_t i = 0; i < 15; i++) { record->net_assets_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->total_danger_exposure_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->security_appraisal_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->security_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->risk_appraisal_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->risk_appraisal_amount_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 38; i++) { record->filler_38[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Etf Risk Appraisement Message lies on the wire at its own offset */
static void lies_etf_risk_appraisement_message(const EtfRiskAppraisementMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->data_seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 28 + i] == record->office_consignment_companys_registration_number[i]); }
  for (size_t i = 0; i < 50; i++) { assert(wire[at + 31 + i] == record->name_of_counterparty[i]); }
  assert(wire[at + 81] == record->otc_derivatives_type);
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 82 + i] == record->net_assets_amount[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 97 + i] == record->total_danger_exposure_amount[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 112 + i] == record->security_appraisal_amount[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 127 + i] == record->security_rate[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 134 + i] == record->risk_appraisal_amount[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 149 + i] == record->risk_appraisal_amount_rate[i]); }
  for (size_t i = 0; i < 38; i++) { assert(wire[at + 156 + i] == record->filler_38[i]); }
  assert(wire[at + 194] == record->end_keyword);
}

/* what was read of Etf Risk Appraisement Message is what was written, byte for byte */
static void equal_etf_risk_appraisement_message(const EtfRiskAppraisementMessage *read, const EtfRiskAppraisementMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->data_seq_number[i] == written->data_seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->date[i] == written->date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->office_consignment_companys_registration_number[i] == written->office_consignment_companys_registration_number[i]); }
  for (size_t i = 0; i < 50; i++) { assert(read->name_of_counterparty[i] == written->name_of_counterparty[i]); }
  assert(read->otc_derivatives_type == written->otc_derivatives_type);
  for (size_t i = 0; i < 15; i++) { assert(read->net_assets_amount[i] == written->net_assets_amount[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->total_danger_exposure_amount[i] == written->total_danger_exposure_amount[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->security_appraisal_amount[i] == written->security_appraisal_amount[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->security_rate[i] == written->security_rate[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->risk_appraisal_amount[i] == written->risk_appraisal_amount[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->risk_appraisal_amount_rate[i] == written->risk_appraisal_amount_rate[i]); }
  for (size_t i = 0; i < 38; i++) { assert(read->filler_38[i] == written->filler_38[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Etf Risk Appraisement Message: written and read back, then read and written back */
static void check_etf_risk_appraisement_message(void) {
  EtfRiskAppraisementMessage sent;
  EtfRiskAppraisementMessage got;
  uint8_t wire[195];
  uint8_t again[195];

  any_etf_risk_appraisement_message(&sent);
  assert(encode_etf_risk_appraisement_message(&sent, wire, 0) == 195);
  lies_etf_risk_appraisement_message(&sent, wire, 0);
  assert(decode_etf_risk_appraisement_message(&got, wire, 0) == 195);
  equal_etf_risk_appraisement_message(&got, &sent);

  for (size_t i = 0; i < 195; i++) { wire[i] = arbitrary(); }
  assert(decode_etf_risk_appraisement_message(&got, wire, 0) == 195);
  assert(encode_etf_risk_appraisement_message(&got, again, 0) == 195);
  for (size_t i = 0; i < 195; i++) { assert(again[i] == wire[i]); }
}

/* ---- Synthetic Etf Constituents Message: 195 bytes --------------------------- */

/* Synthetic ETF basic index composition constituents. */
typedef struct {
  uint8_t isin[12];                                            /* bytes 0 to 11 */
  uint8_t data_seq_number[8];                                  /* bytes 12 to 19 */
  uint8_t date[8];                                             /* bytes 20 to 27 */
  uint8_t office_consignment_companys_registration_number[3];  /* bytes 28 to 30 */
  uint8_t composition_constituents_number[4];                  /* bytes 31 to 34 */
  uint8_t composition_constituents_code[12];                   /* bytes 35 to 46 */
  uint8_t composition_constituents_name[80];                   /* bytes 47 to 126 */
  uint8_t composition_ratio[7];                                /* bytes 127 to 133 */
  uint8_t filler_60[60];                                       /* bytes 134 to 193 */
  uint8_t end_keyword;                                         /* byte 194 */
} SyntheticEtfConstituentsMessage;

/* any Synthetic Etf Constituents Message at all: every byte one the checker chooses */
static void any_synthetic_etf_constituents_message(SyntheticEtfConstituentsMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->date[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->office_consignment_companys_registration_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->composition_constituents_number[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->composition_constituents_code[i] = arbitrary(); }
  for (size_t i = 0; i < 80; i++) { record->composition_constituents_name[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->composition_ratio[i] = arbitrary(); }
  for (size_t i = 0; i < 60; i++) { record->filler_60[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Synthetic Etf Constituents Message to the wire: 195 bytes from at, returning where the next byte goes */
static size_t encode_synthetic_etf_constituents_message(const SyntheticEtfConstituentsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->data_seq_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->date[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->office_consignment_companys_registration_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->composition_constituents_number[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->composition_constituents_code[i]; }
  for (size_t i = 0; i < 80; i++) { wire[at++] = record->composition_constituents_name[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->composition_ratio[i]; }
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->filler_60[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Synthetic Etf Constituents Message off the wire: 195 bytes from at, returning where the next byte lies */
static size_t decode_synthetic_etf_constituents_message(SyntheticEtfConstituentsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->date[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->office_consignment_companys_registration_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->composition_constituents_number[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->composition_constituents_code[i] = wire[at++]; }
  for (size_t i = 0; i < 80; i++) { record->composition_constituents_name[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->composition_ratio[i] = wire[at++]; }
  for (size_t i = 0; i < 60; i++) { record->filler_60[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Synthetic Etf Constituents Message lies on the wire at its own offset */
static void lies_synthetic_etf_constituents_message(const SyntheticEtfConstituentsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->data_seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 28 + i] == record->office_consignment_companys_registration_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->composition_constituents_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 35 + i] == record->composition_constituents_code[i]); }
  for (size_t i = 0; i < 80; i++) { assert(wire[at + 47 + i] == record->composition_constituents_name[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 127 + i] == record->composition_ratio[i]); }
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 134 + i] == record->filler_60[i]); }
  assert(wire[at + 194] == record->end_keyword);
}

/* what was read of Synthetic Etf Constituents Message is what was written, byte for byte */
static void equal_synthetic_etf_constituents_message(const SyntheticEtfConstituentsMessage *read, const SyntheticEtfConstituentsMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->data_seq_number[i] == written->data_seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->date[i] == written->date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->office_consignment_companys_registration_number[i] == written->office_consignment_companys_registration_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->composition_constituents_number[i] == written->composition_constituents_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->composition_constituents_code[i] == written->composition_constituents_code[i]); }
  for (size_t i = 0; i < 80; i++) { assert(read->composition_constituents_name[i] == written->composition_constituents_name[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->composition_ratio[i] == written->composition_ratio[i]); }
  for (size_t i = 0; i < 60; i++) { assert(read->filler_60[i] == written->filler_60[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Synthetic Etf Constituents Message: written and read back, then read and written back */
static void check_synthetic_etf_constituents_message(void) {
  SyntheticEtfConstituentsMessage sent;
  SyntheticEtfConstituentsMessage got;
  uint8_t wire[195];
  uint8_t again[195];

  any_synthetic_etf_constituents_message(&sent);
  assert(encode_synthetic_etf_constituents_message(&sent, wire, 0) == 195);
  lies_synthetic_etf_constituents_message(&sent, wire, 0);
  assert(decode_synthetic_etf_constituents_message(&got, wire, 0) == 195);
  equal_synthetic_etf_constituents_message(&got, &sent);

  for (size_t i = 0; i < 195; i++) { wire[i] = arbitrary(); }
  assert(decode_synthetic_etf_constituents_message(&got, wire, 0) == 195);
  assert(encode_synthetic_etf_constituents_message(&got, again, 0) == 195);
  for (size_t i = 0; i < 195; i++) { assert(again[i] == wire[i]); }
}

/* ---- Elw Investment Indicator Sensitivity Message: 105 bytes ----------------- */

/* ELW Investment Indicator Sensitivity. Theoretical warrant price plus signed Delta/Gamma/Theta/Vega/Rho sensitivities, intrinsic volatility, and prerequisite cost. */
typedef struct {
  uint8_t isin[12];                       /* bytes 0 to 11 */
  uint8_t time[6];                        /* bytes 12 to 17 */
  uint8_t theoretical_warrant_price[10];  /* bytes 18 to 27 */
  uint8_t sensitivity_delta_sign;         /* byte 28 */
  uint8_t sensitivity_delta[7];           /* bytes 29 to 35 */
  uint8_t sensitivity_gamma_sign;         /* byte 36 */
  uint8_t sensitivity_gamma[7];           /* bytes 37 to 43 */
  uint8_t sensitivity_theta_sign;         /* byte 44 */
  uint8_t sensitivity_theta[12];          /* bytes 45 to 56 */
  uint8_t sensitivity_vega_sign;          /* byte 57 */
  uint8_t sensitivity_vega[12];           /* bytes 58 to 69 */
  uint8_t sensitivity_rho_sign;           /* byte 70 */
  uint8_t sensitivity_rho[12];            /* bytes 71 to 82 */
  uint8_t intrinsic_volatility[5];        /* bytes 83 to 87 */
  uint8_t prerequisite_cost[10];          /* bytes 88 to 97 */
  uint8_t filler_6[6];                    /* bytes 98 to 103 */
  uint8_t end_keyword;                    /* byte 104 */
} ElwInvestmentIndicatorSensitivityMessage;

/* any Elw Investment Indicator Sensitivity Message at all: every byte one the checker chooses */
static void any_elw_investment_indicator_sensitivity_message(ElwInvestmentIndicatorSensitivityMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->time[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->theoretical_warrant_price[i] = arbitrary(); }
  record->sensitivity_delta_sign = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->sensitivity_delta[i] = arbitrary(); }
  record->sensitivity_gamma_sign = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->sensitivity_gamma[i] = arbitrary(); }
  record->sensitivity_theta_sign = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->sensitivity_theta[i] = arbitrary(); }
  record->sensitivity_vega_sign = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->sensitivity_vega[i] = arbitrary(); }
  record->sensitivity_rho_sign = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->sensitivity_rho[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->intrinsic_volatility[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->prerequisite_cost[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->filler_6[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Elw Investment Indicator Sensitivity Message to the wire: 105 bytes from at, returning where the next byte goes */
static size_t encode_elw_investment_indicator_sensitivity_message(const ElwInvestmentIndicatorSensitivityMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->time[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->theoretical_warrant_price[i]; }
  wire[at++] = record->sensitivity_delta_sign;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->sensitivity_delta[i]; }
  wire[at++] = record->sensitivity_gamma_sign;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->sensitivity_gamma[i]; }
  wire[at++] = record->sensitivity_theta_sign;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->sensitivity_theta[i]; }
  wire[at++] = record->sensitivity_vega_sign;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->sensitivity_vega[i]; }
  wire[at++] = record->sensitivity_rho_sign;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->sensitivity_rho[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->intrinsic_volatility[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->prerequisite_cost[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->filler_6[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Elw Investment Indicator Sensitivity Message off the wire: 105 bytes from at, returning where the next byte lies */
static size_t decode_elw_investment_indicator_sensitivity_message(ElwInvestmentIndicatorSensitivityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->time[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->theoretical_warrant_price[i] = wire[at++]; }
  record->sensitivity_delta_sign = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->sensitivity_delta[i] = wire[at++]; }
  record->sensitivity_gamma_sign = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->sensitivity_gamma[i] = wire[at++]; }
  record->sensitivity_theta_sign = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->sensitivity_theta[i] = wire[at++]; }
  record->sensitivity_vega_sign = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->sensitivity_vega[i] = wire[at++]; }
  record->sensitivity_rho_sign = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->sensitivity_rho[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->intrinsic_volatility[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->prerequisite_cost[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->filler_6[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Elw Investment Indicator Sensitivity Message lies on the wire at its own offset */
static void lies_elw_investment_indicator_sensitivity_message(const ElwInvestmentIndicatorSensitivityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 12 + i] == record->time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 18 + i] == record->theoretical_warrant_price[i]); }
  assert(wire[at + 28] == record->sensitivity_delta_sign);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 29 + i] == record->sensitivity_delta[i]); }
  assert(wire[at + 36] == record->sensitivity_gamma_sign);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 37 + i] == record->sensitivity_gamma[i]); }
  assert(wire[at + 44] == record->sensitivity_theta_sign);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 45 + i] == record->sensitivity_theta[i]); }
  assert(wire[at + 57] == record->sensitivity_vega_sign);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 58 + i] == record->sensitivity_vega[i]); }
  assert(wire[at + 70] == record->sensitivity_rho_sign);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 71 + i] == record->sensitivity_rho[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 83 + i] == record->intrinsic_volatility[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 88 + i] == record->prerequisite_cost[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 98 + i] == record->filler_6[i]); }
  assert(wire[at + 104] == record->end_keyword);
}

/* what was read of Elw Investment Indicator Sensitivity Message is what was written, byte for byte */
static void equal_elw_investment_indicator_sensitivity_message(const ElwInvestmentIndicatorSensitivityMessage *read, const ElwInvestmentIndicatorSensitivityMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->time[i] == written->time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->theoretical_warrant_price[i] == written->theoretical_warrant_price[i]); }
  assert(read->sensitivity_delta_sign == written->sensitivity_delta_sign);
  for (size_t i = 0; i < 7; i++) { assert(read->sensitivity_delta[i] == written->sensitivity_delta[i]); }
  assert(read->sensitivity_gamma_sign == written->sensitivity_gamma_sign);
  for (size_t i = 0; i < 7; i++) { assert(read->sensitivity_gamma[i] == written->sensitivity_gamma[i]); }
  assert(read->sensitivity_theta_sign == written->sensitivity_theta_sign);
  for (size_t i = 0; i < 12; i++) { assert(read->sensitivity_theta[i] == written->sensitivity_theta[i]); }
  assert(read->sensitivity_vega_sign == written->sensitivity_vega_sign);
  for (size_t i = 0; i < 12; i++) { assert(read->sensitivity_vega[i] == written->sensitivity_vega[i]); }
  assert(read->sensitivity_rho_sign == written->sensitivity_rho_sign);
  for (size_t i = 0; i < 12; i++) { assert(read->sensitivity_rho[i] == written->sensitivity_rho[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->intrinsic_volatility[i] == written->intrinsic_volatility[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->prerequisite_cost[i] == written->prerequisite_cost[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->filler_6[i] == written->filler_6[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Elw Investment Indicator Sensitivity Message: written and read back, then read and written back */
static void check_elw_investment_indicator_sensitivity_message(void) {
  ElwInvestmentIndicatorSensitivityMessage sent;
  ElwInvestmentIndicatorSensitivityMessage got;
  uint8_t wire[105];
  uint8_t again[105];

  any_elw_investment_indicator_sensitivity_message(&sent);
  assert(encode_elw_investment_indicator_sensitivity_message(&sent, wire, 0) == 105);
  lies_elw_investment_indicator_sensitivity_message(&sent, wire, 0);
  assert(decode_elw_investment_indicator_sensitivity_message(&got, wire, 0) == 105);
  equal_elw_investment_indicator_sensitivity_message(&got, &sent);

  for (size_t i = 0; i < 105; i++) { wire[i] = arbitrary(); }
  assert(decode_elw_investment_indicator_sensitivity_message(&got, wire, 0) == 105);
  assert(encode_elw_investment_indicator_sensitivity_message(&got, again, 0) == 105);
  for (size_t i = 0; i < 105; i++) { assert(again[i] == wire[i]); }
}

/* ---- Etn Iiv Message: 65 bytes ----------------------------------------------- */

/* ETN intraday indicative value. Previous-day and during-market/final iIV per ETN. */
typedef struct {
  uint8_t isin[12];                         /* bytes 0 to 11 */
  uint8_t hours[6];                         /* bytes 12 to 17 */
  uint8_t previous_days_iv[9];              /* bytes 18 to 26 */
  uint8_t during_market_hours_final_iv[9];  /* bytes 27 to 35 */
  uint8_t filler_28[28];                    /* bytes 36 to 63 */
  uint8_t end_keyword;                      /* byte 64 */
} EtnIivMessage;

/* any Etn Iiv Message at all: every byte one the checker chooses */
static void any_etn_iiv_message(EtnIivMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->hours[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->previous_days_iv[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->during_market_hours_final_iv[i] = arbitrary(); }
  for (size_t i = 0; i < 28; i++) { record->filler_28[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Etn Iiv Message to the wire: 65 bytes from at, returning where the next byte goes */
static size_t encode_etn_iiv_message(const EtnIivMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->hours[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->previous_days_iv[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->during_market_hours_final_iv[i]; }
  for (size_t i = 0; i < 28; i++) { wire[at++] = record->filler_28[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Etn Iiv Message off the wire: 65 bytes from at, returning where the next byte lies */
static size_t decode_etn_iiv_message(EtnIivMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->hours[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->previous_days_iv[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->during_market_hours_final_iv[i] = wire[at++]; }
  for (size_t i = 0; i < 28; i++) { record->filler_28[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Etn Iiv Message lies on the wire at its own offset */
static void lies_etn_iiv_message(const EtnIivMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 12 + i] == record->hours[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 18 + i] == record->previous_days_iv[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 27 + i] == record->during_market_hours_final_iv[i]); }
  for (size_t i = 0; i < 28; i++) { assert(wire[at + 36 + i] == record->filler_28[i]); }
  assert(wire[at + 64] == record->end_keyword);
}

/* what was read of Etn Iiv Message is what was written, byte for byte */
static void equal_etn_iiv_message(const EtnIivMessage *read, const EtnIivMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->hours[i] == written->hours[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->previous_days_iv[i] == written->previous_days_iv[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->during_market_hours_final_iv[i] == written->during_market_hours_final_iv[i]); }
  for (size_t i = 0; i < 28; i++) { assert(read->filler_28[i] == written->filler_28[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Etn Iiv Message: written and read back, then read and written back */
static void check_etn_iiv_message(void) {
  EtnIivMessage sent;
  EtnIivMessage got;
  uint8_t wire[65];
  uint8_t again[65];

  any_etn_iiv_message(&sent);
  assert(encode_etn_iiv_message(&sent, wire, 0) == 65);
  lies_etn_iiv_message(&sent, wire, 0);
  assert(decode_etn_iiv_message(&got, wire, 0) == 65);
  equal_etn_iiv_message(&got, &sent);

  for (size_t i = 0; i < 65; i++) { wire[i] = arbitrary(); }
  assert(decode_etn_iiv_message(&got, wire, 0) == 65);
  assert(encode_etn_iiv_message(&got, again, 0) == 65);
  for (size_t i = 0; i < 65; i++) { assert(again[i] == wire[i]); }
}

/* ---- Etn Disparate Ratio Message: 95 bytes ----------------------------------- */

/* ETN signed disparate ratio per ETN. */
typedef struct {
  uint8_t isin[12];              /* bytes 0 to 11 */
  uint8_t seq_number[8];         /* bytes 12 to 19 */
  uint8_t date[8];               /* bytes 20 to 27 */
  uint8_t disparate_ratio_sign;  /* byte 28 */
  uint8_t disparate_ratio[9];    /* bytes 29 to 37 */
  uint8_t filler_56[56];         /* bytes 38 to 93 */
  uint8_t end_keyword;           /* byte 94 */
} EtnDisparateRatioMessage;

/* any Etn Disparate Ratio Message at all: every byte one the checker chooses */
static void any_etn_disparate_ratio_message(EtnDisparateRatioMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->date[i] = arbitrary(); }
  record->disparate_ratio_sign = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->disparate_ratio[i] = arbitrary(); }
  for (size_t i = 0; i < 56; i++) { record->filler_56[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Etn Disparate Ratio Message to the wire: 95 bytes from at, returning where the next byte goes */
static size_t encode_etn_disparate_ratio_message(const EtnDisparateRatioMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->seq_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->date[i]; }
  wire[at++] = record->disparate_ratio_sign;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->disparate_ratio[i]; }
  for (size_t i = 0; i < 56; i++) { wire[at++] = record->filler_56[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Etn Disparate Ratio Message off the wire: 95 bytes from at, returning where the next byte lies */
static size_t decode_etn_disparate_ratio_message(EtnDisparateRatioMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->date[i] = wire[at++]; }
  record->disparate_ratio_sign = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->disparate_ratio[i] = wire[at++]; }
  for (size_t i = 0; i < 56; i++) { record->filler_56[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Etn Disparate Ratio Message lies on the wire at its own offset */
static void lies_etn_disparate_ratio_message(const EtnDisparateRatioMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->date[i]); }
  assert(wire[at + 28] == record->disparate_ratio_sign);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 29 + i] == record->disparate_ratio[i]); }
  for (size_t i = 0; i < 56; i++) { assert(wire[at + 38 + i] == record->filler_56[i]); }
  assert(wire[at + 94] == record->end_keyword);
}

/* what was read of Etn Disparate Ratio Message is what was written, byte for byte */
static void equal_etn_disparate_ratio_message(const EtnDisparateRatioMessage *read, const EtnDisparateRatioMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->seq_number[i] == written->seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->date[i] == written->date[i]); }
  assert(read->disparate_ratio_sign == written->disparate_ratio_sign);
  for (size_t i = 0; i < 9; i++) { assert(read->disparate_ratio[i] == written->disparate_ratio[i]); }
  for (size_t i = 0; i < 56; i++) { assert(read->filler_56[i] == written->filler_56[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Etn Disparate Ratio Message: written and read back, then read and written back */
static void check_etn_disparate_ratio_message(void) {
  EtnDisparateRatioMessage sent;
  EtnDisparateRatioMessage got;
  uint8_t wire[95];
  uint8_t again[95];

  any_etn_disparate_ratio_message(&sent);
  assert(encode_etn_disparate_ratio_message(&sent, wire, 0) == 95);
  lies_etn_disparate_ratio_message(&sent, wire, 0);
  assert(decode_etn_disparate_ratio_message(&got, wire, 0) == 95);
  equal_etn_disparate_ratio_message(&got, &sent);

  for (size_t i = 0; i < 95; i++) { wire[i] = arbitrary(); }
  assert(decode_etn_disparate_ratio_message(&got, wire, 0) == 95);
  assert(encode_etn_disparate_ratio_message(&got, again, 0) == 95);
  for (size_t i = 0; i < 95; i++) { assert(again[i] == wire[i]); }
}

/* ---- Etn Transfer Agent Batch Message: 125 bytes ----------------------------- */

/* ETN transfer agent batch data. */
typedef struct {
  uint8_t isin[12];                                              /* bytes 0 to 11 */
  uint8_t seq_number[8];                                         /* bytes 12 to 19 */
  uint8_t final_index_value[9];                                  /* bytes 20 to 28 */
  uint8_t index_value_in_sum_of_money[15];                       /* bytes 29 to 43 */
  uint8_t previous_days_taxable_basic_price[9];                  /* bytes 44 to 52 */
  uint8_t previous_days_taxable_basic_price_before_dividend[9];  /* bytes 53 to 61 */
  uint8_t previous_days_cash_dividend_price[12];                 /* bytes 62 to 73 */
  uint8_t a_day_before_previous_days_taxable_basic_price[9];     /* bytes 74 to 82 */
  uint8_t volatility_futures_type[2];                            /* bytes 83 to 84 */
  uint8_t minimum_quantity_of_call[10];                          /* bytes 85 to 94 */
  uint8_t interest_rate_of_call[10];                             /* bytes 95 to 104 */
  uint8_t expenses[9];                                           /* bytes 105 to 113 */
  uint8_t filler_10[10];                                         /* bytes 114 to 123 */
  uint8_t end_keyword;                                           /* byte 124 */
} EtnTransferAgentBatchMessage;

/* any Etn Transfer Agent Batch Message at all: every byte one the checker chooses */
static void any_etn_transfer_agent_batch_message(EtnTransferAgentBatchMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->final_index_value[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->index_value_in_sum_of_money[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->previous_days_taxable_basic_price[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->previous_days_taxable_basic_price_before_dividend[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->previous_days_cash_dividend_price[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->a_day_before_previous_days_taxable_basic_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->volatility_futures_type[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->minimum_quantity_of_call[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->interest_rate_of_call[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->expenses[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->filler_10[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Etn Transfer Agent Batch Message to the wire: 125 bytes from at, returning where the next byte goes */
static size_t encode_etn_transfer_agent_batch_message(const EtnTransferAgentBatchMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->seq_number[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->final_index_value[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->index_value_in_sum_of_money[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->previous_days_taxable_basic_price[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->previous_days_taxable_basic_price_before_dividend[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->previous_days_cash_dividend_price[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->a_day_before_previous_days_taxable_basic_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->volatility_futures_type[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->minimum_quantity_of_call[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->interest_rate_of_call[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->expenses[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->filler_10[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Etn Transfer Agent Batch Message off the wire: 125 bytes from at, returning where the next byte lies */
static size_t decode_etn_transfer_agent_batch_message(EtnTransferAgentBatchMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->final_index_value[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->index_value_in_sum_of_money[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->previous_days_taxable_basic_price[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->previous_days_taxable_basic_price_before_dividend[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->previous_days_cash_dividend_price[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->a_day_before_previous_days_taxable_basic_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->volatility_futures_type[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->minimum_quantity_of_call[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->interest_rate_of_call[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->expenses[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->filler_10[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Etn Transfer Agent Batch Message lies on the wire at its own offset */
static void lies_etn_transfer_agent_batch_message(const EtnTransferAgentBatchMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->seq_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 20 + i] == record->final_index_value[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 29 + i] == record->index_value_in_sum_of_money[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 44 + i] == record->previous_days_taxable_basic_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 53 + i] == record->previous_days_taxable_basic_price_before_dividend[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 62 + i] == record->previous_days_cash_dividend_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 74 + i] == record->a_day_before_previous_days_taxable_basic_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 83 + i] == record->volatility_futures_type[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 85 + i] == record->minimum_quantity_of_call[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 95 + i] == record->interest_rate_of_call[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 105 + i] == record->expenses[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 114 + i] == record->filler_10[i]); }
  assert(wire[at + 124] == record->end_keyword);
}

/* what was read of Etn Transfer Agent Batch Message is what was written, byte for byte */
static void equal_etn_transfer_agent_batch_message(const EtnTransferAgentBatchMessage *read, const EtnTransferAgentBatchMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->seq_number[i] == written->seq_number[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->final_index_value[i] == written->final_index_value[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->index_value_in_sum_of_money[i] == written->index_value_in_sum_of_money[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->previous_days_taxable_basic_price[i] == written->previous_days_taxable_basic_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->previous_days_taxable_basic_price_before_dividend[i] == written->previous_days_taxable_basic_price_before_dividend[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->previous_days_cash_dividend_price[i] == written->previous_days_cash_dividend_price[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->a_day_before_previous_days_taxable_basic_price[i] == written->a_day_before_previous_days_taxable_basic_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->volatility_futures_type[i] == written->volatility_futures_type[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->minimum_quantity_of_call[i] == written->minimum_quantity_of_call[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->interest_rate_of_call[i] == written->interest_rate_of_call[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->expenses[i] == written->expenses[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->filler_10[i] == written->filler_10[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Etn Transfer Agent Batch Message: written and read back, then read and written back */
static void check_etn_transfer_agent_batch_message(void) {
  EtnTransferAgentBatchMessage sent;
  EtnTransferAgentBatchMessage got;
  uint8_t wire[125];
  uint8_t again[125];

  any_etn_transfer_agent_batch_message(&sent);
  assert(encode_etn_transfer_agent_batch_message(&sent, wire, 0) == 125);
  lies_etn_transfer_agent_batch_message(&sent, wire, 0);
  assert(decode_etn_transfer_agent_batch_message(&got, wire, 0) == 125);
  equal_etn_transfer_agent_batch_message(&got, &sent);

  for (size_t i = 0; i < 125; i++) { wire[i] = arbitrary(); }
  assert(decode_etn_transfer_agent_batch_message(&got, wire, 0) == 125);
  assert(encode_etn_transfer_agent_batch_message(&got, again, 0) == 125);
  for (size_t i = 0; i < 125; i++) { assert(again[i] == wire[i]); }
}

/* ---- Etn Index Constituents Message: 195 bytes ------------------------------- */

/* ETN index composition constituents. */
typedef struct {
  uint8_t isin[12];                                            /* bytes 0 to 11 */
  uint8_t data_seq_number[8];                                  /* bytes 12 to 19 */
  uint8_t date[8];                                             /* bytes 20 to 27 */
  uint8_t office_consignment_companys_registration_number[3];  /* bytes 28 to 30 */
  uint8_t number_of_composition_constituents[4];               /* bytes 31 to 34 */
  uint8_t composition_constituents_code[12];                   /* bytes 35 to 46 */
  uint8_t name_of_composition_constituents[80];                /* bytes 47 to 126 */
  uint8_t composition_rate[7];                                 /* bytes 127 to 133 */
  uint8_t filler_60[60];                                       /* bytes 134 to 193 */
  uint8_t end_keyword;                                         /* byte 194 */
} EtnIndexConstituentsMessage;

/* any Etn Index Constituents Message at all: every byte one the checker chooses */
static void any_etn_index_constituents_message(EtnIndexConstituentsMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->date[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->office_consignment_companys_registration_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->number_of_composition_constituents[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->composition_constituents_code[i] = arbitrary(); }
  for (size_t i = 0; i < 80; i++) { record->name_of_composition_constituents[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->composition_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 60; i++) { record->filler_60[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Etn Index Constituents Message to the wire: 195 bytes from at, returning where the next byte goes */
static size_t encode_etn_index_constituents_message(const EtnIndexConstituentsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->data_seq_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->date[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->office_consignment_companys_registration_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->number_of_composition_constituents[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->composition_constituents_code[i]; }
  for (size_t i = 0; i < 80; i++) { wire[at++] = record->name_of_composition_constituents[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->composition_rate[i]; }
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->filler_60[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Etn Index Constituents Message off the wire: 195 bytes from at, returning where the next byte lies */
static size_t decode_etn_index_constituents_message(EtnIndexConstituentsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->data_seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->date[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->office_consignment_companys_registration_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->number_of_composition_constituents[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->composition_constituents_code[i] = wire[at++]; }
  for (size_t i = 0; i < 80; i++) { record->name_of_composition_constituents[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->composition_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 60; i++) { record->filler_60[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Etn Index Constituents Message lies on the wire at its own offset */
static void lies_etn_index_constituents_message(const EtnIndexConstituentsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->data_seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 28 + i] == record->office_consignment_companys_registration_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->number_of_composition_constituents[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 35 + i] == record->composition_constituents_code[i]); }
  for (size_t i = 0; i < 80; i++) { assert(wire[at + 47 + i] == record->name_of_composition_constituents[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 127 + i] == record->composition_rate[i]); }
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 134 + i] == record->filler_60[i]); }
  assert(wire[at + 194] == record->end_keyword);
}

/* what was read of Etn Index Constituents Message is what was written, byte for byte */
static void equal_etn_index_constituents_message(const EtnIndexConstituentsMessage *read, const EtnIndexConstituentsMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->data_seq_number[i] == written->data_seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->date[i] == written->date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->office_consignment_companys_registration_number[i] == written->office_consignment_companys_registration_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->number_of_composition_constituents[i] == written->number_of_composition_constituents[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->composition_constituents_code[i] == written->composition_constituents_code[i]); }
  for (size_t i = 0; i < 80; i++) { assert(read->name_of_composition_constituents[i] == written->name_of_composition_constituents[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->composition_rate[i] == written->composition_rate[i]); }
  for (size_t i = 0; i < 60; i++) { assert(read->filler_60[i] == written->filler_60[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Etn Index Constituents Message: written and read back, then read and written back */
static void check_etn_index_constituents_message(void) {
  EtnIndexConstituentsMessage sent;
  EtnIndexConstituentsMessage got;
  uint8_t wire[195];
  uint8_t again[195];

  any_etn_index_constituents_message(&sent);
  assert(encode_etn_index_constituents_message(&sent, wire, 0) == 195);
  lies_etn_index_constituents_message(&sent, wire, 0);
  assert(decode_etn_index_constituents_message(&got, wire, 0) == 195);
  equal_etn_index_constituents_message(&got, &sent);

  for (size_t i = 0; i < 195; i++) { wire[i] = arbitrary(); }
  assert(decode_etn_index_constituents_message(&got, wire, 0) == 195);
  assert(encode_etn_index_constituents_message(&got, again, 0) == 195);
  for (size_t i = 0; i < 195; i++) { assert(again[i] == wire[i]); }
}

/* ---- Loan Transaction Available Quantity Message: 45 bytes ------------------- */

/* Loan transaction available quantity public disclosure. Reports the available stock lending quantity for one issue (ISIN) in shares. */
typedef struct {
  uint8_t issue_code[12];                  /* bytes 0 to 11 */
  uint8_t business_code[3];                /* bytes 12 to 14 */
  uint8_t available_lending_quantity[10];  /* bytes 15 to 24 */
  uint8_t filler_19[19];                   /* bytes 25 to 43 */
  uint8_t end_keyword;                     /* byte 44 */
} LoanTransactionAvailableQuantityMessage;

/* any Loan Transaction Available Quantity Message at all: every byte one the checker chooses */
static void any_loan_transaction_available_quantity_message(LoanTransactionAvailableQuantityMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->issue_code[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->business_code[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->available_lending_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 19; i++) { record->filler_19[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Loan Transaction Available Quantity Message to the wire: 45 bytes from at, returning where the next byte goes */
static size_t encode_loan_transaction_available_quantity_message(const LoanTransactionAvailableQuantityMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->issue_code[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->business_code[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->available_lending_quantity[i]; }
  for (size_t i = 0; i < 19; i++) { wire[at++] = record->filler_19[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Loan Transaction Available Quantity Message off the wire: 45 bytes from at, returning where the next byte lies */
static size_t decode_loan_transaction_available_quantity_message(LoanTransactionAvailableQuantityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->issue_code[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->business_code[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->available_lending_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 19; i++) { record->filler_19[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Loan Transaction Available Quantity Message lies on the wire at its own offset */
static void lies_loan_transaction_available_quantity_message(const LoanTransactionAvailableQuantityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->issue_code[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 12 + i] == record->business_code[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 15 + i] == record->available_lending_quantity[i]); }
  for (size_t i = 0; i < 19; i++) { assert(wire[at + 25 + i] == record->filler_19[i]); }
  assert(wire[at + 44] == record->end_keyword);
}

/* what was read of Loan Transaction Available Quantity Message is what was written, byte for byte */
static void equal_loan_transaction_available_quantity_message(const LoanTransactionAvailableQuantityMessage *read, const LoanTransactionAvailableQuantityMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->issue_code[i] == written->issue_code[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->business_code[i] == written->business_code[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->available_lending_quantity[i] == written->available_lending_quantity[i]); }
  for (size_t i = 0; i < 19; i++) { assert(read->filler_19[i] == written->filler_19[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Loan Transaction Available Quantity Message: written and read back, then read and written back */
static void check_loan_transaction_available_quantity_message(void) {
  LoanTransactionAvailableQuantityMessage sent;
  LoanTransactionAvailableQuantityMessage got;
  uint8_t wire[45];
  uint8_t again[45];

  any_loan_transaction_available_quantity_message(&sent);
  assert(encode_loan_transaction_available_quantity_message(&sent, wire, 0) == 45);
  lies_loan_transaction_available_quantity_message(&sent, wire, 0);
  assert(decode_loan_transaction_available_quantity_message(&got, wire, 0) == 45);
  equal_loan_transaction_available_quantity_message(&got, &sent);

  for (size_t i = 0; i < 45; i++) { wire[i] = arbitrary(); }
  assert(decode_loan_transaction_available_quantity_message(&got, wire, 0) == 45);
  assert(encode_loan_transaction_available_quantity_message(&got, again, 0) == 45);
  for (size_t i = 0; i < 45; i++) { assert(again[i] == wire[i]); }
}

/* ---- Foreigner Investment Information Message: 75 bytes ---------------------- */

/* Foreigner investment information for each issue, confirmed data. KOSPI. */
typedef struct {
  uint8_t isin[12];                          /* bytes 0 to 11 */
  uint8_t seq_number[8];                     /* bytes 12 to 19 */
  uint8_t trading_date[8];                   /* bytes 20 to 27 */
  uint8_t issue_limit_ratio[5];              /* bytes 28 to 32 */
  uint8_t individual_limit_ratio[5];         /* bytes 33 to 37 */
  uint8_t number_of_listed_stock[15];        /* bytes 38 to 52 */
  uint8_t available_quantity_for_order[15];  /* bytes 53 to 67 */
  uint8_t limit_exhaustion_type;             /* byte 68 */
  uint8_t filler_5[5];                       /* bytes 69 to 73 */
  uint8_t end_keyword;                       /* byte 74 */
} ForeignerInvestmentInformationMessage;

/* any Foreigner Investment Information Message at all: every byte one the checker chooses */
static void any_foreigner_investment_information_message(ForeignerInvestmentInformationMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->issue_limit_ratio[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->individual_limit_ratio[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->number_of_listed_stock[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->available_quantity_for_order[i] = arbitrary(); }
  record->limit_exhaustion_type = arbitrary();
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Foreigner Investment Information Message to the wire: 75 bytes from at, returning where the next byte goes */
static size_t encode_foreigner_investment_information_message(const ForeignerInvestmentInformationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->seq_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->issue_limit_ratio[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->individual_limit_ratio[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->number_of_listed_stock[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->available_quantity_for_order[i]; }
  wire[at++] = record->limit_exhaustion_type;
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->filler_5[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Foreigner Investment Information Message off the wire: 75 bytes from at, returning where the next byte lies */
static size_t decode_foreigner_investment_information_message(ForeignerInvestmentInformationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->seq_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->issue_limit_ratio[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->individual_limit_ratio[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->number_of_listed_stock[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->available_quantity_for_order[i] = wire[at++]; }
  record->limit_exhaustion_type = wire[at++];
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Foreigner Investment Information Message lies on the wire at its own offset */
static void lies_foreigner_investment_information_message(const ForeignerInvestmentInformationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 28 + i] == record->issue_limit_ratio[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 33 + i] == record->individual_limit_ratio[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 38 + i] == record->number_of_listed_stock[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 53 + i] == record->available_quantity_for_order[i]); }
  assert(wire[at + 68] == record->limit_exhaustion_type);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 69 + i] == record->filler_5[i]); }
  assert(wire[at + 74] == record->end_keyword);
}

/* what was read of Foreigner Investment Information Message is what was written, byte for byte */
static void equal_foreigner_investment_information_message(const ForeignerInvestmentInformationMessage *read, const ForeignerInvestmentInformationMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->seq_number[i] == written->seq_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->issue_limit_ratio[i] == written->issue_limit_ratio[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->individual_limit_ratio[i] == written->individual_limit_ratio[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->number_of_listed_stock[i] == written->number_of_listed_stock[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->available_quantity_for_order[i] == written->available_quantity_for_order[i]); }
  assert(read->limit_exhaustion_type == written->limit_exhaustion_type);
  for (size_t i = 0; i < 5; i++) { assert(read->filler_5[i] == written->filler_5[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Foreigner Investment Information Message: written and read back, then read and written back */
static void check_foreigner_investment_information_message(void) {
  ForeignerInvestmentInformationMessage sent;
  ForeignerInvestmentInformationMessage got;
  uint8_t wire[75];
  uint8_t again[75];

  any_foreigner_investment_information_message(&sent);
  assert(encode_foreigner_investment_information_message(&sent, wire, 0) == 75);
  lies_foreigner_investment_information_message(&sent, wire, 0);
  assert(decode_foreigner_investment_information_message(&got, wire, 0) == 75);
  equal_foreigner_investment_information_message(&got, &sent);

  for (size_t i = 0; i < 75; i++) { wire[i] = arbitrary(); }
  assert(decode_foreigner_investment_information_message(&got, wire, 0) == 75);
  assert(encode_foreigner_investment_information_message(&got, again, 0) == 75);
  for (size_t i = 0; i < 75; i++) { assert(again[i] == wire[i]); }
}

/* ---- Foreigner Available Quantity Message: 35 bytes -------------------------- */

/* Foreigner available quantity for order. KOSPI. */
typedef struct {
  uint8_t isin[12];                         /* bytes 0 to 11 */
  uint8_t available_order_quantity[15];     /* bytes 12 to 26 */
  uint8_t available_quantity_data_type[2];  /* bytes 27 to 28 */
  uint8_t filler_5[5];                      /* bytes 29 to 33 */
  uint8_t end_keyword;                      /* byte 34 */
} ForeignerAvailableQuantityMessage;

/* any Foreigner Available Quantity Message at all: every byte one the checker chooses */
static void any_foreigner_available_quantity_message(ForeignerAvailableQuantityMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->available_order_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->available_quantity_data_type[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Foreigner Available Quantity Message to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_foreigner_available_quantity_message(const ForeignerAvailableQuantityMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->available_order_quantity[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->available_quantity_data_type[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->filler_5[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Foreigner Available Quantity Message off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_foreigner_available_quantity_message(ForeignerAvailableQuantityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->available_order_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->available_quantity_data_type[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->filler_5[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Foreigner Available Quantity Message lies on the wire at its own offset */
static void lies_foreigner_available_quantity_message(const ForeignerAvailableQuantityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 12 + i] == record->available_order_quantity[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 27 + i] == record->available_quantity_data_type[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 29 + i] == record->filler_5[i]); }
  assert(wire[at + 34] == record->end_keyword);
}

/* what was read of Foreigner Available Quantity Message is what was written, byte for byte */
static void equal_foreigner_available_quantity_message(const ForeignerAvailableQuantityMessage *read, const ForeignerAvailableQuantityMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->available_order_quantity[i] == written->available_order_quantity[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->available_quantity_data_type[i] == written->available_quantity_data_type[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->filler_5[i] == written->filler_5[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Foreigner Available Quantity Message: written and read back, then read and written back */
static void check_foreigner_available_quantity_message(void) {
  ForeignerAvailableQuantityMessage sent;
  ForeignerAvailableQuantityMessage got;
  uint8_t wire[35];
  uint8_t again[35];

  any_foreigner_available_quantity_message(&sent);
  assert(encode_foreigner_available_quantity_message(&sent, wire, 0) == 35);
  lies_foreigner_available_quantity_message(&sent, wire, 0);
  assert(decode_foreigner_available_quantity_message(&got, wire, 0) == 35);
  equal_foreigner_available_quantity_message(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_foreigner_available_quantity_message(&got, wire, 0) == 35);
  assert(encode_foreigner_available_quantity_message(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- Foreigner Preliminary Order Message: 35 bytes --------------------------- */

/* Foreigner preliminary order designation or lift. KOSPI. */
typedef struct {
  uint8_t isin[12];                           /* bytes 0 to 11 */
  uint8_t preliminary_order_data_type[2];     /* bytes 12 to 13 */
  uint8_t preliminary_order_process_type;     /* byte 14 */
  uint8_t preliminary_order_date[8];          /* bytes 15 to 22 */
  uint8_t preliminary_order_opening_time[4];  /* bytes 23 to 26 */
  uint8_t preliminary_order_closing_time[4];  /* bytes 27 to 30 */
  uint8_t filler_3[3];                        /* bytes 31 to 33 */
  uint8_t end_keyword;                        /* byte 34 */
} ForeignerPreliminaryOrderMessage;

/* any Foreigner Preliminary Order Message at all: every byte one the checker chooses */
static void any_foreigner_preliminary_order_message(ForeignerPreliminaryOrderMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->preliminary_order_data_type[i] = arbitrary(); }
  record->preliminary_order_process_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->preliminary_order_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->preliminary_order_opening_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->preliminary_order_closing_time[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Foreigner Preliminary Order Message to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_foreigner_preliminary_order_message(const ForeignerPreliminaryOrderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->preliminary_order_data_type[i]; }
  wire[at++] = record->preliminary_order_process_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->preliminary_order_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->preliminary_order_opening_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->preliminary_order_closing_time[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->filler_3[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Foreigner Preliminary Order Message off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_foreigner_preliminary_order_message(ForeignerPreliminaryOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->preliminary_order_data_type[i] = wire[at++]; }
  record->preliminary_order_process_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->preliminary_order_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->preliminary_order_opening_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->preliminary_order_closing_time[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->filler_3[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Foreigner Preliminary Order Message lies on the wire at its own offset */
static void lies_foreigner_preliminary_order_message(const ForeignerPreliminaryOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->preliminary_order_data_type[i]); }
  assert(wire[at + 14] == record->preliminary_order_process_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 15 + i] == record->preliminary_order_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->preliminary_order_opening_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 27 + i] == record->preliminary_order_closing_time[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 31 + i] == record->filler_3[i]); }
  assert(wire[at + 34] == record->end_keyword);
}

/* what was read of Foreigner Preliminary Order Message is what was written, byte for byte */
static void equal_foreigner_preliminary_order_message(const ForeignerPreliminaryOrderMessage *read, const ForeignerPreliminaryOrderMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->preliminary_order_data_type[i] == written->preliminary_order_data_type[i]); }
  assert(read->preliminary_order_process_type == written->preliminary_order_process_type);
  for (size_t i = 0; i < 8; i++) { assert(read->preliminary_order_date[i] == written->preliminary_order_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->preliminary_order_opening_time[i] == written->preliminary_order_opening_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->preliminary_order_closing_time[i] == written->preliminary_order_closing_time[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->filler_3[i] == written->filler_3[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Foreigner Preliminary Order Message: written and read back, then read and written back */
static void check_foreigner_preliminary_order_message(void) {
  ForeignerPreliminaryOrderMessage sent;
  ForeignerPreliminaryOrderMessage got;
  uint8_t wire[35];
  uint8_t again[35];

  any_foreigner_preliminary_order_message(&sent);
  assert(encode_foreigner_preliminary_order_message(&sent, wire, 0) == 35);
  lies_foreigner_preliminary_order_message(&sent, wire, 0);
  assert(decode_foreigner_preliminary_order_message(&got, wire, 0) == 35);
  equal_foreigner_preliminary_order_message(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_foreigner_preliminary_order_message(&got, wire, 0) == 35);
  assert(encode_foreigner_preliminary_order_message(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- Foreigner Confirmed Data Retransmission Message: 55 bytes --------------- */

/* Foreigner confirmed data retransmission. KOSPI. */
typedef struct {
  uint8_t isin[12];                             /* bytes 0 to 11 */
  uint8_t issue_limit_ratio[5];                 /* bytes 12 to 16 */
  uint8_t individual_limit_ratio[5];            /* bytes 17 to 21 */
  uint8_t number_of_listed_stock[15];           /* bytes 22 to 36 */
  uint8_t available_quantity_for_order[15];     /* bytes 37 to 51 */
  uint8_t retransmitted_limit_exhaustion_type;  /* byte 52 */
  uint8_t filler_1;                             /* byte 53 */
  uint8_t end_keyword;                          /* byte 54 */
} ForeignerConfirmedDataRetransmissionMessage;

/* any Foreigner Confirmed Data Retransmission Message at all: every byte one the checker chooses */
static void any_foreigner_confirmed_data_retransmission_message(ForeignerConfirmedDataRetransmissionMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->issue_limit_ratio[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->individual_limit_ratio[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->number_of_listed_stock[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->available_quantity_for_order[i] = arbitrary(); }
  record->retransmitted_limit_exhaustion_type = arbitrary();
  record->filler_1 = arbitrary();
  record->end_keyword = arbitrary();
}

/* Foreigner Confirmed Data Retransmission Message to the wire: 55 bytes from at, returning where the next byte goes */
static size_t encode_foreigner_confirmed_data_retransmission_message(const ForeignerConfirmedDataRetransmissionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->issue_limit_ratio[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->individual_limit_ratio[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->number_of_listed_stock[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->available_quantity_for_order[i]; }
  wire[at++] = record->retransmitted_limit_exhaustion_type;
  wire[at++] = record->filler_1;
  wire[at++] = record->end_keyword;

  return at;
}

/* Foreigner Confirmed Data Retransmission Message off the wire: 55 bytes from at, returning where the next byte lies */
static size_t decode_foreigner_confirmed_data_retransmission_message(ForeignerConfirmedDataRetransmissionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->issue_limit_ratio[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->individual_limit_ratio[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->number_of_listed_stock[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->available_quantity_for_order[i] = wire[at++]; }
  record->retransmitted_limit_exhaustion_type = wire[at++];
  record->filler_1 = wire[at++];
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Foreigner Confirmed Data Retransmission Message lies on the wire at its own offset */
static void lies_foreigner_confirmed_data_retransmission_message(const ForeignerConfirmedDataRetransmissionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 12 + i] == record->issue_limit_ratio[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 17 + i] == record->individual_limit_ratio[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 22 + i] == record->number_of_listed_stock[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 37 + i] == record->available_quantity_for_order[i]); }
  assert(wire[at + 52] == record->retransmitted_limit_exhaustion_type);
  assert(wire[at + 53] == record->filler_1);
  assert(wire[at + 54] == record->end_keyword);
}

/* what was read of Foreigner Confirmed Data Retransmission Message is what was written, byte for byte */
static void equal_foreigner_confirmed_data_retransmission_message(const ForeignerConfirmedDataRetransmissionMessage *read, const ForeignerConfirmedDataRetransmissionMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->issue_limit_ratio[i] == written->issue_limit_ratio[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->individual_limit_ratio[i] == written->individual_limit_ratio[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->number_of_listed_stock[i] == written->number_of_listed_stock[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->available_quantity_for_order[i] == written->available_quantity_for_order[i]); }
  assert(read->retransmitted_limit_exhaustion_type == written->retransmitted_limit_exhaustion_type);
  assert(read->filler_1 == written->filler_1);
  assert(read->end_keyword == written->end_keyword);
}

/* Foreigner Confirmed Data Retransmission Message: written and read back, then read and written back */
static void check_foreigner_confirmed_data_retransmission_message(void) {
  ForeignerConfirmedDataRetransmissionMessage sent;
  ForeignerConfirmedDataRetransmissionMessage got;
  uint8_t wire[55];
  uint8_t again[55];

  any_foreigner_confirmed_data_retransmission_message(&sent);
  assert(encode_foreigner_confirmed_data_retransmission_message(&sent, wire, 0) == 55);
  lies_foreigner_confirmed_data_retransmission_message(&sent, wire, 0);
  assert(decode_foreigner_confirmed_data_retransmission_message(&got, wire, 0) == 55);
  equal_foreigner_confirmed_data_retransmission_message(&got, &sent);

  for (size_t i = 0; i < 55; i++) { wire[i] = arbitrary(); }
  assert(decode_foreigner_confirmed_data_retransmission_message(&got, wire, 0) == 55);
  assert(encode_foreigner_confirmed_data_retransmission_message(&got, again, 0) == 55);
  for (size_t i = 0; i < 55; i++) { assert(again[i] == wire[i]); }
}

/* ---- Foreigner Limit Reduction Message: 45 bytes ----------------------------- */

/* Foreigner limit reduction trading. KOSPI. */
typedef struct {
  uint8_t isin[12];                     /* bytes 0 to 11 */
  uint8_t issue;                        /* byte 12 */
  uint8_t limit_reduction_quantity[9];  /* bytes 13 to 21 */
  uint8_t limit_reduction_price[7];     /* bytes 22 to 28 */
  uint8_t operation_time[8];            /* bytes 29 to 36 */
  uint8_t filler_7[7];                  /* bytes 37 to 43 */
  uint8_t end_keyword;                  /* byte 44 */
} ForeignerLimitReductionMessage;

/* any Foreigner Limit Reduction Message at all: every byte one the checker chooses */
static void any_foreigner_limit_reduction_message(ForeignerLimitReductionMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  record->issue = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->limit_reduction_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->limit_reduction_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->operation_time[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->filler_7[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Foreigner Limit Reduction Message to the wire: 45 bytes from at, returning where the next byte goes */
static size_t encode_foreigner_limit_reduction_message(const ForeignerLimitReductionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  wire[at++] = record->issue;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->limit_reduction_quantity[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->limit_reduction_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->operation_time[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->filler_7[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Foreigner Limit Reduction Message off the wire: 45 bytes from at, returning where the next byte lies */
static size_t decode_foreigner_limit_reduction_message(ForeignerLimitReductionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  record->issue = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->limit_reduction_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->limit_reduction_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->operation_time[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->filler_7[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Foreigner Limit Reduction Message lies on the wire at its own offset */
static void lies_foreigner_limit_reduction_message(const ForeignerLimitReductionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->isin[i]); }
  assert(wire[at + 12] == record->issue);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 13 + i] == record->limit_reduction_quantity[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 22 + i] == record->limit_reduction_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->operation_time[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 37 + i] == record->filler_7[i]); }
  assert(wire[at + 44] == record->end_keyword);
}

/* what was read of Foreigner Limit Reduction Message is what was written, byte for byte */
static void equal_foreigner_limit_reduction_message(const ForeignerLimitReductionMessage *read, const ForeignerLimitReductionMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  assert(read->issue == written->issue);
  for (size_t i = 0; i < 9; i++) { assert(read->limit_reduction_quantity[i] == written->limit_reduction_quantity[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->limit_reduction_price[i] == written->limit_reduction_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->operation_time[i] == written->operation_time[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->filler_7[i] == written->filler_7[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Foreigner Limit Reduction Message: written and read back, then read and written back */
static void check_foreigner_limit_reduction_message(void) {
  ForeignerLimitReductionMessage sent;
  ForeignerLimitReductionMessage got;
  uint8_t wire[45];
  uint8_t again[45];

  any_foreigner_limit_reduction_message(&sent);
  assert(encode_foreigner_limit_reduction_message(&sent, wire, 0) == 45);
  lies_foreigner_limit_reduction_message(&sent, wire, 0);
  assert(decode_foreigner_limit_reduction_message(&got, wire, 0) == 45);
  equal_foreigner_limit_reduction_message(&got, &sent);

  for (size_t i = 0; i < 45; i++) { wire[i] = arbitrary(); }
  assert(decode_foreigner_limit_reduction_message(&got, wire, 0) == 45);
  assert(encode_foreigner_limit_reduction_message(&got, again, 0) == 45);
  for (size_t i = 0; i < 45; i++) { assert(again[i] == wire[i]); }
}

/* ---- Foreigner Trading Settlement Message: 95 bytes -------------------------- */

/* Foreigner trading and settlement situation. KOSPI. */
typedef struct {
  uint8_t seq_number_text[8];       /* bytes 0 to 7 */
  uint8_t trading_settlement_type;  /* byte 8 */
  uint8_t total_bid_quantity[12];   /* bytes 9 to 20 */
  uint8_t total_bid_amount[15];     /* bytes 21 to 35 */
  uint8_t total_ask_quantity[12];   /* bytes 36 to 47 */
  uint8_t total_ask_amount[15];     /* bytes 48 to 62 */
  uint8_t net_bid_quantity_sign;    /* byte 63 */
  uint8_t net_bid_quantity[12];     /* bytes 64 to 75 */
  uint8_t net_bid_amount_sign;      /* byte 76 */
  uint8_t net_bid_amount[15];       /* bytes 77 to 91 */
  uint8_t filler_2[2];              /* bytes 92 to 93 */
  uint8_t end_keyword;              /* byte 94 */
} ForeignerTradingSettlementMessage;

/* any Foreigner Trading Settlement Message at all: every byte one the checker chooses */
static void any_foreigner_trading_settlement_message(ForeignerTradingSettlementMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->seq_number_text[i] = arbitrary(); }
  record->trading_settlement_type = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->total_bid_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->total_bid_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->total_ask_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->total_ask_amount[i] = arbitrary(); }
  record->net_bid_quantity_sign = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->net_bid_quantity[i] = arbitrary(); }
  record->net_bid_amount_sign = arbitrary();
  for (size_t i = 0; i < 15; i++) { record->net_bid_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Foreigner Trading Settlement Message to the wire: 95 bytes from at, returning where the next byte goes */
static size_t encode_foreigner_trading_settlement_message(const ForeignerTradingSettlementMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->seq_number_text[i]; }
  wire[at++] = record->trading_settlement_type;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->total_bid_quantity[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->total_bid_amount[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->total_ask_quantity[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->total_ask_amount[i]; }
  wire[at++] = record->net_bid_quantity_sign;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->net_bid_quantity[i]; }
  wire[at++] = record->net_bid_amount_sign;
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->net_bid_amount[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->filler_2[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Foreigner Trading Settlement Message off the wire: 95 bytes from at, returning where the next byte lies */
static size_t decode_foreigner_trading_settlement_message(ForeignerTradingSettlementMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->seq_number_text[i] = wire[at++]; }
  record->trading_settlement_type = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->total_bid_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->total_bid_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->total_ask_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->total_ask_amount[i] = wire[at++]; }
  record->net_bid_quantity_sign = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->net_bid_quantity[i] = wire[at++]; }
  record->net_bid_amount_sign = wire[at++];
  for (size_t i = 0; i < 15; i++) { record->net_bid_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->filler_2[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Foreigner Trading Settlement Message lies on the wire at its own offset */
static void lies_foreigner_trading_settlement_message(const ForeignerTradingSettlementMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->seq_number_text[i]); }
  assert(wire[at + 8] == record->trading_settlement_type);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 9 + i] == record->total_bid_quantity[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 21 + i] == record->total_bid_amount[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 36 + i] == record->total_ask_quantity[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 48 + i] == record->total_ask_amount[i]); }
  assert(wire[at + 63] == record->net_bid_quantity_sign);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 64 + i] == record->net_bid_quantity[i]); }
  assert(wire[at + 76] == record->net_bid_amount_sign);
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 77 + i] == record->net_bid_amount[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 92 + i] == record->filler_2[i]); }
  assert(wire[at + 94] == record->end_keyword);
}

/* what was read of Foreigner Trading Settlement Message is what was written, byte for byte */
static void equal_foreigner_trading_settlement_message(const ForeignerTradingSettlementMessage *read, const ForeignerTradingSettlementMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->seq_number_text[i] == written->seq_number_text[i]); }
  assert(read->trading_settlement_type == written->trading_settlement_type);
  for (size_t i = 0; i < 12; i++) { assert(read->total_bid_quantity[i] == written->total_bid_quantity[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->total_bid_amount[i] == written->total_bid_amount[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->total_ask_quantity[i] == written->total_ask_quantity[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->total_ask_amount[i] == written->total_ask_amount[i]); }
  assert(read->net_bid_quantity_sign == written->net_bid_quantity_sign);
  for (size_t i = 0; i < 12; i++) { assert(read->net_bid_quantity[i] == written->net_bid_quantity[i]); }
  assert(read->net_bid_amount_sign == written->net_bid_amount_sign);
  for (size_t i = 0; i < 15; i++) { assert(read->net_bid_amount[i] == written->net_bid_amount[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Foreigner Trading Settlement Message: written and read back, then read and written back */
static void check_foreigner_trading_settlement_message(void) {
  ForeignerTradingSettlementMessage sent;
  ForeignerTradingSettlementMessage got;
  uint8_t wire[95];
  uint8_t again[95];

  any_foreigner_trading_settlement_message(&sent);
  assert(encode_foreigner_trading_settlement_message(&sent, wire, 0) == 95);
  lies_foreigner_trading_settlement_message(&sent, wire, 0);
  assert(decode_foreigner_trading_settlement_message(&got, wire, 0) == 95);
  equal_foreigner_trading_settlement_message(&got, &sent);

  for (size_t i = 0; i < 95; i++) { wire[i] = arbitrary(); }
  assert(decode_foreigner_trading_settlement_message(&got, wire, 0) == 95);
  assert(encode_foreigner_trading_settlement_message(&got, again, 0) == 95);
  for (size_t i = 0; i < 95; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bond Idb Negotiable Quotes Message: 340 bytes --------------------------- */

/* Bond IDB negotiable quotes. */
typedef struct {
  uint8_t transmitting_institution_code[2];  /* bytes 0 to 1 */
  uint8_t data_records[6];                   /* bytes 2 to 7 */
  uint8_t trading_date[8];                   /* bytes 8 to 15 */
  uint8_t order_number[6];                   /* bytes 16 to 21 */
  uint8_t order_executed_time[10];           /* bytes 22 to 31 */
  uint8_t bond_idb_process_category;         /* byte 32 */
  uint8_t bond_idb_trading_category;         /* byte 33 */
  uint8_t quotes_announced[50];              /* bytes 34 to 83 */
  uint8_t filler_255[255];                   /* bytes 84 to 338 */
  uint8_t end_keyword;                       /* byte 339 */
} BondIdbNegotiableQuotesMessage;

/* any Bond Idb Negotiable Quotes Message at all: every byte one the checker chooses */
static void any_bond_idb_negotiable_quotes_message(BondIdbNegotiableQuotesMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->transmitting_institution_code[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->data_records[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->order_number[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->order_executed_time[i] = arbitrary(); }
  record->bond_idb_process_category = arbitrary();
  record->bond_idb_trading_category = arbitrary();
  for (size_t i = 0; i < 50; i++) { record->quotes_announced[i] = arbitrary(); }
  for (size_t i = 0; i < 255; i++) { record->filler_255[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Bond Idb Negotiable Quotes Message to the wire: 340 bytes from at, returning where the next byte goes */
static size_t encode_bond_idb_negotiable_quotes_message(const BondIdbNegotiableQuotesMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->transmitting_institution_code[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->data_records[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->order_number[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->order_executed_time[i]; }
  wire[at++] = record->bond_idb_process_category;
  wire[at++] = record->bond_idb_trading_category;
  for (size_t i = 0; i < 50; i++) { wire[at++] = record->quotes_announced[i]; }
  for (size_t i = 0; i < 255; i++) { wire[at++] = record->filler_255[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Bond Idb Negotiable Quotes Message off the wire: 340 bytes from at, returning where the next byte lies */
static size_t decode_bond_idb_negotiable_quotes_message(BondIdbNegotiableQuotesMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->transmitting_institution_code[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->data_records[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->order_number[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->order_executed_time[i] = wire[at++]; }
  record->bond_idb_process_category = wire[at++];
  record->bond_idb_trading_category = wire[at++];
  for (size_t i = 0; i < 50; i++) { record->quotes_announced[i] = wire[at++]; }
  for (size_t i = 0; i < 255; i++) { record->filler_255[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Bond Idb Negotiable Quotes Message lies on the wire at its own offset */
static void lies_bond_idb_negotiable_quotes_message(const BondIdbNegotiableQuotesMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->transmitting_institution_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->data_records[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 16 + i] == record->order_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 22 + i] == record->order_executed_time[i]); }
  assert(wire[at + 32] == record->bond_idb_process_category);
  assert(wire[at + 33] == record->bond_idb_trading_category);
  for (size_t i = 0; i < 50; i++) { assert(wire[at + 34 + i] == record->quotes_announced[i]); }
  for (size_t i = 0; i < 255; i++) { assert(wire[at + 84 + i] == record->filler_255[i]); }
  assert(wire[at + 339] == record->end_keyword);
}

/* what was read of Bond Idb Negotiable Quotes Message is what was written, byte for byte */
static void equal_bond_idb_negotiable_quotes_message(const BondIdbNegotiableQuotesMessage *read, const BondIdbNegotiableQuotesMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->transmitting_institution_code[i] == written->transmitting_institution_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->data_records[i] == written->data_records[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->order_number[i] == written->order_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->order_executed_time[i] == written->order_executed_time[i]); }
  assert(read->bond_idb_process_category == written->bond_idb_process_category);
  assert(read->bond_idb_trading_category == written->bond_idb_trading_category);
  for (size_t i = 0; i < 50; i++) { assert(read->quotes_announced[i] == written->quotes_announced[i]); }
  for (size_t i = 0; i < 255; i++) { assert(read->filler_255[i] == written->filler_255[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Bond Idb Negotiable Quotes Message: written and read back, then read and written back */
static void check_bond_idb_negotiable_quotes_message(void) {
  BondIdbNegotiableQuotesMessage sent;
  BondIdbNegotiableQuotesMessage got;
  uint8_t wire[340];
  uint8_t again[340];

  any_bond_idb_negotiable_quotes_message(&sent);
  assert(encode_bond_idb_negotiable_quotes_message(&sent, wire, 0) == 340);
  lies_bond_idb_negotiable_quotes_message(&sent, wire, 0);
  assert(decode_bond_idb_negotiable_quotes_message(&got, wire, 0) == 340);
  equal_bond_idb_negotiable_quotes_message(&got, &sent);

  for (size_t i = 0; i < 340; i++) { wire[i] = arbitrary(); }
  assert(decode_bond_idb_negotiable_quotes_message(&got, wire, 0) == 340);
  assert(encode_bond_idb_negotiable_quotes_message(&got, again, 0) == 340);
  for (size_t i = 0; i < 340; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bond Idb Market Information Message: 340 bytes -------------------------- */

/* Bond IDB market information. */
typedef struct {
  uint8_t transmitting_institution_code[2];  /* bytes 0 to 1 */
  uint8_t data_records[6];                   /* bytes 2 to 7 */
  uint8_t trading_date[8];                   /* bytes 8 to 15 */
  uint8_t isin[12];                          /* bytes 16 to 27 */
  uint8_t bond_idb_type;                     /* byte 28 */
  uint8_t clearing_category;                 /* byte 29 */
  uint8_t settlement_date[8];                /* bytes 30 to 37 */
  uint8_t final_clearing_time[10];           /* bytes 38 to 47 */
  uint8_t opening_price_yield[5];            /* bytes 48 to 52 */
  uint8_t bond_idb_opening_price[7];         /* bytes 53 to 59 */
  uint8_t high_price_yield[5];               /* bytes 60 to 64 */
  uint8_t bond_idb_high_price[7];            /* bytes 65 to 71 */
  uint8_t low_price_yield[5];                /* bytes 72 to 76 */
  uint8_t bond_idb_low_price[7];             /* bytes 77 to 83 */
  uint8_t previous_day_close_yield[5];       /* bytes 84 to 88 */
  uint8_t previous_day_close[7];             /* bytes 89 to 95 */
  uint8_t final_traded_volume[15];           /* bytes 96 to 110 */
  uint8_t final_traded_yield[5];             /* bytes 111 to 115 */
  uint8_t final_settlement_price[7];         /* bytes 116 to 122 */
  uint8_t final_trading_value[18];           /* bytes 123 to 140 */
  uint8_t yield_change[5];                   /* bytes 141 to 145 */
  uint8_t change_from_previous_day[7];       /* bytes 146 to 152 */
  uint8_t average_yield[5];                  /* bytes 153 to 157 */
  uint8_t average_unit_price[7];             /* bytes 158 to 164 */
  uint8_t accum_records[4];                  /* bytes 165 to 168 */
  uint8_t accum_trading_volume[15];          /* bytes 169 to 183 */
  uint8_t accum_trading_value[18];           /* bytes 184 to 201 */
  uint8_t filler_137[137];                   /* bytes 202 to 338 */
  uint8_t end_keyword;                       /* byte 339 */
} BondIdbMarketInformationMessage;

/* any Bond Idb Market Information Message at all: every byte one the checker chooses */
static void any_bond_idb_market_information_message(BondIdbMarketInformationMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->transmitting_institution_code[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->data_records[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  record->bond_idb_type = arbitrary();
  record->clearing_category = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->final_clearing_time[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->opening_price_yield[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->bond_idb_opening_price[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->high_price_yield[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->bond_idb_high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->low_price_yield[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->bond_idb_low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->previous_day_close_yield[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->previous_day_close[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->final_traded_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->final_traded_yield[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->final_settlement_price[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->final_trading_value[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->yield_change[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->change_from_previous_day[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->average_yield[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->average_unit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->accum_records[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->accum_trading_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->accum_trading_value[i] = arbitrary(); }
  for (size_t i = 0; i < 137; i++) { record->filler_137[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Bond Idb Market Information Message to the wire: 340 bytes from at, returning where the next byte goes */
static size_t encode_bond_idb_market_information_message(const BondIdbMarketInformationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->transmitting_institution_code[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->data_records[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  wire[at++] = record->bond_idb_type;
  wire[at++] = record->clearing_category;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_date[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->final_clearing_time[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->opening_price_yield[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->bond_idb_opening_price[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->high_price_yield[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->bond_idb_high_price[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->low_price_yield[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->bond_idb_low_price[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->previous_day_close_yield[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->previous_day_close[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->final_traded_volume[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->final_traded_yield[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->final_settlement_price[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->final_trading_value[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->yield_change[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->change_from_previous_day[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->average_yield[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->average_unit_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->accum_records[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->accum_trading_volume[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->accum_trading_value[i]; }
  for (size_t i = 0; i < 137; i++) { wire[at++] = record->filler_137[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Bond Idb Market Information Message off the wire: 340 bytes from at, returning where the next byte lies */
static size_t decode_bond_idb_market_information_message(BondIdbMarketInformationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->transmitting_institution_code[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->data_records[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  record->bond_idb_type = wire[at++];
  record->clearing_category = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->final_clearing_time[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->opening_price_yield[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->bond_idb_opening_price[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->high_price_yield[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->bond_idb_high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->low_price_yield[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->bond_idb_low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->previous_day_close_yield[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->previous_day_close[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->final_traded_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->final_traded_yield[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->final_settlement_price[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->final_trading_value[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->yield_change[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->change_from_previous_day[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->average_yield[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->average_unit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->accum_records[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->accum_trading_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->accum_trading_value[i] = wire[at++]; }
  for (size_t i = 0; i < 137; i++) { record->filler_137[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Bond Idb Market Information Message lies on the wire at its own offset */
static void lies_bond_idb_market_information_message(const BondIdbMarketInformationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->transmitting_institution_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->data_records[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 16 + i] == record->isin[i]); }
  assert(wire[at + 28] == record->bond_idb_type);
  assert(wire[at + 29] == record->clearing_category);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->settlement_date[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 38 + i] == record->final_clearing_time[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 48 + i] == record->opening_price_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 53 + i] == record->bond_idb_opening_price[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 60 + i] == record->high_price_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 65 + i] == record->bond_idb_high_price[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 72 + i] == record->low_price_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 77 + i] == record->bond_idb_low_price[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 84 + i] == record->previous_day_close_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 89 + i] == record->previous_day_close[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 96 + i] == record->final_traded_volume[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 111 + i] == record->final_traded_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 116 + i] == record->final_settlement_price[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 123 + i] == record->final_trading_value[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 141 + i] == record->yield_change[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 146 + i] == record->change_from_previous_day[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 153 + i] == record->average_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 158 + i] == record->average_unit_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 165 + i] == record->accum_records[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 169 + i] == record->accum_trading_volume[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 184 + i] == record->accum_trading_value[i]); }
  for (size_t i = 0; i < 137; i++) { assert(wire[at + 202 + i] == record->filler_137[i]); }
  assert(wire[at + 339] == record->end_keyword);
}

/* what was read of Bond Idb Market Information Message is what was written, byte for byte */
static void equal_bond_idb_market_information_message(const BondIdbMarketInformationMessage *read, const BondIdbMarketInformationMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->transmitting_institution_code[i] == written->transmitting_institution_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->data_records[i] == written->data_records[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  assert(read->bond_idb_type == written->bond_idb_type);
  assert(read->clearing_category == written->clearing_category);
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_date[i] == written->settlement_date[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->final_clearing_time[i] == written->final_clearing_time[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->opening_price_yield[i] == written->opening_price_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->bond_idb_opening_price[i] == written->bond_idb_opening_price[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->high_price_yield[i] == written->high_price_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->bond_idb_high_price[i] == written->bond_idb_high_price[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->low_price_yield[i] == written->low_price_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->bond_idb_low_price[i] == written->bond_idb_low_price[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->previous_day_close_yield[i] == written->previous_day_close_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->previous_day_close[i] == written->previous_day_close[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->final_traded_volume[i] == written->final_traded_volume[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->final_traded_yield[i] == written->final_traded_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->final_settlement_price[i] == written->final_settlement_price[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->final_trading_value[i] == written->final_trading_value[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->yield_change[i] == written->yield_change[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->change_from_previous_day[i] == written->change_from_previous_day[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->average_yield[i] == written->average_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->average_unit_price[i] == written->average_unit_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->accum_records[i] == written->accum_records[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->accum_trading_volume[i] == written->accum_trading_volume[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->accum_trading_value[i] == written->accum_trading_value[i]); }
  for (size_t i = 0; i < 137; i++) { assert(read->filler_137[i] == written->filler_137[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Bond Idb Market Information Message: written and read back, then read and written back */
static void check_bond_idb_market_information_message(void) {
  BondIdbMarketInformationMessage sent;
  BondIdbMarketInformationMessage got;
  uint8_t wire[340];
  uint8_t again[340];

  any_bond_idb_market_information_message(&sent);
  assert(encode_bond_idb_market_information_message(&sent, wire, 0) == 340);
  lies_bond_idb_market_information_message(&sent, wire, 0);
  assert(decode_bond_idb_market_information_message(&got, wire, 0) == 340);
  equal_bond_idb_market_information_message(&got, &sent);

  for (size_t i = 0; i < 340; i++) { wire[i] = arbitrary(); }
  assert(decode_bond_idb_market_information_message(&got, wire, 0) == 340);
  assert(encode_bond_idb_market_information_message(&got, again, 0) == 340);
  for (size_t i = 0; i < 340; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bond Idb Order Filled Message: 320 bytes -------------------------------- */

/* Bond IDB order filled. */
typedef struct {
  uint8_t transmitting_institution_code[2];        /* bytes 0 to 1 */
  uint8_t data_records[6];                         /* bytes 2 to 7 */
  uint8_t trading_date[8];                         /* bytes 8 to 15 */
  uint8_t order_number[6];                         /* bytes 16 to 21 */
  uint8_t bond_idb_order_time[10];                 /* bytes 22 to 31 */
  uint8_t bond_idb_process_category;               /* byte 32 */
  uint8_t buyer_category_code[4];                  /* bytes 33 to 36 */
  uint8_t seller_category_code[4];                 /* bytes 37 to 40 */
  uint8_t issue_code[12];                          /* bytes 41 to 52 */
  uint8_t bond_idb_quantity[15];                   /* bytes 53 to 67 */
  uint8_t bond_idb_yield[5];                       /* bytes 68 to 72 */
  uint8_t unit_pricecontract[7];                   /* bytes 73 to 79 */
  uint8_t bond_idb_trading_price[18];              /* bytes 80 to 97 */
  uint8_t order_settlement_type;                   /* byte 98 */
  uint8_t settlement_date[8];                      /* bytes 99 to 106 */
  uint8_t yield_change_from_previous_day[5];       /* bytes 107 to 111 */
  uint8_t unit_price_change_from_previous_day[7];  /* bytes 112 to 118 */
  uint8_t filler_200[200];                         /* bytes 119 to 318 */
  uint8_t end_keyword;                             /* byte 319 */
} BondIdbOrderFilledMessage;

/* any Bond Idb Order Filled Message at all: every byte one the checker chooses */
static void any_bond_idb_order_filled_message(BondIdbOrderFilledMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->transmitting_institution_code[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->data_records[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->order_number[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->bond_idb_order_time[i] = arbitrary(); }
  record->bond_idb_process_category = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->buyer_category_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->seller_category_code[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->issue_code[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->bond_idb_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->bond_idb_yield[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->unit_pricecontract[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->bond_idb_trading_price[i] = arbitrary(); }
  record->order_settlement_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->yield_change_from_previous_day[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->unit_price_change_from_previous_day[i] = arbitrary(); }
  for (size_t i = 0; i < 200; i++) { record->filler_200[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Bond Idb Order Filled Message to the wire: 320 bytes from at, returning where the next byte goes */
static size_t encode_bond_idb_order_filled_message(const BondIdbOrderFilledMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->transmitting_institution_code[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->data_records[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->order_number[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->bond_idb_order_time[i]; }
  wire[at++] = record->bond_idb_process_category;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->buyer_category_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seller_category_code[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->issue_code[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->bond_idb_quantity[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->bond_idb_yield[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->unit_pricecontract[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->bond_idb_trading_price[i]; }
  wire[at++] = record->order_settlement_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_date[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->yield_change_from_previous_day[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->unit_price_change_from_previous_day[i]; }
  for (size_t i = 0; i < 200; i++) { wire[at++] = record->filler_200[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Bond Idb Order Filled Message off the wire: 320 bytes from at, returning where the next byte lies */
static size_t decode_bond_idb_order_filled_message(BondIdbOrderFilledMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->transmitting_institution_code[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->data_records[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->order_number[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->bond_idb_order_time[i] = wire[at++]; }
  record->bond_idb_process_category = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->buyer_category_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->seller_category_code[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->issue_code[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->bond_idb_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->bond_idb_yield[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->unit_pricecontract[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->bond_idb_trading_price[i] = wire[at++]; }
  record->order_settlement_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->yield_change_from_previous_day[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->unit_price_change_from_previous_day[i] = wire[at++]; }
  for (size_t i = 0; i < 200; i++) { record->filler_200[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Bond Idb Order Filled Message lies on the wire at its own offset */
static void lies_bond_idb_order_filled_message(const BondIdbOrderFilledMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->transmitting_institution_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->data_records[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 16 + i] == record->order_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 22 + i] == record->bond_idb_order_time[i]); }
  assert(wire[at + 32] == record->bond_idb_process_category);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->buyer_category_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->seller_category_code[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 41 + i] == record->issue_code[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 53 + i] == record->bond_idb_quantity[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 68 + i] == record->bond_idb_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 73 + i] == record->unit_pricecontract[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 80 + i] == record->bond_idb_trading_price[i]); }
  assert(wire[at + 98] == record->order_settlement_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 99 + i] == record->settlement_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 107 + i] == record->yield_change_from_previous_day[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 112 + i] == record->unit_price_change_from_previous_day[i]); }
  for (size_t i = 0; i < 200; i++) { assert(wire[at + 119 + i] == record->filler_200[i]); }
  assert(wire[at + 319] == record->end_keyword);
}

/* what was read of Bond Idb Order Filled Message is what was written, byte for byte */
static void equal_bond_idb_order_filled_message(const BondIdbOrderFilledMessage *read, const BondIdbOrderFilledMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->transmitting_institution_code[i] == written->transmitting_institution_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->data_records[i] == written->data_records[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->order_number[i] == written->order_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->bond_idb_order_time[i] == written->bond_idb_order_time[i]); }
  assert(read->bond_idb_process_category == written->bond_idb_process_category);
  for (size_t i = 0; i < 4; i++) { assert(read->buyer_category_code[i] == written->buyer_category_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->seller_category_code[i] == written->seller_category_code[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->issue_code[i] == written->issue_code[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->bond_idb_quantity[i] == written->bond_idb_quantity[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->bond_idb_yield[i] == written->bond_idb_yield[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->unit_pricecontract[i] == written->unit_pricecontract[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->bond_idb_trading_price[i] == written->bond_idb_trading_price[i]); }
  assert(read->order_settlement_type == written->order_settlement_type);
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_date[i] == written->settlement_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->yield_change_from_previous_day[i] == written->yield_change_from_previous_day[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->unit_price_change_from_previous_day[i] == written->unit_price_change_from_previous_day[i]); }
  for (size_t i = 0; i < 200; i++) { assert(read->filler_200[i] == written->filler_200[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Bond Idb Order Filled Message: written and read back, then read and written back */
static void check_bond_idb_order_filled_message(void) {
  BondIdbOrderFilledMessage sent;
  BondIdbOrderFilledMessage got;
  uint8_t wire[320];
  uint8_t again[320];

  any_bond_idb_order_filled_message(&sent);
  assert(encode_bond_idb_order_filled_message(&sent, wire, 0) == 320);
  lies_bond_idb_order_filled_message(&sent, wire, 0);
  assert(decode_bond_idb_order_filled_message(&got, wire, 0) == 320);
  equal_bond_idb_order_filled_message(&got, &sent);

  for (size_t i = 0; i < 320; i++) { wire[i] = arbitrary(); }
  assert(decode_bond_idb_order_filled_message(&got, wire, 0) == 320);
  assert(encode_bond_idb_order_filled_message(&got, again, 0) == 320);
  for (size_t i = 0; i < 320; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bond Idb Open Message: 320 bytes ---------------------------------------- */

/* Bond IDB open. */
typedef struct {
  uint8_t transmitting_institution_code[2];  /* bytes 0 to 1 */
  uint8_t data_records[6];                   /* bytes 2 to 7 */
  uint8_t filler_311[311];                   /* bytes 8 to 318 */
  uint8_t end_keyword;                       /* byte 319 */
} BondIdbOpenMessage;

/* any Bond Idb Open Message at all: every byte one the checker chooses */
static void any_bond_idb_open_message(BondIdbOpenMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->transmitting_institution_code[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->data_records[i] = arbitrary(); }
  for (size_t i = 0; i < 311; i++) { record->filler_311[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Bond Idb Open Message to the wire: 320 bytes from at, returning where the next byte goes */
static size_t encode_bond_idb_open_message(const BondIdbOpenMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->transmitting_institution_code[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->data_records[i]; }
  for (size_t i = 0; i < 311; i++) { wire[at++] = record->filler_311[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Bond Idb Open Message off the wire: 320 bytes from at, returning where the next byte lies */
static size_t decode_bond_idb_open_message(BondIdbOpenMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->transmitting_institution_code[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->data_records[i] = wire[at++]; }
  for (size_t i = 0; i < 311; i++) { record->filler_311[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Bond Idb Open Message lies on the wire at its own offset */
static void lies_bond_idb_open_message(const BondIdbOpenMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->transmitting_institution_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->data_records[i]); }
  for (size_t i = 0; i < 311; i++) { assert(wire[at + 8 + i] == record->filler_311[i]); }
  assert(wire[at + 319] == record->end_keyword);
}

/* what was read of Bond Idb Open Message is what was written, byte for byte */
static void equal_bond_idb_open_message(const BondIdbOpenMessage *read, const BondIdbOpenMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->transmitting_institution_code[i] == written->transmitting_institution_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->data_records[i] == written->data_records[i]); }
  for (size_t i = 0; i < 311; i++) { assert(read->filler_311[i] == written->filler_311[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Bond Idb Open Message: written and read back, then read and written back */
static void check_bond_idb_open_message(void) {
  BondIdbOpenMessage sent;
  BondIdbOpenMessage got;
  uint8_t wire[320];
  uint8_t again[320];

  any_bond_idb_open_message(&sent);
  assert(encode_bond_idb_open_message(&sent, wire, 0) == 320);
  lies_bond_idb_open_message(&sent, wire, 0);
  assert(decode_bond_idb_open_message(&got, wire, 0) == 320);
  equal_bond_idb_open_message(&got, &sent);

  for (size_t i = 0; i < 320; i++) { wire[i] = arbitrary(); }
  assert(decode_bond_idb_open_message(&got, wire, 0) == 320);
  assert(encode_bond_idb_open_message(&got, again, 0) == 320);
  for (size_t i = 0; i < 320; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bond Idb Close Message: 320 bytes --------------------------------------- */

/* Bond IDB close. */
typedef struct {
  uint8_t transmitting_institution_code[2];  /* bytes 0 to 1 */
  uint8_t data_records[6];                   /* bytes 2 to 7 */
  uint8_t filler_311[311];                   /* bytes 8 to 318 */
  uint8_t end_keyword;                       /* byte 319 */
} BondIdbCloseMessage;

/* any Bond Idb Close Message at all: every byte one the checker chooses */
static void any_bond_idb_close_message(BondIdbCloseMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->transmitting_institution_code[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->data_records[i] = arbitrary(); }
  for (size_t i = 0; i < 311; i++) { record->filler_311[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Bond Idb Close Message to the wire: 320 bytes from at, returning where the next byte goes */
static size_t encode_bond_idb_close_message(const BondIdbCloseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->transmitting_institution_code[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->data_records[i]; }
  for (size_t i = 0; i < 311; i++) { wire[at++] = record->filler_311[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Bond Idb Close Message off the wire: 320 bytes from at, returning where the next byte lies */
static size_t decode_bond_idb_close_message(BondIdbCloseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->transmitting_institution_code[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->data_records[i] = wire[at++]; }
  for (size_t i = 0; i < 311; i++) { record->filler_311[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Bond Idb Close Message lies on the wire at its own offset */
static void lies_bond_idb_close_message(const BondIdbCloseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->transmitting_institution_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->data_records[i]); }
  for (size_t i = 0; i < 311; i++) { assert(wire[at + 8 + i] == record->filler_311[i]); }
  assert(wire[at + 319] == record->end_keyword);
}

/* what was read of Bond Idb Close Message is what was written, byte for byte */
static void equal_bond_idb_close_message(const BondIdbCloseMessage *read, const BondIdbCloseMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->transmitting_institution_code[i] == written->transmitting_institution_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->data_records[i] == written->data_records[i]); }
  for (size_t i = 0; i < 311; i++) { assert(read->filler_311[i] == written->filler_311[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Bond Idb Close Message: written and read back, then read and written back */
static void check_bond_idb_close_message(void) {
  BondIdbCloseMessage sent;
  BondIdbCloseMessage got;
  uint8_t wire[320];
  uint8_t again[320];

  any_bond_idb_close_message(&sent);
  assert(encode_bond_idb_close_message(&sent, wire, 0) == 320);
  lies_bond_idb_close_message(&sent, wire, 0);
  assert(decode_bond_idb_close_message(&got, wire, 0) == 320);
  equal_bond_idb_close_message(&got, &sent);

  for (size_t i = 0; i < 320; i++) { wire[i] = arbitrary(); }
  assert(decode_bond_idb_close_message(&got, wire, 0) == 320);
  assert(encode_bond_idb_close_message(&got, again, 0) == 320);
  for (size_t i = 0; i < 320; i++) { assert(again[i] == wire[i]); }
}

/* ---- Lean Hog Representative Price Index Message: 95 bytes ------------------- */

/* Lean hog representative price index, at around 10:00. */
typedef struct {
  uint8_t announcement_date_previous_day[8];   /* bytes 0 to 7 */
  uint8_t announcement_date_2_days_before[8];  /* bytes 8 to 15 */
  uint8_t no_of_wholesale_market_counted[2];   /* bytes 16 to 17 */
  uint8_t sum_of_trading_volume[5];            /* bytes 18 to 22 */
  uint8_t total_weight_of_hogs_traded[10];     /* bytes 23 to 32 */
  uint8_t sum_of_trading_value[15];            /* bytes 33 to 47 */
  uint8_t representative_price[4];             /* bytes 48 to 51 */
  uint8_t filler_42[42];                       /* bytes 52 to 93 */
  uint8_t end_keyword;                         /* byte 94 */
} LeanHogRepresentativePriceIndexMessage;

/* any Lean Hog Representative Price Index Message at all: every byte one the checker chooses */
static void any_lean_hog_representative_price_index_message(LeanHogRepresentativePriceIndexMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->announcement_date_previous_day[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->announcement_date_2_days_before[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->no_of_wholesale_market_counted[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->sum_of_trading_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->total_weight_of_hogs_traded[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->sum_of_trading_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->representative_price[i] = arbitrary(); }
  for (size_t i = 0; i < 42; i++) { record->filler_42[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Lean Hog Representative Price Index Message to the wire: 95 bytes from at, returning where the next byte goes */
static size_t encode_lean_hog_representative_price_index_message(const LeanHogRepresentativePriceIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->announcement_date_previous_day[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->announcement_date_2_days_before[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->no_of_wholesale_market_counted[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->sum_of_trading_volume[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->total_weight_of_hogs_traded[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->sum_of_trading_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->representative_price[i]; }
  for (size_t i = 0; i < 42; i++) { wire[at++] = record->filler_42[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Lean Hog Representative Price Index Message off the wire: 95 bytes from at, returning where the next byte lies */
static size_t decode_lean_hog_representative_price_index_message(LeanHogRepresentativePriceIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->announcement_date_previous_day[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->announcement_date_2_days_before[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->no_of_wholesale_market_counted[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->sum_of_trading_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->total_weight_of_hogs_traded[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->sum_of_trading_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->representative_price[i] = wire[at++]; }
  for (size_t i = 0; i < 42; i++) { record->filler_42[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Lean Hog Representative Price Index Message lies on the wire at its own offset */
static void lies_lean_hog_representative_price_index_message(const LeanHogRepresentativePriceIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->announcement_date_previous_day[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->announcement_date_2_days_before[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->no_of_wholesale_market_counted[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 18 + i] == record->sum_of_trading_volume[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 23 + i] == record->total_weight_of_hogs_traded[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 33 + i] == record->sum_of_trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 48 + i] == record->representative_price[i]); }
  for (size_t i = 0; i < 42; i++) { assert(wire[at + 52 + i] == record->filler_42[i]); }
  assert(wire[at + 94] == record->end_keyword);
}

/* what was read of Lean Hog Representative Price Index Message is what was written, byte for byte */
static void equal_lean_hog_representative_price_index_message(const LeanHogRepresentativePriceIndexMessage *read, const LeanHogRepresentativePriceIndexMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->announcement_date_previous_day[i] == written->announcement_date_previous_day[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->announcement_date_2_days_before[i] == written->announcement_date_2_days_before[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->no_of_wholesale_market_counted[i] == written->no_of_wholesale_market_counted[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->sum_of_trading_volume[i] == written->sum_of_trading_volume[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->total_weight_of_hogs_traded[i] == written->total_weight_of_hogs_traded[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->sum_of_trading_value[i] == written->sum_of_trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->representative_price[i] == written->representative_price[i]); }
  for (size_t i = 0; i < 42; i++) { assert(read->filler_42[i] == written->filler_42[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Lean Hog Representative Price Index Message: written and read back, then read and written back */
static void check_lean_hog_representative_price_index_message(void) {
  LeanHogRepresentativePriceIndexMessage sent;
  LeanHogRepresentativePriceIndexMessage got;
  uint8_t wire[95];
  uint8_t again[95];

  any_lean_hog_representative_price_index_message(&sent);
  assert(encode_lean_hog_representative_price_index_message(&sent, wire, 0) == 95);
  lies_lean_hog_representative_price_index_message(&sent, wire, 0);
  assert(decode_lean_hog_representative_price_index_message(&got, wire, 0) == 95);
  equal_lean_hog_representative_price_index_message(&got, &sent);

  for (size_t i = 0; i < 95; i++) { wire[i] = arbitrary(); }
  assert(decode_lean_hog_representative_price_index_message(&got, wire, 0) == 95);
  assert(encode_lean_hog_representative_price_index_message(&got, again, 0) == 95);
  for (size_t i = 0; i < 95; i++) { assert(again[i] == wire[i]); }
}

/* ---- Lean Hog Real Time Price Index Message: 95 bytes ------------------------ */

/* Lean hog real-time price index, at one-minute intervals. */
typedef struct {
  uint8_t announcement_time[4];               /* bytes 0 to 3 */
  uint8_t announcement_date_previous_day[8];  /* bytes 4 to 11 */
  uint8_t announcement_date_today[8];         /* bytes 12 to 19 */
  uint8_t no_of_wholesale_market_counted[2];  /* bytes 20 to 21 */
  uint8_t no_of_hogs_traded[5];               /* bytes 22 to 26 */
  uint8_t total_weight_of_hogs_traded[10];    /* bytes 27 to 36 */
  uint8_t sum_of_trading_value[15];           /* bytes 37 to 51 */
  uint8_t spot_value[4];                      /* bytes 52 to 55 */
  uint8_t filler_38[38];                      /* bytes 56 to 93 */
  uint8_t end_keyword;                        /* byte 94 */
} LeanHogRealTimePriceIndexMessage;

/* any Lean Hog Real Time Price Index Message at all: every byte one the checker chooses */
static void any_lean_hog_real_time_price_index_message(LeanHogRealTimePriceIndexMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->announcement_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->announcement_date_previous_day[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->announcement_date_today[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->no_of_wholesale_market_counted[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->no_of_hogs_traded[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->total_weight_of_hogs_traded[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->sum_of_trading_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->spot_value[i] = arbitrary(); }
  for (size_t i = 0; i < 38; i++) { record->filler_38[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Lean Hog Real Time Price Index Message to the wire: 95 bytes from at, returning where the next byte goes */
static size_t encode_lean_hog_real_time_price_index_message(const LeanHogRealTimePriceIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->announcement_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->announcement_date_previous_day[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->announcement_date_today[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->no_of_wholesale_market_counted[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->no_of_hogs_traded[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->total_weight_of_hogs_traded[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->sum_of_trading_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->spot_value[i]; }
  for (size_t i = 0; i < 38; i++) { wire[at++] = record->filler_38[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Lean Hog Real Time Price Index Message off the wire: 95 bytes from at, returning where the next byte lies */
static size_t decode_lean_hog_real_time_price_index_message(LeanHogRealTimePriceIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->announcement_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->announcement_date_previous_day[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->announcement_date_today[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->no_of_wholesale_market_counted[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->no_of_hogs_traded[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->total_weight_of_hogs_traded[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->sum_of_trading_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->spot_value[i] = wire[at++]; }
  for (size_t i = 0; i < 38; i++) { record->filler_38[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Lean Hog Real Time Price Index Message lies on the wire at its own offset */
static void lies_lean_hog_real_time_price_index_message(const LeanHogRealTimePriceIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->announcement_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->announcement_date_previous_day[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->announcement_date_today[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->no_of_wholesale_market_counted[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 22 + i] == record->no_of_hogs_traded[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 27 + i] == record->total_weight_of_hogs_traded[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 37 + i] == record->sum_of_trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->spot_value[i]); }
  for (size_t i = 0; i < 38; i++) { assert(wire[at + 56 + i] == record->filler_38[i]); }
  assert(wire[at + 94] == record->end_keyword);
}

/* what was read of Lean Hog Real Time Price Index Message is what was written, byte for byte */
static void equal_lean_hog_real_time_price_index_message(const LeanHogRealTimePriceIndexMessage *read, const LeanHogRealTimePriceIndexMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->announcement_time[i] == written->announcement_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->announcement_date_previous_day[i] == written->announcement_date_previous_day[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->announcement_date_today[i] == written->announcement_date_today[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->no_of_wholesale_market_counted[i] == written->no_of_wholesale_market_counted[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->no_of_hogs_traded[i] == written->no_of_hogs_traded[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->total_weight_of_hogs_traded[i] == written->total_weight_of_hogs_traded[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->sum_of_trading_value[i] == written->sum_of_trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->spot_value[i] == written->spot_value[i]); }
  for (size_t i = 0; i < 38; i++) { assert(read->filler_38[i] == written->filler_38[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Lean Hog Real Time Price Index Message: written and read back, then read and written back */
static void check_lean_hog_real_time_price_index_message(void) {
  LeanHogRealTimePriceIndexMessage sent;
  LeanHogRealTimePriceIndexMessage got;
  uint8_t wire[95];
  uint8_t again[95];

  any_lean_hog_real_time_price_index_message(&sent);
  assert(encode_lean_hog_real_time_price_index_message(&sent, wire, 0) == 95);
  lies_lean_hog_real_time_price_index_message(&sent, wire, 0);
  assert(decode_lean_hog_real_time_price_index_message(&got, wire, 0) == 95);
  equal_lean_hog_real_time_price_index_message(&got, &sent);

  for (size_t i = 0; i < 95; i++) { wire[i] = arbitrary(); }
  assert(decode_lean_hog_real_time_price_index_message(&got, wire, 0) == 95);
  assert(encode_lean_hog_real_time_price_index_message(&got, again, 0) == 95);
  for (size_t i = 0; i < 95; i++) { assert(again[i] == wire[i]); }
}

/* ---- Lean Hog Closing Price Index Message: 95 bytes -------------------------- */

/* Lean hog closing price index, at around 18:00. */
typedef struct {
  uint8_t announcement_date_previous_day[8];  /* bytes 0 to 7 */
  uint8_t announcement_date_today[8];         /* bytes 8 to 15 */
  uint8_t no_of_wholesale_market_counted[2];  /* bytes 16 to 17 */
  uint8_t no_of_hogs_traded[5];               /* bytes 18 to 22 */
  uint8_t total_weight_of_hogs_traded[10];    /* bytes 23 to 32 */
  uint8_t sum_of_trading_value[15];           /* bytes 33 to 47 */
  uint8_t lean_hog_opening_price[4];          /* bytes 48 to 51 */
  uint8_t highest_price[4];                   /* bytes 52 to 55 */
  uint8_t lowest_price[4];                    /* bytes 56 to 59 */
  uint8_t lean_hog_closing_price[4];          /* bytes 60 to 63 */
  uint8_t filler_30[30];                      /* bytes 64 to 93 */
  uint8_t end_keyword;                        /* byte 94 */
} LeanHogClosingPriceIndexMessage;

/* any Lean Hog Closing Price Index Message at all: every byte one the checker chooses */
static void any_lean_hog_closing_price_index_message(LeanHogClosingPriceIndexMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->announcement_date_previous_day[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->announcement_date_today[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->no_of_wholesale_market_counted[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->no_of_hogs_traded[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->total_weight_of_hogs_traded[i] = arbitrary(); }
  for (size_t i = 0; i < 15; i++) { record->sum_of_trading_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->lean_hog_opening_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->highest_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->lowest_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->lean_hog_closing_price[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->filler_30[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Lean Hog Closing Price Index Message to the wire: 95 bytes from at, returning where the next byte goes */
static size_t encode_lean_hog_closing_price_index_message(const LeanHogClosingPriceIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->announcement_date_previous_day[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->announcement_date_today[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->no_of_wholesale_market_counted[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->no_of_hogs_traded[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->total_weight_of_hogs_traded[i]; }
  for (size_t i = 0; i < 15; i++) { wire[at++] = record->sum_of_trading_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->lean_hog_opening_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->highest_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->lowest_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->lean_hog_closing_price[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->filler_30[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Lean Hog Closing Price Index Message off the wire: 95 bytes from at, returning where the next byte lies */
static size_t decode_lean_hog_closing_price_index_message(LeanHogClosingPriceIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->announcement_date_previous_day[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->announcement_date_today[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->no_of_wholesale_market_counted[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->no_of_hogs_traded[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->total_weight_of_hogs_traded[i] = wire[at++]; }
  for (size_t i = 0; i < 15; i++) { record->sum_of_trading_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->lean_hog_opening_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->highest_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->lowest_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->lean_hog_closing_price[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->filler_30[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Lean Hog Closing Price Index Message lies on the wire at its own offset */
static void lies_lean_hog_closing_price_index_message(const LeanHogClosingPriceIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->announcement_date_previous_day[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->announcement_date_today[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->no_of_wholesale_market_counted[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 18 + i] == record->no_of_hogs_traded[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 23 + i] == record->total_weight_of_hogs_traded[i]); }
  for (size_t i = 0; i < 15; i++) { assert(wire[at + 33 + i] == record->sum_of_trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 48 + i] == record->lean_hog_opening_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->highest_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 56 + i] == record->lowest_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 60 + i] == record->lean_hog_closing_price[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 64 + i] == record->filler_30[i]); }
  assert(wire[at + 94] == record->end_keyword);
}

/* what was read of Lean Hog Closing Price Index Message is what was written, byte for byte */
static void equal_lean_hog_closing_price_index_message(const LeanHogClosingPriceIndexMessage *read, const LeanHogClosingPriceIndexMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->announcement_date_previous_day[i] == written->announcement_date_previous_day[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->announcement_date_today[i] == written->announcement_date_today[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->no_of_wholesale_market_counted[i] == written->no_of_wholesale_market_counted[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->no_of_hogs_traded[i] == written->no_of_hogs_traded[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->total_weight_of_hogs_traded[i] == written->total_weight_of_hogs_traded[i]); }
  for (size_t i = 0; i < 15; i++) { assert(read->sum_of_trading_value[i] == written->sum_of_trading_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->lean_hog_opening_price[i] == written->lean_hog_opening_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->highest_price[i] == written->highest_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->lowest_price[i] == written->lowest_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->lean_hog_closing_price[i] == written->lean_hog_closing_price[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->filler_30[i] == written->filler_30[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Lean Hog Closing Price Index Message: written and read back, then read and written back */
static void check_lean_hog_closing_price_index_message(void) {
  LeanHogClosingPriceIndexMessage sent;
  LeanHogClosingPriceIndexMessage got;
  uint8_t wire[95];
  uint8_t again[95];

  any_lean_hog_closing_price_index_message(&sent);
  assert(encode_lean_hog_closing_price_index_message(&sent, wire, 0) == 95);
  lies_lean_hog_closing_price_index_message(&sent, wire, 0);
  assert(decode_lean_hog_closing_price_index_message(&got, wire, 0) == 95);
  equal_lean_hog_closing_price_index_message(&got, &sent);

  for (size_t i = 0; i < 95; i++) { wire[i] = arbitrary(); }
  assert(decode_lean_hog_closing_price_index_message(&got, wire, 0) == 95);
  assert(encode_lean_hog_closing_price_index_message(&got, again, 0) == 95);
  for (size_t i = 0; i < 95; i++) { assert(again[i] == wire[i]); }
}

/* ---- Commodity Spot Market Message: 66 bytes --------------------------------- */

/* KRW/USD spot market data: the last ask and bid quotes and the open, high, low and close, whatever the maturity. */
typedef struct {
  uint8_t transmission_date[8];               /* bytes 0 to 7 */
  uint8_t transmission_time[6];               /* bytes 8 to 13 */
  uint8_t base_currency_iso_code[3];          /* bytes 14 to 16 */
  uint8_t smbs_ask_quote[6];                  /* bytes 17 to 22 */
  uint8_t smbs_bid_quote[6];                  /* bytes 23 to 28 */
  uint8_t smbs_closing_price_for_the_day[6];  /* bytes 29 to 34 */
  uint8_t smbs_opening_price[6];              /* bytes 35 to 40 */
  uint8_t smbs_low_price[6];                  /* bytes 41 to 46 */
  uint8_t smbs_high_price[6];                 /* bytes 47 to 52 */
  uint8_t smbs_clearing_price[6];             /* bytes 53 to 58 */
  uint8_t smbs_trading_time[6];               /* bytes 59 to 64 */
  uint8_t end_keyword;                        /* byte 65 */
} CommoditySpotMarketMessage;

/* any Commodity Spot Market Message at all: every byte one the checker chooses */
static void any_commodity_spot_market_message(CommoditySpotMarketMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->transmission_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->transmission_time[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->base_currency_iso_code[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_ask_quote[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_bid_quote[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_closing_price_for_the_day[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_opening_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_clearing_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_trading_time[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Commodity Spot Market Message to the wire: 66 bytes from at, returning where the next byte goes */
static size_t encode_commodity_spot_market_message(const CommoditySpotMarketMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transmission_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->transmission_time[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->base_currency_iso_code[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_ask_quote[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_bid_quote[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_closing_price_for_the_day[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_opening_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_low_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_high_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_clearing_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_trading_time[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Commodity Spot Market Message off the wire: 66 bytes from at, returning where the next byte lies */
static size_t decode_commodity_spot_market_message(CommoditySpotMarketMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->transmission_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->transmission_time[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->base_currency_iso_code[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_ask_quote[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_bid_quote[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_closing_price_for_the_day[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_opening_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_clearing_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_trading_time[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Commodity Spot Market Message lies on the wire at its own offset */
static void lies_commodity_spot_market_message(const CommoditySpotMarketMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->transmission_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 8 + i] == record->transmission_time[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 14 + i] == record->base_currency_iso_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 17 + i] == record->smbs_ask_quote[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 23 + i] == record->smbs_bid_quote[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 29 + i] == record->smbs_closing_price_for_the_day[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 35 + i] == record->smbs_opening_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 41 + i] == record->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 47 + i] == record->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 53 + i] == record->smbs_clearing_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 59 + i] == record->smbs_trading_time[i]); }
  assert(wire[at + 65] == record->end_keyword);
}

/* what was read of Commodity Spot Market Message is what was written, byte for byte */
static void equal_commodity_spot_market_message(const CommoditySpotMarketMessage *read, const CommoditySpotMarketMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->transmission_date[i] == written->transmission_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->transmission_time[i] == written->transmission_time[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->base_currency_iso_code[i] == written->base_currency_iso_code[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_ask_quote[i] == written->smbs_ask_quote[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_bid_quote[i] == written->smbs_bid_quote[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_closing_price_for_the_day[i] == written->smbs_closing_price_for_the_day[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_opening_price[i] == written->smbs_opening_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_low_price[i] == written->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_high_price[i] == written->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_clearing_price[i] == written->smbs_clearing_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_trading_time[i] == written->smbs_trading_time[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Commodity Spot Market Message: written and read back, then read and written back */
static void check_commodity_spot_market_message(void) {
  CommoditySpotMarketMessage sent;
  CommoditySpotMarketMessage got;
  uint8_t wire[66];
  uint8_t again[66];

  any_commodity_spot_market_message(&sent);
  assert(encode_commodity_spot_market_message(&sent, wire, 0) == 66);
  lies_commodity_spot_market_message(&sent, wire, 0);
  assert(decode_commodity_spot_market_message(&got, wire, 0) == 66);
  equal_commodity_spot_market_message(&got, &sent);

  for (size_t i = 0; i < 66; i++) { wire[i] = arbitrary(); }
  assert(decode_commodity_spot_market_message(&got, wire, 0) == 66);
  assert(encode_commodity_spot_market_message(&got, again, 0) == 66);
  for (size_t i = 0; i < 66; i++) { assert(again[i] == wire[i]); }
}

/* ---- Usd Hourly Status Message: 71 bytes ------------------------------------- */

/* KRW/USD hourly transaction status of the previous day, 02:00 base. */
typedef struct {
  uint8_t trading_date[8];        /* bytes 0 to 7 */
  uint8_t trading_time_range[9];  /* bytes 8 to 16 */
  uint8_t smbs_low_price[6];      /* bytes 17 to 22 */
  uint8_t smbs_high_price[6];     /* bytes 23 to 28 */
  uint8_t volume_sp[6];           /* bytes 29 to 34 */
  uint8_t filler_35[35];          /* bytes 35 to 69 */
  uint8_t end_keyword;            /* byte 70 */
} UsdHourlyStatusMessage;

/* any Usd Hourly Status Message at all: every byte one the checker chooses */
static void any_usd_hourly_status_message(UsdHourlyStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->trading_time_range[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->volume_sp[i] = arbitrary(); }
  for (size_t i = 0; i < 35; i++) { record->filler_35[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Usd Hourly Status Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_usd_hourly_status_message(const UsdHourlyStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->trading_time_range[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_low_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_high_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->volume_sp[i]; }
  for (size_t i = 0; i < 35; i++) { wire[at++] = record->filler_35[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Usd Hourly Status Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_usd_hourly_status_message(UsdHourlyStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->trading_time_range[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->volume_sp[i] = wire[at++]; }
  for (size_t i = 0; i < 35; i++) { record->filler_35[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Usd Hourly Status Message lies on the wire at its own offset */
static void lies_usd_hourly_status_message(const UsdHourlyStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 8 + i] == record->trading_time_range[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 17 + i] == record->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 23 + i] == record->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 29 + i] == record->volume_sp[i]); }
  for (size_t i = 0; i < 35; i++) { assert(wire[at + 35 + i] == record->filler_35[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Usd Hourly Status Message is what was written, byte for byte */
static void equal_usd_hourly_status_message(const UsdHourlyStatusMessage *read, const UsdHourlyStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->trading_time_range[i] == written->trading_time_range[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_low_price[i] == written->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_high_price[i] == written->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->volume_sp[i] == written->volume_sp[i]); }
  for (size_t i = 0; i < 35; i++) { assert(read->filler_35[i] == written->filler_35[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Usd Hourly Status Message: written and read back, then read and written back */
static void check_usd_hourly_status_message(void) {
  UsdHourlyStatusMessage sent;
  UsdHourlyStatusMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_usd_hourly_status_message(&sent);
  assert(encode_usd_hourly_status_message(&sent, wire, 0) == 71);
  lies_usd_hourly_status_message(&sent, wire, 0);
  assert(decode_usd_hourly_status_message(&got, wire, 0) == 71);
  equal_usd_hourly_status_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_usd_hourly_status_message(&got, wire, 0) == 71);
  assert(encode_usd_hourly_status_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Usd Hourly Status 1530 Message: 71 bytes -------------------------------- */

/* KRW/USD hourly transaction status of the previous day, 15:30 base. */
typedef struct {
  uint8_t trading_date[8];        /* bytes 0 to 7 */
  uint8_t trading_time_range[9];  /* bytes 8 to 16 */
  uint8_t smbs_low_price[6];      /* bytes 17 to 22 */
  uint8_t smbs_high_price[6];     /* bytes 23 to 28 */
  uint8_t volume_sp[6];           /* bytes 29 to 34 */
  uint8_t filler_35[35];          /* bytes 35 to 69 */
  uint8_t end_keyword;            /* byte 70 */
} UsdHourlyStatus1530Message;

/* any Usd Hourly Status 1530 Message at all: every byte one the checker chooses */
static void any_usd_hourly_status1530_message(UsdHourlyStatus1530Message *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->trading_time_range[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->volume_sp[i] = arbitrary(); }
  for (size_t i = 0; i < 35; i++) { record->filler_35[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Usd Hourly Status 1530 Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_usd_hourly_status1530_message(const UsdHourlyStatus1530Message *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->trading_time_range[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_low_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_high_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->volume_sp[i]; }
  for (size_t i = 0; i < 35; i++) { wire[at++] = record->filler_35[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Usd Hourly Status 1530 Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_usd_hourly_status1530_message(UsdHourlyStatus1530Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->trading_time_range[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->volume_sp[i] = wire[at++]; }
  for (size_t i = 0; i < 35; i++) { record->filler_35[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Usd Hourly Status 1530 Message lies on the wire at its own offset */
static void lies_usd_hourly_status1530_message(const UsdHourlyStatus1530Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 8 + i] == record->trading_time_range[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 17 + i] == record->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 23 + i] == record->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 29 + i] == record->volume_sp[i]); }
  for (size_t i = 0; i < 35; i++) { assert(wire[at + 35 + i] == record->filler_35[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Usd Hourly Status 1530 Message is what was written, byte for byte */
static void equal_usd_hourly_status1530_message(const UsdHourlyStatus1530Message *read, const UsdHourlyStatus1530Message *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->trading_time_range[i] == written->trading_time_range[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_low_price[i] == written->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_high_price[i] == written->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->volume_sp[i] == written->volume_sp[i]); }
  for (size_t i = 0; i < 35; i++) { assert(read->filler_35[i] == written->filler_35[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Usd Hourly Status 1530 Message: written and read back, then read and written back */
static void check_usd_hourly_status1530_message(void) {
  UsdHourlyStatus1530Message sent;
  UsdHourlyStatus1530Message got;
  uint8_t wire[71];
  uint8_t again[71];

  any_usd_hourly_status1530_message(&sent);
  assert(encode_usd_hourly_status1530_message(&sent, wire, 0) == 71);
  lies_usd_hourly_status1530_message(&sent, wire, 0);
  assert(decode_usd_hourly_status1530_message(&got, wire, 0) == 71);
  equal_usd_hourly_status1530_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_usd_hourly_status1530_message(&got, wire, 0) == 71);
  assert(encode_usd_hourly_status1530_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Usd Daily Price Message: 71 bytes --------------------------------------- */

/* KRW/USD open, high, low and close of the previous day by maturity, 02:00 base. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t maturity_type_code[2];             /* bytes 8 to 9 */
  uint8_t maturity_date_settlement_date[8];  /* bytes 10 to 17 */
  uint8_t smbs_low_price[6];                 /* bytes 18 to 23 */
  uint8_t smbs_high_price[6];                /* bytes 24 to 29 */
  uint8_t smbs_opening_price[6];             /* bytes 30 to 35 */
  uint8_t close_rate[6];                     /* bytes 36 to 41 */
  uint8_t filler_28[28];                     /* bytes 42 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} UsdDailyPriceMessage;

/* any Usd Daily Price Message at all: every byte one the checker chooses */
static void any_usd_daily_price_message(UsdDailyPriceMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_opening_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->close_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 28; i++) { record->filler_28[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Usd Daily Price Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_usd_daily_price_message(const UsdDailyPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date_settlement_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_low_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_high_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_opening_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->close_rate[i]; }
  for (size_t i = 0; i < 28; i++) { wire[at++] = record->filler_28[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Usd Daily Price Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_usd_daily_price_message(UsdDailyPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_opening_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->close_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 28; i++) { record->filler_28[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Usd Daily Price Message lies on the wire at its own offset */
static void lies_usd_daily_price_message(const UsdDailyPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 24 + i] == record->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 30 + i] == record->smbs_opening_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 36 + i] == record->close_rate[i]); }
  for (size_t i = 0; i < 28; i++) { assert(wire[at + 42 + i] == record->filler_28[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Usd Daily Price Message is what was written, byte for byte */
static void equal_usd_daily_price_message(const UsdDailyPriceMessage *read, const UsdDailyPriceMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date_settlement_date[i] == written->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_low_price[i] == written->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_high_price[i] == written->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_opening_price[i] == written->smbs_opening_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->close_rate[i] == written->close_rate[i]); }
  for (size_t i = 0; i < 28; i++) { assert(read->filler_28[i] == written->filler_28[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Usd Daily Price Message: written and read back, then read and written back */
static void check_usd_daily_price_message(void) {
  UsdDailyPriceMessage sent;
  UsdDailyPriceMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_usd_daily_price_message(&sent);
  assert(encode_usd_daily_price_message(&sent, wire, 0) == 71);
  lies_usd_daily_price_message(&sent, wire, 0);
  assert(decode_usd_daily_price_message(&got, wire, 0) == 71);
  equal_usd_daily_price_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_usd_daily_price_message(&got, wire, 0) == 71);
  assert(encode_usd_daily_price_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Usd Daily Price 1530 Message: 71 bytes ---------------------------------- */

/* KRW/USD open, high, low and 15:30 rate of the previous day, 15:30 base. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t maturity_type_code[2];             /* bytes 8 to 9 */
  uint8_t maturity_date_settlement_date[8];  /* bytes 10 to 17 */
  uint8_t smbs_low_price[6];                 /* bytes 18 to 23 */
  uint8_t smbs_high_price[6];                /* bytes 24 to 29 */
  uint8_t smbs_opening_price[6];             /* bytes 30 to 35 */
  uint8_t rate_at_1530[6];                   /* bytes 36 to 41 */
  uint8_t filler_28[28];                     /* bytes 42 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} UsdDailyPrice1530Message;

/* any Usd Daily Price 1530 Message at all: every byte one the checker chooses */
static void any_usd_daily_price1530_message(UsdDailyPrice1530Message *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_opening_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->rate_at_1530[i] = arbitrary(); }
  for (size_t i = 0; i < 28; i++) { record->filler_28[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Usd Daily Price 1530 Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_usd_daily_price1530_message(const UsdDailyPrice1530Message *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date_settlement_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_low_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_high_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_opening_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->rate_at_1530[i]; }
  for (size_t i = 0; i < 28; i++) { wire[at++] = record->filler_28[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Usd Daily Price 1530 Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_usd_daily_price1530_message(UsdDailyPrice1530Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_opening_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->rate_at_1530[i] = wire[at++]; }
  for (size_t i = 0; i < 28; i++) { record->filler_28[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Usd Daily Price 1530 Message lies on the wire at its own offset */
static void lies_usd_daily_price1530_message(const UsdDailyPrice1530Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 24 + i] == record->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 30 + i] == record->smbs_opening_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 36 + i] == record->rate_at_1530[i]); }
  for (size_t i = 0; i < 28; i++) { assert(wire[at + 42 + i] == record->filler_28[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Usd Daily Price 1530 Message is what was written, byte for byte */
static void equal_usd_daily_price1530_message(const UsdDailyPrice1530Message *read, const UsdDailyPrice1530Message *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date_settlement_date[i] == written->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_low_price[i] == written->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_high_price[i] == written->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_opening_price[i] == written->smbs_opening_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->rate_at_1530[i] == written->rate_at_1530[i]); }
  for (size_t i = 0; i < 28; i++) { assert(read->filler_28[i] == written->filler_28[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Usd Daily Price 1530 Message: written and read back, then read and written back */
static void check_usd_daily_price1530_message(void) {
  UsdDailyPrice1530Message sent;
  UsdDailyPrice1530Message got;
  uint8_t wire[71];
  uint8_t again[71];

  any_usd_daily_price1530_message(&sent);
  assert(encode_usd_daily_price1530_message(&sent, wire, 0) == 71);
  lies_usd_daily_price1530_message(&sent, wire, 0);
  assert(decode_usd_daily_price1530_message(&got, wire, 0) == 71);
  equal_usd_daily_price1530_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_usd_daily_price1530_message(&got, wire, 0) == 71);
  assert(encode_usd_daily_price1530_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Usd Daily Average Message: 71 bytes ------------------------------------- */

/* KRW/USD average trades of the previous day by maturity, 02:00 base. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t maturity_type_code[2];             /* bytes 8 to 9 */
  uint8_t maturity_date_settlement_date[8];  /* bytes 10 to 17 */
  uint8_t volume_sp[6];                      /* bytes 18 to 23 */
  uint8_t average_rate[7];                   /* bytes 24 to 30 */
  uint8_t mar[6];                            /* bytes 31 to 36 */
  uint8_t filler_33[33];                     /* bytes 37 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} UsdDailyAverageMessage;

/* any Usd Daily Average Message at all: every byte one the checker chooses */
static void any_usd_daily_average_message(UsdDailyAverageMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->volume_sp[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->average_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->mar[i] = arbitrary(); }
  for (size_t i = 0; i < 33; i++) { record->filler_33[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Usd Daily Average Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_usd_daily_average_message(const UsdDailyAverageMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date_settlement_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->volume_sp[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->average_rate[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->mar[i]; }
  for (size_t i = 0; i < 33; i++) { wire[at++] = record->filler_33[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Usd Daily Average Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_usd_daily_average_message(UsdDailyAverageMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->volume_sp[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->average_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->mar[i] = wire[at++]; }
  for (size_t i = 0; i < 33; i++) { record->filler_33[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Usd Daily Average Message lies on the wire at its own offset */
static void lies_usd_daily_average_message(const UsdDailyAverageMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->volume_sp[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 24 + i] == record->average_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 31 + i] == record->mar[i]); }
  for (size_t i = 0; i < 33; i++) { assert(wire[at + 37 + i] == record->filler_33[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Usd Daily Average Message is what was written, byte for byte */
static void equal_usd_daily_average_message(const UsdDailyAverageMessage *read, const UsdDailyAverageMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date_settlement_date[i] == written->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->volume_sp[i] == written->volume_sp[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->average_rate[i] == written->average_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->mar[i] == written->mar[i]); }
  for (size_t i = 0; i < 33; i++) { assert(read->filler_33[i] == written->filler_33[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Usd Daily Average Message: written and read back, then read and written back */
static void check_usd_daily_average_message(void) {
  UsdDailyAverageMessage sent;
  UsdDailyAverageMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_usd_daily_average_message(&sent);
  assert(encode_usd_daily_average_message(&sent, wire, 0) == 71);
  lies_usd_daily_average_message(&sent, wire, 0);
  assert(decode_usd_daily_average_message(&got, wire, 0) == 71);
  equal_usd_daily_average_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_usd_daily_average_message(&got, wire, 0) == 71);
  assert(encode_usd_daily_average_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Usd Daily Average 1530 Message: 71 bytes -------------------------------- */

/* KRW/USD average trades of the previous day, 15:30 base. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t maturity_type_code[2];             /* bytes 8 to 9 */
  uint8_t maturity_date_settlement_date[8];  /* bytes 10 to 17 */
  uint8_t volume_sp[6];                      /* bytes 18 to 23 */
  uint8_t average_rate[7];                   /* bytes 24 to 30 */
  uint8_t mar[6];                            /* bytes 31 to 36 */
  uint8_t filler_33[33];                     /* bytes 37 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} UsdDailyAverage1530Message;

/* any Usd Daily Average 1530 Message at all: every byte one the checker chooses */
static void any_usd_daily_average1530_message(UsdDailyAverage1530Message *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->volume_sp[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->average_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->mar[i] = arbitrary(); }
  for (size_t i = 0; i < 33; i++) { record->filler_33[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Usd Daily Average 1530 Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_usd_daily_average1530_message(const UsdDailyAverage1530Message *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date_settlement_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->volume_sp[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->average_rate[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->mar[i]; }
  for (size_t i = 0; i < 33; i++) { wire[at++] = record->filler_33[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Usd Daily Average 1530 Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_usd_daily_average1530_message(UsdDailyAverage1530Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->volume_sp[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->average_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->mar[i] = wire[at++]; }
  for (size_t i = 0; i < 33; i++) { record->filler_33[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Usd Daily Average 1530 Message lies on the wire at its own offset */
static void lies_usd_daily_average1530_message(const UsdDailyAverage1530Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->volume_sp[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 24 + i] == record->average_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 31 + i] == record->mar[i]); }
  for (size_t i = 0; i < 33; i++) { assert(wire[at + 37 + i] == record->filler_33[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Usd Daily Average 1530 Message is what was written, byte for byte */
static void equal_usd_daily_average1530_message(const UsdDailyAverage1530Message *read, const UsdDailyAverage1530Message *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date_settlement_date[i] == written->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->volume_sp[i] == written->volume_sp[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->average_rate[i] == written->average_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->mar[i] == written->mar[i]); }
  for (size_t i = 0; i < 33; i++) { assert(read->filler_33[i] == written->filler_33[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Usd Daily Average 1530 Message: written and read back, then read and written back */
static void check_usd_daily_average1530_message(void) {
  UsdDailyAverage1530Message sent;
  UsdDailyAverage1530Message got;
  uint8_t wire[71];
  uint8_t again[71];

  any_usd_daily_average1530_message(&sent);
  assert(encode_usd_daily_average1530_message(&sent, wire, 0) == 71);
  lies_usd_daily_average1530_message(&sent, wire, 0);
  assert(decode_usd_daily_average1530_message(&got, wire, 0) == 71);
  equal_usd_daily_average1530_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_usd_daily_average1530_message(&got, wire, 0) == 71);
  assert(encode_usd_daily_average1530_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cross Rate Message: 71 bytes -------------------------------------------- */

/* Announced exchange rates and cross rates. */
typedef struct {
  uint8_t announced_date[8];     /* bytes 0 to 7 */
  uint8_t currency_iso_code[3];  /* bytes 8 to 10 */
  uint8_t cross_rate[10];        /* bytes 11 to 20 */
  uint8_t exchange_rate[7];      /* bytes 21 to 27 */
  uint8_t filler_42[42];         /* bytes 28 to 69 */
  uint8_t end_keyword;           /* byte 70 */
} CrossRateMessage;

/* any Cross Rate Message at all: every byte one the checker chooses */
static void any_cross_rate_message(CrossRateMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->announced_date[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency_iso_code[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->cross_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->exchange_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 42; i++) { record->filler_42[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Cross Rate Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_cross_rate_message(const CrossRateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->announced_date[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency_iso_code[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->cross_rate[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->exchange_rate[i]; }
  for (size_t i = 0; i < 42; i++) { wire[at++] = record->filler_42[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Cross Rate Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_cross_rate_message(CrossRateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->announced_date[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency_iso_code[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->cross_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->exchange_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 42; i++) { record->filler_42[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Cross Rate Message lies on the wire at its own offset */
static void lies_cross_rate_message(const CrossRateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->announced_date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 8 + i] == record->currency_iso_code[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 11 + i] == record->cross_rate[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 21 + i] == record->exchange_rate[i]); }
  for (size_t i = 0; i < 42; i++) { assert(wire[at + 28 + i] == record->filler_42[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Cross Rate Message is what was written, byte for byte */
static void equal_cross_rate_message(const CrossRateMessage *read, const CrossRateMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->announced_date[i] == written->announced_date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency_iso_code[i] == written->currency_iso_code[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->cross_rate[i] == written->cross_rate[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->exchange_rate[i] == written->exchange_rate[i]); }
  for (size_t i = 0; i < 42; i++) { assert(read->filler_42[i] == written->filler_42[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Cross Rate Message: written and read back, then read and written back */
static void check_cross_rate_message(void) {
  CrossRateMessage sent;
  CrossRateMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_cross_rate_message(&sent);
  assert(encode_cross_rate_message(&sent, wire, 0) == 71);
  lies_cross_rate_message(&sent, wire, 0);
  assert(decode_cross_rate_message(&got, wire, 0) == 71);
  equal_cross_rate_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_cross_rate_message(&got, wire, 0) == 71);
  assert(encode_cross_rate_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Swap Daily Message: 71 bytes -------------------------------------------- */

/* Swap trades of the previous day by maturity. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t maturity_type_code[2];             /* bytes 8 to 9 */
  uint8_t maturity_date_settlement_date[8];  /* bytes 10 to 17 */
  uint8_t swap_low_rate[5];                  /* bytes 18 to 22 */
  uint8_t swap_high_rate[5];                 /* bytes 23 to 27 */
  uint8_t swap_open_rate[5];                 /* bytes 28 to 32 */
  uint8_t swap_close_rate[5];                /* bytes 33 to 37 */
  uint8_t swap_average_rate[5];              /* bytes 38 to 42 */
  uint8_t swap_volume[6];                    /* bytes 43 to 48 */
  uint8_t filler_21[21];                     /* bytes 49 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} SwapDailyMessage;

/* any Swap Daily Message at all: every byte one the checker chooses */
static void any_swap_daily_message(SwapDailyMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->swap_low_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->swap_high_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->swap_open_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->swap_close_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->swap_average_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->swap_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 21; i++) { record->filler_21[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Swap Daily Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_swap_daily_message(const SwapDailyMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date_settlement_date[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->swap_low_rate[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->swap_high_rate[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->swap_open_rate[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->swap_close_rate[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->swap_average_rate[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->swap_volume[i]; }
  for (size_t i = 0; i < 21; i++) { wire[at++] = record->filler_21[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Swap Daily Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_swap_daily_message(SwapDailyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->swap_low_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->swap_high_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->swap_open_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->swap_close_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->swap_average_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->swap_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 21; i++) { record->filler_21[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Swap Daily Message lies on the wire at its own offset */
static void lies_swap_daily_message(const SwapDailyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 18 + i] == record->swap_low_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 23 + i] == record->swap_high_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 28 + i] == record->swap_open_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 33 + i] == record->swap_close_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 38 + i] == record->swap_average_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 43 + i] == record->swap_volume[i]); }
  for (size_t i = 0; i < 21; i++) { assert(wire[at + 49 + i] == record->filler_21[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Swap Daily Message is what was written, byte for byte */
static void equal_swap_daily_message(const SwapDailyMessage *read, const SwapDailyMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date_settlement_date[i] == written->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->swap_low_rate[i] == written->swap_low_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->swap_high_rate[i] == written->swap_high_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->swap_open_rate[i] == written->swap_open_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->swap_close_rate[i] == written->swap_close_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->swap_average_rate[i] == written->swap_average_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->swap_volume[i] == written->swap_volume[i]); }
  for (size_t i = 0; i < 21; i++) { assert(read->filler_21[i] == written->filler_21[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Swap Daily Message: written and read back, then read and written back */
static void check_swap_daily_message(void) {
  SwapDailyMessage sent;
  SwapDailyMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_swap_daily_message(&sent);
  assert(encode_swap_daily_message(&sent, wire, 0) == 71);
  lies_swap_daily_message(&sent, wire, 0);
  assert(decode_swap_daily_message(&got, wire, 0) == 71);
  equal_swap_daily_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_swap_daily_message(&got, wire, 0) == 71);
  assert(encode_swap_daily_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Monthly Average Rate Message: 71 bytes ---------------------------------- */

/* Monthly average base exchange rate, last business day of the month. */
typedef struct {
  uint8_t announced_date[8];       /* bytes 0 to 7 */
  uint8_t base_year_and_month[7];  /* bytes 8 to 14 */
  uint8_t exchange_rate[7];        /* bytes 15 to 21 */
  uint8_t filler_48[48];           /* bytes 22 to 69 */
  uint8_t end_keyword;             /* byte 70 */
} MonthlyAverageRateMessage;

/* any Monthly Average Rate Message at all: every byte one the checker chooses */
static void any_monthly_average_rate_message(MonthlyAverageRateMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->announced_date[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->base_year_and_month[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->exchange_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 48; i++) { record->filler_48[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Monthly Average Rate Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_monthly_average_rate_message(const MonthlyAverageRateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->announced_date[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->base_year_and_month[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->exchange_rate[i]; }
  for (size_t i = 0; i < 48; i++) { wire[at++] = record->filler_48[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Monthly Average Rate Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_monthly_average_rate_message(MonthlyAverageRateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->announced_date[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->base_year_and_month[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->exchange_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 48; i++) { record->filler_48[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Monthly Average Rate Message lies on the wire at its own offset */
static void lies_monthly_average_rate_message(const MonthlyAverageRateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->announced_date[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 8 + i] == record->base_year_and_month[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 15 + i] == record->exchange_rate[i]); }
  for (size_t i = 0; i < 48; i++) { assert(wire[at + 22 + i] == record->filler_48[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Monthly Average Rate Message is what was written, byte for byte */
static void equal_monthly_average_rate_message(const MonthlyAverageRateMessage *read, const MonthlyAverageRateMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->announced_date[i] == written->announced_date[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->base_year_and_month[i] == written->base_year_and_month[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->exchange_rate[i] == written->exchange_rate[i]); }
  for (size_t i = 0; i < 48; i++) { assert(read->filler_48[i] == written->filler_48[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Monthly Average Rate Message: written and read back, then read and written back */
static void check_monthly_average_rate_message(void) {
  MonthlyAverageRateMessage sent;
  MonthlyAverageRateMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_monthly_average_rate_message(&sent);
  assert(encode_monthly_average_rate_message(&sent, wire, 0) == 71);
  lies_monthly_average_rate_message(&sent, wire, 0);
  assert(decode_monthly_average_rate_message(&got, wire, 0) == 71);
  equal_monthly_average_rate_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_monthly_average_rate_message(&got, wire, 0) == 71);
  assert(encode_monthly_average_rate_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Foreign Currency Daily Price Message: 71 bytes -------------------------- */

/* Foreign currency daily open, high, low and close. */
typedef struct {
  uint8_t trading_date[8];                 /* bytes 0 to 7 */
  uint8_t currency_iso_code[3];            /* bytes 8 to 10 */
  uint8_t open_rate[8];                    /* bytes 11 to 18 */
  uint8_t high_rate[8];                    /* bytes 19 to 26 */
  uint8_t low_rate[8];                     /* bytes 27 to 34 */
  uint8_t foreign_currency_close_rate[8];  /* bytes 35 to 42 */
  uint8_t filler_27[27];                   /* bytes 43 to 69 */
  uint8_t end_keyword;                     /* byte 70 */
} ForeignCurrencyDailyPriceMessage;

/* any Foreign Currency Daily Price Message at all: every byte one the checker chooses */
static void any_foreign_currency_daily_price_message(ForeignCurrencyDailyPriceMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency_iso_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->open_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->high_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->low_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->foreign_currency_close_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 27; i++) { record->filler_27[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Foreign Currency Daily Price Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_foreign_currency_daily_price_message(const ForeignCurrencyDailyPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency_iso_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->open_rate[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high_rate[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low_rate[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->foreign_currency_close_rate[i]; }
  for (size_t i = 0; i < 27; i++) { wire[at++] = record->filler_27[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Foreign Currency Daily Price Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_foreign_currency_daily_price_message(ForeignCurrencyDailyPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency_iso_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->open_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->high_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->low_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->foreign_currency_close_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 27; i++) { record->filler_27[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Foreign Currency Daily Price Message lies on the wire at its own offset */
static void lies_foreign_currency_daily_price_message(const ForeignCurrencyDailyPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 8 + i] == record->currency_iso_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 11 + i] == record->open_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 19 + i] == record->high_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 27 + i] == record->low_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 35 + i] == record->foreign_currency_close_rate[i]); }
  for (size_t i = 0; i < 27; i++) { assert(wire[at + 43 + i] == record->filler_27[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Foreign Currency Daily Price Message is what was written, byte for byte */
static void equal_foreign_currency_daily_price_message(const ForeignCurrencyDailyPriceMessage *read, const ForeignCurrencyDailyPriceMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency_iso_code[i] == written->currency_iso_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->open_rate[i] == written->open_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->high_rate[i] == written->high_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->low_rate[i] == written->low_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->foreign_currency_close_rate[i] == written->foreign_currency_close_rate[i]); }
  for (size_t i = 0; i < 27; i++) { assert(read->filler_27[i] == written->filler_27[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Foreign Currency Daily Price Message: written and read back, then read and written back */
static void check_foreign_currency_daily_price_message(void) {
  ForeignCurrencyDailyPriceMessage sent;
  ForeignCurrencyDailyPriceMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_foreign_currency_daily_price_message(&sent);
  assert(encode_foreign_currency_daily_price_message(&sent, wire, 0) == 71);
  lies_foreign_currency_daily_price_message(&sent, wire, 0);
  assert(decode_foreign_currency_daily_price_message(&got, wire, 0) == 71);
  equal_foreign_currency_daily_price_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_foreign_currency_daily_price_message(&got, wire, 0) == 71);
  assert(encode_foreign_currency_daily_price_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Foreign Currency Daily Average Message: 71 bytes ------------------------ */

/* Foreign currency daily average, volumes and London and Singapore rates. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t currency_iso_code[3];              /* bytes 8 to 10 */
  uint8_t foreign_currency_average_rate[7];  /* bytes 11 to 17 */
  uint8_t on_volume[7];                      /* bytes 18 to 24 */
  uint8_t total_volume[7];                   /* bytes 25 to 31 */
  uint8_t libor[7];                          /* bytes 32 to 38 */
  uint8_t sibor[7];                          /* bytes 39 to 45 */
  uint8_t filler_24[24];                     /* bytes 46 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} ForeignCurrencyDailyAverageMessage;

/* any Foreign Currency Daily Average Message at all: every byte one the checker chooses */
static void any_foreign_currency_daily_average_message(ForeignCurrencyDailyAverageMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency_iso_code[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->foreign_currency_average_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->on_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->total_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->libor[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->sibor[i] = arbitrary(); }
  for (size_t i = 0; i < 24; i++) { record->filler_24[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Foreign Currency Daily Average Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_foreign_currency_daily_average_message(const ForeignCurrencyDailyAverageMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency_iso_code[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->foreign_currency_average_rate[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->on_volume[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->total_volume[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->libor[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->sibor[i]; }
  for (size_t i = 0; i < 24; i++) { wire[at++] = record->filler_24[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Foreign Currency Daily Average Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_foreign_currency_daily_average_message(ForeignCurrencyDailyAverageMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency_iso_code[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->foreign_currency_average_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->on_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->total_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->libor[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->sibor[i] = wire[at++]; }
  for (size_t i = 0; i < 24; i++) { record->filler_24[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Foreign Currency Daily Average Message lies on the wire at its own offset */
static void lies_foreign_currency_daily_average_message(const ForeignCurrencyDailyAverageMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 8 + i] == record->currency_iso_code[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 11 + i] == record->foreign_currency_average_rate[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 18 + i] == record->on_volume[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 25 + i] == record->total_volume[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 32 + i] == record->libor[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 39 + i] == record->sibor[i]); }
  for (size_t i = 0; i < 24; i++) { assert(wire[at + 46 + i] == record->filler_24[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Foreign Currency Daily Average Message is what was written, byte for byte */
static void equal_foreign_currency_daily_average_message(const ForeignCurrencyDailyAverageMessage *read, const ForeignCurrencyDailyAverageMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency_iso_code[i] == written->currency_iso_code[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->foreign_currency_average_rate[i] == written->foreign_currency_average_rate[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->on_volume[i] == written->on_volume[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->total_volume[i] == written->total_volume[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->libor[i] == written->libor[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->sibor[i] == written->sibor[i]); }
  for (size_t i = 0; i < 24; i++) { assert(read->filler_24[i] == written->filler_24[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Foreign Currency Daily Average Message: written and read back, then read and written back */
static void check_foreign_currency_daily_average_message(void) {
  ForeignCurrencyDailyAverageMessage sent;
  ForeignCurrencyDailyAverageMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_foreign_currency_daily_average_message(&sent);
  assert(encode_foreign_currency_daily_average_message(&sent, wire, 0) == 71);
  lies_foreign_currency_daily_average_message(&sent, wire, 0);
  assert(decode_foreign_currency_daily_average_message(&got, wire, 0) == 71);
  equal_foreign_currency_daily_average_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_foreign_currency_daily_average_message(&got, wire, 0) == 71);
  assert(encode_foreign_currency_daily_average_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Commodity Spot Batch Final Message: 71 bytes ---------------------------- */

/* Final record of a job: the record after the Job Code is filled with 9. */
typedef struct {
  uint8_t final_record_fill[70];  /* bytes 0 to 69 */
  uint8_t end_keyword;            /* byte 70 */
} CommoditySpotBatchFinalMessage;

/* any Commodity Spot Batch Final Message at all: every byte one the checker chooses */
static void any_commodity_spot_batch_final_message(CommoditySpotBatchFinalMessage *record) {
  for (size_t i = 0; i < 70; i++) { record->final_record_fill[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Commodity Spot Batch Final Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_commodity_spot_batch_final_message(const CommoditySpotBatchFinalMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 70; i++) { wire[at++] = record->final_record_fill[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Commodity Spot Batch Final Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_commodity_spot_batch_final_message(CommoditySpotBatchFinalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 70; i++) { record->final_record_fill[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Commodity Spot Batch Final Message lies on the wire at its own offset */
static void lies_commodity_spot_batch_final_message(const CommoditySpotBatchFinalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 70; i++) { assert(wire[at + 0 + i] == record->final_record_fill[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Commodity Spot Batch Final Message is what was written, byte for byte */
static void equal_commodity_spot_batch_final_message(const CommoditySpotBatchFinalMessage *read, const CommoditySpotBatchFinalMessage *written) {
  for (size_t i = 0; i < 70; i++) { assert(read->final_record_fill[i] == written->final_record_fill[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Commodity Spot Batch Final Message: written and read back, then read and written back */
static void check_commodity_spot_batch_final_message(void) {
  CommoditySpotBatchFinalMessage sent;
  CommoditySpotBatchFinalMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_commodity_spot_batch_final_message(&sent);
  assert(encode_commodity_spot_batch_final_message(&sent, wire, 0) == 71);
  lies_commodity_spot_batch_final_message(&sent, wire, 0);
  assert(decode_commodity_spot_batch_final_message(&got, wire, 0) == 71);
  equal_commodity_spot_batch_final_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_commodity_spot_batch_final_message(&got, wire, 0) == 71);
  assert(encode_commodity_spot_batch_final_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Usd Hourly Status Real Time Message: 71 bytes --------------------------- */

/* KRW/USD hourly transaction status. */
typedef struct {
  uint8_t trading_date[8];        /* bytes 0 to 7 */
  uint8_t trading_time_range[9];  /* bytes 8 to 16 */
  uint8_t smbs_low_price[6];      /* bytes 17 to 22 */
  uint8_t smbs_high_price[6];     /* bytes 23 to 28 */
  uint8_t filler_41[41];          /* bytes 29 to 69 */
  uint8_t end_keyword;            /* byte 70 */
} UsdHourlyStatusRealTimeMessage;

/* any Usd Hourly Status Real Time Message at all: every byte one the checker chooses */
static void any_usd_hourly_status_real_time_message(UsdHourlyStatusRealTimeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 9; i++) { record->trading_time_range[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 41; i++) { record->filler_41[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Usd Hourly Status Real Time Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_usd_hourly_status_real_time_message(const UsdHourlyStatusRealTimeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->trading_time_range[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_low_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_high_price[i]; }
  for (size_t i = 0; i < 41; i++) { wire[at++] = record->filler_41[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Usd Hourly Status Real Time Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_usd_hourly_status_real_time_message(UsdHourlyStatusRealTimeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 9; i++) { record->trading_time_range[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 41; i++) { record->filler_41[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Usd Hourly Status Real Time Message lies on the wire at its own offset */
static void lies_usd_hourly_status_real_time_message(const UsdHourlyStatusRealTimeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 8 + i] == record->trading_time_range[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 17 + i] == record->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 23 + i] == record->smbs_high_price[i]); }
  for (size_t i = 0; i < 41; i++) { assert(wire[at + 29 + i] == record->filler_41[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Usd Hourly Status Real Time Message is what was written, byte for byte */
static void equal_usd_hourly_status_real_time_message(const UsdHourlyStatusRealTimeMessage *read, const UsdHourlyStatusRealTimeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 9; i++) { assert(read->trading_time_range[i] == written->trading_time_range[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_low_price[i] == written->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_high_price[i] == written->smbs_high_price[i]); }
  for (size_t i = 0; i < 41; i++) { assert(read->filler_41[i] == written->filler_41[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Usd Hourly Status Real Time Message: written and read back, then read and written back */
static void check_usd_hourly_status_real_time_message(void) {
  UsdHourlyStatusRealTimeMessage sent;
  UsdHourlyStatusRealTimeMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_usd_hourly_status_real_time_message(&sent);
  assert(encode_usd_hourly_status_real_time_message(&sent, wire, 0) == 71);
  lies_usd_hourly_status_real_time_message(&sent, wire, 0);
  assert(decode_usd_hourly_status_real_time_message(&got, wire, 0) == 71);
  equal_usd_hourly_status_real_time_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_usd_hourly_status_real_time_message(&got, wire, 0) == 71);
  assert(encode_usd_hourly_status_real_time_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Usd Order Status Message: 71 bytes -------------------------------------- */

/* KRW/USD orders received by maturity. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t maturity_type_code[2];             /* bytes 8 to 9 */
  uint8_t maturity_date_settlement_date[8];  /* bytes 10 to 17 */
  uint8_t bid_best[6];                       /* bytes 18 to 23 */
  uint8_t offer_best[6];                     /* bytes 24 to 29 */
  uint8_t bid_volume[6];                     /* bytes 30 to 35 */
  uint8_t offer_volume[6];                   /* bytes 36 to 41 */
  uint8_t previous_rate[6];                  /* bytes 42 to 47 */
  uint8_t update_time[6];                    /* bytes 48 to 53 */
  uint8_t filler_16[16];                     /* bytes 54 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} UsdOrderStatusMessage;

/* any Usd Order Status Message at all: every byte one the checker chooses */
static void any_usd_order_status_message(UsdOrderStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->bid_best[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->offer_best[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->bid_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->offer_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->previous_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->update_time[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->filler_16[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Usd Order Status Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_usd_order_status_message(const UsdOrderStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date_settlement_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->bid_best[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->offer_best[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->bid_volume[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->offer_volume[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->previous_rate[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->update_time[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->filler_16[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Usd Order Status Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_usd_order_status_message(UsdOrderStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->bid_best[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->offer_best[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->bid_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->offer_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->previous_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->update_time[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->filler_16[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Usd Order Status Message lies on the wire at its own offset */
static void lies_usd_order_status_message(const UsdOrderStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->bid_best[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 24 + i] == record->offer_best[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 30 + i] == record->bid_volume[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 36 + i] == record->offer_volume[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 42 + i] == record->previous_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 48 + i] == record->update_time[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 54 + i] == record->filler_16[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Usd Order Status Message is what was written, byte for byte */
static void equal_usd_order_status_message(const UsdOrderStatusMessage *read, const UsdOrderStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date_settlement_date[i] == written->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->bid_best[i] == written->bid_best[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->offer_best[i] == written->offer_best[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->bid_volume[i] == written->bid_volume[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->offer_volume[i] == written->offer_volume[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->previous_rate[i] == written->previous_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->update_time[i] == written->update_time[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->filler_16[i] == written->filler_16[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Usd Order Status Message: written and read back, then read and written back */
static void check_usd_order_status_message(void) {
  UsdOrderStatusMessage sent;
  UsdOrderStatusMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_usd_order_status_message(&sent);
  assert(encode_usd_order_status_message(&sent, wire, 0) == 71);
  lies_usd_order_status_message(&sent, wire, 0);
  assert(decode_usd_order_status_message(&got, wire, 0) == 71);
  equal_usd_order_status_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_usd_order_status_message(&got, wire, 0) == 71);
  assert(encode_usd_order_status_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Usd Trade Status Message: 71 bytes -------------------------------------- */

/* KRW/USD trades by maturity. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t maturity_type_code[2];             /* bytes 8 to 9 */
  uint8_t maturity_date_settlement_date[8];  /* bytes 10 to 17 */
  uint8_t smbs_low_price[6];                 /* bytes 18 to 23 */
  uint8_t smbs_high_price[6];                /* bytes 24 to 29 */
  uint8_t smbs_opening_price[6];             /* bytes 30 to 35 */
  uint8_t close_rate[6];                     /* bytes 36 to 41 */
  uint8_t execution_time[6];                 /* bytes 42 to 47 */
  uint8_t filler_22[22];                     /* bytes 48 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} UsdTradeStatusMessage;

/* any Usd Trade Status Message at all: every byte one the checker chooses */
static void any_usd_trade_status_message(UsdTradeStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_opening_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->close_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->execution_time[i] = arbitrary(); }
  for (size_t i = 0; i < 22; i++) { record->filler_22[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Usd Trade Status Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_usd_trade_status_message(const UsdTradeStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date_settlement_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_low_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_high_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_opening_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->close_rate[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->execution_time[i]; }
  for (size_t i = 0; i < 22; i++) { wire[at++] = record->filler_22[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Usd Trade Status Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_usd_trade_status_message(UsdTradeStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_opening_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->close_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->execution_time[i] = wire[at++]; }
  for (size_t i = 0; i < 22; i++) { record->filler_22[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Usd Trade Status Message lies on the wire at its own offset */
static void lies_usd_trade_status_message(const UsdTradeStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 24 + i] == record->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 30 + i] == record->smbs_opening_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 36 + i] == record->close_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 42 + i] == record->execution_time[i]); }
  for (size_t i = 0; i < 22; i++) { assert(wire[at + 48 + i] == record->filler_22[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Usd Trade Status Message is what was written, byte for byte */
static void equal_usd_trade_status_message(const UsdTradeStatusMessage *read, const UsdTradeStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date_settlement_date[i] == written->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_low_price[i] == written->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_high_price[i] == written->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_opening_price[i] == written->smbs_opening_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->close_rate[i] == written->close_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->execution_time[i] == written->execution_time[i]); }
  for (size_t i = 0; i < 22; i++) { assert(read->filler_22[i] == written->filler_22[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Usd Trade Status Message: written and read back, then read and written back */
static void check_usd_trade_status_message(void) {
  UsdTradeStatusMessage sent;
  UsdTradeStatusMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_usd_trade_status_message(&sent);
  assert(encode_usd_trade_status_message(&sent, wire, 0) == 71);
  lies_usd_trade_status_message(&sent, wire, 0);
  assert(decode_usd_trade_status_message(&got, wire, 0) == 71);
  equal_usd_trade_status_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_usd_trade_status_message(&got, wire, 0) == 71);
  assert(encode_usd_trade_status_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Swap Order Status Message: 71 bytes ------------------------------------- */

/* Swap orders received by maturity, 15:30 base. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t maturity_type_code[2];             /* bytes 8 to 9 */
  uint8_t maturity_date_settlement_date[8];  /* bytes 10 to 17 */
  uint8_t swap_bid_best[5];                  /* bytes 18 to 22 */
  uint8_t swap_offer_best[5];                /* bytes 23 to 27 */
  uint8_t swap_bid_volume[6];                /* bytes 28 to 33 */
  uint8_t swap_offer_volume[6];              /* bytes 34 to 39 */
  uint8_t swap_prev_rate[5];                 /* bytes 40 to 44 */
  uint8_t filler_25[25];                     /* bytes 45 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} SwapOrderStatusMessage;

/* any Swap Order Status Message at all: every byte one the checker chooses */
static void any_swap_order_status_message(SwapOrderStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->swap_bid_best[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->swap_offer_best[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->swap_bid_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->swap_offer_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->swap_prev_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->filler_25[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Swap Order Status Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_swap_order_status_message(const SwapOrderStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date_settlement_date[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->swap_bid_best[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->swap_offer_best[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->swap_bid_volume[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->swap_offer_volume[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->swap_prev_rate[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->filler_25[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Swap Order Status Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_swap_order_status_message(SwapOrderStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->swap_bid_best[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->swap_offer_best[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->swap_bid_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->swap_offer_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->swap_prev_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->filler_25[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Swap Order Status Message lies on the wire at its own offset */
static void lies_swap_order_status_message(const SwapOrderStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 18 + i] == record->swap_bid_best[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 23 + i] == record->swap_offer_best[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 28 + i] == record->swap_bid_volume[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 34 + i] == record->swap_offer_volume[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 40 + i] == record->swap_prev_rate[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 45 + i] == record->filler_25[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Swap Order Status Message is what was written, byte for byte */
static void equal_swap_order_status_message(const SwapOrderStatusMessage *read, const SwapOrderStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date_settlement_date[i] == written->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->swap_bid_best[i] == written->swap_bid_best[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->swap_offer_best[i] == written->swap_offer_best[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->swap_bid_volume[i] == written->swap_bid_volume[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->swap_offer_volume[i] == written->swap_offer_volume[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->swap_prev_rate[i] == written->swap_prev_rate[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->filler_25[i] == written->filler_25[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Swap Order Status Message: written and read back, then read and written back */
static void check_swap_order_status_message(void) {
  SwapOrderStatusMessage sent;
  SwapOrderStatusMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_swap_order_status_message(&sent);
  assert(encode_swap_order_status_message(&sent, wire, 0) == 71);
  lies_swap_order_status_message(&sent, wire, 0);
  assert(decode_swap_order_status_message(&got, wire, 0) == 71);
  equal_swap_order_status_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_swap_order_status_message(&got, wire, 0) == 71);
  assert(encode_swap_order_status_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Swap Order Status 0200 Message: 71 bytes -------------------------------- */

/* Swap orders received by maturity, 02:00 base. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t maturity_type_code[2];             /* bytes 8 to 9 */
  uint8_t maturity_date_settlement_date[8];  /* bytes 10 to 17 */
  uint8_t smbs_swap_best_offer_amt[5];       /* bytes 18 to 22 */
  uint8_t smbs_swap_best_bid_amt[5];         /* bytes 23 to 27 */
  uint8_t smbs_swap_best_offer_vol[6];       /* bytes 28 to 33 */
  uint8_t smbs_swap_best_bid_vol[6];         /* bytes 34 to 39 */
  uint8_t smbs_swap_previous_rate[5];        /* bytes 40 to 44 */
  uint8_t order_time[6];                     /* bytes 45 to 50 */
  uint8_t filler_19[19];                     /* bytes 51 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} SwapOrderStatus0200Message;

/* any Swap Order Status 0200 Message at all: every byte one the checker chooses */
static void any_swap_order_status0200_message(SwapOrderStatus0200Message *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->smbs_swap_best_offer_amt[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->smbs_swap_best_bid_amt[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_swap_best_offer_vol[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_swap_best_bid_vol[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->smbs_swap_previous_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->order_time[i] = arbitrary(); }
  for (size_t i = 0; i < 19; i++) { record->filler_19[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Swap Order Status 0200 Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_swap_order_status0200_message(const SwapOrderStatus0200Message *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date_settlement_date[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->smbs_swap_best_offer_amt[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->smbs_swap_best_bid_amt[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_swap_best_offer_vol[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_swap_best_bid_vol[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->smbs_swap_previous_rate[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->order_time[i]; }
  for (size_t i = 0; i < 19; i++) { wire[at++] = record->filler_19[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Swap Order Status 0200 Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_swap_order_status0200_message(SwapOrderStatus0200Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->smbs_swap_best_offer_amt[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->smbs_swap_best_bid_amt[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_swap_best_offer_vol[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_swap_best_bid_vol[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->smbs_swap_previous_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->order_time[i] = wire[at++]; }
  for (size_t i = 0; i < 19; i++) { record->filler_19[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Swap Order Status 0200 Message lies on the wire at its own offset */
static void lies_swap_order_status0200_message(const SwapOrderStatus0200Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 18 + i] == record->smbs_swap_best_offer_amt[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 23 + i] == record->smbs_swap_best_bid_amt[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 28 + i] == record->smbs_swap_best_offer_vol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 34 + i] == record->smbs_swap_best_bid_vol[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 40 + i] == record->smbs_swap_previous_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 45 + i] == record->order_time[i]); }
  for (size_t i = 0; i < 19; i++) { assert(wire[at + 51 + i] == record->filler_19[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Swap Order Status 0200 Message is what was written, byte for byte */
static void equal_swap_order_status0200_message(const SwapOrderStatus0200Message *read, const SwapOrderStatus0200Message *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date_settlement_date[i] == written->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->smbs_swap_best_offer_amt[i] == written->smbs_swap_best_offer_amt[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->smbs_swap_best_bid_amt[i] == written->smbs_swap_best_bid_amt[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_swap_best_offer_vol[i] == written->smbs_swap_best_offer_vol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_swap_best_bid_vol[i] == written->smbs_swap_best_bid_vol[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->smbs_swap_previous_rate[i] == written->smbs_swap_previous_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->order_time[i] == written->order_time[i]); }
  for (size_t i = 0; i < 19; i++) { assert(read->filler_19[i] == written->filler_19[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Swap Order Status 0200 Message: written and read back, then read and written back */
static void check_swap_order_status0200_message(void) {
  SwapOrderStatus0200Message sent;
  SwapOrderStatus0200Message got;
  uint8_t wire[71];
  uint8_t again[71];

  any_swap_order_status0200_message(&sent);
  assert(encode_swap_order_status0200_message(&sent, wire, 0) == 71);
  lies_swap_order_status0200_message(&sent, wire, 0);
  assert(decode_swap_order_status0200_message(&got, wire, 0) == 71);
  equal_swap_order_status0200_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_swap_order_status0200_message(&got, wire, 0) == 71);
  assert(encode_swap_order_status0200_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Swap Trade Status Message: 71 bytes ------------------------------------- */

/* Swap trades by maturity. No longer generated since v1.21 (2026-09-14). */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t maturity_type_code[2];             /* bytes 8 to 9 */
  uint8_t maturity_date_settlement_date[8];  /* bytes 10 to 17 */
  uint8_t swap_low_rate[5];                  /* bytes 18 to 22 */
  uint8_t swap_high_rate[5];                 /* bytes 23 to 27 */
  uint8_t swap_open_rate[5];                 /* bytes 28 to 32 */
  uint8_t swap_close_rate[5];                /* bytes 33 to 37 */
  uint8_t filler_32[32];                     /* bytes 38 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} SwapTradeStatusMessage;

/* any Swap Trade Status Message at all: every byte one the checker chooses */
static void any_swap_trade_status_message(SwapTradeStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->swap_low_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->swap_high_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->swap_open_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->swap_close_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->filler_32[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Swap Trade Status Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_swap_trade_status_message(const SwapTradeStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date_settlement_date[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->swap_low_rate[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->swap_high_rate[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->swap_open_rate[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->swap_close_rate[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->filler_32[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Swap Trade Status Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_swap_trade_status_message(SwapTradeStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->swap_low_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->swap_high_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->swap_open_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->swap_close_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->filler_32[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Swap Trade Status Message lies on the wire at its own offset */
static void lies_swap_trade_status_message(const SwapTradeStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 18 + i] == record->swap_low_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 23 + i] == record->swap_high_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 28 + i] == record->swap_open_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 33 + i] == record->swap_close_rate[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 38 + i] == record->filler_32[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Swap Trade Status Message is what was written, byte for byte */
static void equal_swap_trade_status_message(const SwapTradeStatusMessage *read, const SwapTradeStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date_settlement_date[i] == written->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->swap_low_rate[i] == written->swap_low_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->swap_high_rate[i] == written->swap_high_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->swap_open_rate[i] == written->swap_open_rate[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->swap_close_rate[i] == written->swap_close_rate[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->filler_32[i] == written->filler_32[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Swap Trade Status Message: written and read back, then read and written back */
static void check_swap_trade_status_message(void) {
  SwapTradeStatusMessage sent;
  SwapTradeStatusMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_swap_trade_status_message(&sent);
  assert(encode_swap_trade_status_message(&sent, wire, 0) == 71);
  lies_swap_trade_status_message(&sent, wire, 0);
  assert(decode_swap_trade_status_message(&got, wire, 0) == 71);
  equal_swap_trade_status_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_swap_trade_status_message(&got, wire, 0) == 71);
  assert(encode_swap_trade_status_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Usd Hourly Quote Message: 71 bytes -------------------------------------- */

/* Spot exchange bid and offer quotes, hourly. */
typedef struct {
  uint8_t trading_date[8];        /* bytes 0 to 7 */
  uint8_t trading_time_short[4];  /* bytes 8 to 11 */
  uint8_t smbs_ask_quote[6];      /* bytes 12 to 17 */
  uint8_t smbs_bid_quote[6];      /* bytes 18 to 23 */
  uint8_t filler_46[46];          /* bytes 24 to 69 */
  uint8_t end_keyword;            /* byte 70 */
} UsdHourlyQuoteMessage;

/* any Usd Hourly Quote Message at all: every byte one the checker chooses */
static void any_usd_hourly_quote_message(UsdHourlyQuoteMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trading_time_short[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_ask_quote[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_bid_quote[i] = arbitrary(); }
  for (size_t i = 0; i < 46; i++) { record->filler_46[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Usd Hourly Quote Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_usd_hourly_quote_message(const UsdHourlyQuoteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_time_short[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_ask_quote[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_bid_quote[i]; }
  for (size_t i = 0; i < 46; i++) { wire[at++] = record->filler_46[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Usd Hourly Quote Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_usd_hourly_quote_message(UsdHourlyQuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trading_time_short[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_ask_quote[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_bid_quote[i] = wire[at++]; }
  for (size_t i = 0; i < 46; i++) { record->filler_46[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Usd Hourly Quote Message lies on the wire at its own offset */
static void lies_usd_hourly_quote_message(const UsdHourlyQuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->trading_time_short[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 12 + i] == record->smbs_ask_quote[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->smbs_bid_quote[i]); }
  for (size_t i = 0; i < 46; i++) { assert(wire[at + 24 + i] == record->filler_46[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Usd Hourly Quote Message is what was written, byte for byte */
static void equal_usd_hourly_quote_message(const UsdHourlyQuoteMessage *read, const UsdHourlyQuoteMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trading_time_short[i] == written->trading_time_short[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_ask_quote[i] == written->smbs_ask_quote[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_bid_quote[i] == written->smbs_bid_quote[i]); }
  for (size_t i = 0; i < 46; i++) { assert(read->filler_46[i] == written->filler_46[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Usd Hourly Quote Message: written and read back, then read and written back */
static void check_usd_hourly_quote_message(void) {
  UsdHourlyQuoteMessage sent;
  UsdHourlyQuoteMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_usd_hourly_quote_message(&sent);
  assert(encode_usd_hourly_quote_message(&sent, wire, 0) == 71);
  lies_usd_hourly_quote_message(&sent, wire, 0);
  assert(decode_usd_hourly_quote_message(&got, wire, 0) == 71);
  equal_usd_hourly_quote_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_usd_hourly_quote_message(&got, wire, 0) == 71);
  assert(encode_usd_hourly_quote_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Foreign Currency Order Status Message: 71 bytes ------------------------- */

/* Foreign currency orders received by maturity. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t currency_iso_code[3];              /* bytes 8 to 10 */
  uint8_t maturity_type_code[2];             /* bytes 11 to 12 */
  uint8_t bid_rate[8];                       /* bytes 13 to 20 */
  uint8_t offer_rate[8];                     /* bytes 21 to 28 */
  uint8_t foreign_currency_bid_volume[7];    /* bytes 29 to 35 */
  uint8_t foreign_currency_offer_volume[7];  /* bytes 36 to 42 */
  uint8_t filler_27[27];                     /* bytes 43 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} ForeignCurrencyOrderStatusMessage;

/* any Foreign Currency Order Status Message at all: every byte one the checker chooses */
static void any_foreign_currency_order_status_message(ForeignCurrencyOrderStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency_iso_code[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->offer_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->foreign_currency_bid_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->foreign_currency_offer_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 27; i++) { record->filler_27[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Foreign Currency Order Status Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_foreign_currency_order_status_message(const ForeignCurrencyOrderStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency_iso_code[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_rate[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->offer_rate[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->foreign_currency_bid_volume[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->foreign_currency_offer_volume[i]; }
  for (size_t i = 0; i < 27; i++) { wire[at++] = record->filler_27[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Foreign Currency Order Status Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_foreign_currency_order_status_message(ForeignCurrencyOrderStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency_iso_code[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->offer_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->foreign_currency_bid_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->foreign_currency_offer_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 27; i++) { record->filler_27[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Foreign Currency Order Status Message lies on the wire at its own offset */
static void lies_foreign_currency_order_status_message(const ForeignCurrencyOrderStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 8 + i] == record->currency_iso_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 11 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 13 + i] == record->bid_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->offer_rate[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 29 + i] == record->foreign_currency_bid_volume[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 36 + i] == record->foreign_currency_offer_volume[i]); }
  for (size_t i = 0; i < 27; i++) { assert(wire[at + 43 + i] == record->filler_27[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Foreign Currency Order Status Message is what was written, byte for byte */
static void equal_foreign_currency_order_status_message(const ForeignCurrencyOrderStatusMessage *read, const ForeignCurrencyOrderStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency_iso_code[i] == written->currency_iso_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_rate[i] == written->bid_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->offer_rate[i] == written->offer_rate[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->foreign_currency_bid_volume[i] == written->foreign_currency_bid_volume[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->foreign_currency_offer_volume[i] == written->foreign_currency_offer_volume[i]); }
  for (size_t i = 0; i < 27; i++) { assert(read->filler_27[i] == written->filler_27[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Foreign Currency Order Status Message: written and read back, then read and written back */
static void check_foreign_currency_order_status_message(void) {
  ForeignCurrencyOrderStatusMessage sent;
  ForeignCurrencyOrderStatusMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_foreign_currency_order_status_message(&sent);
  assert(encode_foreign_currency_order_status_message(&sent, wire, 0) == 71);
  lies_foreign_currency_order_status_message(&sent, wire, 0);
  assert(decode_foreign_currency_order_status_message(&got, wire, 0) == 71);
  equal_foreign_currency_order_status_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_foreign_currency_order_status_message(&got, wire, 0) == 71);
  assert(encode_foreign_currency_order_status_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Usd Customer Rate Message: 71 bytes ------------------------------------- */

/* KRW/USD spot customer exchange rate. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t maturity_type_code[2];             /* bytes 8 to 9 */
  uint8_t maturity_date_settlement_date[8];  /* bytes 10 to 17 */
  uint8_t name_of_bank[10];                  /* bytes 18 to 27 */
  uint8_t offer_best[6];                     /* bytes 28 to 33 */
  uint8_t bid_best[6];                       /* bytes 34 to 39 */
  uint8_t smbs_low_price[6];                 /* bytes 40 to 45 */
  uint8_t smbs_high_price[6];                /* bytes 46 to 51 */
  uint8_t smbs_opening_price[6];             /* bytes 52 to 57 */
  uint8_t mar[6];                            /* bytes 58 to 63 */
  uint8_t update_time[6];                    /* bytes 64 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} UsdCustomerRateMessage;

/* any Usd Customer Rate Message at all: every byte one the checker chooses */
static void any_usd_customer_rate_message(UsdCustomerRateMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->name_of_bank[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->offer_best[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->bid_best[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_opening_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->mar[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->update_time[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Usd Customer Rate Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_usd_customer_rate_message(const UsdCustomerRateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date_settlement_date[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->name_of_bank[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->offer_best[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->bid_best[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_low_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_high_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_opening_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->mar[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->update_time[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Usd Customer Rate Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_usd_customer_rate_message(UsdCustomerRateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->name_of_bank[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->offer_best[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->bid_best[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_low_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_high_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_opening_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->mar[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->update_time[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Usd Customer Rate Message lies on the wire at its own offset */
static void lies_usd_customer_rate_message(const UsdCustomerRateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 18 + i] == record->name_of_bank[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 28 + i] == record->offer_best[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 34 + i] == record->bid_best[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 40 + i] == record->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 46 + i] == record->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 52 + i] == record->smbs_opening_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 58 + i] == record->mar[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 64 + i] == record->update_time[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Usd Customer Rate Message is what was written, byte for byte */
static void equal_usd_customer_rate_message(const UsdCustomerRateMessage *read, const UsdCustomerRateMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date_settlement_date[i] == written->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->name_of_bank[i] == written->name_of_bank[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->offer_best[i] == written->offer_best[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->bid_best[i] == written->bid_best[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_low_price[i] == written->smbs_low_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_high_price[i] == written->smbs_high_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_opening_price[i] == written->smbs_opening_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->mar[i] == written->mar[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->update_time[i] == written->update_time[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Usd Customer Rate Message: written and read back, then read and written back */
static void check_usd_customer_rate_message(void) {
  UsdCustomerRateMessage sent;
  UsdCustomerRateMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_usd_customer_rate_message(&sent);
  assert(encode_usd_customer_rate_message(&sent, wire, 0) == 71);
  lies_usd_customer_rate_message(&sent, wire, 0);
  assert(decode_usd_customer_rate_message(&got, wire, 0) == 71);
  equal_usd_customer_rate_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_usd_customer_rate_message(&got, wire, 0) == 71);
  assert(encode_usd_customer_rate_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Usd Interbank Clearing Rate Message: 71 bytes --------------------------- */

/* KRW/USD spot interbank settled exchange rate, every 30 minutes. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t maturity_type_code[2];             /* bytes 8 to 9 */
  uint8_t maturity_date_settlement_date[8];  /* bytes 10 to 17 */
  uint8_t trading_time_short[4];             /* bytes 18 to 21 */
  uint8_t smbs_clearing_price[6];            /* bytes 22 to 27 */
  uint8_t filler_42[42];                     /* bytes 28 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} UsdInterbankClearingRateMessage;

/* any Usd Interbank Clearing Rate Message at all: every byte one the checker chooses */
static void any_usd_interbank_clearing_rate_message(UsdInterbankClearingRateMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trading_time_short[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->smbs_clearing_price[i] = arbitrary(); }
  for (size_t i = 0; i < 42; i++) { record->filler_42[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Usd Interbank Clearing Rate Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_usd_interbank_clearing_rate_message(const UsdInterbankClearingRateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date_settlement_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_time_short[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->smbs_clearing_price[i]; }
  for (size_t i = 0; i < 42; i++) { wire[at++] = record->filler_42[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Usd Interbank Clearing Rate Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_usd_interbank_clearing_rate_message(UsdInterbankClearingRateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trading_time_short[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->smbs_clearing_price[i] = wire[at++]; }
  for (size_t i = 0; i < 42; i++) { record->filler_42[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Usd Interbank Clearing Rate Message lies on the wire at its own offset */
static void lies_usd_interbank_clearing_rate_message(const UsdInterbankClearingRateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->trading_time_short[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 22 + i] == record->smbs_clearing_price[i]); }
  for (size_t i = 0; i < 42; i++) { assert(wire[at + 28 + i] == record->filler_42[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Usd Interbank Clearing Rate Message is what was written, byte for byte */
static void equal_usd_interbank_clearing_rate_message(const UsdInterbankClearingRateMessage *read, const UsdInterbankClearingRateMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date_settlement_date[i] == written->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trading_time_short[i] == written->trading_time_short[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->smbs_clearing_price[i] == written->smbs_clearing_price[i]); }
  for (size_t i = 0; i < 42; i++) { assert(read->filler_42[i] == written->filler_42[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Usd Interbank Clearing Rate Message: written and read back, then read and written back */
static void check_usd_interbank_clearing_rate_message(void) {
  UsdInterbankClearingRateMessage sent;
  UsdInterbankClearingRateMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_usd_interbank_clearing_rate_message(&sent);
  assert(encode_usd_interbank_clearing_rate_message(&sent, wire, 0) == 71);
  lies_usd_interbank_clearing_rate_message(&sent, wire, 0);
  assert(decode_usd_interbank_clearing_rate_message(&got, wire, 0) == 71);
  equal_usd_interbank_clearing_rate_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_usd_interbank_clearing_rate_message(&got, wire, 0) == 71);
  assert(encode_usd_interbank_clearing_rate_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cnh Trade Status Message: 71 bytes -------------------------------------- */

/* KRW/CNH trades by maturity. */
typedef struct {
  uint8_t trading_date[8];                   /* bytes 0 to 7 */
  uint8_t maturity_type_code[2];             /* bytes 8 to 9 */
  uint8_t maturity_date_settlement_date[8];  /* bytes 10 to 17 */
  uint8_t cnh_low_rate[6];                   /* bytes 18 to 23 */
  uint8_t cnh_high_rate[6];                  /* bytes 24 to 29 */
  uint8_t cnh_open_rate[6];                  /* bytes 30 to 35 */
  uint8_t cnh_close_rate[6];                 /* bytes 36 to 41 */
  uint8_t trading_time_spot[6];              /* bytes 42 to 47 */
  uint8_t filler_22[22];                     /* bytes 48 to 69 */
  uint8_t end_keyword;                       /* byte 70 */
} CnhTradeStatusMessage;

/* any Cnh Trade Status Message at all: every byte one the checker chooses */
static void any_cnh_trade_status_message(CnhTradeStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->cnh_low_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->cnh_high_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->cnh_open_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->cnh_close_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->trading_time_spot[i] = arbitrary(); }
  for (size_t i = 0; i < 22; i++) { record->filler_22[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Cnh Trade Status Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_cnh_trade_status_message(const CnhTradeStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_type_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date_settlement_date[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->cnh_low_rate[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->cnh_high_rate[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->cnh_open_rate[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->cnh_close_rate[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->trading_time_spot[i]; }
  for (size_t i = 0; i < 22; i++) { wire[at++] = record->filler_22[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Cnh Trade Status Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_cnh_trade_status_message(CnhTradeStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_type_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date_settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->cnh_low_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->cnh_high_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->cnh_open_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->cnh_close_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->trading_time_spot[i] = wire[at++]; }
  for (size_t i = 0; i < 22; i++) { record->filler_22[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Cnh Trade Status Message lies on the wire at its own offset */
static void lies_cnh_trade_status_message(const CnhTradeStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 18 + i] == record->cnh_low_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 24 + i] == record->cnh_high_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 30 + i] == record->cnh_open_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 36 + i] == record->cnh_close_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 42 + i] == record->trading_time_spot[i]); }
  for (size_t i = 0; i < 22; i++) { assert(wire[at + 48 + i] == record->filler_22[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Cnh Trade Status Message is what was written, byte for byte */
static void equal_cnh_trade_status_message(const CnhTradeStatusMessage *read, const CnhTradeStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_type_code[i] == written->maturity_type_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date_settlement_date[i] == written->maturity_date_settlement_date[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->cnh_low_rate[i] == written->cnh_low_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->cnh_high_rate[i] == written->cnh_high_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->cnh_open_rate[i] == written->cnh_open_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->cnh_close_rate[i] == written->cnh_close_rate[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->trading_time_spot[i] == written->trading_time_spot[i]); }
  for (size_t i = 0; i < 22; i++) { assert(read->filler_22[i] == written->filler_22[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Cnh Trade Status Message: written and read back, then read and written back */
static void check_cnh_trade_status_message(void) {
  CnhTradeStatusMessage sent;
  CnhTradeStatusMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_cnh_trade_status_message(&sent);
  assert(encode_cnh_trade_status_message(&sent, wire, 0) == 71);
  lies_cnh_trade_status_message(&sent, wire, 0);
  assert(decode_cnh_trade_status_message(&got, wire, 0) == 71);
  equal_cnh_trade_status_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_cnh_trade_status_message(&got, wire, 0) == 71);
  assert(encode_cnh_trade_status_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Usd Time Weighted Average Message: 71 bytes ----------------------------- */

/* KRW/USD spot time weighted average at every hour, 02:00 base. */
typedef struct {
  uint8_t trading_date[8];      /* bytes 0 to 7 */
  uint8_t smbs_quote_time[4];   /* bytes 8 to 11 */
  uint8_t weighted_average[7];  /* bytes 12 to 18 */
  uint8_t filler_51[51];        /* bytes 19 to 69 */
  uint8_t end_keyword;          /* byte 70 */
} UsdTimeWeightedAverageMessage;

/* any Usd Time Weighted Average Message at all: every byte one the checker chooses */
static void any_usd_time_weighted_average_message(UsdTimeWeightedAverageMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->smbs_quote_time[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->weighted_average[i] = arbitrary(); }
  for (size_t i = 0; i < 51; i++) { record->filler_51[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Usd Time Weighted Average Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_usd_time_weighted_average_message(const UsdTimeWeightedAverageMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->smbs_quote_time[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->weighted_average[i]; }
  for (size_t i = 0; i < 51; i++) { wire[at++] = record->filler_51[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Usd Time Weighted Average Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_usd_time_weighted_average_message(UsdTimeWeightedAverageMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->trading_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->smbs_quote_time[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->weighted_average[i] = wire[at++]; }
  for (size_t i = 0; i < 51; i++) { record->filler_51[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Usd Time Weighted Average Message lies on the wire at its own offset */
static void lies_usd_time_weighted_average_message(const UsdTimeWeightedAverageMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->trading_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->smbs_quote_time[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 12 + i] == record->weighted_average[i]); }
  for (size_t i = 0; i < 51; i++) { assert(wire[at + 19 + i] == record->filler_51[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Usd Time Weighted Average Message is what was written, byte for byte */
static void equal_usd_time_weighted_average_message(const UsdTimeWeightedAverageMessage *read, const UsdTimeWeightedAverageMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->trading_date[i] == written->trading_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->smbs_quote_time[i] == written->smbs_quote_time[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->weighted_average[i] == written->weighted_average[i]); }
  for (size_t i = 0; i < 51; i++) { assert(read->filler_51[i] == written->filler_51[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Usd Time Weighted Average Message: written and read back, then read and written back */
static void check_usd_time_weighted_average_message(void) {
  UsdTimeWeightedAverageMessage sent;
  UsdTimeWeightedAverageMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_usd_time_weighted_average_message(&sent);
  assert(encode_usd_time_weighted_average_message(&sent, wire, 0) == 71);
  lies_usd_time_weighted_average_message(&sent, wire, 0);
  assert(decode_usd_time_weighted_average_message(&got, wire, 0) == 71);
  equal_usd_time_weighted_average_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_usd_time_weighted_average_message(&got, wire, 0) == 71);
  assert(encode_usd_time_weighted_average_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Commodity Spot Real Time Final Message: 71 bytes ------------------------ */

/* Final record of a job: the record after the Job Code is filled with 9. */
typedef struct {
  uint8_t final_record_fill[70];  /* bytes 0 to 69 */
  uint8_t end_keyword;            /* byte 70 */
} CommoditySpotRealTimeFinalMessage;

/* any Commodity Spot Real Time Final Message at all: every byte one the checker chooses */
static void any_commodity_spot_real_time_final_message(CommoditySpotRealTimeFinalMessage *record) {
  for (size_t i = 0; i < 70; i++) { record->final_record_fill[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Commodity Spot Real Time Final Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_commodity_spot_real_time_final_message(const CommoditySpotRealTimeFinalMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 70; i++) { wire[at++] = record->final_record_fill[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Commodity Spot Real Time Final Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_commodity_spot_real_time_final_message(CommoditySpotRealTimeFinalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 70; i++) { record->final_record_fill[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Commodity Spot Real Time Final Message lies on the wire at its own offset */
static void lies_commodity_spot_real_time_final_message(const CommoditySpotRealTimeFinalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 70; i++) { assert(wire[at + 0 + i] == record->final_record_fill[i]); }
  assert(wire[at + 70] == record->end_keyword);
}

/* what was read of Commodity Spot Real Time Final Message is what was written, byte for byte */
static void equal_commodity_spot_real_time_final_message(const CommoditySpotRealTimeFinalMessage *read, const CommoditySpotRealTimeFinalMessage *written) {
  for (size_t i = 0; i < 70; i++) { assert(read->final_record_fill[i] == written->final_record_fill[i]); }
  assert(read->end_keyword == written->end_keyword);
}

/* Commodity Spot Real Time Final Message: written and read back, then read and written back */
static void check_commodity_spot_real_time_final_message(void) {
  CommoditySpotRealTimeFinalMessage sent;
  CommoditySpotRealTimeFinalMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_commodity_spot_real_time_final_message(&sent);
  assert(encode_commodity_spot_real_time_final_message(&sent, wire, 0) == 71);
  lies_commodity_spot_real_time_final_message(&sent, wire, 0);
  assert(decode_commodity_spot_real_time_final_message(&got, wire, 0) == 71);
  equal_commodity_spot_real_time_final_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_commodity_spot_real_time_final_message(&got, wire, 0) == 71);
  assert(encode_commodity_spot_real_time_final_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Polling Data Message: 5 bytes ------------------------------------------- */

/* Polling Data. Transmitted at one-minute intervals. */
typedef struct {
  uint8_t current_time_1_minute_interval[4];  /* bytes 0 to 3 */
  uint8_t end_keyword;                        /* byte 4 */
} PollingDataMessage;

/* any Polling Data Message at all: every byte one the checker chooses */
static void any_polling_data_message(PollingDataMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->current_time_1_minute_interval[i] = arbitrary(); }
  record->end_keyword = arbitrary();
}

/* Polling Data Message to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_polling_data_message(const PollingDataMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->current_time_1_minute_interval[i]; }
  wire[at++] = record->end_keyword;

  return at;
}

/* Polling Data Message off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_polling_data_message(PollingDataMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->current_time_1_minute_interval[i] = wire[at++]; }
  record->end_keyword = wire[at++];

  return at;
}

/* every field of Polling Data Message lies on the wire at its own offset */
static void lies_polling_data_message(const PollingDataMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->current_time_1_minute_interval[i]); }
  assert(wire[at + 4] == record->end_keyword);
}

/* what was read of Polling Data Message is what was written, byte for byte */
static void equal_polling_data_message(const PollingDataMessage *read, const PollingDataMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->current_time_1_minute_interval[i] == written->current_time_1_minute_interval[i]); }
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

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_k_otc_issue_closing_message();
  check_k_otc_market_operation_message();
  check_k_otc_market_action_message();
  check_k_otc_quote_message();
  check_k_otc_order_filled_message();
  check_k_otc_issue_batch_message();
  check_k_otc_public_disclosure_batch_message();
  check_k_otc_public_disclosure_message();
  check_otc_bond_traded_info_message();
  check_otc_bond_trades_per_institution_message();
  check_otc_bond_types_per_investor_message();
  check_k_bond_message();
  check_otc_bond_final_quotes_yield_message();
  check_mkf_index_message();
  check_mkf_index_jpy_message();
  check_wisefn_index_message();
  check_kis_index_message();
  check_mkf_bond_index_message();
  check_kis_bond_index_message();
  check_kebi_bond_index_message();
  check_kabi_bond_index_message();
  check_nicepni_bond_index_message();
  check_domestic_etf_inav_message();
  check_domestic_etf_estimated_inav_message();
  check_global_etf_inav_message();
  check_etf_tracking_error_message();
  check_global_etf_tracking_error_message();
  check_etp_pdf_message();
  check_etp_operator_information_message();
  check_etp_transfer_agent_batch_message();
  check_etf_risk_appraisement_message();
  check_synthetic_etf_constituents_message();
  check_elw_investment_indicator_sensitivity_message();
  check_etn_iiv_message();
  check_etn_disparate_ratio_message();
  check_etn_transfer_agent_batch_message();
  check_etn_index_constituents_message();
  check_loan_transaction_available_quantity_message();
  check_foreigner_investment_information_message();
  check_foreigner_available_quantity_message();
  check_foreigner_preliminary_order_message();
  check_foreigner_confirmed_data_retransmission_message();
  check_foreigner_limit_reduction_message();
  check_foreigner_trading_settlement_message();
  check_bond_idb_negotiable_quotes_message();
  check_bond_idb_market_information_message();
  check_bond_idb_order_filled_message();
  check_bond_idb_open_message();
  check_bond_idb_close_message();
  check_lean_hog_representative_price_index_message();
  check_lean_hog_real_time_price_index_message();
  check_lean_hog_closing_price_index_message();
  check_commodity_spot_market_message();
  check_usd_hourly_status_message();
  check_usd_hourly_status1530_message();
  check_usd_daily_price_message();
  check_usd_daily_price1530_message();
  check_usd_daily_average_message();
  check_usd_daily_average1530_message();
  check_cross_rate_message();
  check_swap_daily_message();
  check_monthly_average_rate_message();
  check_foreign_currency_daily_price_message();
  check_foreign_currency_daily_average_message();
  check_commodity_spot_batch_final_message();
  check_usd_hourly_status_real_time_message();
  check_usd_order_status_message();
  check_usd_trade_status_message();
  check_swap_order_status_message();
  check_swap_order_status0200_message();
  check_swap_trade_status_message();
  check_usd_hourly_quote_message();
  check_foreign_currency_order_status_message();
  check_usd_customer_rate_message();
  check_usd_interbank_clearing_rate_message();
  check_cnh_trade_status_message();
  check_usd_time_weighted_average_message();
  check_commodity_spot_real_time_final_message();
  check_polling_data_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
