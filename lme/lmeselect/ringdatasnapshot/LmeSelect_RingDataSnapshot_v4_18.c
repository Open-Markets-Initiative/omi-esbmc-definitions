// lme/lmeselect/ringdatasnapshot/LmeSelect_RingDataSnapshot_v4_18.c
/*
 * The London Metal Exchange LMEsource RingData Refresh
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

/* ---- Packet Header: 16 bytes ------------------------------------------------- */

/* LMEsource packet header, giving the packet size, the number of messages it carries, the sequence number of the first of them and the time the packet was sent */
typedef struct {
  uint8_t pkt_size[2];   /* bytes 0 to 1 */
  uint8_t msg_count;     /* byte 2 */
  uint8_t filler;        /* byte 3 */
  uint8_t seq_num[4];    /* bytes 4 to 7 */
  uint8_t send_time[8];  /* bytes 8 to 15 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->pkt_size[i] = arbitrary(); }
  record->msg_count = arbitrary();
  record->filler = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->send_time[i] = arbitrary(); }
}

/* Packet Header to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->pkt_size[i]; }
  wire[at++] = record->msg_count;
  wire[at++] = record->filler;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->send_time[i]; }

  return at;
}

/* Packet Header off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->pkt_size[i] = wire[at++]; }
  record->msg_count = wire[at++];
  record->filler = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->send_time[i] = wire[at++]; }

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->pkt_size[i]); }
  assert(wire[at + 2] == record->msg_count);
  assert(wire[at + 3] == record->filler);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->send_time[i]); }
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->pkt_size[i] == written->pkt_size[i]); }
  assert(read->msg_count == written->msg_count);
  assert(read->filler == written->filler);
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->send_time[i] == written->send_time[i]); }
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[16];
  uint8_t again[16];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 16);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 16);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 16);
  assert(encode_packet_header(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 4 bytes ------------------------------------------------- */

/* LMEsource message header, giving the size of the message and its type */
typedef struct {
  uint8_t msg_size[2];  /* bytes 0 to 1 */
  uint8_t msg_type[2];  /* bytes 2 to 3 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->msg_size[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->msg_type[i] = arbitrary(); }
}

/* Message Header to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->msg_size[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->msg_type[i]; }

  return at;
}

/* Message Header off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->msg_size[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->msg_type[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->msg_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->msg_type[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->msg_size[i] == written->msg_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->msg_type[i] == written->msg_type[i]); }
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[4];
  uint8_t again[4];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 4);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 4);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 4);
  assert(encode_message_header(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sequence Reset Message: 4 bytes ----------------------------------------- */

/* Sent on each multicast channel at start of day, and intraday in case of a disaster recovery. The client must ignore the sequence number of the Sequence Reset message itself and set the next expected sequence number to NewSeqNo, clear all cached data for all instruments and subscribe to the refresh channels to receive the current state of the market. */
typedef struct {
  uint8_t new_seq_no[4];  /* bytes 0 to 3 */
} SequenceResetMessage;

/* any Sequence Reset Message at all: every byte one the checker chooses */
static void any_sequence_reset_message(SequenceResetMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->new_seq_no[i] = arbitrary(); }
}

/* Sequence Reset Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_sequence_reset_message(const SequenceResetMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->new_seq_no[i]; }

  return at;
}

/* Sequence Reset Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_sequence_reset_message(SequenceResetMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->new_seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Sequence Reset Message lies on the wire at its own offset */
static void lies_sequence_reset_message(const SequenceResetMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->new_seq_no[i]); }
}

/* what was read of Sequence Reset Message is what was written, byte for byte */
static void equal_sequence_reset_message(const SequenceResetMessage *read, const SequenceResetMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->new_seq_no[i] == written->new_seq_no[i]); }
}

