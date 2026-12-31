// gpw/wse/quotes/Wse_Quotes_v6_8.c
/*
 * Giełda Papierów Wartościowych w Warszawie Warsaw Stock Exchange Quotes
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
 *   - a field filling what is left of what holds it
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

/* ---- Packet Header: 16 bytes ------------------------------------------------- */

/* All messages are preceded by a common packet header format, which section 1.1 states for every Market Information message */
typedef struct {
  uint8_t packet_length[2];           /* bytes 0 to 1 */
  uint8_t packet_type[2];             /* bytes 2 to 3 */
  uint8_t packet_sequence_number[4];  /* bytes 4 to 7 */
  uint8_t send_time[4];               /* bytes 8 to 11 */
  uint8_t service_id[2];              /* bytes 12 to 13 */
  uint8_t delivery_flag;              /* byte 14 */
  uint8_t number_msg_entries;         /* byte 15 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->packet_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->packet_type[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->packet_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->send_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->service_id[i] = arbitrary(); }
  record->delivery_flag = arbitrary();
  record->number_msg_entries = arbitrary();
}

/* Packet Header to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->packet_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->packet_type[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->packet_sequence_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->send_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->service_id[i]; }
  wire[at++] = record->delivery_flag;
  wire[at++] = record->number_msg_entries;

  return at;
}

/* Packet Header off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->packet_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->packet_type[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->packet_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->send_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->service_id[i] = wire[at++]; }
  record->delivery_flag = wire[at++];
  record->number_msg_entries = wire[at++];

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->packet_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->packet_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->packet_sequence_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->send_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->service_id[i]); }
  assert(wire[at + 14] == record->delivery_flag);
  assert(wire[at + 15] == record->number_msg_entries);
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->packet_length[i] == written->packet_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->packet_type[i] == written->packet_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->packet_sequence_number[i] == written->packet_sequence_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->send_time[i] == written->send_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->service_id[i] == written->service_id[i]); }
  assert(read->delivery_flag == written->delivery_flag);
  assert(read->number_msg_entries == written->number_msg_entries);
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

typedef struct {
  uint8_t message_size[2];  /* bytes 0 to 1 */
  uint8_t message_type[2];  /* bytes 2 to 3 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->message_size[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_type[i] = arbitrary(); }
}

/* Message Header to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_size[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_type[i]; }

  return at;
}

/* Message Header off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->message_size[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_type[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->message_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->message_type[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->message_size[i] == written->message_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_type[i] == written->message_type[i]); }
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

/* ---- Quotes And Bbo 5 Message: 48 bytes -------------------------------------- */

/* A Quotes & BBO5 message indicates the modification of one or more of the N best limits (N being the number of limits disseminated for the given exchange 1 ) for an instrument and, during the Pre-Opening phase, the modification of the "market summary" for the instrument */
typedef struct {
  uint8_t symbol_index[4];            /* bytes 0 to 3 */
  uint8_t source_seq_num[4];          /* bytes 4 to 7 */
  uint8_t source_time[4];             /* bytes 8 to 11 */
  uint8_t quote_link_id[4];           /* bytes 12 to 15 */
  uint8_t ask_price[4];               /* bytes 16 to 19 */
  uint8_t ask_size[4];                /* bytes 20 to 23 */
  uint8_t bid_price[4];               /* bytes 24 to 27 */
  uint8_t bid_size[4];                /* bytes 28 to 31 */
  uint8_t system_id[4];               /* bytes 32 to 35 */
  uint8_t number_ask_orders[2];       /* bytes 36 to 37 */
  uint8_t number_bid_orders[2];       /* bytes 38 to 39 */
  uint8_t source_time_micro_secs[2];  /* bytes 40 to 41 */
  uint8_t type_of_ask_price;          /* byte 42 */
  uint8_t type_of_bid_price;          /* byte 43 */
  uint8_t quote_condition;            /* byte 44 */
  uint8_t quote_number;               /* byte 45 */
  uint8_t price_scale_code;           /* byte 46 */
  uint8_t reserved_1;                 /* byte 47 */
} QuotesAndBbo5Message;

/* any Quotes And Bbo 5 Message at all: every byte one the checker chooses */
static void any_quotes_and_bbo5_message(QuotesAndBbo5Message *record) {
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->source_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->source_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quote_link_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->system_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->number_ask_orders[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->number_bid_orders[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_time_micro_secs[i] = arbitrary(); }
  record->type_of_ask_price = arbitrary();
  record->type_of_bid_price = arbitrary();
  record->quote_condition = arbitrary();
  record->quote_number = arbitrary();
  record->price_scale_code = arbitrary();
  record->reserved_1 = arbitrary();
}

/* Quotes And Bbo 5 Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_quotes_and_bbo5_message(const QuotesAndBbo5Message *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->source_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->source_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quote_link_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->system_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->number_ask_orders[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->number_bid_orders[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_time_micro_secs[i]; }
  wire[at++] = record->type_of_ask_price;
  wire[at++] = record->type_of_bid_price;
  wire[at++] = record->quote_condition;
  wire[at++] = record->quote_number;
  wire[at++] = record->price_scale_code;
  wire[at++] = record->reserved_1;

  return at;
}

/* Quotes And Bbo 5 Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_quotes_and_bbo5_message(QuotesAndBbo5Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->source_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->source_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quote_link_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->system_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->number_ask_orders[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->number_bid_orders[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_time_micro_secs[i] = wire[at++]; }
  record->type_of_ask_price = wire[at++];
  record->type_of_bid_price = wire[at++];
  record->quote_condition = wire[at++];
  record->quote_number = wire[at++];
  record->price_scale_code = wire[at++];
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Quotes And Bbo 5 Message lies on the wire at its own offset */
static void lies_quotes_and_bbo5_message(const QuotesAndBbo5Message *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->symbol_index[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->source_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->source_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->quote_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->ask_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->system_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 36 + i] == record->number_ask_orders[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->number_bid_orders[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 40 + i] == record->source_time_micro_secs[i]); }
  assert(wire[at + 42] == record->type_of_ask_price);
  assert(wire[at + 43] == record->type_of_bid_price);
  assert(wire[at + 44] == record->quote_condition);
  assert(wire[at + 45] == record->quote_number);
  assert(wire[at + 46] == record->price_scale_code);
  assert(wire[at + 47] == record->reserved_1);
}

/* what was read of Quotes And Bbo 5 Message is what was written, byte for byte */
static void equal_quotes_and_bbo5_message(const QuotesAndBbo5Message *read, const QuotesAndBbo5Message *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->source_seq_num[i] == written->source_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->source_time[i] == written->source_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quote_link_id[i] == written->quote_link_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_price[i] == written->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_size[i] == written->ask_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_price[i] == written->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size[i] == written->bid_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->system_id[i] == written->system_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->number_ask_orders[i] == written->number_ask_orders[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->number_bid_orders[i] == written->number_bid_orders[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_time_micro_secs[i] == written->source_time_micro_secs[i]); }
  assert(read->type_of_ask_price == written->type_of_ask_price);
  assert(read->type_of_bid_price == written->type_of_bid_price);
  assert(read->quote_condition == written->quote_condition);
  assert(read->quote_number == written->quote_number);
  assert(read->price_scale_code == written->price_scale_code);
  assert(read->reserved_1 == written->reserved_1);
}

/* Quotes And Bbo 5 Message: written and read back, then read and written back */
static void check_quotes_and_bbo5_message(void) {
  QuotesAndBbo5Message sent;
  QuotesAndBbo5Message got;
  uint8_t wire[48];
  uint8_t again[48];

  any_quotes_and_bbo5_message(&sent);
  assert(encode_quotes_and_bbo5_message(&sent, wire, 0) == 48);
  lies_quotes_and_bbo5_message(&sent, wire, 0);
  assert(decode_quotes_and_bbo5_message(&got, wire, 0) == 48);
  equal_quotes_and_bbo5_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_quotes_and_bbo5_message(&got, wire, 0) == 48);
  assert(encode_quotes_and_bbo5_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Indication Of Interest Message: 160 bytes ------------------------------- */

/* The Indication of Interest message disseminates an indication of interest for a given instrument to all participants */
typedef struct {
  uint8_t symbol_index[4];            /* bytes 0 to 3 */
  uint8_t source_seq_num[4];          /* bytes 4 to 7 */
  uint8_t source_time[4];             /* bytes 8 to 11 */
  uint8_t ioiutpid[4];                /* bytes 12 to 15 */
  uint8_t ioi_qty[4];                 /* bytes 16 to 19 */
  uint8_t price[4];                   /* bytes 20 to 23 */
  uint8_t validity_time[4];           /* bytes 24 to 27 */
  uint8_t system_id[4];               /* bytes 28 to 31 */
  uint8_t source_time_micro_secs[2];  /* bytes 32 to 33 */
  uint8_t price_scale_code;           /* byte 34 */
  uint8_t ioi_trans_type;             /* byte 35 */
  uint8_t firm_id[11];                /* bytes 36 to 46 */
  uint8_t side;                       /* byte 47 */
  uint8_t settlement_date[8];         /* bytes 48 to 55 */
  uint8_t text[100];                  /* bytes 56 to 155 */
  uint8_t trade_type;                 /* byte 156 */
  uint8_t reserved_3[3];              /* bytes 157 to 159 */
} IndicationOfInterestMessage;

/* any Indication Of Interest Message at all: every byte one the checker chooses */
static void any_indication_of_interest_message(IndicationOfInterestMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->source_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->source_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ioiutpid[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ioi_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->validity_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->system_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_time_micro_secs[i] = arbitrary(); }
  record->price_scale_code = arbitrary();
  record->ioi_trans_type = arbitrary();
  for (size_t i = 0; i < 11; i++) { record->firm_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 100; i++) { record->text[i] = arbitrary(); }
  record->trade_type = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = arbitrary(); }
}

/* Indication Of Interest Message to the wire: 160 bytes from at, returning where the next byte goes */
static size_t encode_indication_of_interest_message(const IndicationOfInterestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->source_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->source_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ioiutpid[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ioi_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->validity_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->system_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_time_micro_secs[i]; }
  wire[at++] = record->price_scale_code;
  wire[at++] = record->ioi_trans_type;
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->firm_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_date[i]; }
  for (size_t i = 0; i < 100; i++) { wire[at++] = record->text[i]; }
  wire[at++] = record->trade_type;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->reserved_3[i]; }

  return at;
}

