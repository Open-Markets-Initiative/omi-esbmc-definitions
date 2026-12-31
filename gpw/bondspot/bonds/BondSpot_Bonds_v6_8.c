// gpw/bondspot/bonds/BondSpot_Bonds_v6_8.c
/*
 * Giełda Papierów Wartościowych w Warszawie BondSpot Bonds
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

/* ---- Interest For Settlement Day Message: 40 bytes --------------------------- */

/* This message informs about the interest for settlement day for bonds and mortgage-backed bonds */
typedef struct {
  uint8_t symbol_index[4];            /* bytes 0 to 3 */
  uint8_t source_time[4];             /* bytes 4 to 7 */
  uint8_t source_seq_num[4];          /* bytes 8 to 11 */
  uint8_t system_id[4];               /* bytes 12 to 15 */
  uint8_t date[4];                    /* bytes 16 to 19 */
  uint8_t settlement_date[8];         /* bytes 20 to 27 */
  uint8_t interest[4];                /* bytes 28 to 31 */
  uint8_t source_time_micro_secs[2];  /* bytes 32 to 33 */
  uint8_t currency[3];                /* bytes 34 to 36 */
  uint8_t interest_scale_code;        /* byte 37 */
  uint8_t reserved_2[2];              /* bytes 38 to 39 */
} InterestForSettlementDayMessage;

/* any Interest For Settlement Day Message at all: every byte one the checker chooses */
static void any_interest_for_settlement_day_message(InterestForSettlementDayMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->source_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->source_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->system_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->settlement_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->interest[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_time_micro_secs[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  record->interest_scale_code = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
}

/* Interest For Settlement Day Message to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_interest_for_settlement_day_message(const InterestForSettlementDayMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->source_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->source_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->system_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->interest[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_time_micro_secs[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  wire[at++] = record->interest_scale_code;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }

  return at;
}

/* Interest For Settlement Day Message off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_interest_for_settlement_day_message(InterestForSettlementDayMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->source_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->source_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->system_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->settlement_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->interest[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_time_micro_secs[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  record->interest_scale_code = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }

  return at;
}

/* every field of Interest For Settlement Day Message lies on the wire at its own offset */
static void lies_interest_for_settlement_day_message(const InterestForSettlementDayMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->symbol_index[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->source_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->source_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->system_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->settlement_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->interest[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->source_time_micro_secs[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 34 + i] == record->currency[i]); }
  assert(wire[at + 37] == record->interest_scale_code);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->reserved_2[i]); }
}

/* what was read of Interest For Settlement Day Message is what was written, byte for byte */
static void equal_interest_for_settlement_day_message(const InterestForSettlementDayMessage *read, const InterestForSettlementDayMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->source_time[i] == written->source_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->source_seq_num[i] == written->source_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->system_id[i] == written->system_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->date[i] == written->date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_date[i] == written->settlement_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->interest[i] == written->interest[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_time_micro_secs[i] == written->source_time_micro_secs[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  assert(read->interest_scale_code == written->interest_scale_code);
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
}

/* Interest For Settlement Day Message: written and read back, then read and written back */
static void check_interest_for_settlement_day_message(void) {
  InterestForSettlementDayMessage sent;
  InterestForSettlementDayMessage got;
  uint8_t wire[40];
  uint8_t again[40];

  any_interest_for_settlement_day_message(&sent);
  assert(encode_interest_for_settlement_day_message(&sent, wire, 0) == 40);
  lies_interest_for_settlement_day_message(&sent, wire, 0);
  assert(decode_interest_for_settlement_day_message(&got, wire, 0) == 40);
  equal_interest_for_settlement_day_message(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_interest_for_settlement_day_message(&got, wire, 0) == 40);
  assert(encode_interest_for_settlement_day_message(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Yield To Maturity Message: 44 bytes ------------------------------------- */

/* This message informs about the values of particular types of yield to maturity (YTM) */
typedef struct {
  uint8_t symbol_index[4];            /* bytes 0 to 3 */
  uint8_t source_time[4];             /* bytes 4 to 7 */
  uint8_t source_seq_num[4];          /* bytes 8 to 11 */
  uint8_t system_id[4];               /* bytes 12 to 15 */
  uint8_t date[4];                    /* bytes 16 to 19 */
  uint8_t price[4];                   /* bytes 20 to 23 */
  uint8_t source_time_micro_secs[2];  /* bytes 24 to 25 */
  uint8_t ytm_scale_code;             /* byte 26 */
  uint8_t price_scale_code;           /* byte 27 */
  uint8_t ytm[4];                     /* bytes 28 to 31 */
  uint8_t message_indicator;          /* byte 32 */
  uint8_t algorithm_indicator;        /* byte 33 */
  uint8_t maturity_indicator;         /* byte 34 */
  uint8_t message_level;              /* byte 35 */
  uint8_t maturity_date[4];           /* bytes 36 to 39 */
  uint8_t trade_id_number[4];         /* bytes 40 to 43 */
} YieldToMaturityMessage;

/* any Yield To Maturity Message at all: every byte one the checker chooses */
static void any_yield_to_maturity_message(YieldToMaturityMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->source_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->source_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->system_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_time_micro_secs[i] = arbitrary(); }
  record->ytm_scale_code = arbitrary();
  record->price_scale_code = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->ytm[i] = arbitrary(); }
  record->message_indicator = arbitrary();
  record->algorithm_indicator = arbitrary();
  record->maturity_indicator = arbitrary();
  record->message_level = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->maturity_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_id_number[i] = arbitrary(); }
}

/* Yield To Maturity Message to the wire: 44 bytes from at, returning where the next byte goes */
static size_t encode_yield_to_maturity_message(const YieldToMaturityMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->source_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->source_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->system_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_time_micro_secs[i]; }
  wire[at++] = record->ytm_scale_code;
  wire[at++] = record->price_scale_code;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ytm[i]; }
  wire[at++] = record->message_indicator;
  wire[at++] = record->algorithm_indicator;
  wire[at++] = record->maturity_indicator;
  wire[at++] = record->message_level;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->maturity_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id_number[i]; }

  return at;
}