/* Sequence Reset Message: written and read back, then read and written back */
static void check_sequence_reset_message(void) {
  SequenceResetMessage sent;
  SequenceResetMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_sequence_reset_message(&sent);
  assert(encode_sequence_reset_message(&sent, wire, 0) == 4);
  lies_sequence_reset_message(&sent, wire, 0);
  assert(decode_sequence_reset_message(&got, wire, 0) == 4);
  equal_sequence_reset_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_sequence_reset_message(&got, wire, 0) == 4);
  assert(encode_sequence_reset_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market State Product Message: 15 bytes ---------------------------------- */

/* Indicates the trading state of the product on the Ring and includes the ring session. */
typedef struct {
  uint8_t trading_venue[2];  /* bytes 0 to 1 */
  uint8_t timeof_event[8];   /* bytes 2 to 9 */
  uint8_t product_code[2];   /* bytes 10 to 11 */
  uint8_t trading_state;     /* byte 12 */
  uint8_t ring_session[2];   /* bytes 13 to 14 */
} MarketStateProductMessage;

/* any Market State Product Message at all: every byte one the checker chooses */
static void any_market_state_product_message(MarketStateProductMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->trading_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timeof_event[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->product_code[i] = arbitrary(); }
  record->trading_state = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->ring_session[i] = arbitrary(); }
}

/* Market State Product Message to the wire: 15 bytes from at, returning where the next byte goes */
static size_t encode_market_state_product_message(const MarketStateProductMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timeof_event[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->product_code[i]; }
  wire[at++] = record->trading_state;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ring_session[i]; }

  return at;
}

/* Market State Product Message off the wire: 15 bytes from at, returning where the next byte lies */
static size_t decode_market_state_product_message(MarketStateProductMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->trading_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timeof_event[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->product_code[i] = wire[at++]; }
  record->trading_state = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->ring_session[i] = wire[at++]; }

  return at;
}

/* every field of Market State Product Message lies on the wire at its own offset */
static void lies_market_state_product_message(const MarketStateProductMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->trading_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->timeof_event[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->product_code[i]); }
  assert(wire[at + 12] == record->trading_state);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 13 + i] == record->ring_session[i]); }
}

/* what was read of Market State Product Message is what was written, byte for byte */
static void equal_market_state_product_message(const MarketStateProductMessage *read, const MarketStateProductMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->trading_venue[i] == written->trading_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timeof_event[i] == written->timeof_event[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->product_code[i] == written->product_code[i]); }
  assert(read->trading_state == written->trading_state);
  for (size_t i = 0; i < 2; i++) { assert(read->ring_session[i] == written->ring_session[i]); }
}

/* Market State Product Message: written and read back, then read and written back */
static void check_market_state_product_message(void) {
  MarketStateProductMessage sent;
  MarketStateProductMessage got;
  uint8_t wire[15];
  uint8_t again[15];

  any_market_state_product_message(&sent);
  assert(encode_market_state_product_message(&sent, wire, 0) == 15);
  lies_market_state_product_message(&sent, wire, 0);
  assert(decode_market_state_product_message(&got, wire, 0) == 15);
  equal_market_state_product_message(&got, &sent);

  for (size_t i = 0; i < 15; i++) { wire[i] = arbitrary(); }
  assert(decode_market_state_product_message(&got, wire, 0) == 15);
  assert(encode_market_state_product_message(&got, again, 0) == 15);
  for (size_t i = 0; i < 15; i++) { assert(again[i] == wire[i]); }
}

/* ---- Indicative Trade Price Message: 29 bytes -------------------------------- */

/* Generated each time there is a trade price and when a price has been deleted. */
typedef struct {
  uint8_t timeof_event[8];            /* bytes 0 to 7 */
  uint8_t tradable_instrument_id[8];  /* bytes 8 to 15 */
  uint8_t trading_venue[2];           /* bytes 16 to 17 */
  uint8_t ring_session[2];            /* bytes 18 to 19 */
  uint8_t indicative_price_type;      /* byte 20 */
  uint8_t indicative_trade_price[8];  /* bytes 21 to 28 */
} IndicativeTradePriceMessage;

/* any Indicative Trade Price Message at all: every byte one the checker chooses */
static void any_indicative_trade_price_message(IndicativeTradePriceMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timeof_event[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->tradable_instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trading_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ring_session[i] = arbitrary(); }
  record->indicative_price_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->indicative_trade_price[i] = arbitrary(); }
}

