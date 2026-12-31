// iex/iexequities/tops/IexEquities_Tops_v1_56.c
/*
 * Investors Exchange Top Of Book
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

/* ---- Iextp Header: 40 bytes -------------------------------------------------- */

/* IexTp packet header */
typedef struct {
  uint8_t version;                           /* byte 0 */
  uint8_t reserved;                          /* byte 1 */
  uint8_t message_protocol_id[2];            /* bytes 2 to 3 */
  uint8_t channel_id[4];                     /* bytes 4 to 7 */
  uint8_t session_id[4];                     /* bytes 8 to 11 */
  uint8_t payload_length[2];                 /* bytes 12 to 13 */
  uint8_t message_count[2];                  /* bytes 14 to 15 */
  uint8_t stream_offset[8];                  /* bytes 16 to 23 */
  uint8_t first_message_sequence_number[8];  /* bytes 24 to 31 */
  uint8_t send_time[8];                      /* bytes 32 to 39 */
} IextpHeader;

/* any Iextp Header at all: every byte one the checker chooses */
static void any_iextp_header(IextpHeader *record) {
  record->version = arbitrary();
  record->reserved = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->message_protocol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->channel_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->session_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->payload_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_count[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->stream_offset[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->first_message_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->send_time[i] = arbitrary(); }
}

/* Iextp Header to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_iextp_header(const IextpHeader *record, uint8_t *wire, size_t at) {
  wire[at++] = record->version;
  wire[at++] = record->reserved;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_protocol_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->session_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->payload_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_count[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stream_offset[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->first_message_sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->send_time[i]; }

  return at;
}

/* Iextp Header off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_iextp_header(IextpHeader *record, const uint8_t *wire, size_t at) {
  record->version = wire[at++];
  record->reserved = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->message_protocol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->channel_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->session_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->payload_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_count[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->stream_offset[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->first_message_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->send_time[i] = wire[at++]; }

  return at;
}

/* every field of Iextp Header lies on the wire at its own offset */
static void lies_iextp_header(const IextpHeader *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->version);
  assert(wire[at + 1] == record->reserved);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->message_protocol_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->channel_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->session_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->payload_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->message_count[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->stream_offset[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->first_message_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->send_time[i]); }
}

/* what was read of Iextp Header is what was written, byte for byte */
static void equal_iextp_header(const IextpHeader *read, const IextpHeader *written) {
  assert(read->version == written->version);
  assert(read->reserved == written->reserved);
  for (size_t i = 0; i < 2; i++) { assert(read->message_protocol_id[i] == written->message_protocol_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->channel_id[i] == written->channel_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->session_id[i] == written->session_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->payload_length[i] == written->payload_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_count[i] == written->message_count[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->stream_offset[i] == written->stream_offset[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->first_message_sequence_number[i] == written->first_message_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->send_time[i] == written->send_time[i]); }
}

/* Iextp Header: written and read back, then read and written back */
static void check_iextp_header(void) {
  IextpHeader sent;
  IextpHeader got;
  uint8_t wire[40];
  uint8_t again[40];

  any_iextp_header(&sent);
  assert(encode_iextp_header(&sent, wire, 0) == 40);
  lies_iextp_header(&sent, wire, 0);
  assert(decode_iextp_header(&got, wire, 0) == 40);
  equal_iextp_header(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_iextp_header(&got, wire, 0) == 40);
  assert(encode_iextp_header(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 3 bytes ------------------------------------------------- */

/* IexTp message header */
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

/* ---- Quote Update Message: 41 bytes ------------------------------------------ */

/* Tops broadcasts a real-time Quote Update Message each time IEX's best bid or offer quotation is updated during the trading day */
typedef struct {
  uint8_t quote_update_flags;  /* byte 0 */
  uint8_t timestamp[8];        /* bytes 1 to 8 */
  uint8_t symbol[8];           /* bytes 9 to 16 */
  uint8_t bid_size[4];         /* bytes 17 to 20 */
  uint8_t bid_price[8];        /* bytes 21 to 28 */
  uint8_t ask_price[8];        /* bytes 29 to 36 */
  uint8_t ask_size[4];         /* bytes 37 to 40 */
} QuoteUpdateMessage;

/* any Quote Update Message at all: every byte one the checker chooses */
static void any_quote_update_message(QuoteUpdateMessage *record) {
  record->quote_update_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_size[i] = arbitrary(); }
}

/* Quote Update Message to the wire: 41 bytes from at, returning where the next byte goes */
static size_t encode_quote_update_message(const QuoteUpdateMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->quote_update_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_size[i]; }

  return at;
}

/* Quote Update Message off the wire: 41 bytes from at, returning where the next byte lies */
static size_t decode_quote_update_message(QuoteUpdateMessage *record, const uint8_t *wire, size_t at) {
  record->quote_update_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_size[i] = wire[at++]; }

  return at;
}

/* every field of Quote Update Message lies on the wire at its own offset */
static void lies_quote_update_message(const QuoteUpdateMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->quote_update_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 1 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->bid_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->ask_size[i]); }
}

/* what was read of Quote Update Message is what was written, byte for byte */
static void equal_quote_update_message(const QuoteUpdateMessage *read, const QuoteUpdateMessage *written) {
  assert(read->quote_update_flags == written->quote_update_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size[i] == written->bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_price[i] == written->bid_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_price[i] == written->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_size[i] == written->ask_size[i]); }
}