/* Yield To Maturity Message off the wire: 44 bytes from at, returning where the next byte lies */
static size_t decode_yield_to_maturity_message(YieldToMaturityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->source_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->source_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->system_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_time_micro_secs[i] = wire[at++]; }
  record->ytm_scale_code = wire[at++];
  record->price_scale_code = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->ytm[i] = wire[at++]; }
  record->message_indicator = wire[at++];
  record->algorithm_indicator = wire[at++];
  record->maturity_indicator = wire[at++];
  record->message_level = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->maturity_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_id_number[i] = wire[at++]; }

  return at;
}

/* every field of Yield To Maturity Message lies on the wire at its own offset */
static void lies_yield_to_maturity_message(const YieldToMaturityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->symbol_index[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->source_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->source_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->system_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->source_time_micro_secs[i]); }
  assert(wire[at + 26] == record->ytm_scale_code);
  assert(wire[at + 27] == record->price_scale_code);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->ytm[i]); }
  assert(wire[at + 32] == record->message_indicator);
  assert(wire[at + 33] == record->algorithm_indicator);
  assert(wire[at + 34] == record->maturity_indicator);
  assert(wire[at + 35] == record->message_level);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->maturity_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->trade_id_number[i]); }
}

/* what was read of Yield To Maturity Message is what was written, byte for byte */
static void equal_yield_to_maturity_message(const YieldToMaturityMessage *read, const YieldToMaturityMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->source_time[i] == written->source_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->source_seq_num[i] == written->source_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->system_id[i] == written->system_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->date[i] == written->date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_time_micro_secs[i] == written->source_time_micro_secs[i]); }
  assert(read->ytm_scale_code == written->ytm_scale_code);
  assert(read->price_scale_code == written->price_scale_code);
  for (size_t i = 0; i < 4; i++) { assert(read->ytm[i] == written->ytm[i]); }
  assert(read->message_indicator == written->message_indicator);
  assert(read->algorithm_indicator == written->algorithm_indicator);
  assert(read->maturity_indicator == written->maturity_indicator);
  assert(read->message_level == written->message_level);
  for (size_t i = 0; i < 4; i++) { assert(read->maturity_date[i] == written->maturity_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id_number[i] == written->trade_id_number[i]); }
}

/* Yield To Maturity Message: written and read back, then read and written back */
static void check_yield_to_maturity_message(void) {
  YieldToMaturityMessage sent;
  YieldToMaturityMessage got;
  uint8_t wire[44];
  uint8_t again[44];

  any_yield_to_maturity_message(&sent);
  assert(encode_yield_to_maturity_message(&sent, wire, 0) == 44);
  lies_yield_to_maturity_message(&sent, wire, 0);
  assert(decode_yield_to_maturity_message(&got, wire, 0) == 44);
  equal_yield_to_maturity_message(&got, &sent);

  for (size_t i = 0; i < 44; i++) { wire[i] = arbitrary(); }
  assert(decode_yield_to_maturity_message(&got, wire, 0) == 44);
  assert(encode_yield_to_maturity_message(&got, again, 0) == 44);
  for (size_t i = 0; i < 44; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_interest_for_settlement_day_message();
  check_yield_to_maturity_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