/* Indication Of Interest Message off the wire: 160 bytes from at, returning where the next byte lies */
static size_t decode_indication_of_interest_message(IndicationOfInterestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->source_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->source_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ioiutpid[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ioi_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->validity_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->system_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_time_micro_secs[i] = wire[at++]; }
  record->price_scale_code = wire[at++];
  record->ioi_trans_type = wire[at++];
  for (size_t i = 0; i < 11; i++) { record->firm_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 100; i++) { record->text[i] = wire[at++]; }
  record->trade_type = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = wire[at++]; }

  return at;
}

/* every field of Indication Of Interest Message lies on the wire at its own offset */
static void lies_indication_of_interest_message(const IndicationOfInterestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->symbol_index[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->source_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->source_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->ioiutpid[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->ioi_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->validity_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->system_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->source_time_micro_secs[i]); }
  assert(wire[at + 34] == record->price_scale_code);
  assert(wire[at + 35] == record->ioi_trans_type);
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 36 + i] == record->firm_id[i]); }
  assert(wire[at + 47] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->settlement_date[i]); }
  for (size_t i = 0; i < 100; i++) { assert(wire[at + 56 + i] == record->text[i]); }
  assert(wire[at + 156] == record->trade_type);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 157 + i] == record->reserved_3[i]); }
}