/* Indicative Trade Price Message to the wire: 29 bytes from at, returning where the next byte goes */
static size_t encode_indicative_trade_price_message(const IndicativeTradePriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timeof_event[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->tradable_instrument_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trading_venue[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ring_session[i]; }
  wire[at++] = record->indicative_price_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->indicative_trade_price[i]; }

  return at;
}

/* Indicative Trade Price Message off the wire: 29 bytes from at, returning where the next byte lies */
static size_t decode_indicative_trade_price_message(IndicativeTradePriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timeof_event[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->tradable_instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trading_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ring_session[i] = wire[at++]; }
  record->indicative_price_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->indicative_trade_price[i] = wire[at++]; }

  return at;
}

/* every field of Indicative Trade Price Message lies on the wire at its own offset */
static void lies_indicative_trade_price_message(const IndicativeTradePriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timeof_event[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->tradable_instrument_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->trading_venue[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->ring_session[i]); }
  assert(wire[at + 20] == record->indicative_price_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->indicative_trade_price[i]); }
}

/* what was read of Indicative Trade Price Message is what was written, byte for byte */
static void equal_indicative_trade_price_message(const IndicativeTradePriceMessage *read, const IndicativeTradePriceMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timeof_event[i] == written->timeof_event[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->tradable_instrument_id[i] == written->tradable_instrument_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trading_venue[i] == written->trading_venue[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ring_session[i] == written->ring_session[i]); }
  assert(read->indicative_price_type == written->indicative_price_type);
  for (size_t i = 0; i < 8; i++) { assert(read->indicative_trade_price[i] == written->indicative_trade_price[i]); }
}

/* Indicative Trade Price Message: written and read back, then read and written back */
static void check_indicative_trade_price_message(void) {
  IndicativeTradePriceMessage sent;
  IndicativeTradePriceMessage got;
  uint8_t wire[29];
  uint8_t again[29];

  any_indicative_trade_price_message(&sent);
  assert(encode_indicative_trade_price_message(&sent, wire, 0) == 29);
  lies_indicative_trade_price_message(&sent, wire, 0);
  assert(decode_indicative_trade_price_message(&got, wire, 0) == 29);
  equal_indicative_trade_price_message(&got, &sent);

  for (size_t i = 0; i < 29; i++) { wire[i] = arbitrary(); }
  assert(decode_indicative_trade_price_message(&got, wire, 0) == 29);
  assert(encode_indicative_trade_price_message(&got, again, 0) == 29);
  for (size_t i = 0; i < 29; i++) { assert(again[i] == wire[i]); }
}

/* ---- Refresh Complete Message: 4 bytes --------------------------------------- */

/* Published to mark the end of a refresh cycle. */
typedef struct {
  uint8_t last_seq_num[4];  /* bytes 0 to 3 */
} RefreshCompleteMessage;

/* any Refresh Complete Message at all: every byte one the checker chooses */
static void any_refresh_complete_message(RefreshCompleteMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->last_seq_num[i] = arbitrary(); }
}

/* Refresh Complete Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_refresh_complete_message(const RefreshCompleteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_seq_num[i]; }

  return at;
}

/* Refresh Complete Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_refresh_complete_message(RefreshCompleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->last_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of Refresh Complete Message lies on the wire at its own offset */
static void lies_refresh_complete_message(const RefreshCompleteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->last_seq_num[i]); }
}

/* what was read of Refresh Complete Message is what was written, byte for byte */
static void equal_refresh_complete_message(const RefreshCompleteMessage *read, const RefreshCompleteMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->last_seq_num[i] == written->last_seq_num[i]); }
}

/* Refresh Complete Message: written and read back, then read and written back */
static void check_refresh_complete_message(void) {
  RefreshCompleteMessage sent;
  RefreshCompleteMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_refresh_complete_message(&sent);
  assert(encode_refresh_complete_message(&sent, wire, 0) == 4);
  lies_refresh_complete_message(&sent, wire, 0);
  assert(decode_refresh_complete_message(&got, wire, 0) == 4);
  equal_refresh_complete_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_refresh_complete_message(&got, wire, 0) == 4);
  assert(encode_refresh_complete_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_sequence_reset_message();
  check_market_state_product_message();
  check_indicative_trade_price_message();
  check_refresh_complete_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
