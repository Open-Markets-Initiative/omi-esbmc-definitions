// memx/memxoptions/memoirtop/MemxOptions_MemoirTop_v1_6_a.c
/*
 * The Members Exchange Member Order Information Record Top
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
 *   - a block whose stated length holds more than its fields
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

/* ---- Common Header: 18 bytes ------------------------------------------------- */

/* Common Header */
typedef struct {
  uint8_t message_type;        /* byte 0 */
  uint8_t header_length;       /* byte 1 */
  uint8_t session_id[8];       /* bytes 2 to 9 */
  uint8_t sequence_number[8];  /* bytes 10 to 17 */
} CommonHeader;

/* any Common Header at all: every byte one the checker chooses */
static void any_common_header(CommonHeader *record) {
  record->message_type = arbitrary();
  record->header_length = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->session_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = arbitrary(); }
}

/* Common Header to the wire: 18 bytes from at, returning where the next byte goes */
static size_t encode_common_header(const CommonHeader *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_type;
  wire[at++] = record->header_length;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->session_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sequence_number[i]; }

  return at;
}

/* Common Header off the wire: 18 bytes from at, returning where the next byte lies */
static size_t decode_common_header(CommonHeader *record, const uint8_t *wire, size_t at) {
  record->message_type = wire[at++];
  record->header_length = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->session_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Common Header lies on the wire at its own offset */
static void lies_common_header(const CommonHeader *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_type);
  assert(wire[at + 1] == record->header_length);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->sequence_number[i]); }
}

/* what was read of Common Header is what was written, byte for byte */
static void equal_common_header(const CommonHeader *read, const CommonHeader *written) {
  assert(read->message_type == written->message_type);
  assert(read->header_length == written->header_length);
  for (size_t i = 0; i < 8; i++) { assert(read->session_id[i] == written->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
}

/* Common Header: written and read back, then read and written back */
static void check_common_header(void) {
  CommonHeader sent;
  CommonHeader got;
  uint8_t wire[18];
  uint8_t again[18];

  any_common_header(&sent);
  assert(encode_common_header(&sent, wire, 0) == 18);
  lies_common_header(&sent, wire, 0);
  assert(decode_common_header(&got, wire, 0) == 18);
  equal_common_header(&got, &sent);

  for (size_t i = 0; i < 18; i++) { wire[i] = arbitrary(); }
  assert(decode_common_header(&got, wire, 0) == 18);
  assert(encode_common_header(&got, again, 0) == 18);
  for (size_t i = 0; i < 18; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sbe Header: 6 bytes ----------------------------------------------------- */

/* Sbe Header */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t template_id;      /* byte 2 */
  uint8_t schema_id;        /* byte 3 */
  uint8_t version[2];       /* bytes 4 to 5 */
} SbeHeader;

/* any Sbe Header at all: every byte one the checker chooses */
static void any_sbe_header(SbeHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  record->template_id = arbitrary();
  record->schema_id = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
}

/* Sbe Header to the wire: 6 bytes from at, returning where the next byte goes */
static size_t encode_sbe_header(const SbeHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  wire[at++] = record->template_id;
  wire[at++] = record->schema_id;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }

  return at;
}

/* Sbe Header off the wire: 6 bytes from at, returning where the next byte lies */
static size_t decode_sbe_header(SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  record->template_id = wire[at++];
  record->schema_id = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }

  return at;
}

/* every field of Sbe Header lies on the wire at its own offset */
static void lies_sbe_header(const SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  assert(wire[at + 2] == record->template_id);
  assert(wire[at + 3] == record->schema_id);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->version[i]); }
}

/* what was read of Sbe Header is what was written, byte for byte */
static void equal_sbe_header(const SbeHeader *read, const SbeHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  assert(read->template_id == written->template_id);
  assert(read->schema_id == written->schema_id);
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
}

