// databento/normalized/Databento_MarketData_Normalized_v1_GatewayStream.c
/*
 * Databento Normalized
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
 *   - a length prefix framing what follows
 *   - a run counted by a field
 *   - a run filling what frames it
 *   - a run of a stated number of entries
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

/* ---- Record Header: 16 bytes ------------------------------------------------- */

/* DBN common header of every record */
typedef struct {
  uint8_t record_length;     /* byte 0 */
  uint8_t rtype;             /* byte 1 */
  uint8_t publisher_id[2];   /* bytes 2 to 3 */
  uint8_t instrument_id[4];  /* bytes 4 to 7 */
  uint8_t ts_event[8];       /* bytes 8 to 15 */
} RecordHeader;

/* any Record Header at all: every byte one the checker chooses */
static void any_record_header(RecordHeader *record) {
  record->record_length = arbitrary();
  record->rtype = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->publisher_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ts_event[i] = arbitrary(); }
}

/* Record Header to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_record_header(const RecordHeader *record, uint8_t *wire, size_t at) {
  wire[at++] = record->record_length;
  wire[at++] = record->rtype;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->publisher_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ts_event[i]; }

  return at;
}

/* Record Header off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_record_header(RecordHeader *record, const uint8_t *wire, size_t at) {
  record->record_length = wire[at++];
  record->rtype = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->publisher_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ts_event[i] = wire[at++]; }

  return at;
}

/* every field of Record Header lies on the wire at its own offset */
static void lies_record_header(const RecordHeader *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->record_length);
  assert(wire[at + 1] == record->rtype);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->publisher_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->ts_event[i]); }
}

/* what was read of Record Header is what was written, byte for byte */
static void equal_record_header(const RecordHeader *read, const RecordHeader *written) {
  assert(read->record_length == written->record_length);
  assert(read->rtype == written->rtype);
  for (size_t i = 0; i < 2; i++) { assert(read->publisher_id[i] == written->publisher_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ts_event[i] == written->ts_event[i]); }
}

/* Record Header: written and read back, then read and written back */
static void check_record_header(void) {
  RecordHeader sent;
  RecordHeader got;
  uint8_t wire[16];
  uint8_t again[16];

  any_record_header(&sent);
  assert(encode_record_header(&sent, wire, 0) == 16);
  lies_record_header(&sent, wire, 0);
  assert(decode_record_header(&got, wire, 0) == 16);
  equal_record_header(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_record_header(&got, wire, 0) == 16);
  assert(encode_record_header(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Msg: 32 bytes ----------------------------------------------------- */

/* Market by price implementation with a book depth of 0; equivalent to MBP-0, the record of the trades schema */
typedef struct {
  uint8_t price[8];        /* bytes 0 to 7 */
  uint8_t size[4];         /* bytes 8 to 11 */
  uint8_t action;          /* byte 12 */
  uint8_t side;            /* byte 13 */
  uint8_t flags;           /* byte 14 */
  uint8_t depth;           /* byte 15 */
  uint8_t ts_recv[8];      /* bytes 16 to 23 */
  uint8_t ts_in_delta[4];  /* bytes 24 to 27 */
  uint8_t sequence[4];     /* bytes 28 to 31 */
} TradeMsg;

/* any Trade Msg at all: every byte one the checker chooses */
static void any_trade_msg(TradeMsg *record) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  record->action = arbitrary();
  record->side = arbitrary();
  record->flags = arbitrary();
  record->depth = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ts_in_delta[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sequence[i] = arbitrary(); }
}

/* Trade Msg to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_trade_msg(const TradeMsg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  wire[at++] = record->action;
  wire[at++] = record->side;
  wire[at++] = record->flags;
  wire[at++] = record->depth;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ts_recv[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ts_in_delta[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence[i]; }

  return at;
}

/* Trade Msg off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_trade_msg(TradeMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  record->action = wire[at++];
  record->side = wire[at++];
  record->flags = wire[at++];
  record->depth = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ts_in_delta[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sequence[i] = wire[at++]; }

  return at;
}

/* every field of Trade Msg lies on the wire at its own offset */
static void lies_trade_msg(const TradeMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->size[i]); }
  assert(wire[at + 12] == record->action);
  assert(wire[at + 13] == record->side);
  assert(wire[at + 14] == record->flags);
  assert(wire[at + 15] == record->depth);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->ts_recv[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->ts_in_delta[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->sequence[i]); }
}

