// euronext/optiq/streamproregulatory/Euronext_Optiq_StreamProRegulatory_v6_71.c
/*
 * Euronext Stream Pro Regulatory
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
 *   - a Conversion rule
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

/* Stream Pro Market Data Packet Header */
typedef struct {
  uint8_t packet_time[8];             /* bytes 0 to 7 */
  uint8_t packet_sequence_number[4];  /* bytes 8 to 11 */
  uint8_t packet_flags[2];            /* bytes 12 to 13 */
  uint8_t channel_id[2];              /* bytes 14 to 15 */
} MarketDataPacketHeader;

/* any Market Data Packet Header at all: every byte one the checker chooses */
static void any_market_data_packet_header(MarketDataPacketHeader *record) {
  for (size_t i = 0; i < 8; i++) { record->packet_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->packet_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->packet_flags[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->channel_id[i] = arbitrary(); }
}

/* Market Data Packet Header to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_market_data_packet_header(const MarketDataPacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->packet_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->packet_sequence_number[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->packet_flags[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->channel_id[i]; }

  return at;
}

/* Market Data Packet Header off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_market_data_packet_header(MarketDataPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->packet_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->packet_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->packet_flags[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->channel_id[i] = wire[at++]; }

  return at;
}

/* every field of Market Data Packet Header lies on the wire at its own offset */
static void lies_market_data_packet_header(const MarketDataPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->packet_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->packet_sequence_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->packet_flags[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->channel_id[i]); }
}

/* what was read of Market Data Packet Header is what was written, byte for byte */
static void equal_market_data_packet_header(const MarketDataPacketHeader *read, const MarketDataPacketHeader *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->packet_time[i] == written->packet_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->packet_sequence_number[i] == written->packet_sequence_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->packet_flags[i] == written->packet_flags[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->channel_id[i] == written->channel_id[i]); }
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

/* ---- Message Header: 8 bytes ------------------------------------------------- */

/* Optiq Sbe message header — message identifiers and length of message root */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t template_id[2];   /* bytes 2 to 3 */
  uint8_t schema_id[2];     /* bytes 4 to 5 */
  uint8_t version[2];       /* bytes 6 to 7 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
}

/* Message Header to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->template_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->schema_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }

  return at;
}

/* Message Header off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->version[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->template_id[i] == written->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->schema_id[i] == written->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[8];
  uint8_t again[8];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 8);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 8);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 8);
  assert(encode_message_header(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Rts 1 Pre Trade Transparency Message: 172 bytes ------------------------- */

/* RTS1PreTradeTransparencyMessage */
typedef struct {
  uint8_t update_date_and_time[28];                    /* bytes 0 to 27 */
  uint8_t instrument_identification_code[12];          /* bytes 28 to 39 */
  uint8_t side[4];                                     /* bytes 40 to 43 */
  uint8_t market_maker[20];                            /* bytes 44 to 63 */
  uint8_t price[20];                                   /* bytes 64 to 83 */
  uint8_t price_currency[3];                           /* bytes 84 to 86 */
  uint8_t price_notation[4];                           /* bytes 87 to 90 */
  uint8_t quantity[20];                                /* bytes 91 to 110 */
  uint8_t quantity_currency[3];                        /* bytes 111 to 113 */
  uint8_t aggregated_number_of_orders_and_quotes[18];  /* bytes 114 to 131 */
  uint8_t venue[4];                                    /* bytes 132 to 135 */
  uint8_t trading_system_type[4];                      /* bytes 136 to 139 */
  uint8_t trading_phase[4];                            /* bytes 140 to 143 */
  uint8_t publication_date_and_time[28];               /* bytes 144 to 171 */
} Rts1PreTradeTransparencyMessage;