/* Sbe Header: written and read back, then read and written back */
static void check_sbe_header(void) {
  SbeHeader sent;
  SbeHeader got;
  uint8_t wire[6];
  uint8_t again[6];

  any_sbe_header(&sent);
  assert(encode_sbe_header(&sent, wire, 0) == 6);
  lies_sbe_header(&sent, wire, 0);
  assert(decode_sbe_header(&got, wire, 0) == 6);
  equal_sbe_header(&got, &sent);

  for (size_t i = 0; i < 6; i++) { wire[i] = arbitrary(); }
  assert(decode_sbe_header(&got, wire, 0) == 6);
  assert(encode_sbe_header(&got, again, 0) == 6);
  for (size_t i = 0; i < 6; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instrument Directory Message: 56 bytes ---------------------------------- */

/* InstrumentDirectoryMessage */
typedef struct {
  uint8_t timestamp[8];          /* bytes 0 to 7 */
  uint8_t symbol[8];             /* bytes 8 to 15 */
  uint8_t options_product_type;  /* byte 16 */
  uint8_t underlier[6];          /* bytes 17 to 22 */
  uint8_t osi_root[6];           /* bytes 23 to 28 */
  uint8_t maturity_date[8];      /* bytes 29 to 36 */
  uint8_t strike_put_or_call;    /* byte 37 */
  uint8_t strike_price[8];       /* bytes 38 to 45 */
  uint8_t closing_only;          /* byte 46 */
  uint8_t closing_time[8];       /* bytes 47 to 54 */
  uint8_t is_test_symbol;        /* byte 55 */
} InstrumentDirectoryMessage;

/* any Instrument Directory Message at all: every byte one the checker chooses */
static void any_instrument_directory_message(InstrumentDirectoryMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  record->options_product_type = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->underlier[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->osi_root[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date[i] = arbitrary(); }
  record->strike_put_or_call = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
  record->closing_only = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->closing_time[i] = arbitrary(); }
  record->is_test_symbol = arbitrary();
}

/* Instrument Directory Message to the wire: 56 bytes from at, returning where the next byte goes */
static size_t encode_instrument_directory_message(const InstrumentDirectoryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->options_product_type;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->underlier[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->osi_root[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date[i]; }
  wire[at++] = record->strike_put_or_call;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }
  wire[at++] = record->closing_only;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->closing_time[i]; }
  wire[at++] = record->is_test_symbol;

  return at;
}

/* Instrument Directory Message off the wire: 56 bytes from at, returning where the next byte lies */
static size_t decode_instrument_directory_message(InstrumentDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  record->options_product_type = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->underlier[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->osi_root[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date[i] = wire[at++]; }
  record->strike_put_or_call = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }
  record->closing_only = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->closing_time[i] = wire[at++]; }
  record->is_test_symbol = wire[at++];

  return at;
}

/* every field of Instrument Directory Message lies on the wire at its own offset */
static void lies_instrument_directory_message(const InstrumentDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  assert(wire[at + 16] == record->options_product_type);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 17 + i] == record->underlier[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 23 + i] == record->osi_root[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->maturity_date[i]); }
  assert(wire[at + 37] == record->strike_put_or_call);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->strike_price[i]); }
  assert(wire[at + 46] == record->closing_only);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 47 + i] == record->closing_time[i]); }
  assert(wire[at + 55] == record->is_test_symbol);
}