/* Quote Update Message: written and read back, then read and written back */
static void check_quote_update_message(void) {
  QuoteUpdateMessage sent;
  QuoteUpdateMessage got;
  uint8_t wire[41];
  uint8_t again[41];

  any_quote_update_message(&sent);
  assert(encode_quote_update_message(&sent, wire, 0) == 41);
  lies_quote_update_message(&sent, wire, 0);
  assert(decode_quote_update_message(&got, wire, 0) == 41);
  equal_quote_update_message(&got, &sent);

  for (size_t i = 0; i < 41; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_update_message(&got, wire, 0) == 41);
  assert(encode_quote_update_message(&got, again, 0) == 41);
  for (size_t i = 0; i < 41; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Report Message: 41 bytes ------------------------------------------ */

/* Trade Report Messages are sent when an order on the IEX Order Book is executed in whole or in part */
typedef struct {
  uint8_t sale_condition_flags;  /* byte 0 */
  uint8_t timestamp[8];          /* bytes 1 to 8 */
  uint8_t symbol[8];             /* bytes 9 to 16 */
  uint8_t size[4];               /* bytes 17 to 20 */
  uint8_t price[8];              /* bytes 21 to 28 */
  uint8_t trade_id[8];           /* bytes 29 to 36 */
  uint8_t reserved_4[4];         /* bytes 37 to 40 */
} TradeReportMessage;

/* any Trade Report Message at all: every byte one the checker chooses */
static void any_trade_report_message(TradeReportMessage *record) {
  record->sale_condition_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
}

/* Trade Report Message to the wire: 41 bytes from at, returning where the next byte goes */
static size_t encode_trade_report_message(const TradeReportMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->sale_condition_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }

  return at;
}

/* Trade Report Message off the wire: 41 bytes from at, returning where the next byte lies */
static size_t decode_trade_report_message(TradeReportMessage *record, const uint8_t *wire, size_t at) {
  record->sale_condition_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }

  return at;
}

/* every field of Trade Report Message lies on the wire at its own offset */
static void lies_trade_report_message(const TradeReportMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->sale_condition_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 1 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->reserved_4[i]); }
}

/* what was read of Trade Report Message is what was written, byte for byte */
static void equal_trade_report_message(const TradeReportMessage *read, const TradeReportMessage *written) {
  assert(read->sale_condition_flags == written->sale_condition_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
}

/* Trade Report Message: written and read back, then read and written back */
static void check_trade_report_message(void) {
  TradeReportMessage sent;
  TradeReportMessage got;
  uint8_t wire[41];
  uint8_t again[41];

  any_trade_report_message(&sent);
  assert(encode_trade_report_message(&sent, wire, 0) == 41);
  lies_trade_report_message(&sent, wire, 0);
  assert(decode_trade_report_message(&got, wire, 0) == 41);
  equal_trade_report_message(&got, &sent);

  for (size_t i = 0; i < 41; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_report_message(&got, wire, 0) == 41);
  assert(encode_trade_report_message(&got, again, 0) == 41);
  for (size_t i = 0; i < 41; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Break Message: 41 bytes ------------------------------------------- */

/* Trade Break Messages are sent when an execution on IEX is broken on that same trading day */
typedef struct {
  uint8_t sale_condition_flags;  /* byte 0 */
  uint8_t timestamp[8];          /* bytes 1 to 8 */
  uint8_t symbol[8];             /* bytes 9 to 16 */
  uint8_t size[4];               /* bytes 17 to 20 */
  uint8_t price[8];              /* bytes 21 to 28 */
  uint8_t trade_id[8];           /* bytes 29 to 36 */
  uint8_t reserved_4[4];         /* bytes 37 to 40 */
} TradeBreakMessage;

/* any Trade Break Message at all: every byte one the checker chooses */
static void any_trade_break_message(TradeBreakMessage *record) {
  record->sale_condition_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
}

/* Trade Break Message to the wire: 41 bytes from at, returning where the next byte goes */
static size_t encode_trade_break_message(const TradeBreakMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->sale_condition_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }

  return at;
}

/* Trade Break Message off the wire: 41 bytes from at, returning where the next byte lies */
static size_t decode_trade_break_message(TradeBreakMessage *record, const uint8_t *wire, size_t at) {
  record->sale_condition_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }

  return at;
}

/* every field of Trade Break Message lies on the wire at its own offset */
static void lies_trade_break_message(const TradeBreakMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->sale_condition_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 1 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->reserved_4[i]); }
}

/* what was read of Trade Break Message is what was written, byte for byte */
static void equal_trade_break_message(const TradeBreakMessage *read, const TradeBreakMessage *written) {
  assert(read->sale_condition_flags == written->sale_condition_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
}

/* Trade Break Message: written and read back, then read and written back */
static void check_trade_break_message(void) {
  TradeBreakMessage sent;
  TradeBreakMessage got;
  uint8_t wire[41];
  uint8_t again[41];

  any_trade_break_message(&sent);
  assert(encode_trade_break_message(&sent, wire, 0) == 41);
  lies_trade_break_message(&sent, wire, 0);
  assert(decode_trade_break_message(&got, wire, 0) == 41);
  equal_trade_break_message(&got, &sent);

  for (size_t i = 0; i < 41; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_break_message(&got, wire, 0) == 41);
  assert(encode_trade_break_message(&got, again, 0) == 41);
  for (size_t i = 0; i < 41; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_iextp_header();
  check_message_header();
  check_quote_update_message();
  check_trade_report_message();
  check_trade_break_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
