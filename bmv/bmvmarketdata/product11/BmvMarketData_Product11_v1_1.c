// bmv/bmvmarketdata/product11/BmvMarketData_Product11_v1_1.c
/*
 * Bolsa Mexicana de Valores Bmv Market Data Product 11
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

/* ---- INTRA Multicast Header: 17 bytes ---------------------------------------- */

/* BMV INTRA Multicast Header */
typedef struct {
  uint8_t length[2];           /* bytes 0 to 1 */
  uint8_t total_messages;      /* byte 2 */
  uint8_t market_data_group;   /* byte 3 */
  uint8_t session;             /* byte 4 */
  uint8_t sequence_number[4];  /* bytes 5 to 8 */
  uint8_t datetime[8];         /* bytes 9 to 16 */
} INTRAMulticastHeader;

/* any INTRA Multicast Header at all: every byte one the checker chooses */
static void any_i_n_t_r_a_multicast_header(INTRAMulticastHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->length[i] = arbitrary(); }
  record->total_messages = arbitrary();
  record->market_data_group = arbitrary();
  record->session = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->datetime[i] = arbitrary(); }
}

/* INTRA Multicast Header to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_i_n_t_r_a_multicast_header(const INTRAMulticastHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->length[i]; }
  wire[at++] = record->total_messages;
  wire[at++] = record->market_data_group;
  wire[at++] = record->session;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->datetime[i]; }

  return at;
}

/* INTRA Multicast Header off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_i_n_t_r_a_multicast_header(INTRAMulticastHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->length[i] = wire[at++]; }
  record->total_messages = wire[at++];
  record->market_data_group = wire[at++];
  record->session = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->datetime[i] = wire[at++]; }

  return at;
}

/* every field of INTRA Multicast Header lies on the wire at its own offset */
static void lies_i_n_t_r_a_multicast_header(const INTRAMulticastHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->length[i]); }
  assert(wire[at + 2] == record->total_messages);
  assert(wire[at + 3] == record->market_data_group);
  assert(wire[at + 4] == record->session);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->datetime[i]); }
}

/* what was read of INTRA Multicast Header is what was written, byte for byte */
static void equal_i_n_t_r_a_multicast_header(const INTRAMulticastHeader *read, const INTRAMulticastHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->length[i] == written->length[i]); }
  assert(read->total_messages == written->total_messages);
  assert(read->market_data_group == written->market_data_group);
  assert(read->session == written->session);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->datetime[i] == written->datetime[i]); }
}

/* INTRA Multicast Header: written and read back, then read and written back */
static void check_i_n_t_r_a_multicast_header(void) {
  INTRAMulticastHeader sent;
  INTRAMulticastHeader got;
  uint8_t wire[17];
  uint8_t again[17];

  any_i_n_t_r_a_multicast_header(&sent);
  assert(encode_i_n_t_r_a_multicast_header(&sent, wire, 0) == 17);
  lies_i_n_t_r_a_multicast_header(&sent, wire, 0);
  assert(decode_i_n_t_r_a_multicast_header(&got, wire, 0) == 17);
  equal_i_n_t_r_a_multicast_header(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_i_n_t_r_a_multicast_header(&got, wire, 0) == 17);
  assert(encode_i_n_t_r_a_multicast_header(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 3 bytes ------------------------------------------------- */

/* Message length and message type */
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

/* ---- Events System Message: 22 bytes ----------------------------------------- */

/* The system of events message is used to inform that an event has occurred, which needs to be of public domain. */
typedef struct {
  uint8_t instrument_number[4];  /* bytes 0 to 3 */
  uint8_t event_code;            /* byte 4 */
  uint8_t market;                /* byte 5 */
  uint8_t sending_time[8];       /* bytes 6 to 13 */
  uint8_t ending_time[8];        /* bytes 14 to 21 */
} EventsSystemMessage;

/* any Events System Message at all: every byte one the checker chooses */
static void any_events_system_message(EventsSystemMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_number[i] = arbitrary(); }
  record->event_code = arbitrary();
  record->market = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ending_time[i] = arbitrary(); }
}

/* Events System Message to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_events_system_message(const EventsSystemMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_number[i]; }
  wire[at++] = record->event_code;
  wire[at++] = record->market;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ending_time[i]; }

  return at;
}

/* Events System Message off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_events_system_message(EventsSystemMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_number[i] = wire[at++]; }
  record->event_code = wire[at++];
  record->market = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ending_time[i] = wire[at++]; }

  return at;
}

/* every field of Events System Message lies on the wire at its own offset */
static void lies_events_system_message(const EventsSystemMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_number[i]); }
  assert(wire[at + 4] == record->event_code);
  assert(wire[at + 5] == record->market);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 6 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->ending_time[i]); }
}