/* what was read of Instrument Directory Message is what was written, byte for byte */
static void equal_instrument_directory_message(const InstrumentDirectoryMessage *read, const InstrumentDirectoryMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->options_product_type == written->options_product_type);
  for (size_t i = 0; i < 6; i++) { assert(read->underlier[i] == written->underlier[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->osi_root[i] == written->osi_root[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date[i] == written->maturity_date[i]); }
  assert(read->strike_put_or_call == written->strike_put_or_call);
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  assert(read->closing_only == written->closing_only);
  for (size_t i = 0; i < 8; i++) { assert(read->closing_time[i] == written->closing_time[i]); }
  assert(read->is_test_symbol == written->is_test_symbol);
}

/* Instrument Directory Message: written and read back, then read and written back */
static void check_instrument_directory_message(void) {
  InstrumentDirectoryMessage sent;
  InstrumentDirectoryMessage got;
  uint8_t wire[56];
  uint8_t again[56];

  any_instrument_directory_message(&sent);
  assert(encode_instrument_directory_message(&sent, wire, 0) == 56);
  lies_instrument_directory_message(&sent, wire, 0);
  assert(decode_instrument_directory_message(&got, wire, 0) == 56);
  equal_instrument_directory_message(&got, &sent);

  for (size_t i = 0; i < 56; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_directory_message(&got, wire, 0) == 56);
  assert(encode_instrument_directory_message(&got, again, 0) == 56);
  for (size_t i = 0; i < 56; i++) { assert(again[i] == wire[i]); }
}

/* ---- Options Instrument Status Message: 19 bytes ----------------------------- */

/* OptionsInstrumentStatusMessage */
typedef struct {
  uint8_t timestamp[8];                      /* bytes 0 to 7 */
  uint8_t symbol[8];                         /* bytes 8 to 15 */
  uint8_t instrument_trading_status;         /* byte 16 */
  uint8_t instrument_trading_status_reason;  /* byte 17 */
  uint8_t trading_session;                   /* byte 18 */
} OptionsInstrumentStatusMessage;

/* any Options Instrument Status Message at all: every byte one the checker chooses */
static void any_options_instrument_status_message(OptionsInstrumentStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  record->instrument_trading_status = arbitrary();
  record->instrument_trading_status_reason = arbitrary();
  record->trading_session = arbitrary();
}

/* Options Instrument Status Message to the wire: 19 bytes from at, returning where the next byte goes */
static size_t encode_options_instrument_status_message(const OptionsInstrumentStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  wire[at++] = record->instrument_trading_status;
  wire[at++] = record->instrument_trading_status_reason;
  wire[at++] = record->trading_session;

  return at;
}

/* Options Instrument Status Message off the wire: 19 bytes from at, returning where the next byte lies */
static size_t decode_options_instrument_status_message(OptionsInstrumentStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  record->instrument_trading_status = wire[at++];
  record->instrument_trading_status_reason = wire[at++];
  record->trading_session = wire[at++];

  return at;
}

/* every field of Options Instrument Status Message lies on the wire at its own offset */
static void lies_options_instrument_status_message(const OptionsInstrumentStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  assert(wire[at + 16] == record->instrument_trading_status);
  assert(wire[at + 17] == record->instrument_trading_status_reason);
  assert(wire[at + 18] == record->trading_session);
}

/* what was read of Options Instrument Status Message is what was written, byte for byte */
static void equal_options_instrument_status_message(const OptionsInstrumentStatusMessage *read, const OptionsInstrumentStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  assert(read->instrument_trading_status == written->instrument_trading_status);
  assert(read->instrument_trading_status_reason == written->instrument_trading_status_reason);
  assert(read->trading_session == written->trading_session);
}

/* Options Instrument Status Message: written and read back, then read and written back */
static void check_options_instrument_status_message(void) {
  OptionsInstrumentStatusMessage sent;
  OptionsInstrumentStatusMessage got;
  uint8_t wire[19];
  uint8_t again[19];

  any_options_instrument_status_message(&sent);
  assert(encode_options_instrument_status_message(&sent, wire, 0) == 19);
  lies_options_instrument_status_message(&sent, wire, 0);
  assert(decode_options_instrument_status_message(&got, wire, 0) == 19);
  equal_options_instrument_status_message(&got, &sent);

  for (size_t i = 0; i < 19; i++) { wire[i] = arbitrary(); }
  assert(decode_options_instrument_status_message(&got, wire, 0) == 19);
  assert(encode_options_instrument_status_message(&got, again, 0) == 19);
  for (size_t i = 0; i < 19; i++) { assert(again[i] == wire[i]); }
}

/* ---- Underlier Instrument Status Message: 15 bytes --------------------------- */

/* UnderlierInstrumentStatusMessage */
typedef struct {
  uint8_t timestamp[8];     /* bytes 0 to 7 */
  uint8_t trading_session;  /* byte 8 */
  uint8_t underlier[6];     /* bytes 9 to 14 */
} UnderlierInstrumentStatusMessage;

/* any Underlier Instrument Status Message at all: every byte one the checker chooses */
static void any_underlier_instrument_status_message(UnderlierInstrumentStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->trading_session = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->underlier[i] = arbitrary(); }
}

/* Underlier Instrument Status Message to the wire: 15 bytes from at, returning where the next byte goes */
static size_t encode_underlier_instrument_status_message(const UnderlierInstrumentStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->trading_session;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->underlier[i]; }

  return at;
}

/* Underlier Instrument Status Message off the wire: 15 bytes from at, returning where the next byte lies */
static size_t decode_underlier_instrument_status_message(UnderlierInstrumentStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->trading_session = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->underlier[i] = wire[at++]; }

  return at;
}

/* every field of Underlier Instrument Status Message lies on the wire at its own offset */
static void lies_underlier_instrument_status_message(const UnderlierInstrumentStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->trading_session);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 9 + i] == record->underlier[i]); }
}