/* any Rts 1 Pre Trade Transparency Message at all: every byte one the checker chooses */
static void any_rts1_pre_trade_transparency_message(Rts1PreTradeTransparencyMessage *record) {
  for (size_t i = 0; i < 28; i++) { record->update_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->side[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->market_maker[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->price_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->quantity_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->aggregated_number_of_orders_and_quotes[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->venue[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trading_system_type[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trading_phase[i] = arbitrary(); }
  for (size_t i = 0; i < 28; i++) { record->publication_date_and_time[i] = arbitrary(); }
}

/* Rts 1 Pre Trade Transparency Message to the wire: 172 bytes from at, returning where the next byte goes */
static size_t encode_rts1_pre_trade_transparency_message(const Rts1PreTradeTransparencyMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 28; i++) { wire[at++] = record->update_date_and_time[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->instrument_identification_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->side[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->market_maker[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->price_currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_notation[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->quantity_currency[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->aggregated_number_of_orders_and_quotes[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->venue[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_system_type[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_phase[i]; }
  for (size_t i = 0; i < 28; i++) { wire[at++] = record->publication_date_and_time[i]; }

  return at;
}

/* Rts 1 Pre Trade Transparency Message off the wire: 172 bytes from at, returning where the next byte lies */
static size_t decode_rts1_pre_trade_transparency_message(Rts1PreTradeTransparencyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 28; i++) { record->update_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->side[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->market_maker[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->price_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->quantity_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->aggregated_number_of_orders_and_quotes[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->venue[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trading_system_type[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trading_phase[i] = wire[at++]; }
  for (size_t i = 0; i < 28; i++) { record->publication_date_and_time[i] = wire[at++]; }

  return at;
}

/* every field of Rts 1 Pre Trade Transparency Message lies on the wire at its own offset */
static void lies_rts1_pre_trade_transparency_message(const Rts1PreTradeTransparencyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 28; i++) { assert(wire[at + 0 + i] == record->update_date_and_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 28 + i] == record->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->side[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 44 + i] == record->market_maker[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 64 + i] == record->price[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 84 + i] == record->price_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 87 + i] == record->price_notation[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 91 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 111 + i] == record->quantity_currency[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 114 + i] == record->aggregated_number_of_orders_and_quotes[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 132 + i] == record->venue[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 136 + i] == record->trading_system_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 140 + i] == record->trading_phase[i]); }
  for (size_t i = 0; i < 28; i++) { assert(wire[at + 144 + i] == record->publication_date_and_time[i]); }
}

/* what was read of Rts 1 Pre Trade Transparency Message is what was written, byte for byte */
static void equal_rts1_pre_trade_transparency_message(const Rts1PreTradeTransparencyMessage *read, const Rts1PreTradeTransparencyMessage *written) {
  for (size_t i = 0; i < 28; i++) { assert(read->update_date_and_time[i] == written->update_date_and_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->instrument_identification_code[i] == written->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->side[i] == written->side[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->market_maker[i] == written->market_maker[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->price_currency[i] == written->price_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_notation[i] == written->price_notation[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->quantity_currency[i] == written->quantity_currency[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->aggregated_number_of_orders_and_quotes[i] == written->aggregated_number_of_orders_and_quotes[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->venue[i] == written->venue[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trading_system_type[i] == written->trading_system_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trading_phase[i] == written->trading_phase[i]); }
  for (size_t i = 0; i < 28; i++) { assert(read->publication_date_and_time[i] == written->publication_date_and_time[i]); }
}

/* Rts 1 Pre Trade Transparency Message: written and read back, then read and written back */
static void check_rts1_pre_trade_transparency_message(void) {
  Rts1PreTradeTransparencyMessage sent;
  Rts1PreTradeTransparencyMessage got;
  uint8_t wire[172];
  uint8_t again[172];

  any_rts1_pre_trade_transparency_message(&sent);
  assert(encode_rts1_pre_trade_transparency_message(&sent, wire, 0) == 172);
  lies_rts1_pre_trade_transparency_message(&sent, wire, 0);
  assert(decode_rts1_pre_trade_transparency_message(&got, wire, 0) == 172);
  equal_rts1_pre_trade_transparency_message(&got, &sent);

  for (size_t i = 0; i < 172; i++) { wire[i] = arbitrary(); }
  assert(decode_rts1_pre_trade_transparency_message(&got, wire, 0) == 172);
  assert(encode_rts1_pre_trade_transparency_message(&got, again, 0) == 172);
  for (size_t i = 0; i < 172; i++) { assert(again[i] == wire[i]); }
}

/* ---- Rts 1 Post Trade Transparency Message: 287 bytes ------------------------ */

/* RTS1PostTradeTransparencyMessage */
typedef struct {
  uint8_t trading_date_and_time[28];                 /* bytes 0 to 27 */
  uint8_t instrument_identification_code[12];        /* bytes 28 to 39 */
  uint8_t price[20];                                 /* bytes 40 to 59 */
  uint8_t missing_price[4];                          /* bytes 60 to 63 */
  uint8_t price_currency[3];                         /* bytes 64 to 66 */
  uint8_t price_notation[4];                         /* bytes 67 to 70 */
  uint8_t quantity[20];                              /* bytes 71 to 90 */
  uint8_t venue_of_execution[4];                     /* bytes 91 to 94 */
  uint8_t third_country_trading_venue_execution[4];  /* bytes 95 to 98 */
  uint8_t trading_system_type[4];                    /* bytes 99 to 102 */
  uint8_t publication_date_and_time[28];             /* bytes 103 to 130 */
  uint8_t venue_of_publication[4];                   /* bytes 131 to 134 */
  uint8_t transaction_identification_code[52];       /* bytes 135 to 186 */
  uint8_t flags[100];                                /* bytes 187 to 286 */
} Rts1PostTradeTransparencyMessage;

/* any Rts 1 Post Trade Transparency Message at all: every byte one the checker chooses */
static void any_rts1_post_trade_transparency_message(Rts1PostTradeTransparencyMessage *record) {
  for (size_t i = 0; i < 28; i++) { record->trading_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->missing_price[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->price_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->third_country_trading_venue_execution[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trading_system_type[i] = arbitrary(); }
  for (size_t i = 0; i < 28; i++) { record->publication_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->venue_of_publication[i] = arbitrary(); }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 100; i++) { record->flags[i] = arbitrary(); }
}

/* Rts 1 Post Trade Transparency Message to the wire: 287 bytes from at, returning where the next byte goes */
static size_t encode_rts1_post_trade_transparency_message(const Rts1PostTradeTransparencyMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 28; i++) { wire[at++] = record->trading_date_and_time[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->instrument_identification_code[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->missing_price[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->price_currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_notation[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->venue_of_execution[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->third_country_trading_venue_execution[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_system_type[i]; }
  for (size_t i = 0; i < 28; i++) { wire[at++] = record->publication_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->venue_of_publication[i]; }
  for (size_t i = 0; i < 52; i++) { wire[at++] = record->transaction_identification_code[i]; }
  for (size_t i = 0; i < 100; i++) { wire[at++] = record->flags[i]; }

  return at;
}

/* Rts 1 Post Trade Transparency Message off the wire: 287 bytes from at, returning where the next byte lies */
static size_t decode_rts1_post_trade_transparency_message(Rts1PostTradeTransparencyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 28; i++) { record->trading_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->missing_price[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->price_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->third_country_trading_venue_execution[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trading_system_type[i] = wire[at++]; }
  for (size_t i = 0; i < 28; i++) { record->publication_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->venue_of_publication[i] = wire[at++]; }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 100; i++) { record->flags[i] = wire[at++]; }

  return at;
}

/* every field of Rts 1 Post Trade Transparency Message lies on the wire at its own offset */
static void lies_rts1_post_trade_transparency_message(const Rts1PostTradeTransparencyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 28; i++) { assert(wire[at + 0 + i] == record->trading_date_and_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 28 + i] == record->instrument_identification_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 40 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 60 + i] == record->missing_price[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 64 + i] == record->price_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 67 + i] == record->price_notation[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 71 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 91 + i] == record->venue_of_execution[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 95 + i] == record->third_country_trading_venue_execution[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 99 + i] == record->trading_system_type[i]); }
  for (size_t i = 0; i < 28; i++) { assert(wire[at + 103 + i] == record->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 131 + i] == record->venue_of_publication[i]); }
  for (size_t i = 0; i < 52; i++) { assert(wire[at + 135 + i] == record->transaction_identification_code[i]); }
  for (size_t i = 0; i < 100; i++) { assert(wire[at + 187 + i] == record->flags[i]); }
}

/* what was read of Rts 1 Post Trade Transparency Message is what was written, byte for byte */
static void equal_rts1_post_trade_transparency_message(const Rts1PostTradeTransparencyMessage *read, const Rts1PostTradeTransparencyMessage *written) {
  for (size_t i = 0; i < 28; i++) { assert(read->trading_date_and_time[i] == written->trading_date_and_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->instrument_identification_code[i] == written->instrument_identification_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->missing_price[i] == written->missing_price[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->price_currency[i] == written->price_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_notation[i] == written->price_notation[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->venue_of_execution[i] == written->venue_of_execution[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->third_country_trading_venue_execution[i] == written->third_country_trading_venue_execution[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trading_system_type[i] == written->trading_system_type[i]); }
  for (size_t i = 0; i < 28; i++) { assert(read->publication_date_and_time[i] == written->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->venue_of_publication[i] == written->venue_of_publication[i]); }
  for (size_t i = 0; i < 52; i++) { assert(read->transaction_identification_code[i] == written->transaction_identification_code[i]); }
  for (size_t i = 0; i < 100; i++) { assert(read->flags[i] == written->flags[i]); }
}

/* Rts 1 Post Trade Transparency Message: written and read back, then read and written back */
static void check_rts1_post_trade_transparency_message(void) {
  Rts1PostTradeTransparencyMessage sent;
  Rts1PostTradeTransparencyMessage got;
  uint8_t wire[287];
  uint8_t again[287];

  any_rts1_post_trade_transparency_message(&sent);
  assert(encode_rts1_post_trade_transparency_message(&sent, wire, 0) == 287);
  lies_rts1_post_trade_transparency_message(&sent, wire, 0);
  assert(decode_rts1_post_trade_transparency_message(&got, wire, 0) == 287);
  equal_rts1_post_trade_transparency_message(&got, &sent);

  for (size_t i = 0; i < 287; i++) { wire[i] = arbitrary(); }
  assert(decode_rts1_post_trade_transparency_message(&got, wire, 0) == 287);
  assert(encode_rts1_post_trade_transparency_message(&got, again, 0) == 287);
  for (size_t i = 0; i < 287; i++) { assert(again[i] == wire[i]); }
}

/* ---- Rts 2 Post Trade Transparency Message: 359 bytes ------------------------ */

/* RTS2PostTradeTransparencyMessage */
typedef struct {
  uint8_t trading_date_and_time[28];                        /* bytes 0 to 27 */
  uint8_t instrument_identification_code[12];               /* bytes 28 to 39 */
  uint8_t price[20];                                        /* bytes 40 to 59 */
  uint8_t missing_price[4];                                 /* bytes 60 to 63 */
  uint8_t price_currency[3];                                /* bytes 64 to 66 */
  uint8_t price_notation[4];                                /* bytes 67 to 70 */
  uint8_t quantity[20];                                     /* bytes 71 to 90 */
  uint8_t quantity_in_measurement_unit[20];                 /* bytes 91 to 110 */
  uint8_t notation_of_the_quantity_in_measurement_unit[4];  /* bytes 111 to 114 */
  uint8_t notional_amount[20];                              /* bytes 115 to 134 */
  uint8_t notional_currency[3];                             /* bytes 135 to 137 */
  uint8_t venue_of_execution[4];                            /* bytes 138 to 141 */
  uint8_t third_country_trading_venue_execution[4];         /* bytes 142 to 145 */
  uint8_t publication_date_and_time[28];                    /* bytes 146 to 173 */
  uint8_t venue_of_publication[4];                          /* bytes 174 to 177 */
  uint8_t transaction_identification_code[52];              /* bytes 178 to 229 */
  uint8_t transaction_to_be_cleared[5];                     /* bytes 230 to 234 */
  uint8_t flags[100];                                       /* bytes 235 to 334 */
  uint8_t trading_system[4];                                /* bytes 335 to 338 */
  uint8_t number_of_transactions[20];                       /* bytes 339 to 358 */
} Rts2PostTradeTransparencyMessage;

/* any Rts 2 Post Trade Transparency Message at all: every byte one the checker chooses */
static void any_rts2_post_trade_transparency_message(Rts2PostTradeTransparencyMessage *record) {
  for (size_t i = 0; i < 28; i++) { record->trading_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->missing_price[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->price_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->quantity_in_measurement_unit[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->notation_of_the_quantity_in_measurement_unit[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->third_country_trading_venue_execution[i] = arbitrary(); }
  for (size_t i = 0; i < 28; i++) { record->publication_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->venue_of_publication[i] = arbitrary(); }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->transaction_to_be_cleared[i] = arbitrary(); }
  for (size_t i = 0; i < 100; i++) { record->flags[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trading_system[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->number_of_transactions[i] = arbitrary(); }
}

/* Rts 2 Post Trade Transparency Message to the wire: 359 bytes from at, returning where the next byte goes */
static size_t encode_rts2_post_trade_transparency_message(const Rts2PostTradeTransparencyMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 28; i++) { wire[at++] = record->trading_date_and_time[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->instrument_identification_code[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->missing_price[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->price_currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_notation[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->quantity_in_measurement_unit[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->notation_of_the_quantity_in_measurement_unit[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->notional_amount[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->notional_currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->venue_of_execution[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->third_country_trading_venue_execution[i]; }
  for (size_t i = 0; i < 28; i++) { wire[at++] = record->publication_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->venue_of_publication[i]; }
  for (size_t i = 0; i < 52; i++) { wire[at++] = record->transaction_identification_code[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->transaction_to_be_cleared[i]; }
  for (size_t i = 0; i < 100; i++) { wire[at++] = record->flags[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_system[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->number_of_transactions[i]; }

  return at;
}

/* Rts 2 Post Trade Transparency Message off the wire: 359 bytes from at, returning where the next byte lies */
static size_t decode_rts2_post_trade_transparency_message(Rts2PostTradeTransparencyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 28; i++) { record->trading_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->missing_price[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->price_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->quantity_in_measurement_unit[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->notation_of_the_quantity_in_measurement_unit[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->third_country_trading_venue_execution[i] = wire[at++]; }
  for (size_t i = 0; i < 28; i++) { record->publication_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->venue_of_publication[i] = wire[at++]; }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->transaction_to_be_cleared[i] = wire[at++]; }
  for (size_t i = 0; i < 100; i++) { record->flags[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trading_system[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->number_of_transactions[i] = wire[at++]; }

  return at;
}

/* every field of Rts 2 Post Trade Transparency Message lies on the wire at its own offset */
static void lies_rts2_post_trade_transparency_message(const Rts2PostTradeTransparencyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 28; i++) { assert(wire[at + 0 + i] == record->trading_date_and_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 28 + i] == record->instrument_identification_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 40 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 60 + i] == record->missing_price[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 64 + i] == record->price_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 67 + i] == record->price_notation[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 71 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 91 + i] == record->quantity_in_measurement_unit[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 111 + i] == record->notation_of_the_quantity_in_measurement_unit[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 115 + i] == record->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 135 + i] == record->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 138 + i] == record->venue_of_execution[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 142 + i] == record->third_country_trading_venue_execution[i]); }
  for (size_t i = 0; i < 28; i++) { assert(wire[at + 146 + i] == record->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 174 + i] == record->venue_of_publication[i]); }
  for (size_t i = 0; i < 52; i++) { assert(wire[at + 178 + i] == record->transaction_identification_code[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 230 + i] == record->transaction_to_be_cleared[i]); }
  for (size_t i = 0; i < 100; i++) { assert(wire[at + 235 + i] == record->flags[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 335 + i] == record->trading_system[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 339 + i] == record->number_of_transactions[i]); }
}

/* what was read of Rts 2 Post Trade Transparency Message is what was written, byte for byte */
static void equal_rts2_post_trade_transparency_message(const Rts2PostTradeTransparencyMessage *read, const Rts2PostTradeTransparencyMessage *written) {
  for (size_t i = 0; i < 28; i++) { assert(read->trading_date_and_time[i] == written->trading_date_and_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->instrument_identification_code[i] == written->instrument_identification_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->missing_price[i] == written->missing_price[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->price_currency[i] == written->price_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_notation[i] == written->price_notation[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->quantity_in_measurement_unit[i] == written->quantity_in_measurement_unit[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->notation_of_the_quantity_in_measurement_unit[i] == written->notation_of_the_quantity_in_measurement_unit[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->notional_amount[i] == written->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->notional_currency[i] == written->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->venue_of_execution[i] == written->venue_of_execution[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->third_country_trading_venue_execution[i] == written->third_country_trading_venue_execution[i]); }
  for (size_t i = 0; i < 28; i++) { assert(read->publication_date_and_time[i] == written->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->venue_of_publication[i] == written->venue_of_publication[i]); }
  for (size_t i = 0; i < 52; i++) { assert(read->transaction_identification_code[i] == written->transaction_identification_code[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->transaction_to_be_cleared[i] == written->transaction_to_be_cleared[i]); }
  for (size_t i = 0; i < 100; i++) { assert(read->flags[i] == written->flags[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trading_system[i] == written->trading_system[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->number_of_transactions[i] == written->number_of_transactions[i]); }
}

/* Rts 2 Post Trade Transparency Message: written and read back, then read and written back */
static void check_rts2_post_trade_transparency_message(void) {
  Rts2PostTradeTransparencyMessage sent;
  Rts2PostTradeTransparencyMessage got;
  uint8_t wire[359];
  uint8_t again[359];

  any_rts2_post_trade_transparency_message(&sent);
  assert(encode_rts2_post_trade_transparency_message(&sent, wire, 0) == 359);
  lies_rts2_post_trade_transparency_message(&sent, wire, 0);
  assert(decode_rts2_post_trade_transparency_message(&got, wire, 0) == 359);
  equal_rts2_post_trade_transparency_message(&got, &sent);

  for (size_t i = 0; i < 359; i++) { wire[i] = arbitrary(); }
  assert(decode_rts2_post_trade_transparency_message(&got, wire, 0) == 359);
  assert(encode_rts2_post_trade_transparency_message(&got, again, 0) == 359);
  for (size_t i = 0; i < 359; i++) { assert(again[i] == wire[i]); }
}

/* ---- Channels Configuration Message: 793 bytes ------------------------------- */

/* ChannelsConfigurationMessage */
typedef struct {
  uint8_t message_name[255];               /* bytes 0 to 254 */
  uint8_t session_trading_day[2];          /* bytes 255 to 256 */
  uint8_t kafka_topic_name[20];            /* bytes 257 to 276 */
  uint8_t kafka_topic_content_label[255];  /* bytes 277 to 531 */
  uint8_t data_set_family[255];            /* bytes 532 to 786 */
  uint8_t environment;                     /* byte 787 */
  uint8_t partition_number;                /* byte 788 */
  uint8_t optiq_segment;                   /* byte 789 */
  uint8_t subsegment;                      /* byte 790 */
  uint8_t channel_type;                    /* byte 791 */
  uint8_t emitter_type;                    /* byte 792 */
} ChannelsConfigurationMessage;

/* any Channels Configuration Message at all: every byte one the checker chooses */
static void any_channels_configuration_message(ChannelsConfigurationMessage *record) {
  for (size_t i = 0; i < 255; i++) { record->message_name[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->session_trading_day[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->kafka_topic_name[i] = arbitrary(); }
  for (size_t i = 0; i < 255; i++) { record->kafka_topic_content_label[i] = arbitrary(); }
  for (size_t i = 0; i < 255; i++) { record->data_set_family[i] = arbitrary(); }
  record->environment = arbitrary();
  record->partition_number = arbitrary();
  record->optiq_segment = arbitrary();
  record->subsegment = arbitrary();
  record->channel_type = arbitrary();
  record->emitter_type = arbitrary();
}

/* Channels Configuration Message to the wire: 793 bytes from at, returning where the next byte goes */
static size_t encode_channels_configuration_message(const ChannelsConfigurationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 255; i++) { wire[at++] = record->message_name[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->session_trading_day[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->kafka_topic_name[i]; }
  for (size_t i = 0; i < 255; i++) { wire[at++] = record->kafka_topic_content_label[i]; }
  for (size_t i = 0; i < 255; i++) { wire[at++] = record->data_set_family[i]; }
  wire[at++] = record->environment;
  wire[at++] = record->partition_number;
  wire[at++] = record->optiq_segment;
  wire[at++] = record->subsegment;
  wire[at++] = record->channel_type;
  wire[at++] = record->emitter_type;

  return at;
}

/* Channels Configuration Message off the wire: 793 bytes from at, returning where the next byte lies */
static size_t decode_channels_configuration_message(ChannelsConfigurationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 255; i++) { record->message_name[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->session_trading_day[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->kafka_topic_name[i] = wire[at++]; }
  for (size_t i = 0; i < 255; i++) { record->kafka_topic_content_label[i] = wire[at++]; }
  for (size_t i = 0; i < 255; i++) { record->data_set_family[i] = wire[at++]; }
  record->environment = wire[at++];
  record->partition_number = wire[at++];
  record->optiq_segment = wire[at++];
  record->subsegment = wire[at++];
  record->channel_type = wire[at++];
  record->emitter_type = wire[at++];

  return at;
}

/* every field of Channels Configuration Message lies on the wire at its own offset */
static void lies_channels_configuration_message(const ChannelsConfigurationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 255; i++) { assert(wire[at + 0 + i] == record->message_name[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 255 + i] == record->session_trading_day[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 257 + i] == record->kafka_topic_name[i]); }
  for (size_t i = 0; i < 255; i++) { assert(wire[at + 277 + i] == record->kafka_topic_content_label[i]); }
  for (size_t i = 0; i < 255; i++) { assert(wire[at + 532 + i] == record->data_set_family[i]); }
  assert(wire[at + 787] == record->environment);
  assert(wire[at + 788] == record->partition_number);
  assert(wire[at + 789] == record->optiq_segment);
  assert(wire[at + 790] == record->subsegment);
  assert(wire[at + 791] == record->channel_type);
  assert(wire[at + 792] == record->emitter_type);
}

/* what was read of Channels Configuration Message is what was written, byte for byte */
static void equal_channels_configuration_message(const ChannelsConfigurationMessage *read, const ChannelsConfigurationMessage *written) {
  for (size_t i = 0; i < 255; i++) { assert(read->message_name[i] == written->message_name[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->session_trading_day[i] == written->session_trading_day[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->kafka_topic_name[i] == written->kafka_topic_name[i]); }
  for (size_t i = 0; i < 255; i++) { assert(read->kafka_topic_content_label[i] == written->kafka_topic_content_label[i]); }
  for (size_t i = 0; i < 255; i++) { assert(read->data_set_family[i] == written->data_set_family[i]); }
  assert(read->environment == written->environment);
  assert(read->partition_number == written->partition_number);
  assert(read->optiq_segment == written->optiq_segment);
  assert(read->subsegment == written->subsegment);
  assert(read->channel_type == written->channel_type);
  assert(read->emitter_type == written->emitter_type);
}

/* Channels Configuration Message: written and read back, then read and written back */
static void check_channels_configuration_message(void) {
  ChannelsConfigurationMessage sent;
  ChannelsConfigurationMessage got;
  uint8_t wire[793];
  uint8_t again[793];

  any_channels_configuration_message(&sent);
  assert(encode_channels_configuration_message(&sent, wire, 0) == 793);
  lies_channels_configuration_message(&sent, wire, 0);
  assert(decode_channels_configuration_message(&got, wire, 0) == 793);
  equal_channels_configuration_message(&got, &sent);

  for (size_t i = 0; i < 793; i++) { wire[i] = arbitrary(); }
  assert(decode_channels_configuration_message(&got, wire, 0) == 793);
  assert(encode_channels_configuration_message(&got, again, 0) == 793);
  for (size_t i = 0; i < 793; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_market_data_packet_header();
  check_message_header();
  check_rts1_pre_trade_transparency_message();
  check_rts1_post_trade_transparency_message();
  check_rts2_post_trade_transparency_message();
  check_channels_configuration_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