/* what was read of Events System Message is what was written, byte for byte */
static void equal_events_system_message(const EventsSystemMessage *read, const EventsSystemMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_number[i] == written->instrument_number[i]); }
  assert(read->event_code == written->event_code);
  assert(read->market == written->market);
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ending_time[i] == written->ending_time[i]); }
}

/* Events System Message: written and read back, then read and written back */
static void check_events_system_message(void) {
  EventsSystemMessage sent;
  EventsSystemMessage got;
  uint8_t wire[22];
  uint8_t again[22];

  any_events_system_message(&sent);
  assert(encode_events_system_message(&sent, wire, 0) == 22);
  lies_events_system_message(&sent, wire, 0);
  assert(decode_events_system_message(&got, wire, 0) == 22);
  equal_events_system_message(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_events_system_message(&got, wire, 0) == 22);
  assert(encode_events_system_message(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Cancellation Message: 8 bytes ------------------------------------- */

/* This message is sent when a transaction is cancelled from the BMV system. */
typedef struct {
  uint8_t instrument_number[4];  /* bytes 0 to 3 */
  uint8_t trade_number[4];       /* bytes 4 to 7 */
} TradeCancellationMessage;

/* any Trade Cancellation Message at all: every byte one the checker chooses */
static void any_trade_cancellation_message(TradeCancellationMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = arbitrary(); }
}

/* Trade Cancellation Message to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_trade_cancellation_message(const TradeCancellationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_number[i]; }

  return at;
}

/* Trade Cancellation Message off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_trade_cancellation_message(TradeCancellationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = wire[at++]; }

  return at;
}

/* every field of Trade Cancellation Message lies on the wire at its own offset */
static void lies_trade_cancellation_message(const TradeCancellationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->trade_number[i]); }
}

/* what was read of Trade Cancellation Message is what was written, byte for byte */
static void equal_trade_cancellation_message(const TradeCancellationMessage *read, const TradeCancellationMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_number[i] == written->instrument_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_number[i] == written->trade_number[i]); }
}