/* what was read of Underlier Instrument Status Message is what was written, byte for byte */
static void equal_underlier_instrument_status_message(const UnderlierInstrumentStatusMessage *read, const UnderlierInstrumentStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->trading_session == written->trading_session);
  for (size_t i = 0; i < 6; i++) { assert(read->underlier[i] == written->underlier[i]); }
}

/* Underlier Instrument Status Message: written and read back, then read and written back */
static void check_underlier_instrument_status_message(void) {
  UnderlierInstrumentStatusMessage sent;
  UnderlierInstrumentStatusMessage got;
  uint8_t wire[15];
  uint8_t again[15];

  any_underlier_instrument_status_message(&sent);
  assert(encode_underlier_instrument_status_message(&sent, wire, 0) == 15);
  lies_underlier_instrument_status_message(&sent, wire, 0);
  assert(decode_underlier_instrument_status_message(&got, wire, 0) == 15);
  equal_underlier_instrument_status_message(&got, &sent);

  for (size_t i = 0; i < 15; i++) { wire[i] = arbitrary(); }
  assert(decode_underlier_instrument_status_message(&got, wire, 0) == 15);
  assert(encode_underlier_instrument_status_message(&got, again, 0) == 15);
  for (size_t i = 0; i < 15; i++) { assert(again[i] == wire[i]); }
}

/* ---- Broken Trade Message: 36 bytes ------------------------------------------ */

/* BrokenTradeMessage */
typedef struct {
  uint8_t timestamp[8];          /* bytes 0 to 7 */
  uint8_t symbol[8];             /* bytes 8 to 15 */
  uint8_t trade_id[8];           /* bytes 16 to 23 */
  uint8_t original_quantity[4];  /* bytes 24 to 27 */
  uint8_t original_price[8];     /* bytes 28 to 35 */
} BrokenTradeMessage;

/* any Broken Trade Message at all: every byte one the checker chooses */
static void any_broken_trade_message(BrokenTradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->original_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->original_price[i] = arbitrary(); }
}

/* Broken Trade Message to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_broken_trade_message(const BrokenTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->original_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->original_price[i]; }

  return at;
}

/* Broken Trade Message off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_broken_trade_message(BrokenTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->original_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->original_price[i] = wire[at++]; }

  return at;
}

/* every field of Broken Trade Message lies on the wire at its own offset */
static void lies_broken_trade_message(const BrokenTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->original_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->original_price[i]); }
}

/* what was read of Broken Trade Message is what was written, byte for byte */
static void equal_broken_trade_message(const BrokenTradeMessage *read, const BrokenTradeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->original_quantity[i] == written->original_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->original_price[i] == written->original_price[i]); }
}

/* Broken Trade Message: written and read back, then read and written back */
static void check_broken_trade_message(void) {
  BrokenTradeMessage sent;
  BrokenTradeMessage got;
  uint8_t wire[36];
  uint8_t again[36];

  any_broken_trade_message(&sent);
  assert(encode_broken_trade_message(&sent, wire, 0) == 36);
  lies_broken_trade_message(&sent, wire, 0);
  assert(decode_broken_trade_message(&got, wire, 0) == 36);
  equal_broken_trade_message(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_broken_trade_message(&got, wire, 0) == 36);
  assert(encode_broken_trade_message(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Corrected Trade Message: 48 bytes --------------------------------------- */

/* CorrectedTradeMessage */
typedef struct {
  uint8_t timestamp[8];           /* bytes 0 to 7 */
  uint8_t symbol[8];              /* bytes 8 to 15 */
  uint8_t trade_id[8];            /* bytes 16 to 23 */
  uint8_t original_quantity[4];   /* bytes 24 to 27 */
  uint8_t original_price[8];      /* bytes 28 to 35 */
  uint8_t corrected_quantity[4];  /* bytes 36 to 39 */
  uint8_t corrected_price[8];     /* bytes 40 to 47 */
} CorrectedTradeMessage;

/* any Corrected Trade Message at all: every byte one the checker chooses */
static void any_corrected_trade_message(CorrectedTradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->original_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->original_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->corrected_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->corrected_price[i] = arbitrary(); }
}

/* Corrected Trade Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_corrected_trade_message(const CorrectedTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->original_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->original_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->corrected_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->corrected_price[i]; }

  return at;
}

/* Corrected Trade Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_corrected_trade_message(CorrectedTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->original_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->original_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->corrected_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->corrected_price[i] = wire[at++]; }

  return at;
}

/* every field of Corrected Trade Message lies on the wire at its own offset */
static void lies_corrected_trade_message(const CorrectedTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->original_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->original_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->corrected_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->corrected_price[i]); }
}