/* what was read of Trade Msg is what was written, byte for byte */
static void equal_trade_msg(const TradeMsg *read, const TradeMsg *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  assert(read->action == written->action);
  assert(read->side == written->side);
  assert(read->flags == written->flags);
  assert(read->depth == written->depth);
  for (size_t i = 0; i < 8; i++) { assert(read->ts_recv[i] == written->ts_recv[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ts_in_delta[i] == written->ts_in_delta[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sequence[i] == written->sequence[i]); }
}

/* Trade Msg: written and read back, then read and written back */
static void check_trade_msg(void) {
  TradeMsg sent;
  TradeMsg got;
  uint8_t wire[32];
  uint8_t again[32];

  any_trade_msg(&sent);
  assert(encode_trade_msg(&sent, wire, 0) == 32);
  lies_trade_msg(&sent, wire, 0);
  assert(decode_trade_msg(&got, wire, 0) == 32);
  equal_trade_msg(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_msg(&got, wire, 0) == 32);
  assert(encode_trade_msg(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bid Ask Pair: 32 bytes -------------------------------------------------- */

/* A level */
typedef struct {
  uint8_t bid_px[8];  /* bytes 0 to 7 */
  uint8_t ask_px[8];  /* bytes 8 to 15 */
  uint8_t bid_sz[4];  /* bytes 16 to 19 */
  uint8_t ask_sz[4];  /* bytes 20 to 23 */
  uint8_t bid_ct[4];  /* bytes 24 to 27 */
  uint8_t ask_ct[4];  /* bytes 28 to 31 */
} BidAskPair;

/* any Bid Ask Pair at all: every byte one the checker chooses */
static void any_bid_ask_pair(BidAskPair *record) {
  for (size_t i = 0; i < 8; i++) { record->bid_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_px[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_sz[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_sz[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_ct[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_ct[i] = arbitrary(); }
}

/* Bid Ask Pair to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_bid_ask_pair(const BidAskPair *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_px[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_sz[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_sz[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_ct[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_ct[i]; }

  return at;
}

/* Bid Ask Pair off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_bid_ask_pair(BidAskPair *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->bid_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_px[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_sz[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_sz[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_ct[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_ct[i] = wire[at++]; }

  return at;
}

/* every field of Bid Ask Pair lies on the wire at its own offset */
static void lies_bid_ask_pair(const BidAskPair *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->bid_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->ask_px[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->bid_sz[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->ask_sz[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->bid_ct[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->ask_ct[i]); }
}

/* what was read of Bid Ask Pair is what was written, byte for byte */
static void equal_bid_ask_pair(const BidAskPair *read, const BidAskPair *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->bid_px[i] == written->bid_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_px[i] == written->ask_px[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_sz[i] == written->bid_sz[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_sz[i] == written->ask_sz[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_ct[i] == written->bid_ct[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_ct[i] == written->ask_ct[i]); }
}

/* Bid Ask Pair: written and read back, then read and written back */
static void check_bid_ask_pair(void) {
  BidAskPair sent;
  BidAskPair got;
  uint8_t wire[32];
  uint8_t again[32];

  any_bid_ask_pair(&sent);
  assert(encode_bid_ask_pair(&sent, wire, 0) == 32);
  lies_bid_ask_pair(&sent, wire, 0);
  assert(decode_bid_ask_pair(&got, wire, 0) == 32);
  equal_bid_ask_pair(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_bid_ask_pair(&got, wire, 0) == 32);
  assert(encode_bid_ask_pair(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mbp 1 Msg: 64 bytes ----------------------------------------------------- */

/* Market by price implementation with a known book depth of 1; the record of the mbp-1 and tbbo schemas */
typedef struct {
  uint8_t price[8];         /* bytes 0 to 7 */
  uint8_t size[4];          /* bytes 8 to 11 */
  uint8_t action;           /* byte 12 */
  uint8_t side;             /* byte 13 */
  uint8_t flags;            /* byte 14 */
  uint8_t depth;            /* byte 15 */
  uint8_t ts_recv[8];       /* bytes 16 to 23 */
  uint8_t ts_in_delta[4];   /* bytes 24 to 27 */
  uint8_t sequence[4];      /* bytes 28 to 31 */
  BidAskPair bid_ask_pair;  /* bytes 32 to 63 */
} Mbp1Msg;

/* any Mbp 1 Msg at all: every byte one the checker chooses */
static void any_mbp1_msg(Mbp1Msg *record) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  record->action = arbitrary();
  record->side = arbitrary();
  record->flags = arbitrary();
  record->depth = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ts_in_delta[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sequence[i] = arbitrary(); }
  any_bid_ask_pair(&record->bid_ask_pair);
}

/* Mbp 1 Msg to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_mbp1_msg(const Mbp1Msg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  wire[at++] = record->action;
  wire[at++] = record->side;
  wire[at++] = record->flags;
  wire[at++] = record->depth;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ts_recv[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ts_in_delta[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence[i]; }
  at = encode_bid_ask_pair(&record->bid_ask_pair, wire, at);

  return at;
}

/* Mbp 1 Msg off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_mbp1_msg(Mbp1Msg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  record->action = wire[at++];
  record->side = wire[at++];
  record->flags = wire[at++];
  record->depth = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ts_in_delta[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sequence[i] = wire[at++]; }
  at = decode_bid_ask_pair(&record->bid_ask_pair, wire, at);

  return at;
}

/* every field of Mbp 1 Msg lies on the wire at its own offset */
static void lies_mbp1_msg(const Mbp1Msg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->size[i]); }
  assert(wire[at + 12] == record->action);
  assert(wire[at + 13] == record->side);
  assert(wire[at + 14] == record->flags);
  assert(wire[at + 15] == record->depth);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->ts_recv[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->ts_in_delta[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->sequence[i]); }
  lies_bid_ask_pair(&record->bid_ask_pair, wire, at + 32);
}

/* what was read of Mbp 1 Msg is what was written, byte for byte */
static void equal_mbp1_msg(const Mbp1Msg *read, const Mbp1Msg *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  assert(read->action == written->action);
  assert(read->side == written->side);
  assert(read->flags == written->flags);
  assert(read->depth == written->depth);
  for (size_t i = 0; i < 8; i++) { assert(read->ts_recv[i] == written->ts_recv[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ts_in_delta[i] == written->ts_in_delta[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sequence[i] == written->sequence[i]); }
  equal_bid_ask_pair(&read->bid_ask_pair, &written->bid_ask_pair);
}

/* Mbp 1 Msg: written and read back, then read and written back */
static void check_mbp1_msg(void) {
  Mbp1Msg sent;
  Mbp1Msg got;
  uint8_t wire[64];
  uint8_t again[64];

  any_mbp1_msg(&sent);
  assert(encode_mbp1_msg(&sent, wire, 0) == 64);
  lies_mbp1_msg(&sent, wire, 0);
  assert(decode_mbp1_msg(&got, wire, 0) == 64);
  equal_mbp1_msg(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_mbp1_msg(&got, wire, 0) == 64);
  assert(encode_mbp1_msg(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ohlcv Msg: 40 bytes ----------------------------------------------------- */

/* Open, high, low, close, and volume; the record of the ohlcv schemas */
typedef struct {
  uint8_t open[8];    /* bytes 0 to 7 */
  uint8_t high[8];    /* bytes 8 to 15 */
  uint8_t low[8];     /* bytes 16 to 23 */
  uint8_t close[8];   /* bytes 24 to 31 */
  uint8_t volume[8];  /* bytes 32 to 39 */
} OhlcvMsg;

/* any Ohlcv Msg at all: every byte one the checker chooses */
static void any_ohlcv_msg(OhlcvMsg *record) {
  for (size_t i = 0; i < 8; i++) { record->open[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->high[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->low[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->close[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->volume[i] = arbitrary(); }
}

/* Ohlcv Msg to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_ohlcv_msg(const OhlcvMsg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->open[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->close[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->volume[i]; }

  return at;
}

/* Ohlcv Msg off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_ohlcv_msg(OhlcvMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->open[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->high[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->low[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->close[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->volume[i] = wire[at++]; }

  return at;
}

/* every field of Ohlcv Msg lies on the wire at its own offset */
static void lies_ohlcv_msg(const OhlcvMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->open[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->high[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->low[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->close[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->volume[i]); }
}

/* what was read of Ohlcv Msg is what was written, byte for byte */
static void equal_ohlcv_msg(const OhlcvMsg *read, const OhlcvMsg *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->open[i] == written->open[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->high[i] == written->high[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->low[i] == written->low[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->close[i] == written->close[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->volume[i] == written->volume[i]); }
}

/* Ohlcv Msg: written and read back, then read and written back */
static void check_ohlcv_msg(void) {
  OhlcvMsg sent;
  OhlcvMsg got;
  uint8_t wire[40];
  uint8_t again[40];

  any_ohlcv_msg(&sent);
  assert(encode_ohlcv_msg(&sent, wire, 0) == 40);
  lies_ohlcv_msg(&sent, wire, 0);
  assert(decode_ohlcv_msg(&got, wire, 0) == 40);
  equal_ohlcv_msg(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_ohlcv_msg(&got, wire, 0) == 40);
  assert(encode_ohlcv_msg(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Status Msg: 24 bytes ---------------------------------------------------- */

/* A trading status update message; the record of the status schema */
typedef struct {
  uint8_t ts_recv[8];                /* bytes 0 to 7 */
  uint8_t status_action[2];          /* bytes 8 to 9 */
  uint8_t status_reason[2];          /* bytes 10 to 11 */
  uint8_t trading_event[2];          /* bytes 12 to 13 */
  uint8_t is_trading;                /* byte 14 */
  uint8_t is_quoting;                /* byte 15 */
  uint8_t is_short_sell_restricted;  /* byte 16 */
  uint8_t reserved_7[7];             /* bytes 17 to 23 */
} StatusMsg;

/* any Status Msg at all: every byte one the checker chooses */
static void any_status_msg(StatusMsg *record) {
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->status_action[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->status_reason[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trading_event[i] = arbitrary(); }
  record->is_trading = arbitrary();
  record->is_quoting = arbitrary();
  record->is_short_sell_restricted = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = arbitrary(); }
}

/* Status Msg to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_status_msg(const StatusMsg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ts_recv[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->status_action[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->status_reason[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_event[i]; }
  wire[at++] = record->is_trading;
  wire[at++] = record->is_quoting;
  wire[at++] = record->is_short_sell_restricted;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->reserved_7[i]; }

  return at;
}

/* Status Msg off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_status_msg(StatusMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->status_action[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->status_reason[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trading_event[i] = wire[at++]; }
  record->is_trading = wire[at++];
  record->is_quoting = wire[at++];
  record->is_short_sell_restricted = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = wire[at++]; }

  return at;
}

/* every field of Status Msg lies on the wire at its own offset */
static void lies_status_msg(const StatusMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->ts_recv[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->status_action[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->status_reason[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->trading_event[i]); }
  assert(wire[at + 14] == record->is_trading);
  assert(wire[at + 15] == record->is_quoting);
  assert(wire[at + 16] == record->is_short_sell_restricted);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 17 + i] == record->reserved_7[i]); }
}

/* what was read of Status Msg is what was written, byte for byte */
static void equal_status_msg(const StatusMsg *read, const StatusMsg *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->ts_recv[i] == written->ts_recv[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->status_action[i] == written->status_action[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->status_reason[i] == written->status_reason[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trading_event[i] == written->trading_event[i]); }
  assert(read->is_trading == written->is_trading);
  assert(read->is_quoting == written->is_quoting);
  assert(read->is_short_sell_restricted == written->is_short_sell_restricted);
  for (size_t i = 0; i < 7; i++) { assert(read->reserved_7[i] == written->reserved_7[i]); }
}

/* Status Msg: written and read back, then read and written back */
static void check_status_msg(void) {
  StatusMsg sent;
  StatusMsg got;
  uint8_t wire[24];
  uint8_t again[24];

  any_status_msg(&sent);
  assert(encode_status_msg(&sent, wire, 0) == 24);
  lies_status_msg(&sent, wire, 0);
  assert(decode_status_msg(&got, wire, 0) == 24);
  equal_status_msg(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_status_msg(&got, wire, 0) == 24);
  assert(encode_status_msg(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instrument Def Msg: 344 bytes ------------------------------------------- */

/* A definition of an instrument; the record of the definition schema */
typedef struct {
  uint8_t ts_recv[8];                     /* bytes 0 to 7 */
  uint8_t min_price_increment[8];         /* bytes 8 to 15 */
  uint8_t display_factor[8];              /* bytes 16 to 23 */
  uint8_t expiration[8];                  /* bytes 24 to 31 */
  uint8_t activation[8];                  /* bytes 32 to 39 */
  uint8_t high_limit_price[8];            /* bytes 40 to 47 */
  uint8_t low_limit_price[8];             /* bytes 48 to 55 */
  uint8_t max_price_variation[8];         /* bytes 56 to 63 */
  uint8_t trading_reference_price[8];     /* bytes 64 to 71 */
  uint8_t unit_of_measure_qty[8];         /* bytes 72 to 79 */
  uint8_t min_price_increment_amount[8];  /* bytes 80 to 87 */
  uint8_t price_ratio[8];                 /* bytes 88 to 95 */
  uint8_t inst_attrib_value[4];           /* bytes 96 to 99 */
  uint8_t underlying_id[4];               /* bytes 100 to 103 */
  uint8_t raw_instrument_id[4];           /* bytes 104 to 107 */
  uint8_t market_depth_implied[4];        /* bytes 108 to 111 */
  uint8_t market_depth[4];                /* bytes 112 to 115 */
  uint8_t market_segment_id[4];           /* bytes 116 to 119 */
  uint8_t max_trade_vol[4];               /* bytes 120 to 123 */
  uint8_t min_lot_size[4];                /* bytes 124 to 127 */
  uint8_t min_lot_size_block[4];          /* bytes 128 to 131 */
  uint8_t min_lot_size_round_lot[4];      /* bytes 132 to 135 */
  uint8_t min_trade_vol[4];               /* bytes 136 to 139 */
  uint8_t reserved_4[4];                  /* bytes 140 to 143 */
  uint8_t contract_multiplier[4];         /* bytes 144 to 147 */
  uint8_t decay_quantity[4];              /* bytes 148 to 151 */
  uint8_t original_contract_size[4];      /* bytes 152 to 155 */
  uint8_t second_reserved_4[4];           /* bytes 156 to 159 */
  uint8_t trading_reference_date[2];      /* bytes 160 to 161 */
  uint8_t appl_id[2];                     /* bytes 162 to 163 */
  uint8_t maturity_year[2];               /* bytes 164 to 165 */
  uint8_t decay_start_date[2];            /* bytes 166 to 167 */
  uint8_t channel[2];                     /* bytes 168 to 169 */
  uint8_t currency[4];                    /* bytes 170 to 173 */
  uint8_t settl_currency[4];              /* bytes 174 to 177 */
  uint8_t secsubtype[6];                  /* bytes 178 to 183 */
  uint8_t raw_symbol[22];                 /* bytes 184 to 205 */
  uint8_t group[21];                      /* bytes 206 to 226 */
  uint8_t exchange[5];                    /* bytes 227 to 231 */
  uint8_t asset[7];                       /* bytes 232 to 238 */
  uint8_t cfi[7];                         /* bytes 239 to 245 */
  uint8_t security_type[7];               /* bytes 246 to 252 */
  uint8_t unit_of_measure[31];            /* bytes 253 to 283 */
  uint8_t underlying[21];                 /* bytes 284 to 304 */
  uint8_t strike_price_currency[4];       /* bytes 305 to 308 */
  uint8_t instrument_class;               /* byte 309 */
  uint8_t reserved_2[2];                  /* bytes 310 to 311 */
  uint8_t strike_price[8];                /* bytes 312 to 319 */
  uint8_t reserved_6[6];                  /* bytes 320 to 325 */
  uint8_t match_algorithm;                /* byte 326 */
  uint8_t md_security_trading_status;     /* byte 327 */
  uint8_t main_fraction;                  /* byte 328 */
  uint8_t price_display_format;           /* byte 329 */
  uint8_t settl_price_type;               /* byte 330 */
  uint8_t sub_fraction;                   /* byte 331 */
  uint8_t underlying_product;             /* byte 332 */
  uint8_t security_update_action;         /* byte 333 */
  uint8_t maturity_month;                 /* byte 334 */
  uint8_t maturity_day;                   /* byte 335 */
  uint8_t maturity_week;                  /* byte 336 */
  uint8_t user_defined_instrument;        /* byte 337 */
  uint8_t contract_multiplier_unit;       /* byte 338 */
  uint8_t flow_schedule_type;             /* byte 339 */
  uint8_t tick_rule;                      /* byte 340 */
  uint8_t dummy_3[3];                     /* bytes 341 to 343 */
} InstrumentDefMsg;

/* any Instrument Def Msg at all: every byte one the checker chooses */
static void any_instrument_def_msg(InstrumentDefMsg *record) {
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->min_price_increment[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->display_factor[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->expiration[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->activation[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->high_limit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->low_limit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->max_price_variation[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trading_reference_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->unit_of_measure_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->min_price_increment_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_ratio[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->inst_attrib_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->underlying_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->raw_instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_depth_implied[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_depth[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_segment_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->max_trade_vol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_lot_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_lot_size_block[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_lot_size_round_lot[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_trade_vol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->contract_multiplier[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->decay_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->original_contract_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->second_reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trading_reference_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->appl_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maturity_year[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->decay_start_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->channel[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->settl_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->secsubtype[i] = arbitrary(); }
  for (size_t i = 0; i < 22; i++) { record->raw_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 21; i++) { record->group[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->exchange[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->asset[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->cfi[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->security_type[i] = arbitrary(); }
  for (size_t i = 0; i < 31; i++) { record->unit_of_measure[i] = arbitrary(); }
  for (size_t i = 0; i < 21; i++) { record->underlying[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price_currency[i] = arbitrary(); }
  record->instrument_class = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->reserved_6[i] = arbitrary(); }
  record->match_algorithm = arbitrary();
  record->md_security_trading_status = arbitrary();
  record->main_fraction = arbitrary();
  record->price_display_format = arbitrary();
  record->settl_price_type = arbitrary();
  record->sub_fraction = arbitrary();
  record->underlying_product = arbitrary();
  record->security_update_action = arbitrary();
  record->maturity_month = arbitrary();
  record->maturity_day = arbitrary();
  record->maturity_week = arbitrary();
  record->user_defined_instrument = arbitrary();
  record->contract_multiplier_unit = arbitrary();
  record->flow_schedule_type = arbitrary();
  record->tick_rule = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->dummy_3[i] = arbitrary(); }
}

/* Instrument Def Msg to the wire: 344 bytes from at, returning where the next byte goes */
static size_t encode_instrument_def_msg(const InstrumentDefMsg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ts_recv[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->min_price_increment[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->display_factor[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expiration[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->activation[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high_limit_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low_limit_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->max_price_variation[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_reference_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->unit_of_measure_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->min_price_increment_amount[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_ratio[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->inst_attrib_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->underlying_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->raw_instrument_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_depth_implied[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_depth[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_segment_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->max_trade_vol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_lot_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_lot_size_block[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_lot_size_round_lot[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_trade_vol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->contract_multiplier[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->decay_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->original_contract_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->second_reserved_4[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_reference_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->appl_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maturity_year[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->decay_start_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->channel[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->settl_currency[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->secsubtype[i]; }
  for (size_t i = 0; i < 22; i++) { wire[at++] = record->raw_symbol[i]; }
  for (size_t i = 0; i < 21; i++) { wire[at++] = record->group[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->exchange[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->asset[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->cfi[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->security_type[i]; }
  for (size_t i = 0; i < 31; i++) { wire[at++] = record->unit_of_measure[i]; }
  for (size_t i = 0; i < 21; i++) { wire[at++] = record->underlying[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price_currency[i]; }
  wire[at++] = record->instrument_class;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->reserved_6[i]; }
  wire[at++] = record->match_algorithm;
  wire[at++] = record->md_security_trading_status;
  wire[at++] = record->main_fraction;
  wire[at++] = record->price_display_format;
  wire[at++] = record->settl_price_type;
  wire[at++] = record->sub_fraction;
  wire[at++] = record->underlying_product;
  wire[at++] = record->security_update_action;
  wire[at++] = record->maturity_month;
  wire[at++] = record->maturity_day;
  wire[at++] = record->maturity_week;
  wire[at++] = record->user_defined_instrument;
  wire[at++] = record->contract_multiplier_unit;
  wire[at++] = record->flow_schedule_type;
  wire[at++] = record->tick_rule;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->dummy_3[i]; }

  return at;
}

/* Instrument Def Msg off the wire: 344 bytes from at, returning where the next byte lies */
static size_t decode_instrument_def_msg(InstrumentDefMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->min_price_increment[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->display_factor[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->expiration[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->activation[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->high_limit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->low_limit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->max_price_variation[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trading_reference_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->unit_of_measure_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->min_price_increment_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_ratio[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->inst_attrib_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->underlying_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->raw_instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_depth_implied[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_depth[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_segment_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->max_trade_vol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_lot_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_lot_size_block[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_lot_size_round_lot[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_trade_vol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->contract_multiplier[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->decay_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->original_contract_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->second_reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trading_reference_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->appl_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maturity_year[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->decay_start_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->channel[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->settl_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->secsubtype[i] = wire[at++]; }
  for (size_t i = 0; i < 22; i++) { record->raw_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 21; i++) { record->group[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->exchange[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->asset[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->cfi[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->security_type[i] = wire[at++]; }
  for (size_t i = 0; i < 31; i++) { record->unit_of_measure[i] = wire[at++]; }
  for (size_t i = 0; i < 21; i++) { record->underlying[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price_currency[i] = wire[at++]; }
  record->instrument_class = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->reserved_6[i] = wire[at++]; }
  record->match_algorithm = wire[at++];
  record->md_security_trading_status = wire[at++];
  record->main_fraction = wire[at++];
  record->price_display_format = wire[at++];
  record->settl_price_type = wire[at++];
  record->sub_fraction = wire[at++];
  record->underlying_product = wire[at++];
  record->security_update_action = wire[at++];
  record->maturity_month = wire[at++];
  record->maturity_day = wire[at++];
  record->maturity_week = wire[at++];
  record->user_defined_instrument = wire[at++];
  record->contract_multiplier_unit = wire[at++];
  record->flow_schedule_type = wire[at++];
  record->tick_rule = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->dummy_3[i] = wire[at++]; }

  return at;
}

/* every field of Instrument Def Msg lies on the wire at its own offset */
static void lies_instrument_def_msg(const InstrumentDefMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->ts_recv[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->min_price_increment[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->display_factor[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->expiration[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->activation[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->high_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->low_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->max_price_variation[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 64 + i] == record->trading_reference_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 72 + i] == record->unit_of_measure_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 80 + i] == record->min_price_increment_amount[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 88 + i] == record->price_ratio[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 96 + i] == record->inst_attrib_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 100 + i] == record->underlying_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 104 + i] == record->raw_instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 108 + i] == record->market_depth_implied[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 112 + i] == record->market_depth[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 116 + i] == record->market_segment_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 120 + i] == record->max_trade_vol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 124 + i] == record->min_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 128 + i] == record->min_lot_size_block[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 132 + i] == record->min_lot_size_round_lot[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 136 + i] == record->min_trade_vol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 140 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 144 + i] == record->contract_multiplier[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 148 + i] == record->decay_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 152 + i] == record->original_contract_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 156 + i] == record->second_reserved_4[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 160 + i] == record->trading_reference_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 162 + i] == record->appl_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 164 + i] == record->maturity_year[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 166 + i] == record->decay_start_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 168 + i] == record->channel[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 170 + i] == record->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 174 + i] == record->settl_currency[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 178 + i] == record->secsubtype[i]); }
  for (size_t i = 0; i < 22; i++) { assert(wire[at + 184 + i] == record->raw_symbol[i]); }
  for (size_t i = 0; i < 21; i++) { assert(wire[at + 206 + i] == record->group[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 227 + i] == record->exchange[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 232 + i] == record->asset[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 239 + i] == record->cfi[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 246 + i] == record->security_type[i]); }
  for (size_t i = 0; i < 31; i++) { assert(wire[at + 253 + i] == record->unit_of_measure[i]); }
  for (size_t i = 0; i < 21; i++) { assert(wire[at + 284 + i] == record->underlying[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 305 + i] == record->strike_price_currency[i]); }
  assert(wire[at + 309] == record->instrument_class);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 310 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 312 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 320 + i] == record->reserved_6[i]); }
  assert(wire[at + 326] == record->match_algorithm);
  assert(wire[at + 327] == record->md_security_trading_status);
  assert(wire[at + 328] == record->main_fraction);
  assert(wire[at + 329] == record->price_display_format);
  assert(wire[at + 330] == record->settl_price_type);
  assert(wire[at + 331] == record->sub_fraction);
  assert(wire[at + 332] == record->underlying_product);
  assert(wire[at + 333] == record->security_update_action);
  assert(wire[at + 334] == record->maturity_month);
  assert(wire[at + 335] == record->maturity_day);
  assert(wire[at + 336] == record->maturity_week);
  assert(wire[at + 337] == record->user_defined_instrument);
  assert(wire[at + 338] == record->contract_multiplier_unit);
  assert(wire[at + 339] == record->flow_schedule_type);
  assert(wire[at + 340] == record->tick_rule);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 341 + i] == record->dummy_3[i]); }
}

/* what was read of Instrument Def Msg is what was written, byte for byte */
static void equal_instrument_def_msg(const InstrumentDefMsg *read, const InstrumentDefMsg *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->ts_recv[i] == written->ts_recv[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->min_price_increment[i] == written->min_price_increment[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->display_factor[i] == written->display_factor[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->expiration[i] == written->expiration[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->activation[i] == written->activation[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->high_limit_price[i] == written->high_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->low_limit_price[i] == written->low_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->max_price_variation[i] == written->max_price_variation[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trading_reference_price[i] == written->trading_reference_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->unit_of_measure_qty[i] == written->unit_of_measure_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->min_price_increment_amount[i] == written->min_price_increment_amount[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_ratio[i] == written->price_ratio[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->inst_attrib_value[i] == written->inst_attrib_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->underlying_id[i] == written->underlying_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->raw_instrument_id[i] == written->raw_instrument_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_depth_implied[i] == written->market_depth_implied[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_depth[i] == written->market_depth[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_segment_id[i] == written->market_segment_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->max_trade_vol[i] == written->max_trade_vol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_lot_size[i] == written->min_lot_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_lot_size_block[i] == written->min_lot_size_block[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_lot_size_round_lot[i] == written->min_lot_size_round_lot[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_trade_vol[i] == written->min_trade_vol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->contract_multiplier[i] == written->contract_multiplier[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->decay_quantity[i] == written->decay_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->original_contract_size[i] == written->original_contract_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->second_reserved_4[i] == written->second_reserved_4[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trading_reference_date[i] == written->trading_reference_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->appl_id[i] == written->appl_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maturity_year[i] == written->maturity_year[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->decay_start_date[i] == written->decay_start_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->channel[i] == written->channel[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->settl_currency[i] == written->settl_currency[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->secsubtype[i] == written->secsubtype[i]); }
  for (size_t i = 0; i < 22; i++) { assert(read->raw_symbol[i] == written->raw_symbol[i]); }
  for (size_t i = 0; i < 21; i++) { assert(read->group[i] == written->group[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->exchange[i] == written->exchange[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->asset[i] == written->asset[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->cfi[i] == written->cfi[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->security_type[i] == written->security_type[i]); }
  for (size_t i = 0; i < 31; i++) { assert(read->unit_of_measure[i] == written->unit_of_measure[i]); }
  for (size_t i = 0; i < 21; i++) { assert(read->underlying[i] == written->underlying[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price_currency[i] == written->strike_price_currency[i]); }
  assert(read->instrument_class == written->instrument_class);
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->reserved_6[i] == written->reserved_6[i]); }
  assert(read->match_algorithm == written->match_algorithm);
  assert(read->md_security_trading_status == written->md_security_trading_status);
  assert(read->main_fraction == written->main_fraction);
  assert(read->price_display_format == written->price_display_format);
  assert(read->settl_price_type == written->settl_price_type);
  assert(read->sub_fraction == written->sub_fraction);
  assert(read->underlying_product == written->underlying_product);
  assert(read->security_update_action == written->security_update_action);
  assert(read->maturity_month == written->maturity_month);
  assert(read->maturity_day == written->maturity_day);
  assert(read->maturity_week == written->maturity_week);
  assert(read->user_defined_instrument == written->user_defined_instrument);
  assert(read->contract_multiplier_unit == written->contract_multiplier_unit);
  assert(read->flow_schedule_type == written->flow_schedule_type);
  assert(read->tick_rule == written->tick_rule);
  for (size_t i = 0; i < 3; i++) { assert(read->dummy_3[i] == written->dummy_3[i]); }
}

/* Instrument Def Msg: written and read back, then read and written back */
static void check_instrument_def_msg(void) {
  InstrumentDefMsg sent;
  InstrumentDefMsg got;
  uint8_t wire[344];
  uint8_t again[344];

  any_instrument_def_msg(&sent);
  assert(encode_instrument_def_msg(&sent, wire, 0) == 344);
  lies_instrument_def_msg(&sent, wire, 0);
  assert(decode_instrument_def_msg(&got, wire, 0) == 344);
  equal_instrument_def_msg(&got, &sent);

  for (size_t i = 0; i < 344; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_def_msg(&got, wire, 0) == 344);
  assert(encode_instrument_def_msg(&got, again, 0) == 344);
  for (size_t i = 0; i < 344; i++) { assert(again[i] == wire[i]); }
}

/* ---- Imbalance Msg: 96 bytes ------------------------------------------------- */

/* An auction imbalance message; the record of the imbalance schema */
typedef struct {
  uint8_t ts_recv[8];                  /* bytes 0 to 7 */
  uint8_t ref_price[8];                /* bytes 8 to 15 */
  uint8_t auction_time[8];             /* bytes 16 to 23 */
  uint8_t cont_book_clr_price[8];      /* bytes 24 to 31 */
  uint8_t auct_interest_clr_price[8];  /* bytes 32 to 39 */
  uint8_t ssr_filling_price[8];        /* bytes 40 to 47 */
  uint8_t ind_match_price[8];          /* bytes 48 to 55 */
  uint8_t upper_collar[8];             /* bytes 56 to 63 */
  uint8_t lower_collar[8];             /* bytes 64 to 71 */
  uint8_t paired_qty[4];               /* bytes 72 to 75 */
  uint8_t total_imbalance_qty[4];      /* bytes 76 to 79 */
  uint8_t market_imbalance_qty[4];     /* bytes 80 to 83 */
  uint8_t unpaired_qty[4];             /* bytes 84 to 87 */
  uint8_t auction_type;                /* byte 88 */
  uint8_t side;                        /* byte 89 */
  uint8_t auction_status;              /* byte 90 */
  uint8_t freeze_status;               /* byte 91 */
  uint8_t num_extensions;              /* byte 92 */
  uint8_t unpaired_side;               /* byte 93 */
  uint8_t significant_imbalance;       /* byte 94 */
  uint8_t reserved_1;                  /* byte 95 */
} ImbalanceMsg;

/* any Imbalance Msg at all: every byte one the checker chooses */
static void any_imbalance_msg(ImbalanceMsg *record) {
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ref_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->auction_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cont_book_clr_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->auct_interest_clr_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ssr_filling_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ind_match_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->upper_collar[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->lower_collar[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->paired_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_imbalance_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_imbalance_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->unpaired_qty[i] = arbitrary(); }
  record->auction_type = arbitrary();
  record->side = arbitrary();
  record->auction_status = arbitrary();
  record->freeze_status = arbitrary();
  record->num_extensions = arbitrary();
  record->unpaired_side = arbitrary();
  record->significant_imbalance = arbitrary();
  record->reserved_1 = arbitrary();
}

/* Imbalance Msg to the wire: 96 bytes from at, returning where the next byte goes */
static size_t encode_imbalance_msg(const ImbalanceMsg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ts_recv[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ref_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->auction_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cont_book_clr_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->auct_interest_clr_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ssr_filling_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ind_match_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->upper_collar[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->lower_collar[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->paired_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_imbalance_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_imbalance_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->unpaired_qty[i]; }
  wire[at++] = record->auction_type;
  wire[at++] = record->side;
  wire[at++] = record->auction_status;
  wire[at++] = record->freeze_status;
  wire[at++] = record->num_extensions;
  wire[at++] = record->unpaired_side;
  wire[at++] = record->significant_imbalance;
  wire[at++] = record->reserved_1;

  return at;
}

/* Imbalance Msg off the wire: 96 bytes from at, returning where the next byte lies */
static size_t decode_imbalance_msg(ImbalanceMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ref_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->auction_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cont_book_clr_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->auct_interest_clr_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ssr_filling_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ind_match_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->upper_collar[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->lower_collar[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->paired_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_imbalance_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_imbalance_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->unpaired_qty[i] = wire[at++]; }
  record->auction_type = wire[at++];
  record->side = wire[at++];
  record->auction_status = wire[at++];
  record->freeze_status = wire[at++];
  record->num_extensions = wire[at++];
  record->unpaired_side = wire[at++];
  record->significant_imbalance = wire[at++];
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Imbalance Msg lies on the wire at its own offset */
static void lies_imbalance_msg(const ImbalanceMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->ts_recv[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->ref_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->auction_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->cont_book_clr_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->auct_interest_clr_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->ssr_filling_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->ind_match_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->upper_collar[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 64 + i] == record->lower_collar[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 72 + i] == record->paired_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 76 + i] == record->total_imbalance_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 80 + i] == record->market_imbalance_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 84 + i] == record->unpaired_qty[i]); }
  assert(wire[at + 88] == record->auction_type);
  assert(wire[at + 89] == record->side);
  assert(wire[at + 90] == record->auction_status);
  assert(wire[at + 91] == record->freeze_status);
  assert(wire[at + 92] == record->num_extensions);
  assert(wire[at + 93] == record->unpaired_side);
  assert(wire[at + 94] == record->significant_imbalance);
  assert(wire[at + 95] == record->reserved_1);
}

/* what was read of Imbalance Msg is what was written, byte for byte */
static void equal_imbalance_msg(const ImbalanceMsg *read, const ImbalanceMsg *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->ts_recv[i] == written->ts_recv[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ref_price[i] == written->ref_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->auction_time[i] == written->auction_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cont_book_clr_price[i] == written->cont_book_clr_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->auct_interest_clr_price[i] == written->auct_interest_clr_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ssr_filling_price[i] == written->ssr_filling_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ind_match_price[i] == written->ind_match_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->upper_collar[i] == written->upper_collar[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->lower_collar[i] == written->lower_collar[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->paired_qty[i] == written->paired_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_imbalance_qty[i] == written->total_imbalance_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_imbalance_qty[i] == written->market_imbalance_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->unpaired_qty[i] == written->unpaired_qty[i]); }
  assert(read->auction_type == written->auction_type);
  assert(read->side == written->side);
  assert(read->auction_status == written->auction_status);
  assert(read->freeze_status == written->freeze_status);
  assert(read->num_extensions == written->num_extensions);
  assert(read->unpaired_side == written->unpaired_side);
  assert(read->significant_imbalance == written->significant_imbalance);
  assert(read->reserved_1 == written->reserved_1);
}

/* Imbalance Msg: written and read back, then read and written back */
static void check_imbalance_msg(void) {
  ImbalanceMsg sent;
  ImbalanceMsg got;
  uint8_t wire[96];
  uint8_t again[96];

  any_imbalance_msg(&sent);
  assert(encode_imbalance_msg(&sent, wire, 0) == 96);
  lies_imbalance_msg(&sent, wire, 0);
  assert(decode_imbalance_msg(&got, wire, 0) == 96);
  equal_imbalance_msg(&got, &sent);

  for (size_t i = 0; i < 96; i++) { wire[i] = arbitrary(); }
  assert(decode_imbalance_msg(&got, wire, 0) == 96);
  assert(encode_imbalance_msg(&got, again, 0) == 96);
  for (size_t i = 0; i < 96; i++) { assert(again[i] == wire[i]); }
}

/* ---- Error Msg: 64 bytes ----------------------------------------------------- */

/* An error message from the Databento Live Subscription Gateway (LSG) */
typedef struct {
  uint8_t err[64];  /* bytes 0 to 63 */
} ErrorMsg;

/* any Error Msg at all: every byte one the checker chooses */
static void any_error_msg(ErrorMsg *record) {
  for (size_t i = 0; i < 64; i++) { record->err[i] = arbitrary(); }
}

/* Error Msg to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_error_msg(const ErrorMsg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 64; i++) { wire[at++] = record->err[i]; }

  return at;
}

/* Error Msg off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_error_msg(ErrorMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 64; i++) { record->err[i] = wire[at++]; }

  return at;
}

/* every field of Error Msg lies on the wire at its own offset */
static void lies_error_msg(const ErrorMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 64; i++) { assert(wire[at + 0 + i] == record->err[i]); }
}

/* what was read of Error Msg is what was written, byte for byte */
static void equal_error_msg(const ErrorMsg *read, const ErrorMsg *written) {
  for (size_t i = 0; i < 64; i++) { assert(read->err[i] == written->err[i]); }
}

/* Error Msg: written and read back, then read and written back */
static void check_error_msg(void) {
  ErrorMsg sent;
  ErrorMsg got;
  uint8_t wire[64];
  uint8_t again[64];

  any_error_msg(&sent);
  assert(encode_error_msg(&sent, wire, 0) == 64);
  lies_error_msg(&sent, wire, 0);
  assert(decode_error_msg(&got, wire, 0) == 64);
  equal_error_msg(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_error_msg(&got, wire, 0) == 64);
  assert(encode_error_msg(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- Symbol Mapping Msg: 64 bytes -------------------------------------------- */

/* A symbol mapping message, which maps a symbol of one SType to another */
typedef struct {
  uint8_t stype_in_symbol[22];   /* bytes 0 to 21 */
  uint8_t stype_out_symbol[22];  /* bytes 22 to 43 */
  uint8_t dummy_4[4];            /* bytes 44 to 47 */
  uint8_t start_ts[8];           /* bytes 48 to 55 */
  uint8_t end_ts[8];             /* bytes 56 to 63 */
} SymbolMappingMsg;

/* any Symbol Mapping Msg at all: every byte one the checker chooses */
static void any_symbol_mapping_msg(SymbolMappingMsg *record) {
  for (size_t i = 0; i < 22; i++) { record->stype_in_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 22; i++) { record->stype_out_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->dummy_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->start_ts[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->end_ts[i] = arbitrary(); }
}

/* Symbol Mapping Msg to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_symbol_mapping_msg(const SymbolMappingMsg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 22; i++) { wire[at++] = record->stype_in_symbol[i]; }
  for (size_t i = 0; i < 22; i++) { wire[at++] = record->stype_out_symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->dummy_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->start_ts[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->end_ts[i]; }

  return at;
}

/* Symbol Mapping Msg off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_symbol_mapping_msg(SymbolMappingMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 22; i++) { record->stype_in_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 22; i++) { record->stype_out_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->dummy_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->start_ts[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->end_ts[i] = wire[at++]; }

  return at;
}

/* every field of Symbol Mapping Msg lies on the wire at its own offset */
static void lies_symbol_mapping_msg(const SymbolMappingMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 22; i++) { assert(wire[at + 0 + i] == record->stype_in_symbol[i]); }
  for (size_t i = 0; i < 22; i++) { assert(wire[at + 22 + i] == record->stype_out_symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->dummy_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->start_ts[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->end_ts[i]); }
}

/* what was read of Symbol Mapping Msg is what was written, byte for byte */
static void equal_symbol_mapping_msg(const SymbolMappingMsg *read, const SymbolMappingMsg *written) {
  for (size_t i = 0; i < 22; i++) { assert(read->stype_in_symbol[i] == written->stype_in_symbol[i]); }
  for (size_t i = 0; i < 22; i++) { assert(read->stype_out_symbol[i] == written->stype_out_symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->dummy_4[i] == written->dummy_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->start_ts[i] == written->start_ts[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->end_ts[i] == written->end_ts[i]); }
}

/* Symbol Mapping Msg: written and read back, then read and written back */
static void check_symbol_mapping_msg(void) {
  SymbolMappingMsg sent;
  SymbolMappingMsg got;
  uint8_t wire[64];
  uint8_t again[64];

  any_symbol_mapping_msg(&sent);
  assert(encode_symbol_mapping_msg(&sent, wire, 0) == 64);
  lies_symbol_mapping_msg(&sent, wire, 0);
  assert(decode_symbol_mapping_msg(&got, wire, 0) == 64);
  equal_symbol_mapping_msg(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_symbol_mapping_msg(&got, wire, 0) == 64);
  assert(encode_symbol_mapping_msg(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Msg: 64 bytes ---------------------------------------------------- */

/* A non-error message from the Databento Live Subscription Gateway (LSG); also used for heartbeating */
typedef struct {
  uint8_t msg[64];  /* bytes 0 to 63 */
} SystemMsg;

/* any System Msg at all: every byte one the checker chooses */
static void any_system_msg(SystemMsg *record) {
  for (size_t i = 0; i < 64; i++) { record->msg[i] = arbitrary(); }
}

/* System Msg to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_system_msg(const SystemMsg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 64; i++) { wire[at++] = record->msg[i]; }

  return at;
}

/* System Msg off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_system_msg(SystemMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 64; i++) { record->msg[i] = wire[at++]; }

  return at;
}

/* every field of System Msg lies on the wire at its own offset */
static void lies_system_msg(const SystemMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 64; i++) { assert(wire[at + 0 + i] == record->msg[i]); }
}

/* what was read of System Msg is what was written, byte for byte */
static void equal_system_msg(const SystemMsg *read, const SystemMsg *written) {
  for (size_t i = 0; i < 64; i++) { assert(read->msg[i] == written->msg[i]); }
}

/* System Msg: written and read back, then read and written back */
static void check_system_msg(void) {
  SystemMsg sent;
  SystemMsg got;
  uint8_t wire[64];
  uint8_t again[64];

  any_system_msg(&sent);
  assert(encode_system_msg(&sent, wire, 0) == 64);
  lies_system_msg(&sent, wire, 0);
  assert(decode_system_msg(&got, wire, 0) == 64);
  equal_system_msg(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_system_msg(&got, wire, 0) == 64);
  assert(encode_system_msg(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- Stat Msg: 48 bytes ------------------------------------------------------ */

/* A statistics message; the record of the statistics schema */
typedef struct {
  uint8_t ts_recv[8];      /* bytes 0 to 7 */
  uint8_t ts_ref[8];       /* bytes 8 to 15 */
  uint8_t price[8];        /* bytes 16 to 23 */
  uint8_t quantity[4];     /* bytes 24 to 27 */
  uint8_t sequence[4];     /* bytes 28 to 31 */
  uint8_t ts_in_delta[4];  /* bytes 32 to 35 */
  uint8_t stat_type[2];    /* bytes 36 to 37 */
  uint8_t channel[2];      /* bytes 38 to 39 */
  uint8_t update_action;   /* byte 40 */
  uint8_t stat_flags;      /* byte 41 */
  uint8_t reserved_6[6];   /* bytes 42 to 47 */
} StatMsg;

/* any Stat Msg at all: every byte one the checker chooses */
static void any_stat_msg(StatMsg *record) {
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ts_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sequence[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ts_in_delta[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->stat_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->channel[i] = arbitrary(); }
  record->update_action = arbitrary();
  record->stat_flags = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->reserved_6[i] = arbitrary(); }
}

/* Stat Msg to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_stat_msg(const StatMsg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ts_recv[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ts_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ts_in_delta[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stat_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->channel[i]; }
  wire[at++] = record->update_action;
  wire[at++] = record->stat_flags;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->reserved_6[i]; }

  return at;
}

/* Stat Msg off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_stat_msg(StatMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ts_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sequence[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ts_in_delta[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->stat_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->channel[i] = wire[at++]; }
  record->update_action = wire[at++];
  record->stat_flags = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->reserved_6[i] = wire[at++]; }

  return at;
}

/* every field of Stat Msg lies on the wire at its own offset */
static void lies_stat_msg(const StatMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->ts_recv[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->ts_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->sequence[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->ts_in_delta[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 36 + i] == record->stat_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->channel[i]); }
  assert(wire[at + 40] == record->update_action);
  assert(wire[at + 41] == record->stat_flags);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 42 + i] == record->reserved_6[i]); }
}

/* what was read of Stat Msg is what was written, byte for byte */
static void equal_stat_msg(const StatMsg *read, const StatMsg *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->ts_recv[i] == written->ts_recv[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ts_ref[i] == written->ts_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sequence[i] == written->sequence[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ts_in_delta[i] == written->ts_in_delta[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->stat_type[i] == written->stat_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->channel[i] == written->channel[i]); }
  assert(read->update_action == written->update_action);
  assert(read->stat_flags == written->stat_flags);
  for (size_t i = 0; i < 6; i++) { assert(read->reserved_6[i] == written->reserved_6[i]); }
}

/* Stat Msg: written and read back, then read and written back */
static void check_stat_msg(void) {
  StatMsg sent;
  StatMsg got;
  uint8_t wire[48];
  uint8_t again[48];

  any_stat_msg(&sent);
  assert(encode_stat_msg(&sent, wire, 0) == 48);
  lies_stat_msg(&sent, wire, 0);
  assert(decode_stat_msg(&got, wire, 0) == 48);
  equal_stat_msg(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_stat_msg(&got, wire, 0) == 48);
  assert(encode_stat_msg(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mbo Msg: 40 bytes ------------------------------------------------------- */

/* A market-by-order (MBO) tick message */
typedef struct {
  uint8_t order_id[8];     /* bytes 0 to 7 */
  uint8_t price[8];        /* bytes 8 to 15 */
  uint8_t size[4];         /* bytes 16 to 19 */
  uint8_t flags;           /* byte 20 */
  uint8_t channel_id;      /* byte 21 */
  uint8_t action;          /* byte 22 */
  uint8_t side;            /* byte 23 */
  uint8_t ts_recv[8];      /* bytes 24 to 31 */
  uint8_t ts_in_delta[4];  /* bytes 32 to 35 */
  uint8_t sequence[4];     /* bytes 36 to 39 */
} MboMsg;

/* any Mbo Msg at all: every byte one the checker chooses */
static void any_mbo_msg(MboMsg *record) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  record->flags = arbitrary();
  record->channel_id = arbitrary();
  record->action = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ts_in_delta[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sequence[i] = arbitrary(); }
}

/* Mbo Msg to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_mbo_msg(const MboMsg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  wire[at++] = record->flags;
  wire[at++] = record->channel_id;
  wire[at++] = record->action;
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ts_recv[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ts_in_delta[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence[i]; }

  return at;
}

/* Mbo Msg off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_mbo_msg(MboMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  record->flags = wire[at++];
  record->channel_id = wire[at++];
  record->action = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ts_in_delta[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sequence[i] = wire[at++]; }

  return at;
}

/* every field of Mbo Msg lies on the wire at its own offset */
static void lies_mbo_msg(const MboMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->size[i]); }
  assert(wire[at + 20] == record->flags);
  assert(wire[at + 21] == record->channel_id);
  assert(wire[at + 22] == record->action);
  assert(wire[at + 23] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->ts_recv[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->ts_in_delta[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->sequence[i]); }
}

/* what was read of Mbo Msg is what was written, byte for byte */
static void equal_mbo_msg(const MboMsg *read, const MboMsg *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  assert(read->flags == written->flags);
  assert(read->channel_id == written->channel_id);
  assert(read->action == written->action);
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->ts_recv[i] == written->ts_recv[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ts_in_delta[i] == written->ts_in_delta[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sequence[i] == written->sequence[i]); }
}

/* Mbo Msg: written and read back, then read and written back */
static void check_mbo_msg(void) {
  MboMsg sent;
  MboMsg got;
  uint8_t wire[40];
  uint8_t again[40];

  any_mbo_msg(&sent);
  assert(encode_mbo_msg(&sent, wire, 0) == 40);
  lies_mbo_msg(&sent, wire, 0);
  assert(decode_mbo_msg(&got, wire, 0) == 40);
  equal_mbo_msg(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_mbo_msg(&got, wire, 0) == 40);
  assert(encode_mbo_msg(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Consolidated Bid Ask Pair: 32 bytes ------------------------------------- */

/* A price level consolidated from multiple venues */
typedef struct {
  uint8_t bid_px[8];             /* bytes 0 to 7 */
  uint8_t ask_px[8];             /* bytes 8 to 15 */
  uint8_t bid_sz[4];             /* bytes 16 to 19 */
  uint8_t ask_sz[4];             /* bytes 20 to 23 */
  uint8_t bid_pb[2];             /* bytes 24 to 25 */
  uint8_t reserved_2[2];         /* bytes 26 to 27 */
  uint8_t ask_pb[2];             /* bytes 28 to 29 */
  uint8_t second_reserved_2[2];  /* bytes 30 to 31 */
} ConsolidatedBidAskPair;

/* any Consolidated Bid Ask Pair at all: every byte one the checker chooses */
static void any_consolidated_bid_ask_pair(ConsolidatedBidAskPair *record) {
  for (size_t i = 0; i < 8; i++) { record->bid_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_px[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_sz[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_sz[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->bid_pb[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ask_pb[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->second_reserved_2[i] = arbitrary(); }
}

/* Consolidated Bid Ask Pair to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_consolidated_bid_ask_pair(const ConsolidatedBidAskPair *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_px[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_sz[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_sz[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->bid_pb[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ask_pb[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->second_reserved_2[i]; }

  return at;
}

/* Consolidated Bid Ask Pair off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_consolidated_bid_ask_pair(ConsolidatedBidAskPair *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->bid_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_px[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_sz[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_sz[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->bid_pb[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ask_pb[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->second_reserved_2[i] = wire[at++]; }

  return at;
}

/* every field of Consolidated Bid Ask Pair lies on the wire at its own offset */
static void lies_consolidated_bid_ask_pair(const ConsolidatedBidAskPair *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->bid_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->ask_px[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->bid_sz[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->ask_sz[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->bid_pb[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 26 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 28 + i] == record->ask_pb[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->second_reserved_2[i]); }
}

/* what was read of Consolidated Bid Ask Pair is what was written, byte for byte */
static void equal_consolidated_bid_ask_pair(const ConsolidatedBidAskPair *read, const ConsolidatedBidAskPair *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->bid_px[i] == written->bid_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_px[i] == written->ask_px[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_sz[i] == written->bid_sz[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_sz[i] == written->ask_sz[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->bid_pb[i] == written->bid_pb[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ask_pb[i] == written->ask_pb[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->second_reserved_2[i] == written->second_reserved_2[i]); }
}

/* Consolidated Bid Ask Pair: written and read back, then read and written back */
static void check_consolidated_bid_ask_pair(void) {
  ConsolidatedBidAskPair sent;
  ConsolidatedBidAskPair got;
  uint8_t wire[32];
  uint8_t again[32];

  any_consolidated_bid_ask_pair(&sent);
  assert(encode_consolidated_bid_ask_pair(&sent, wire, 0) == 32);
  lies_consolidated_bid_ask_pair(&sent, wire, 0);
  assert(decode_consolidated_bid_ask_pair(&got, wire, 0) == 32);
  equal_consolidated_bid_ask_pair(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_consolidated_bid_ask_pair(&got, wire, 0) == 32);
  assert(encode_consolidated_bid_ask_pair(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cmbp 1 Msg: 64 bytes ---------------------------------------------------- */

/* Consolidated market by price implementation with a known book depth of 1; the record of the cmbp-1 and tcbbo schemas */
typedef struct {
  uint8_t price[8];                                  /* bytes 0 to 7 */
  uint8_t size[4];                                   /* bytes 8 to 11 */
  uint8_t action;                                    /* byte 12 */
  uint8_t side;                                      /* byte 13 */
  uint8_t flags;                                     /* byte 14 */
  uint8_t reserved_1;                                /* byte 15 */
  uint8_t ts_recv[8];                                /* bytes 16 to 23 */
  uint8_t ts_in_delta[4];                            /* bytes 24 to 27 */
  uint8_t reserved_4[4];                             /* bytes 28 to 31 */
  ConsolidatedBidAskPair consolidated_bid_ask_pair;  /* bytes 32 to 63 */
} Cmbp1Msg;

/* any Cmbp 1 Msg at all: every byte one the checker chooses */
static void any_cmbp1_msg(Cmbp1Msg *record) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  record->action = arbitrary();
  record->side = arbitrary();
  record->flags = arbitrary();
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ts_in_delta[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  any_consolidated_bid_ask_pair(&record->consolidated_bid_ask_pair);
}

/* Cmbp 1 Msg to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_cmbp1_msg(const Cmbp1Msg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  wire[at++] = record->action;
  wire[at++] = record->side;
  wire[at++] = record->flags;
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ts_recv[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ts_in_delta[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  at = encode_consolidated_bid_ask_pair(&record->consolidated_bid_ask_pair, wire, at);

  return at;
}

/* Cmbp 1 Msg off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_cmbp1_msg(Cmbp1Msg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  record->action = wire[at++];
  record->side = wire[at++];
  record->flags = wire[at++];
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ts_in_delta[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  at = decode_consolidated_bid_ask_pair(&record->consolidated_bid_ask_pair, wire, at);

  return at;
}

/* every field of Cmbp 1 Msg lies on the wire at its own offset */
static void lies_cmbp1_msg(const Cmbp1Msg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->size[i]); }
  assert(wire[at + 12] == record->action);
  assert(wire[at + 13] == record->side);
  assert(wire[at + 14] == record->flags);
  assert(wire[at + 15] == record->reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->ts_recv[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->ts_in_delta[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->reserved_4[i]); }
  lies_consolidated_bid_ask_pair(&record->consolidated_bid_ask_pair, wire, at + 32);
}

/* what was read of Cmbp 1 Msg is what was written, byte for byte */
static void equal_cmbp1_msg(const Cmbp1Msg *read, const Cmbp1Msg *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  assert(read->action == written->action);
  assert(read->side == written->side);
  assert(read->flags == written->flags);
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(read->ts_recv[i] == written->ts_recv[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ts_in_delta[i] == written->ts_in_delta[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  equal_consolidated_bid_ask_pair(&read->consolidated_bid_ask_pair, &written->consolidated_bid_ask_pair);
}

/* Cmbp 1 Msg: written and read back, then read and written back */
static void check_cmbp1_msg(void) {
  Cmbp1Msg sent;
  Cmbp1Msg got;
  uint8_t wire[64];
  uint8_t again[64];

  any_cmbp1_msg(&sent);
  assert(encode_cmbp1_msg(&sent, wire, 0) == 64);
  lies_cmbp1_msg(&sent, wire, 0);
  assert(decode_cmbp1_msg(&got, wire, 0) == 64);
  equal_cmbp1_msg(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_cmbp1_msg(&got, wire, 0) == 64);
  assert(encode_cmbp1_msg(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cbbo Msg: 64 bytes ------------------------------------------------------ */

/* Subsampled consolidated market by price with a known book depth of 1; the record of the cbbo-1s and cbbo-1m schemas */
typedef struct {
  uint8_t price[8];                                  /* bytes 0 to 7 */
  uint8_t size[4];                                   /* bytes 8 to 11 */
  uint8_t reserved_1;                                /* byte 12 */
  uint8_t side;                                      /* byte 13 */
  uint8_t flags;                                     /* byte 14 */
  uint8_t second_reserved_1;                         /* byte 15 */
  uint8_t ts_recv[8];                                /* bytes 16 to 23 */
  uint8_t reserved_8[8];                             /* bytes 24 to 31 */
  ConsolidatedBidAskPair consolidated_bid_ask_pair;  /* bytes 32 to 63 */
} CbboMsg;

/* any Cbbo Msg at all: every byte one the checker chooses */
static void any_cbbo_msg(CbboMsg *record) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  record->side = arbitrary();
  record->flags = arbitrary();
  record->second_reserved_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  any_consolidated_bid_ask_pair(&record->consolidated_bid_ask_pair);
}

/* Cbbo Msg to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_cbbo_msg(const CbboMsg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  wire[at++] = record->reserved_1;
  wire[at++] = record->side;
  wire[at++] = record->flags;
  wire[at++] = record->second_reserved_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ts_recv[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  at = encode_consolidated_bid_ask_pair(&record->consolidated_bid_ask_pair, wire, at);

  return at;
}

/* Cbbo Msg off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_cbbo_msg(CbboMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  record->side = wire[at++];
  record->flags = wire[at++];
  record->second_reserved_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  at = decode_consolidated_bid_ask_pair(&record->consolidated_bid_ask_pair, wire, at);

  return at;
}

/* every field of Cbbo Msg lies on the wire at its own offset */
static void lies_cbbo_msg(const CbboMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->size[i]); }
  assert(wire[at + 12] == record->reserved_1);
  assert(wire[at + 13] == record->side);
  assert(wire[at + 14] == record->flags);
  assert(wire[at + 15] == record->second_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->ts_recv[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->reserved_8[i]); }
  lies_consolidated_bid_ask_pair(&record->consolidated_bid_ask_pair, wire, at + 32);
}

/* what was read of Cbbo Msg is what was written, byte for byte */
static void equal_cbbo_msg(const CbboMsg *read, const CbboMsg *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  assert(read->reserved_1 == written->reserved_1);
  assert(read->side == written->side);
  assert(read->flags == written->flags);
  assert(read->second_reserved_1 == written->second_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(read->ts_recv[i] == written->ts_recv[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  equal_consolidated_bid_ask_pair(&read->consolidated_bid_ask_pair, &written->consolidated_bid_ask_pair);
}

/* Cbbo Msg: written and read back, then read and written back */
static void check_cbbo_msg(void) {
  CbboMsg sent;
  CbboMsg got;
  uint8_t wire[64];
  uint8_t again[64];

  any_cbbo_msg(&sent);
  assert(encode_cbbo_msg(&sent, wire, 0) == 64);
  lies_cbbo_msg(&sent, wire, 0);
  assert(decode_cbbo_msg(&got, wire, 0) == 64);
  equal_cbbo_msg(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_cbbo_msg(&got, wire, 0) == 64);
  assert(encode_cbbo_msg(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- Bbo Msg: 64 bytes ------------------------------------------------------- */

/* Subsampled market by price with a known book depth of 1; the record of the bbo-1s and bbo-1m schemas */
typedef struct {
  uint8_t price[8];           /* bytes 0 to 7 */
  uint8_t size[4];            /* bytes 8 to 11 */
  uint8_t reserved_1;         /* byte 12 */
  uint8_t side;               /* byte 13 */
  uint8_t flags;              /* byte 14 */
  uint8_t second_reserved_1;  /* byte 15 */
  uint8_t ts_recv[8];         /* bytes 16 to 23 */
  uint8_t reserved_4[4];      /* bytes 24 to 27 */
  uint8_t sequence[4];        /* bytes 28 to 31 */
  BidAskPair bid_ask_pair;    /* bytes 32 to 63 */
} BboMsg;

/* any Bbo Msg at all: every byte one the checker chooses */
static void any_bbo_msg(BboMsg *record) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  record->side = arbitrary();
  record->flags = arbitrary();
  record->second_reserved_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sequence[i] = arbitrary(); }
  any_bid_ask_pair(&record->bid_ask_pair);
}

/* Bbo Msg to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_bbo_msg(const BboMsg *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  wire[at++] = record->reserved_1;
  wire[at++] = record->side;
  wire[at++] = record->flags;
  wire[at++] = record->second_reserved_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ts_recv[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence[i]; }
  at = encode_bid_ask_pair(&record->bid_ask_pair, wire, at);

  return at;
}

/* Bbo Msg off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_bbo_msg(BboMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  record->side = wire[at++];
  record->flags = wire[at++];
  record->second_reserved_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->ts_recv[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sequence[i] = wire[at++]; }
  at = decode_bid_ask_pair(&record->bid_ask_pair, wire, at);

  return at;
}

/* every field of Bbo Msg lies on the wire at its own offset */
static void lies_bbo_msg(const BboMsg *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->size[i]); }
  assert(wire[at + 12] == record->reserved_1);
  assert(wire[at + 13] == record->side);
  assert(wire[at + 14] == record->flags);
  assert(wire[at + 15] == record->second_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->ts_recv[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->sequence[i]); }
  lies_bid_ask_pair(&record->bid_ask_pair, wire, at + 32);
}

/* what was read of Bbo Msg is what was written, byte for byte */
static void equal_bbo_msg(const BboMsg *read, const BboMsg *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  assert(read->reserved_1 == written->reserved_1);
  assert(read->side == written->side);
  assert(read->flags == written->flags);
  assert(read->second_reserved_1 == written->second_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(read->ts_recv[i] == written->ts_recv[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sequence[i] == written->sequence[i]); }
  equal_bid_ask_pair(&read->bid_ask_pair, &written->bid_ask_pair);
}

/* Bbo Msg: written and read back, then read and written back */
static void check_bbo_msg(void) {
  BboMsg sent;
  BboMsg got;
  uint8_t wire[64];
  uint8_t again[64];

  any_bbo_msg(&sent);
  assert(encode_bbo_msg(&sent, wire, 0) == 64);
  lies_bbo_msg(&sent, wire, 0);
  assert(decode_bbo_msg(&got, wire, 0) == 64);
  equal_bbo_msg(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_bbo_msg(&got, wire, 0) == 64);
  assert(encode_bbo_msg(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_record_header();
  check_trade_msg();
  check_bid_ask_pair();
  check_mbp1_msg();
  check_ohlcv_msg();
  check_status_msg();
  check_instrument_def_msg();
  check_imbalance_msg();
  check_error_msg();
  check_symbol_mapping_msg();
  check_system_msg();
  check_stat_msg();
  check_mbo_msg();
  check_consolidated_bid_ask_pair();
  check_cmbp1_msg();
  check_cbbo_msg();
  check_bbo_msg();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