/* Trade Cancellation Message: written and read back, then read and written back */
static void check_trade_cancellation_message(void) {
  TradeCancellationMessage sent;
  TradeCancellationMessage got;
  uint8_t wire[8];
  uint8_t again[8];

  any_trade_cancellation_message(&sent);
  assert(encode_trade_cancellation_message(&sent, wire, 0) == 8);
  lies_trade_cancellation_message(&sent, wire, 0);
  assert(decode_trade_cancellation_message(&got, wire, 0) == 8);
  equal_trade_cancellation_message(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_cancellation_message(&got, wire, 0) == 8);
  assert(encode_trade_cancellation_message(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Capital Trades Message: 51 bytes ---------------------------------------- */

/* Contains information on any BMV accepted transaction. */
typedef struct {
  uint8_t instrument_number[4];  /* bytes 0 to 3 */
  uint8_t trade_time[8];         /* bytes 4 to 11 */
  uint8_t volume[4];             /* bytes 12 to 15 */
  uint8_t price[8];              /* bytes 16 to 23 */
  uint8_t concertation_type;     /* byte 24 */
  uint8_t trade_number[4];       /* bytes 25 to 28 */
  uint8_t price_setter;          /* byte 29 */
  uint8_t operation_type;        /* byte 30 */
  uint8_t amount[8];             /* bytes 31 to 38 */
  uint8_t buy[5];                /* bytes 39 to 43 */
  uint8_t sell[5];               /* bytes 44 to 48 */
  uint8_t settlement;            /* byte 49 */
  uint8_t auction_indicator;     /* byte 50 */
} CapitalTradesMessage;

/* any Capital Trades Message at all: every byte one the checker chooses */
static void any_capital_trades_message(CapitalTradesMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->concertation_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = arbitrary(); }
  record->price_setter = arbitrary();
  record->operation_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->amount[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->buy[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->sell[i] = arbitrary(); }
  record->settlement = arbitrary();
  record->auction_indicator = arbitrary();
}

/* Capital Trades Message to the wire: 51 bytes from at, returning where the next byte goes */
static size_t encode_capital_trades_message(const CapitalTradesMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->concertation_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_number[i]; }
  wire[at++] = record->price_setter;
  wire[at++] = record->operation_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->amount[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->buy[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->sell[i]; }
  wire[at++] = record->settlement;
  wire[at++] = record->auction_indicator;

  return at;
}

/* Capital Trades Message off the wire: 51 bytes from at, returning where the next byte lies */
static size_t decode_capital_trades_message(CapitalTradesMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->concertation_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = wire[at++]; }
  record->price_setter = wire[at++];
  record->operation_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->amount[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->buy[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->sell[i] = wire[at++]; }
  record->settlement = wire[at++];
  record->auction_indicator = wire[at++];

  return at;
}

/* every field of Capital Trades Message lies on the wire at its own offset */
static void lies_capital_trades_message(const CapitalTradesMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->trade_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price[i]); }
  assert(wire[at + 24] == record->concertation_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->trade_number[i]); }
  assert(wire[at + 29] == record->price_setter);
  assert(wire[at + 30] == record->operation_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 31 + i] == record->amount[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 39 + i] == record->buy[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 44 + i] == record->sell[i]); }
  assert(wire[at + 49] == record->settlement);
  assert(wire[at + 50] == record->auction_indicator);
}

/* what was read of Capital Trades Message is what was written, byte for byte */
static void equal_capital_trades_message(const CapitalTradesMessage *read, const CapitalTradesMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_number[i] == written->instrument_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_time[i] == written->trade_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume[i] == written->volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->concertation_type == written->concertation_type);
  for (size_t i = 0; i < 4; i++) { assert(read->trade_number[i] == written->trade_number[i]); }
  assert(read->price_setter == written->price_setter);
  assert(read->operation_type == written->operation_type);
  for (size_t i = 0; i < 8; i++) { assert(read->amount[i] == written->amount[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->buy[i] == written->buy[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->sell[i] == written->sell[i]); }
  assert(read->settlement == written->settlement);
  assert(read->auction_indicator == written->auction_indicator);
}

/* Capital Trades Message: written and read back, then read and written back */
static void check_capital_trades_message(void) {
  CapitalTradesMessage sent;
  CapitalTradesMessage got;
  uint8_t wire[51];
  uint8_t again[51];

  any_capital_trades_message(&sent);
  assert(encode_capital_trades_message(&sent, wire, 0) == 51);
  lies_capital_trades_message(&sent, wire, 0);
  assert(decode_capital_trades_message(&got, wire, 0) == 51);
  equal_capital_trades_message(&got, &sent);

  for (size_t i = 0; i < 51; i++) { wire[i] = arbitrary(); }
  assert(decode_capital_trades_message(&got, wire, 0) == 51);
  assert(encode_capital_trades_message(&got, again, 0) == 51);
  for (size_t i = 0; i < 51; i++) { assert(again[i] == wire[i]); }
}

/* ---- Registry Operations Message: 61 bytes ----------------------------------- */

/* Sent whenever there is a debt or capital instrument placement. */
typedef struct {
  uint8_t instrument_number[4];  /* bytes 0 to 3 */
  uint8_t offer_type;            /* byte 4 */
  uint8_t income;                /* byte 5 */
  uint8_t value_type[4];         /* bytes 6 to 9 */
  uint8_t issuer[7];             /* bytes 10 to 16 */
  uint8_t series[6];             /* bytes 17 to 22 */
  uint8_t maximum_volume[8];     /* bytes 23 to 30 */
  uint8_t registered_volume[8];  /* bytes 31 to 38 */
  uint8_t price_rate[8];         /* bytes 39 to 46 */
  uint8_t settlement_date[8];    /* bytes 47 to 54 */
  uint8_t firm[5];               /* bytes 55 to 59 */
  uint8_t movement;              /* byte 60 */
} RegistryOperationsMessage;

/* any Registry Operations Message at all: every byte one the checker chooses */
static void any_registry_operations_message(RegistryOperationsMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_number[i] = arbitrary(); }
  record->offer_type = arbitrary();
  record->income = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->value_type[i] = arbitrary(); }
  for (size_t i = 0; i < 7; i++) { record->issuer[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->series[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maximum_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->registered_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->firm[i] = arbitrary(); }
  record->movement = arbitrary();
}

/* Registry Operations Message to the wire: 61 bytes from at, returning where the next byte goes */
static size_t encode_registry_operations_message(const RegistryOperationsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_number[i]; }
  wire[at++] = record->offer_type;
  wire[at++] = record->income;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->value_type[i]; }
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->issuer[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->series[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maximum_volume[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->registered_volume[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_rate[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_date[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->firm[i]; }
  wire[at++] = record->movement;

  return at;
}

/* Registry Operations Message off the wire: 61 bytes from at, returning where the next byte lies */
static size_t decode_registry_operations_message(RegistryOperationsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_number[i] = wire[at++]; }
  record->offer_type = wire[at++];
  record->income = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->value_type[i] = wire[at++]; }
  for (size_t i = 0; i < 7; i++) { record->issuer[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->series[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maximum_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->registered_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->firm[i] = wire[at++]; }
  record->movement = wire[at++];

  return at;
}

/* every field of Registry Operations Message lies on the wire at its own offset */
static void lies_registry_operations_message(const RegistryOperationsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_number[i]); }
  assert(wire[at + 4] == record->offer_type);
  assert(wire[at + 5] == record->income);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 6 + i] == record->value_type[i]); }
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 10 + i] == record->issuer[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 17 + i] == record->series[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 23 + i] == record->maximum_volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 31 + i] == record->registered_volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 39 + i] == record->price_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 47 + i] == record->settlement_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 55 + i] == record->firm[i]); }
  assert(wire[at + 60] == record->movement);
}