/* what was read of Corrected Trade Message is what was written, byte for byte */
static void equal_corrected_trade_message(const CorrectedTradeMessage *read, const CorrectedTradeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->original_quantity[i] == written->original_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->original_price[i] == written->original_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->corrected_quantity[i] == written->corrected_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->corrected_price[i] == written->corrected_price[i]); }
}

/* Corrected Trade Message: written and read back, then read and written back */
static void check_corrected_trade_message(void) {
  CorrectedTradeMessage sent;
  CorrectedTradeMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_corrected_trade_message(&sent);
  assert(encode_corrected_trade_message(&sent, wire, 0) == 48);
  lies_corrected_trade_message(&sent, wire, 0);
  assert(decode_corrected_trade_message(&got, wire, 0) == 48);
  equal_corrected_trade_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_corrected_trade_message(&got, wire, 0) == 48);
  assert(encode_corrected_trade_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Snapshot Complete Message: 16 bytes ------------------------------------- */

/* SnapshotCompleteMessage */
typedef struct {
  uint8_t timestamp[8];              /* bytes 0 to 7 */
  uint8_t as_of_sequence_number[8];  /* bytes 8 to 15 */
} SnapshotCompleteMessage;

/* any Snapshot Complete Message at all: every byte one the checker chooses */
static void any_snapshot_complete_message(SnapshotCompleteMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->as_of_sequence_number[i] = arbitrary(); }
}

/* Snapshot Complete Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_snapshot_complete_message(const SnapshotCompleteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->as_of_sequence_number[i]; }

  return at;
}

/* Snapshot Complete Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_snapshot_complete_message(SnapshotCompleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->as_of_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Snapshot Complete Message lies on the wire at its own offset */
static void lies_snapshot_complete_message(const SnapshotCompleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->as_of_sequence_number[i]); }
}

/* what was read of Snapshot Complete Message is what was written, byte for byte */
static void equal_snapshot_complete_message(const SnapshotCompleteMessage *read, const SnapshotCompleteMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->as_of_sequence_number[i] == written->as_of_sequence_number[i]); }
}

/* Snapshot Complete Message: written and read back, then read and written back */
static void check_snapshot_complete_message(void) {
  SnapshotCompleteMessage sent;
  SnapshotCompleteMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_snapshot_complete_message(&sent);
  assert(encode_snapshot_complete_message(&sent, wire, 0) == 16);
  lies_snapshot_complete_message(&sent, wire, 0);
  assert(decode_snapshot_complete_message(&got, wire, 0) == 16);
  equal_snapshot_complete_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_snapshot_complete_message(&got, wire, 0) == 16);
  assert(encode_snapshot_complete_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Best Bid Offer Message: 48 bytes ---------------------------------------- */

/* BestBidOfferMessage */
typedef struct {
  uint8_t timestamp[8];         /* bytes 0 to 7 */
  uint8_t symbol[8];            /* bytes 8 to 15 */
  uint8_t total_bid_size[4];    /* bytes 16 to 19 */
  uint8_t cust_bid_size[4];     /* bytes 20 to 23 */
  uint8_t bid_price[8];         /* bytes 24 to 31 */
  uint8_t total_offer_size[4];  /* bytes 32 to 35 */
  uint8_t cust_offer_size[4];   /* bytes 36 to 39 */
  uint8_t offer_price[8];       /* bytes 40 to 47 */
} BestBidOfferMessage;

/* any Best Bid Offer Message at all: every byte one the checker chooses */
static void any_best_bid_offer_message(BestBidOfferMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cust_bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_offer_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cust_offer_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->offer_price[i] = arbitrary(); }
}

/* Best Bid Offer Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_best_bid_offer_message(const BestBidOfferMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_bid_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cust_bid_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_offer_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cust_offer_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->offer_price[i]; }

  return at;
}

/* Best Bid Offer Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_best_bid_offer_message(BestBidOfferMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cust_bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_offer_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cust_offer_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->offer_price[i] = wire[at++]; }

  return at;
}

/* every field of Best Bid Offer Message lies on the wire at its own offset */
static void lies_best_bid_offer_message(const BestBidOfferMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->total_bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->cust_bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->total_offer_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->cust_offer_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->offer_price[i]); }
}

