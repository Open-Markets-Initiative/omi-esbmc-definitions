// moex/asts/instrumentstatus/Moex_Asts_InstrumentStatus_v1_13.c
/*
 * Moscow Exchange SIMBA ASTS Instrument Status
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

/* ---- Market Data Packet Header: 16 bytes ------------------------------------- */

/* Packet sending time, packet serial number, packet size and flags */
typedef struct {
  uint8_t msg_seq_num[4];   /* bytes 0 to 3 */
  uint8_t msg_size[2];      /* bytes 4 to 5 */
  uint8_t msg_flags[2];     /* bytes 6 to 7 */
  uint8_t sending_time[8];  /* bytes 8 to 15 */
} MarketDataPacketHeader;

/* any Market Data Packet Header at all: every byte one the checker chooses */
static void any_market_data_packet_header(MarketDataPacketHeader *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->msg_size[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->msg_flags[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
}

/* Market Data Packet Header to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_market_data_packet_header(const MarketDataPacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->msg_size[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->msg_flags[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }

  return at;
}

/* Market Data Packet Header off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_market_data_packet_header(MarketDataPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->msg_size[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->msg_flags[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }

  return at;
}

/* every field of Market Data Packet Header lies on the wire at its own offset */
static void lies_market_data_packet_header(const MarketDataPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->msg_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->msg_flags[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->sending_time[i]); }
}

/* what was read of Market Data Packet Header is what was written, byte for byte */
static void equal_market_data_packet_header(const MarketDataPacketHeader *read, const MarketDataPacketHeader *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->msg_size[i] == written->msg_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->msg_flags[i] == written->msg_flags[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
}

/* Market Data Packet Header: written and read back, then read and written back */
static void check_market_data_packet_header(void) {
  MarketDataPacketHeader sent;
  MarketDataPacketHeader got;
  uint8_t wire[16];
  uint8_t again[16];

  any_market_data_packet_header(&sent);
  assert(encode_market_data_packet_header(&sent, wire, 0) == 16);
  lies_market_data_packet_header(&sent, wire, 0);
  assert(decode_market_data_packet_header(&got, wire, 0) == 16);
  equal_market_data_packet_header(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_market_data_packet_header(&got, wire, 0) == 16);
  assert(encode_market_data_packet_header(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sbe Header: 8 bytes ----------------------------------------------------- */

/* Root block length, message template id, message schema id and schema version */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t template_id[2];   /* bytes 2 to 3 */
  uint8_t schema_id[2];     /* bytes 4 to 5 */
  uint8_t version[2];       /* bytes 6 to 7 */
} SbeHeader;

/* any Sbe Header at all: every byte one the checker chooses */
static void any_sbe_header(SbeHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
}

/* Sbe Header to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_sbe_header(const SbeHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->template_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->schema_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }

  return at;
}

/* Sbe Header off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_sbe_header(SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }

  return at;
}

/* every field of Sbe Header lies on the wire at its own offset */
static void lies_sbe_header(const SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->version[i]); }
}

/* what was read of Sbe Header is what was written, byte for byte */
static void equal_sbe_header(const SbeHeader *read, const SbeHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->template_id[i] == written->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->schema_id[i] == written->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
}

/* Sbe Header: written and read back, then read and written back */
static void check_sbe_header(void) {
  SbeHeader sent;
  SbeHeader got;
  uint8_t wire[8];
  uint8_t again[8];

  any_sbe_header(&sent);
  assert(encode_sbe_header(&sent, wire, 0) == 8);
  lies_sbe_header(&sent, wire, 0);
  assert(decode_sbe_header(&got, wire, 0) == 8);
  equal_sbe_header(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_sbe_header(&got, wire, 0) == 8);
  assert(encode_sbe_header(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Status Message: 35 bytes --------------------------------------- */

/* SecurityStatusMessage */
typedef struct {
  uint8_t trading_session_id;      /* byte 0 */
  uint8_t trading_session_sub_id;  /* byte 1 */
  uint8_t board[4];                /* bytes 2 to 5 */
  uint8_t symbol[12];              /* bytes 6 to 17 */
  uint8_t low_limit_px[8];         /* bytes 18 to 25 */
  uint8_t high_limit_px[8];        /* bytes 26 to 33 */
  uint8_t sec_status;              /* byte 34 */
} SecurityStatusMessage;

/* any Security Status Message at all: every byte one the checker chooses */
static void any_security_status_message(SecurityStatusMessage *record) {
  record->trading_session_id = arbitrary();
  record->trading_session_sub_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->board[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->low_limit_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->high_limit_px[i] = arbitrary(); }
  record->sec_status = arbitrary();
}

/* Security Status Message to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_security_status_message(const SecurityStatusMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->trading_session_id;
  wire[at++] = record->trading_session_sub_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->board[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low_limit_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high_limit_px[i]; }
  wire[at++] = record->sec_status;

  return at;
}

/* Security Status Message off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_security_status_message(SecurityStatusMessage *record, const uint8_t *wire, size_t at) {
  record->trading_session_id = wire[at++];
  record->trading_session_sub_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->board[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->low_limit_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->high_limit_px[i] = wire[at++]; }
  record->sec_status = wire[at++];

  return at;
}

/* every field of Security Status Message lies on the wire at its own offset */
static void lies_security_status_message(const SecurityStatusMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->trading_session_id);
  assert(wire[at + 1] == record->trading_session_sub_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 6 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->low_limit_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->high_limit_px[i]); }
  assert(wire[at + 34] == record->sec_status);
}

/* what was read of Security Status Message is what was written, byte for byte */
static void equal_security_status_message(const SecurityStatusMessage *read, const SecurityStatusMessage *written) {
  assert(read->trading_session_id == written->trading_session_id);
  assert(read->trading_session_sub_id == written->trading_session_sub_id);
  for (size_t i = 0; i < 4; i++) { assert(read->board[i] == written->board[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->low_limit_px[i] == written->low_limit_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->high_limit_px[i] == written->high_limit_px[i]); }
  assert(read->sec_status == written->sec_status);
}

/* Security Status Message: written and read back, then read and written back */
static void check_security_status_message(void) {
  SecurityStatusMessage sent;
  SecurityStatusMessage got;
  uint8_t wire[35];
  uint8_t again[35];

  any_security_status_message(&sent);
  assert(encode_security_status_message(&sent, wire, 0) == 35);
  lies_security_status_message(&sent, wire, 0);
  assert(decode_security_status_message(&got, wire, 0) == 35);
  equal_security_status_message(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_security_status_message(&got, wire, 0) == 35);
  assert(encode_security_status_message(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trading Session Status Message: 2 bytes --------------------------------- */

/* TradingSessionStatusMessage */
typedef struct {
  uint8_t market_segment_id;  /* byte 0 */
  uint8_t trad_ses_status;    /* byte 1 */
} TradingSessionStatusMessage;

/* any Trading Session Status Message at all: every byte one the checker chooses */
static void any_trading_session_status_message(TradingSessionStatusMessage *record) {
  record->market_segment_id = arbitrary();
  record->trad_ses_status = arbitrary();
}

/* Trading Session Status Message to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_trading_session_status_message(const TradingSessionStatusMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_segment_id;
  wire[at++] = record->trad_ses_status;

  return at;
}

/* Trading Session Status Message off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_trading_session_status_message(TradingSessionStatusMessage *record, const uint8_t *wire, size_t at) {
  record->market_segment_id = wire[at++];
  record->trad_ses_status = wire[at++];

  return at;
}

/* every field of Trading Session Status Message lies on the wire at its own offset */
static void lies_trading_session_status_message(const TradingSessionStatusMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_segment_id);
  assert(wire[at + 1] == record->trad_ses_status);
}

/* what was read of Trading Session Status Message is what was written, byte for byte */
static void equal_trading_session_status_message(const TradingSessionStatusMessage *read, const TradingSessionStatusMessage *written) {
  assert(read->market_segment_id == written->market_segment_id);
  assert(read->trad_ses_status == written->trad_ses_status);
}

/* Trading Session Status Message: written and read back, then read and written back */
static void check_trading_session_status_message(void) {
  TradingSessionStatusMessage sent;
  TradingSessionStatusMessage got;
  uint8_t wire[2];
  uint8_t again[2];

  any_trading_session_status_message(&sent);
  assert(encode_trading_session_status_message(&sent, wire, 0) == 2);
  lies_trading_session_status_message(&sent, wire, 0);
  assert(decode_trading_session_status_message(&got, wire, 0) == 2);
  equal_trading_session_status_message(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_trading_session_status_message(&got, wire, 0) == 2);
  assert(encode_trading_session_status_message(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_market_data_packet_header();
  check_sbe_header();
  check_security_status_message();
  check_trading_session_status_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