/* what was read of Registry Operations Message is what was written, byte for byte */
static void equal_registry_operations_message(const RegistryOperationsMessage *read, const RegistryOperationsMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_number[i] == written->instrument_number[i]); }
  assert(read->offer_type == written->offer_type);
  assert(read->income == written->income);
  for (size_t i = 0; i < 4; i++) { assert(read->value_type[i] == written->value_type[i]); }
  for (size_t i = 0; i < 7; i++) { assert(read->issuer[i] == written->issuer[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->series[i] == written->series[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maximum_volume[i] == written->maximum_volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->registered_volume[i] == written->registered_volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_rate[i] == written->price_rate[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_date[i] == written->settlement_date[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->firm[i] == written->firm[i]); }
  assert(read->movement == written->movement);
}

/* Registry Operations Message: written and read back, then read and written back */
static void check_registry_operations_message(void) {
  RegistryOperationsMessage sent;
  RegistryOperationsMessage got;
  uint8_t wire[61];
  uint8_t again[61];

  any_registry_operations_message(&sent);
  assert(encode_registry_operations_message(&sent, wire, 0) == 61);
  lies_registry_operations_message(&sent, wire, 0);
  assert(decode_registry_operations_message(&got, wire, 0) == 61);
  equal_registry_operations_message(&got, &sent);

  for (size_t i = 0; i < 61; i++) { wire[i] = arbitrary(); }
  assert(decode_registry_operations_message(&got, wire, 0) == 61);
  assert(encode_registry_operations_message(&got, again, 0) == 61);
  for (size_t i = 0; i < 61; i++) { assert(again[i] == wire[i]); }
}

/* ---- Public Offerings Message: 66 bytes -------------------------------------- */

/* Trade from a Public offering. */
typedef struct {
  uint8_t instrument_number[4];       /* bytes 0 to 3 */
  uint8_t number[4];                  /* bytes 4 to 7 */
  uint8_t volume_long[8];             /* bytes 8 to 15 */
  uint8_t discount_rate_or_price[8];  /* bytes 16 to 23 */
  uint8_t rate_of_return[4];          /* bytes 24 to 27 */
  uint8_t term_days[2];               /* bytes 28 to 29 */
  uint8_t currency_type;              /* byte 30 */
  uint8_t settlement;                 /* byte 31 */
  uint8_t buy[5];                     /* bytes 32 to 36 */
  uint8_t sell[5];                    /* bytes 37 to 41 */
  uint8_t placement_date[8];          /* bytes 42 to 49 */
  uint8_t issue_date[8];              /* bytes 50 to 57 */
  uint8_t maturity_date[8];           /* bytes 58 to 65 */
} PublicOfferingsMessage;

/* any Public Offerings Message at all: every byte one the checker chooses */
static void any_public_offerings_message(PublicOfferingsMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->instrument_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->volume_long[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->discount_rate_or_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rate_of_return[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->term_days[i] = arbitrary(); }
  record->currency_type = arbitrary();
  record->settlement = arbitrary();
  for (size_t i = 0; i < 5; i++) { record->buy[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->sell[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->placement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->issue_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity_date[i] = arbitrary(); }
}

/* Public Offerings Message to the wire: 66 bytes from at, returning where the next byte goes */
static size_t encode_public_offerings_message(const PublicOfferingsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->volume_long[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->discount_rate_or_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rate_of_return[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->term_days[i]; }
  wire[at++] = record->currency_type;
  wire[at++] = record->settlement;
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->buy[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->sell[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->placement_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->issue_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity_date[i]; }

  return at;
}

/* Public Offerings Message off the wire: 66 bytes from at, returning where the next byte lies */
static size_t decode_public_offerings_message(PublicOfferingsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->instrument_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->volume_long[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->discount_rate_or_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rate_of_return[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->term_days[i] = wire[at++]; }
  record->currency_type = wire[at++];
  record->settlement = wire[at++];
  for (size_t i = 0; i < 5; i++) { record->buy[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->sell[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->placement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->issue_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity_date[i] = wire[at++]; }

  return at;
}

/* every field of Public Offerings Message lies on the wire at its own offset */
static void lies_public_offerings_message(const PublicOfferingsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->instrument_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->volume_long[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->discount_rate_or_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->rate_of_return[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 28 + i] == record->term_days[i]); }
  assert(wire[at + 30] == record->currency_type);
  assert(wire[at + 31] == record->settlement);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 32 + i] == record->buy[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 37 + i] == record->sell[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->placement_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 50 + i] == record->issue_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 58 + i] == record->maturity_date[i]); }
}

/* what was read of Public Offerings Message is what was written, byte for byte */
static void equal_public_offerings_message(const PublicOfferingsMessage *read, const PublicOfferingsMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_number[i] == written->instrument_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->number[i] == written->number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->volume_long[i] == written->volume_long[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->discount_rate_or_price[i] == written->discount_rate_or_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rate_of_return[i] == written->rate_of_return[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->term_days[i] == written->term_days[i]); }
  assert(read->currency_type == written->currency_type);
  assert(read->settlement == written->settlement);
  for (size_t i = 0; i < 5; i++) { assert(read->buy[i] == written->buy[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->sell[i] == written->sell[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->placement_date[i] == written->placement_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->issue_date[i] == written->issue_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity_date[i] == written->maturity_date[i]); }
}

/* Public Offerings Message: written and read back, then read and written back */
static void check_public_offerings_message(void) {
  PublicOfferingsMessage sent;
  PublicOfferingsMessage got;
  uint8_t wire[66];
  uint8_t again[66];

  any_public_offerings_message(&sent);
  assert(encode_public_offerings_message(&sent, wire, 0) == 66);
  lies_public_offerings_message(&sent, wire, 0);
  assert(decode_public_offerings_message(&got, wire, 0) == 66);
  equal_public_offerings_message(&got, &sent);

  for (size_t i = 0; i < 66; i++) { wire[i] = arbitrary(); }
  assert(decode_public_offerings_message(&got, wire, 0) == 66);
  assert(encode_public_offerings_message(&got, again, 0) == 66);
  for (size_t i = 0; i < 66; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_i_n_t_r_a_multicast_header();
  check_message_header();
  check_events_system_message();
  check_trade_cancellation_message();
  check_capital_trades_message();
  check_registry_operations_message();
  check_public_offerings_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