/* what was read of Best Bid Offer Message is what was written, byte for byte */
static void equal_best_bid_offer_message(const BestBidOfferMessage *read, const BestBidOfferMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_bid_size[i] == written->total_bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cust_bid_size[i] == written->cust_bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_price[i] == written->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_offer_size[i] == written->total_offer_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cust_offer_size[i] == written->cust_offer_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->offer_price[i] == written->offer_price[i]); }
}

/* Best Bid Offer Message: written and read back, then read and written back */
static void check_best_bid_offer_message(void) {
  BestBidOfferMessage sent;
  BestBidOfferMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_best_bid_offer_message(&sent);
  assert(encode_best_bid_offer_message(&sent, wire, 0) == 48);
  lies_best_bid_offer_message(&sent, wire, 0);
  assert(decode_best_bid_offer_message(&got, wire, 0) == 48);
  equal_best_bid_offer_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_best_bid_offer_message(&got, wire, 0) == 48);
  assert(encode_best_bid_offer_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Best Bid Message: 32 bytes ---------------------------------------------- */

/* BestBidMessage */
typedef struct {
  uint8_t timestamp[8];       /* bytes 0 to 7 */
  uint8_t symbol[8];          /* bytes 8 to 15 */
  uint8_t total_bid_size[4];  /* bytes 16 to 19 */
  uint8_t cust_bid_size[4];   /* bytes 20 to 23 */
  uint8_t bid_price[8];       /* bytes 24 to 31 */
} BestBidMessage;

/* any Best Bid Message at all: every byte one the checker chooses */
static void any_best_bid_message(BestBidMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cust_bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = arbitrary(); }
}

/* Best Bid Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_best_bid_message(const BestBidMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_bid_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cust_bid_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_price[i]; }

  return at;
}

/* Best Bid Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_best_bid_message(BestBidMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cust_bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = wire[at++]; }

  return at;
}

/* every field of Best Bid Message lies on the wire at its own offset */
static void lies_best_bid_message(const BestBidMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->total_bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->cust_bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->bid_price[i]); }
}

/* what was read of Best Bid Message is what was written, byte for byte */
static void equal_best_bid_message(const BestBidMessage *read, const BestBidMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_bid_size[i] == written->total_bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cust_bid_size[i] == written->cust_bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_price[i] == written->bid_price[i]); }
}

/* Best Bid Message: written and read back, then read and written back */
static void check_best_bid_message(void) {
  BestBidMessage sent;
  BestBidMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_best_bid_message(&sent);
  assert(encode_best_bid_message(&sent, wire, 0) == 32);
  lies_best_bid_message(&sent, wire, 0);
  assert(decode_best_bid_message(&got, wire, 0) == 32);
  equal_best_bid_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_best_bid_message(&got, wire, 0) == 32);
  assert(encode_best_bid_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Best Offer Message: 32 bytes -------------------------------------------- */

/* BestOfferMessage */
typedef struct {
  uint8_t timestamp[8];         /* bytes 0 to 7 */
  uint8_t symbol[8];            /* bytes 8 to 15 */
  uint8_t total_offer_size[4];  /* bytes 16 to 19 */
  uint8_t cust_offer_size[4];   /* bytes 20 to 23 */
  uint8_t offer_price[8];       /* bytes 24 to 31 */
} BestOfferMessage;

/* any Best Offer Message at all: every byte one the checker chooses */
static void any_best_offer_message(BestOfferMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_offer_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cust_offer_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->offer_price[i] = arbitrary(); }
}

/* Best Offer Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_best_offer_message(const BestOfferMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_offer_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cust_offer_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->offer_price[i]; }

  return at;
}

/* Best Offer Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_best_offer_message(BestOfferMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_offer_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cust_offer_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->offer_price[i] = wire[at++]; }

  return at;
}

/* every field of Best Offer Message lies on the wire at its own offset */
static void lies_best_offer_message(const BestOfferMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->total_offer_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->cust_offer_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->offer_price[i]); }
}