/* what was read of Indication Of Interest Message is what was written, byte for byte */
static void equal_indication_of_interest_message(const IndicationOfInterestMessage *read, const IndicationOfInterestMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->source_seq_num[i] == written->source_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->source_time[i] == written->source_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ioiutpid[i] == written->ioiutpid[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ioi_qty[i] == written->ioi_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->validity_time[i] == written->validity_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->system_id[i] == written->system_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_time_micro_secs[i] == written->source_time_micro_secs[i]); }
  assert(read->price_scale_code == written->price_scale_code);
  assert(read->ioi_trans_type == written->ioi_trans_type);
  for (size_t i = 0; i < 11; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_date[i] == written->settlement_date[i]); }
  for (size_t i = 0; i < 100; i++) { assert(read->text[i] == written->text[i]); }
  assert(read->trade_type == written->trade_type);
  for (size_t i = 0; i < 3; i++) { assert(read->reserved_3[i] == written->reserved_3[i]); }
}

/* Indication Of Interest Message: written and read back, then read and written back */
static void check_indication_of_interest_message(void) {
  IndicationOfInterestMessage sent;
  IndicationOfInterestMessage got;
  uint8_t wire[160];
  uint8_t again[160];

  any_indication_of_interest_message(&sent);
  assert(encode_indication_of_interest_message(&sent, wire, 0) == 160);
  lies_indication_of_interest_message(&sent, wire, 0);
  assert(decode_indication_of_interest_message(&got, wire, 0) == 160);
  equal_indication_of_interest_message(&got, &sent);

  for (size_t i = 0; i < 160; i++) { wire[i] = arbitrary(); }
  assert(decode_indication_of_interest_message(&got, wire, 0) == 160);
  assert(encode_indication_of_interest_message(&got, again, 0) == 160);
  for (size_t i = 0; i < 160; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_quotes_and_bbo5_message();
  check_indication_of_interest_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