/* what was read of Best Offer Message is what was written, byte for byte */
static void equal_best_offer_message(const BestOfferMessage *read, const BestOfferMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_offer_size[i] == written->total_offer_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cust_offer_size[i] == written->cust_offer_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->offer_price[i] == written->offer_price[i]); }
}

/* Best Offer Message: written and read back, then read and written back */
static void check_best_offer_message(void) {
  BestOfferMessage sent;
  BestOfferMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_best_offer_message(&sent);
  assert(encode_best_offer_message(&sent, wire, 0) == 32);
  lies_best_offer_message(&sent, wire, 0);
  assert(decode_best_offer_message(&got, wire, 0) == 32);
  equal_best_offer_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_best_offer_message(&got, wire, 0) == 32);
  assert(encode_best_offer_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Best Bid Short Message: 22 bytes ---------------------------------------- */

/* BestBidShortMessage */
typedef struct {
  uint8_t timestamp[8];             /* bytes 0 to 7 */
  uint8_t symbol[8];                /* bytes 8 to 15 */
  uint8_t total_bid_size_short[2];  /* bytes 16 to 17 */
  uint8_t cust_bid_size_short[2];   /* bytes 18 to 19 */
  uint8_t bid_price_short[2];       /* bytes 20 to 21 */
} BestBidShortMessage;

/* any Best Bid Short Message at all: every byte one the checker chooses */
static void any_best_bid_short_message(BestBidShortMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->total_bid_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->cust_bid_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->bid_price_short[i] = arbitrary(); }
}

/* Best Bid Short Message to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_best_bid_short_message(const BestBidShortMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->total_bid_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->cust_bid_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->bid_price_short[i]; }

  return at;
}

/* Best Bid Short Message off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_best_bid_short_message(BestBidShortMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->total_bid_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->cust_bid_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->bid_price_short[i] = wire[at++]; }

  return at;
}

/* every field of Best Bid Short Message lies on the wire at its own offset */
static void lies_best_bid_short_message(const BestBidShortMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->total_bid_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->cust_bid_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->bid_price_short[i]); }
}

/* what was read of Best Bid Short Message is what was written, byte for byte */
static void equal_best_bid_short_message(const BestBidShortMessage *read, const BestBidShortMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->total_bid_size_short[i] == written->total_bid_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->cust_bid_size_short[i] == written->cust_bid_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->bid_price_short[i] == written->bid_price_short[i]); }
}

/* Best Bid Short Message: written and read back, then read and written back */
static void check_best_bid_short_message(void) {
  BestBidShortMessage sent;
  BestBidShortMessage got;
  uint8_t wire[22];
  uint8_t again[22];

  any_best_bid_short_message(&sent);
  assert(encode_best_bid_short_message(&sent, wire, 0) == 22);
  lies_best_bid_short_message(&sent, wire, 0);
  assert(decode_best_bid_short_message(&got, wire, 0) == 22);
  equal_best_bid_short_message(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_best_bid_short_message(&got, wire, 0) == 22);
  assert(encode_best_bid_short_message(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- Best Offer Short Message: 22 bytes -------------------------------------- */

/* BestOfferShortMessage */
typedef struct {
  uint8_t timestamp[8];               /* bytes 0 to 7 */
  uint8_t symbol[8];                  /* bytes 8 to 15 */
  uint8_t total_offer_size_short[2];  /* bytes 16 to 17 */
  uint8_t cust_offer_size_short[2];   /* bytes 18 to 19 */
  uint8_t offer_price_short[2];       /* bytes 20 to 21 */
} BestOfferShortMessage;

/* any Best Offer Short Message at all: every byte one the checker chooses */
static void any_best_offer_short_message(BestOfferShortMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->total_offer_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->cust_offer_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->offer_price_short[i] = arbitrary(); }
}

/* Best Offer Short Message to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_best_offer_short_message(const BestOfferShortMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->total_offer_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->cust_offer_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->offer_price_short[i]; }

  return at;
}

/* Best Offer Short Message off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_best_offer_short_message(BestOfferShortMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->total_offer_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->cust_offer_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->offer_price_short[i] = wire[at++]; }

  return at;
}

/* every field of Best Offer Short Message lies on the wire at its own offset */
static void lies_best_offer_short_message(const BestOfferShortMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->total_offer_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->cust_offer_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->offer_price_short[i]); }
}

/* what was read of Best Offer Short Message is what was written, byte for byte */
static void equal_best_offer_short_message(const BestOfferShortMessage *read, const BestOfferShortMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->total_offer_size_short[i] == written->total_offer_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->cust_offer_size_short[i] == written->cust_offer_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->offer_price_short[i] == written->offer_price_short[i]); }
}

/* Best Offer Short Message: written and read back, then read and written back */
static void check_best_offer_short_message(void) {
  BestOfferShortMessage sent;
  BestOfferShortMessage got;
  uint8_t wire[22];
  uint8_t again[22];

  any_best_offer_short_message(&sent);
  assert(encode_best_offer_short_message(&sent, wire, 0) == 22);
  lies_best_offer_short_message(&sent, wire, 0);
  assert(decode_best_offer_short_message(&got, wire, 0) == 22);
  equal_best_offer_short_message(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_best_offer_short_message(&got, wire, 0) == 22);
  assert(encode_best_offer_short_message(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 43 bytes ------------------------------------------------- */

/* TradeMessage */
typedef struct {
  uint8_t timestamp[8];      /* bytes 0 to 7 */
  uint8_t symbol[8];         /* bytes 8 to 15 */
  uint8_t trade_id[8];       /* bytes 16 to 23 */
  uint8_t trade_conditions;  /* byte 24 */
  uint8_t side;              /* byte 25 */
  uint8_t quantity[4];       /* bytes 26 to 29 */
  uint8_t price[8];          /* bytes 30 to 37 */
  uint8_t cust_quantity[4];  /* bytes 38 to 41 */
  uint8_t capacity;          /* byte 42 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  record->trade_conditions = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cust_quantity[i] = arbitrary(); }
  record->capacity = arbitrary();
}

/* Trade Message to the wire: 43 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  wire[at++] = record->trade_conditions;
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cust_quantity[i]; }
  wire[at++] = record->capacity;

  return at;
}

/* Trade Message off the wire: 43 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  record->trade_conditions = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cust_quantity[i] = wire[at++]; }
  record->capacity = wire[at++];

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->trade_id[i]); }
  assert(wire[at + 24] == record->trade_conditions);
  assert(wire[at + 25] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 38 + i] == record->cust_quantity[i]); }
  assert(wire[at + 42] == record->capacity);
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  assert(read->trade_conditions == written->trade_conditions);
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cust_quantity[i] == written->cust_quantity[i]); }
  assert(read->capacity == written->capacity);
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[43];
  uint8_t again[43];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 43);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 43);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 43; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 43);
  assert(encode_trade_message(&got, again, 0) == 43);
  for (size_t i = 0; i < 43; i++) { assert(again[i] == wire[i]); }
}

/* ---- Clear Book Message: 16 bytes -------------------------------------------- */

/* ClearBookMessage */
typedef struct {
  uint8_t timestamp[8];  /* bytes 0 to 7 */
  uint8_t symbol[8];     /* bytes 8 to 15 */
} ClearBookMessage;

/* any Clear Book Message at all: every byte one the checker chooses */
static void any_clear_book_message(ClearBookMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
}

/* Clear Book Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_clear_book_message(const ClearBookMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }

  return at;
}

/* Clear Book Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_clear_book_message(ClearBookMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }

  return at;
}

/* every field of Clear Book Message lies on the wire at its own offset */
static void lies_clear_book_message(const ClearBookMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->symbol[i]); }
}

/* what was read of Clear Book Message is what was written, byte for byte */
static void equal_clear_book_message(const ClearBookMessage *read, const ClearBookMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
}

/* Clear Book Message: written and read back, then read and written back */
static void check_clear_book_message(void) {
  ClearBookMessage sent;
  ClearBookMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_clear_book_message(&sent);
  assert(encode_clear_book_message(&sent, wire, 0) == 16);
  lies_clear_book_message(&sent, wire, 0);
  assert(decode_clear_book_message(&got, wire, 0) == 16);
  equal_clear_book_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_clear_book_message(&got, wire, 0) == 16);
  assert(encode_clear_book_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_common_header();
  check_sbe_header();
  check_instrument_directory_message();
  check_options_instrument_status_message();
  check_underlier_instrument_status_message();
  check_broken_trade_message();
  check_corrected_trade_message();
  check_snapshot_complete_message();
  check_best_bid_offer_message();
  check_best_bid_message();
  check_best_offer_message();
  check_best_bid_short_message();
  check_best_offer_short_message();
  check_trade_message();
  check_clear_book_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
