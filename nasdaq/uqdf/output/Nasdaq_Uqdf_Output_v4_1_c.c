// nasdaq/uqdf/output/Nasdaq_Uqdf_Output_v4_1_c.c
/*
 * National Association of Securities Dealers Automated Quotations (Nasdaq) Output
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
 *   - a field present only on a condition
 *   - a length prefix framing what follows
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

/* ---- Packet Header: 20 bytes ------------------------------------------------- */

/* Utp Mold Udp 64 Packet Header */
typedef struct {
  uint8_t session[10];         /* bytes 0 to 9 */
  uint8_t sequence_number[8];  /* bytes 10 to 17 */
  uint8_t message_count[2];    /* bytes 18 to 19 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  for (size_t i = 0; i < 10; i++) { record->session[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_count[i] = arbitrary(); }
}

/* Packet Header to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->session[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_count[i]; }

  return at;
}

/* Packet Header off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { record->session[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_count[i] = wire[at++]; }

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 0 + i] == record->session[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->message_count[i]); }
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  for (size_t i = 0; i < 10; i++) { assert(read->session[i] == written->session[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_count[i] == written->message_count[i]); }
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[20];
  uint8_t again[20];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 20);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 20);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 20);
  assert(encode_packet_header(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 4 bytes ------------------------------------------------- */

/* Utp Mold Udp 64 Message Header */
typedef struct {
  uint8_t message_length[2];  /* bytes 0 to 1 */
  uint8_t version;            /* byte 2 */
  uint8_t message_category;   /* byte 3 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
  record->version = arbitrary();
  record->message_category = arbitrary();
}

/* Message Header to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }
  wire[at++] = record->version;
  wire[at++] = record->message_category;

  return at;
}

/* Message Header off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }
  record->version = wire[at++];
  record->message_category = wire[at++];

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->message_length[i]); }
  assert(wire[at + 2] == record->version);
  assert(wire[at + 3] == record->message_category);
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
  assert(read->version == written->version);
  assert(read->message_category == written->message_category);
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

/* ---- Finra Adf Market Participant Quotation Message: 74 bytes ---------------- */

/* FINRA ADF Quotation Message. Sent for FINRA quotes that do not affect the NBBO or FINRA BBO. May also be produced when the FINRA BBO quote impacts either the current FINRA best bid or best ask. */
typedef struct {
  uint8_t market_center_originator;     /* byte 0 */
  uint8_t sub_market_center_id;         /* byte 1 */
  uint8_t sip_timestamp[8];             /* bytes 2 to 9 */
  uint8_t timestamp_1[8];               /* bytes 10 to 17 */
  uint8_t participant_token[8];         /* bytes 18 to 25 */
  uint8_t timestamp_2[8];               /* bytes 26 to 33 */
  uint8_t symbol_long[11];              /* bytes 34 to 44 */
  uint8_t bid_price[8];                 /* bytes 45 to 52 */
  uint8_t bid_size[4];                  /* bytes 53 to 56 */
  uint8_t ask_price[8];                 /* bytes 57 to 64 */
  uint8_t ask_size[4];                  /* bytes 65 to 68 */
  uint8_t quote_condition;              /* byte 69 */
  uint8_t finra_market_participant[4];  /* bytes 70 to 73 */
} FinraAdfMarketParticipantQuotationMessage;

/* any Finra Adf Market Participant Quotation Message at all: every byte one the checker chooses */
static void any_finra_adf_market_participant_quotation_message(FinraAdfMarketParticipantQuotationMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_2[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_size[i] = arbitrary(); }
  record->quote_condition = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->finra_market_participant[i] = arbitrary(); }
}

/* Finra Adf Market Participant Quotation Message to the wire: 74 bytes from at, returning where the next byte goes */
static size_t encode_finra_adf_market_participant_quotation_message(const FinraAdfMarketParticipantQuotationMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_2[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->symbol_long[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_size[i]; }
  wire[at++] = record->quote_condition;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->finra_market_participant[i]; }

  return at;
}

/* Finra Adf Market Participant Quotation Message off the wire: 74 bytes from at, returning where the next byte lies */
static size_t decode_finra_adf_market_participant_quotation_message(FinraAdfMarketParticipantQuotationMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_2[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_size[i] = wire[at++]; }
  record->quote_condition = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->finra_market_participant[i] = wire[at++]; }

  return at;
}

/* every field of Finra Adf Market Participant Quotation Message lies on the wire at its own offset */
static void lies_finra_adf_market_participant_quotation_message(const FinraAdfMarketParticipantQuotationMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->timestamp_2[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 34 + i] == record->symbol_long[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 45 + i] == record->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 53 + i] == record->bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 57 + i] == record->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 65 + i] == record->ask_size[i]); }
  assert(wire[at + 69] == record->quote_condition);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 70 + i] == record->finra_market_participant[i]); }
}

/* what was read of Finra Adf Market Participant Quotation Message is what was written, byte for byte */
static void equal_finra_adf_market_participant_quotation_message(const FinraAdfMarketParticipantQuotationMessage *read, const FinraAdfMarketParticipantQuotationMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_2[i] == written->timestamp_2[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->symbol_long[i] == written->symbol_long[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_price[i] == written->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size[i] == written->bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_price[i] == written->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_size[i] == written->ask_size[i]); }
  assert(read->quote_condition == written->quote_condition);
  for (size_t i = 0; i < 4; i++) { assert(read->finra_market_participant[i] == written->finra_market_participant[i]); }
}

/* Finra Adf Market Participant Quotation Message: written and read back, then read and written back */
static void check_finra_adf_market_participant_quotation_message(void) {
  FinraAdfMarketParticipantQuotationMessage sent;
  FinraAdfMarketParticipantQuotationMessage got;
  uint8_t wire[74];
  uint8_t again[74];

  any_finra_adf_market_participant_quotation_message(&sent);
  assert(encode_finra_adf_market_participant_quotation_message(&sent, wire, 0) == 74);
  lies_finra_adf_market_participant_quotation_message(&sent, wire, 0);
  assert(decode_finra_adf_market_participant_quotation_message(&got, wire, 0) == 74);
  equal_finra_adf_market_participant_quotation_message(&got, &sent);

  for (size_t i = 0; i < 74; i++) { wire[i] = arbitrary(); }
  assert(decode_finra_adf_market_participant_quotation_message(&got, wire, 0) == 74);
  assert(encode_finra_adf_market_participant_quotation_message(&got, again, 0) == 74);
  for (size_t i = 0; i < 74; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cross Sro Trading Action Message: 56 bytes ------------------------------ */

/* Informs subscribers of trading actions (halts, pauses, quotation resumptions and trading resumptions) impacting the trading of a NASDAQ-listed issue across all UTP participants */
typedef struct {
  uint8_t market_center_originator;           /* byte 0 */
  uint8_t sub_market_center_id;               /* byte 1 */
  uint8_t sip_timestamp[8];                   /* bytes 2 to 9 */
  uint8_t timestamp_1[8];                     /* bytes 10 to 17 */
  uint8_t participant_token[8];               /* bytes 18 to 25 */
  uint8_t symbol_long[11];                    /* bytes 26 to 36 */
  uint8_t trading_action_state_indicator;     /* byte 37 */
  uint8_t trading_action_sequence_number[4];  /* bytes 38 to 41 */
  uint8_t action_time[8];                     /* bytes 42 to 49 */
  uint8_t reason_for_the_trading_action[6];   /* bytes 50 to 55 */
} CrossSroTradingActionMessage;

/* any Cross Sro Trading Action Message at all: every byte one the checker chooses */
static void any_cross_sro_trading_action_message(CrossSroTradingActionMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = arbitrary(); }
  record->trading_action_state_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->trading_action_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->action_time[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->reason_for_the_trading_action[i] = arbitrary(); }
}

/* Cross Sro Trading Action Message to the wire: 56 bytes from at, returning where the next byte goes */
static size_t encode_cross_sro_trading_action_message(const CrossSroTradingActionMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->symbol_long[i]; }
  wire[at++] = record->trading_action_state_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_action_sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->action_time[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->reason_for_the_trading_action[i]; }

  return at;
}

/* Cross Sro Trading Action Message off the wire: 56 bytes from at, returning where the next byte lies */
static size_t decode_cross_sro_trading_action_message(CrossSroTradingActionMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = wire[at++]; }
  record->trading_action_state_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->trading_action_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->action_time[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->reason_for_the_trading_action[i] = wire[at++]; }

  return at;
}

/* every field of Cross Sro Trading Action Message lies on the wire at its own offset */
static void lies_cross_sro_trading_action_message(const CrossSroTradingActionMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 26 + i] == record->symbol_long[i]); }
  assert(wire[at + 37] == record->trading_action_state_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 38 + i] == record->trading_action_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->action_time[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 50 + i] == record->reason_for_the_trading_action[i]); }
}

/* what was read of Cross Sro Trading Action Message is what was written, byte for byte */
static void equal_cross_sro_trading_action_message(const CrossSroTradingActionMessage *read, const CrossSroTradingActionMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->symbol_long[i] == written->symbol_long[i]); }
  assert(read->trading_action_state_indicator == written->trading_action_state_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->trading_action_sequence_number[i] == written->trading_action_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->action_time[i] == written->action_time[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->reason_for_the_trading_action[i] == written->reason_for_the_trading_action[i]); }
}

/* Cross Sro Trading Action Message: written and read back, then read and written back */
static void check_cross_sro_trading_action_message(void) {
  CrossSroTradingActionMessage sent;
  CrossSroTradingActionMessage got;
  uint8_t wire[56];
  uint8_t again[56];

  any_cross_sro_trading_action_message(&sent);
  assert(encode_cross_sro_trading_action_message(&sent, wire, 0) == 56);
  lies_cross_sro_trading_action_message(&sent, wire, 0);
  assert(decode_cross_sro_trading_action_message(&got, wire, 0) == 56);
  equal_cross_sro_trading_action_message(&got, &sent);

  for (size_t i = 0; i < 56; i++) { wire[i] = arbitrary(); }
  assert(decode_cross_sro_trading_action_message(&got, wire, 0) == 56);
  assert(encode_cross_sro_trading_action_message(&got, again, 0) == 56);
  for (size_t i = 0; i < 56; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Center Trading Action Message: 47 bytes -------------------------- */

/* Informs UTP data feed subscribers when a UTP participant invokes or releases a market center-specific trading halt for a NASDAQ-listed security */
typedef struct {
  uint8_t market_center_originator;        /* byte 0 */
  uint8_t sub_market_center_id;            /* byte 1 */
  uint8_t sip_timestamp[8];                /* bytes 2 to 9 */
  uint8_t timestamp_1[8];                  /* bytes 10 to 17 */
  uint8_t participant_token[8];            /* bytes 18 to 25 */
  uint8_t symbol_long[11];                 /* bytes 26 to 36 */
  uint8_t trading_action_state_indicator;  /* byte 37 */
  uint8_t action_time[8];                  /* bytes 38 to 45 */
  uint8_t market_center_identifier;        /* byte 46 */
} MarketCenterTradingActionMessage;

/* any Market Center Trading Action Message at all: every byte one the checker chooses */
static void any_market_center_trading_action_message(MarketCenterTradingActionMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = arbitrary(); }
  record->trading_action_state_indicator = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->action_time[i] = arbitrary(); }
  record->market_center_identifier = arbitrary();
}

/* Market Center Trading Action Message to the wire: 47 bytes from at, returning where the next byte goes */
static size_t encode_market_center_trading_action_message(const MarketCenterTradingActionMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->symbol_long[i]; }
  wire[at++] = record->trading_action_state_indicator;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->action_time[i]; }
  wire[at++] = record->market_center_identifier;

  return at;
}

/* Market Center Trading Action Message off the wire: 47 bytes from at, returning where the next byte lies */
static size_t decode_market_center_trading_action_message(MarketCenterTradingActionMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = wire[at++]; }
  record->trading_action_state_indicator = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->action_time[i] = wire[at++]; }
  record->market_center_identifier = wire[at++];

  return at;
}

/* every field of Market Center Trading Action Message lies on the wire at its own offset */
static void lies_market_center_trading_action_message(const MarketCenterTradingActionMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 26 + i] == record->symbol_long[i]); }
  assert(wire[at + 37] == record->trading_action_state_indicator);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->action_time[i]); }
  assert(wire[at + 46] == record->market_center_identifier);
}

/* what was read of Market Center Trading Action Message is what was written, byte for byte */
static void equal_market_center_trading_action_message(const MarketCenterTradingActionMessage *read, const MarketCenterTradingActionMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->symbol_long[i] == written->symbol_long[i]); }
  assert(read->trading_action_state_indicator == written->trading_action_state_indicator);
  for (size_t i = 0; i < 8; i++) { assert(read->action_time[i] == written->action_time[i]); }
  assert(read->market_center_identifier == written->market_center_identifier);
}

/* Market Center Trading Action Message: written and read back, then read and written back */
static void check_market_center_trading_action_message(void) {
  MarketCenterTradingActionMessage sent;
  MarketCenterTradingActionMessage got;
  uint8_t wire[47];
  uint8_t again[47];

  any_market_center_trading_action_message(&sent);
  assert(encode_market_center_trading_action_message(&sent, wire, 0) == 47);
  lies_market_center_trading_action_message(&sent, wire, 0);
  assert(decode_market_center_trading_action_message(&got, wire, 0) == 47);
  equal_market_center_trading_action_message(&got, &sent);

  for (size_t i = 0; i < 47; i++) { wire[i] = arbitrary(); }
  assert(decode_market_center_trading_action_message(&got, wire, 0) == 47);
  assert(encode_market_center_trading_action_message(&got, again, 0) == 47);
  for (size_t i = 0; i < 47; i++) { assert(again[i] == wire[i]); }
}

/* ---- Current Symbol Directory Message: 87 bytes ------------------------------ */

/* Issue Symbol Directory Message providing reference data for NASDAQ-listed securities */
typedef struct {
  uint8_t market_center_originator;        /* byte 0 */
  uint8_t sub_market_center_id;            /* byte 1 */
  uint8_t sip_timestamp[8];                /* bytes 2 to 9 */
  uint8_t timestamp_1[8];                  /* bytes 10 to 17 */
  uint8_t participant_token[8];            /* bytes 18 to 25 */
  uint8_t symbol_long[11];                 /* bytes 26 to 36 */
  uint8_t old_symbol[11];                  /* bytes 37 to 47 */
  uint8_t issue_name[30];                  /* bytes 48 to 77 */
  uint8_t issue_type;                      /* byte 78 */
  uint8_t issue_subtype[2];                /* bytes 79 to 80 */
  uint8_t market_tier;                     /* byte 81 */
  uint8_t authenticity;                    /* byte 82 */
  uint8_t short_sale_threshold_indicator;  /* byte 83 */
  uint8_t round_lot_size[2];               /* bytes 84 to 85 */
  uint8_t financial_status_indicator;      /* byte 86 */
} CurrentSymbolDirectoryMessage;

/* any Current Symbol Directory Message at all: every byte one the checker chooses */
static void any_current_symbol_directory_message(CurrentSymbolDirectoryMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->old_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->issue_name[i] = arbitrary(); }
  record->issue_type = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->issue_subtype[i] = arbitrary(); }
  record->market_tier = arbitrary();
  record->authenticity = arbitrary();
  record->short_sale_threshold_indicator = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->round_lot_size[i] = arbitrary(); }
  record->financial_status_indicator = arbitrary();
}

/* Current Symbol Directory Message to the wire: 87 bytes from at, returning where the next byte goes */
static size_t encode_current_symbol_directory_message(const CurrentSymbolDirectoryMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->symbol_long[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->old_symbol[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->issue_name[i]; }
  wire[at++] = record->issue_type;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->issue_subtype[i]; }
  wire[at++] = record->market_tier;
  wire[at++] = record->authenticity;
  wire[at++] = record->short_sale_threshold_indicator;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->round_lot_size[i]; }
  wire[at++] = record->financial_status_indicator;

  return at;
}

/* Current Symbol Directory Message off the wire: 87 bytes from at, returning where the next byte lies */
static size_t decode_current_symbol_directory_message(CurrentSymbolDirectoryMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->old_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->issue_name[i] = wire[at++]; }
  record->issue_type = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->issue_subtype[i] = wire[at++]; }
  record->market_tier = wire[at++];
  record->authenticity = wire[at++];
  record->short_sale_threshold_indicator = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->round_lot_size[i] = wire[at++]; }
  record->financial_status_indicator = wire[at++];

  return at;
}

/* every field of Current Symbol Directory Message lies on the wire at its own offset */
static void lies_current_symbol_directory_message(const CurrentSymbolDirectoryMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 26 + i] == record->symbol_long[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 37 + i] == record->old_symbol[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 48 + i] == record->issue_name[i]); }
  assert(wire[at + 78] == record->issue_type);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 79 + i] == record->issue_subtype[i]); }
  assert(wire[at + 81] == record->market_tier);
  assert(wire[at + 82] == record->authenticity);
  assert(wire[at + 83] == record->short_sale_threshold_indicator);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 84 + i] == record->round_lot_size[i]); }
  assert(wire[at + 86] == record->financial_status_indicator);
}

/* what was read of Current Symbol Directory Message is what was written, byte for byte */
static void equal_current_symbol_directory_message(const CurrentSymbolDirectoryMessage *read, const CurrentSymbolDirectoryMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->symbol_long[i] == written->symbol_long[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->old_symbol[i] == written->old_symbol[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->issue_name[i] == written->issue_name[i]); }
  assert(read->issue_type == written->issue_type);
  for (size_t i = 0; i < 2; i++) { assert(read->issue_subtype[i] == written->issue_subtype[i]); }
  assert(read->market_tier == written->market_tier);
  assert(read->authenticity == written->authenticity);
  assert(read->short_sale_threshold_indicator == written->short_sale_threshold_indicator);
  for (size_t i = 0; i < 2; i++) { assert(read->round_lot_size[i] == written->round_lot_size[i]); }
  assert(read->financial_status_indicator == written->financial_status_indicator);
}

/* Current Symbol Directory Message: written and read back, then read and written back */
static void check_current_symbol_directory_message(void) {
  CurrentSymbolDirectoryMessage sent;
  CurrentSymbolDirectoryMessage got;
  uint8_t wire[87];
  uint8_t again[87];

  any_current_symbol_directory_message(&sent);
  assert(encode_current_symbol_directory_message(&sent, wire, 0) == 87);
  lies_current_symbol_directory_message(&sent, wire, 0);
  assert(decode_current_symbol_directory_message(&got, wire, 0) == 87);
  equal_current_symbol_directory_message(&got, &sent);

  for (size_t i = 0; i < 87; i++) { wire[i] = arbitrary(); }
  assert(decode_current_symbol_directory_message(&got, wire, 0) == 87);
  assert(encode_current_symbol_directory_message(&got, again, 0) == 87);
  for (size_t i = 0; i < 87; i++) { assert(again[i] == wire[i]); }
}

/* ---- Enhanced Symbol Directory Message: 114 bytes ---------------------------- */

/* Enhanced Symbol Directory Message, sent alongside the Current Symbol Directory Message, adding ETP, new issue, MPI tick, trading state, halt reason and Reg SHO fields */
typedef struct {
  uint8_t market_center_originator;                          /* byte 0 */
  uint8_t sub_market_center_id;                              /* byte 1 */
  uint8_t sip_timestamp[8];                                  /* bytes 2 to 9 */
  uint8_t timestamp_1[8];                                    /* bytes 10 to 17 */
  uint8_t participant_token[8];                              /* bytes 18 to 25 */
  uint8_t symbol_long[11];                                   /* bytes 26 to 36 */
  uint8_t old_symbol[11];                                    /* bytes 37 to 47 */
  uint8_t issue_name[30];                                    /* bytes 48 to 77 */
  uint8_t issue_type;                                        /* byte 78 */
  uint8_t issue_subtype[2];                                  /* bytes 79 to 80 */
  uint8_t market_tier;                                       /* byte 81 */
  uint8_t authenticity;                                      /* byte 82 */
  uint8_t short_sale_threshold_indicator;                    /* byte 83 */
  uint8_t round_lot_size[2];                                 /* bytes 84 to 85 */
  uint8_t financial_status_indicator;                        /* byte 86 */
  uint8_t exchange_traded_product_flag;                      /* byte 87 */
  uint8_t new_issue_indicator;                               /* byte 88 */
  uint8_t minimum_price_increment;                           /* byte 89 */
  uint8_t trading_action_state_indicator;                    /* byte 90 */
  uint8_t reason_for_halt[6];                                /* bytes 91 to 96 */
  uint8_t reg_sho_action;                                    /* byte 97 */
  uint8_t consolidated_prior_day_close_price[8];             /* bytes 98 to 105 */
  uint8_t listing_market_official_prior_day_close_price[8];  /* bytes 106 to 113 */
} EnhancedSymbolDirectoryMessage;

/* any Enhanced Symbol Directory Message at all: every byte one the checker chooses */
static void any_enhanced_symbol_directory_message(EnhancedSymbolDirectoryMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->old_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->issue_name[i] = arbitrary(); }
  record->issue_type = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->issue_subtype[i] = arbitrary(); }
  record->market_tier = arbitrary();
  record->authenticity = arbitrary();
  record->short_sale_threshold_indicator = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->round_lot_size[i] = arbitrary(); }
  record->financial_status_indicator = arbitrary();
  record->exchange_traded_product_flag = arbitrary();
  record->new_issue_indicator = arbitrary();
  record->minimum_price_increment = arbitrary();
  record->trading_action_state_indicator = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->reason_for_halt[i] = arbitrary(); }
  record->reg_sho_action = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->consolidated_prior_day_close_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->listing_market_official_prior_day_close_price[i] = arbitrary(); }
}

/* Enhanced Symbol Directory Message to the wire: 114 bytes from at, returning where the next byte goes */
static size_t encode_enhanced_symbol_directory_message(const EnhancedSymbolDirectoryMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->symbol_long[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->old_symbol[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->issue_name[i]; }
  wire[at++] = record->issue_type;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->issue_subtype[i]; }
  wire[at++] = record->market_tier;
  wire[at++] = record->authenticity;
  wire[at++] = record->short_sale_threshold_indicator;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->round_lot_size[i]; }
  wire[at++] = record->financial_status_indicator;
  wire[at++] = record->exchange_traded_product_flag;
  wire[at++] = record->new_issue_indicator;
  wire[at++] = record->minimum_price_increment;
  wire[at++] = record->trading_action_state_indicator;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->reason_for_halt[i]; }
  wire[at++] = record->reg_sho_action;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->consolidated_prior_day_close_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->listing_market_official_prior_day_close_price[i]; }

  return at;
}

/* Enhanced Symbol Directory Message off the wire: 114 bytes from at, returning where the next byte lies */
static size_t decode_enhanced_symbol_directory_message(EnhancedSymbolDirectoryMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->old_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->issue_name[i] = wire[at++]; }
  record->issue_type = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->issue_subtype[i] = wire[at++]; }
  record->market_tier = wire[at++];
  record->authenticity = wire[at++];
  record->short_sale_threshold_indicator = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->round_lot_size[i] = wire[at++]; }
  record->financial_status_indicator = wire[at++];
  record->exchange_traded_product_flag = wire[at++];
  record->new_issue_indicator = wire[at++];
  record->minimum_price_increment = wire[at++];
  record->trading_action_state_indicator = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->reason_for_halt[i] = wire[at++]; }
  record->reg_sho_action = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->consolidated_prior_day_close_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->listing_market_official_prior_day_close_price[i] = wire[at++]; }

  return at;
}

/* every field of Enhanced Symbol Directory Message lies on the wire at its own offset */
static void lies_enhanced_symbol_directory_message(const EnhancedSymbolDirectoryMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 26 + i] == record->symbol_long[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 37 + i] == record->old_symbol[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 48 + i] == record->issue_name[i]); }
  assert(wire[at + 78] == record->issue_type);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 79 + i] == record->issue_subtype[i]); }
  assert(wire[at + 81] == record->market_tier);
  assert(wire[at + 82] == record->authenticity);
  assert(wire[at + 83] == record->short_sale_threshold_indicator);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 84 + i] == record->round_lot_size[i]); }
  assert(wire[at + 86] == record->financial_status_indicator);
  assert(wire[at + 87] == record->exchange_traded_product_flag);
  assert(wire[at + 88] == record->new_issue_indicator);
  assert(wire[at + 89] == record->minimum_price_increment);
  assert(wire[at + 90] == record->trading_action_state_indicator);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 91 + i] == record->reason_for_halt[i]); }
  assert(wire[at + 97] == record->reg_sho_action);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 98 + i] == record->consolidated_prior_day_close_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 106 + i] == record->listing_market_official_prior_day_close_price[i]); }
}

/* what was read of Enhanced Symbol Directory Message is what was written, byte for byte */
static void equal_enhanced_symbol_directory_message(const EnhancedSymbolDirectoryMessage *read, const EnhancedSymbolDirectoryMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->symbol_long[i] == written->symbol_long[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->old_symbol[i] == written->old_symbol[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->issue_name[i] == written->issue_name[i]); }
  assert(read->issue_type == written->issue_type);
  for (size_t i = 0; i < 2; i++) { assert(read->issue_subtype[i] == written->issue_subtype[i]); }
  assert(read->market_tier == written->market_tier);
  assert(read->authenticity == written->authenticity);
  assert(read->short_sale_threshold_indicator == written->short_sale_threshold_indicator);
  for (size_t i = 0; i < 2; i++) { assert(read->round_lot_size[i] == written->round_lot_size[i]); }
  assert(read->financial_status_indicator == written->financial_status_indicator);
  assert(read->exchange_traded_product_flag == written->exchange_traded_product_flag);
  assert(read->new_issue_indicator == written->new_issue_indicator);
  assert(read->minimum_price_increment == written->minimum_price_increment);
  assert(read->trading_action_state_indicator == written->trading_action_state_indicator);
  for (size_t i = 0; i < 6; i++) { assert(read->reason_for_halt[i] == written->reason_for_halt[i]); }
  assert(read->reg_sho_action == written->reg_sho_action);
  for (size_t i = 0; i < 8; i++) { assert(read->consolidated_prior_day_close_price[i] == written->consolidated_prior_day_close_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->listing_market_official_prior_day_close_price[i] == written->listing_market_official_prior_day_close_price[i]); }
}

/* Enhanced Symbol Directory Message: written and read back, then read and written back */
static void check_enhanced_symbol_directory_message(void) {
  EnhancedSymbolDirectoryMessage sent;
  EnhancedSymbolDirectoryMessage got;
  uint8_t wire[114];
  uint8_t again[114];

  any_enhanced_symbol_directory_message(&sent);
  assert(encode_enhanced_symbol_directory_message(&sent, wire, 0) == 114);
  lies_enhanced_symbol_directory_message(&sent, wire, 0);
  assert(decode_enhanced_symbol_directory_message(&got, wire, 0) == 114);
  equal_enhanced_symbol_directory_message(&got, &sent);

  for (size_t i = 0; i < 114; i++) { wire[i] = arbitrary(); }
  assert(decode_enhanced_symbol_directory_message(&got, wire, 0) == 114);
  assert(encode_enhanced_symbol_directory_message(&got, again, 0) == 114);
  for (size_t i = 0; i < 114; i++) { assert(again[i] == wire[i]); }
}

/* ---- Reg Sho Short Sale Price Test Restricted Indicator Message: 38 bytes ---- */

/* Reg SHO Restriction Indicator Message indicating the Rule 201 status for NASDAQ-listed securities */
typedef struct {
  uint8_t market_center_originator;  /* byte 0 */
  uint8_t sub_market_center_id;      /* byte 1 */
  uint8_t sip_timestamp[8];          /* bytes 2 to 9 */
  uint8_t timestamp_1[8];            /* bytes 10 to 17 */
  uint8_t participant_token[8];      /* bytes 18 to 25 */
  uint8_t symbol_long[11];           /* bytes 26 to 36 */
  uint8_t reg_sho_action;            /* byte 37 */
} RegShoShortSalePriceTestRestrictedIndicatorMessage;

/* any Reg Sho Short Sale Price Test Restricted Indicator Message at all: every byte one the checker chooses */
static void any_reg_sho_short_sale_price_test_restricted_indicator_message(RegShoShortSalePriceTestRestrictedIndicatorMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = arbitrary(); }
  record->reg_sho_action = arbitrary();
}

/* Reg Sho Short Sale Price Test Restricted Indicator Message to the wire: 38 bytes from at, returning where the next byte goes */
static size_t encode_reg_sho_short_sale_price_test_restricted_indicator_message(const RegShoShortSalePriceTestRestrictedIndicatorMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->symbol_long[i]; }
  wire[at++] = record->reg_sho_action;

  return at;
}

/* Reg Sho Short Sale Price Test Restricted Indicator Message off the wire: 38 bytes from at, returning where the next byte lies */
static size_t decode_reg_sho_short_sale_price_test_restricted_indicator_message(RegShoShortSalePriceTestRestrictedIndicatorMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = wire[at++]; }
  record->reg_sho_action = wire[at++];

  return at;
}

/* every field of Reg Sho Short Sale Price Test Restricted Indicator Message lies on the wire at its own offset */
static void lies_reg_sho_short_sale_price_test_restricted_indicator_message(const RegShoShortSalePriceTestRestrictedIndicatorMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 26 + i] == record->symbol_long[i]); }
  assert(wire[at + 37] == record->reg_sho_action);
}

/* what was read of Reg Sho Short Sale Price Test Restricted Indicator Message is what was written, byte for byte */
static void equal_reg_sho_short_sale_price_test_restricted_indicator_message(const RegShoShortSalePriceTestRestrictedIndicatorMessage *read, const RegShoShortSalePriceTestRestrictedIndicatorMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->symbol_long[i] == written->symbol_long[i]); }
  assert(read->reg_sho_action == written->reg_sho_action);
}

/* Reg Sho Short Sale Price Test Restricted Indicator Message: written and read back, then read and written back */
static void check_reg_sho_short_sale_price_test_restricted_indicator_message(void) {
  RegShoShortSalePriceTestRestrictedIndicatorMessage sent;
  RegShoShortSalePriceTestRestrictedIndicatorMessage got;
  uint8_t wire[38];
  uint8_t again[38];

  any_reg_sho_short_sale_price_test_restricted_indicator_message(&sent);
  assert(encode_reg_sho_short_sale_price_test_restricted_indicator_message(&sent, wire, 0) == 38);
  lies_reg_sho_short_sale_price_test_restricted_indicator_message(&sent, wire, 0);
  assert(decode_reg_sho_short_sale_price_test_restricted_indicator_message(&got, wire, 0) == 38);
  equal_reg_sho_short_sale_price_test_restricted_indicator_message(&got, &sent);

  for (size_t i = 0; i < 38; i++) { wire[i] = arbitrary(); }
  assert(decode_reg_sho_short_sale_price_test_restricted_indicator_message(&got, wire, 0) == 38);
  assert(encode_reg_sho_short_sale_price_test_restricted_indicator_message(&got, again, 0) == 38);
  for (size_t i = 0; i < 38; i++) { assert(again[i] == wire[i]); }
}

/* ---- Limit Up Limit Down Price Band Message: 62 bytes ------------------------ */

/* LULD Price Band Message containing the Limit Up-Limit Down price bands for a NASDAQ-listed security */
typedef struct {
  uint8_t market_center_originator;           /* byte 0 */
  uint8_t sub_market_center_id;               /* byte 1 */
  uint8_t sip_timestamp[8];                   /* bytes 2 to 9 */
  uint8_t timestamp_1[8];                     /* bytes 10 to 17 */
  uint8_t participant_token[8];               /* bytes 18 to 25 */
  uint8_t symbol_long[11];                    /* bytes 26 to 36 */
  uint8_t luld_price_band_indicator;          /* byte 37 */
  uint8_t luld_price_band_effective_time[8];  /* bytes 38 to 45 */
  uint8_t limit_down_price[8];                /* bytes 46 to 53 */
  uint8_t limit_up_price[8];                  /* bytes 54 to 61 */
} LimitUpLimitDownPriceBandMessage;

/* any Limit Up Limit Down Price Band Message at all: every byte one the checker chooses */
static void any_limit_up_limit_down_price_band_message(LimitUpLimitDownPriceBandMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = arbitrary(); }
  record->luld_price_band_indicator = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->luld_price_band_effective_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_down_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_up_price[i] = arbitrary(); }
}

/* Limit Up Limit Down Price Band Message to the wire: 62 bytes from at, returning where the next byte goes */
static size_t encode_limit_up_limit_down_price_band_message(const LimitUpLimitDownPriceBandMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->symbol_long[i]; }
  wire[at++] = record->luld_price_band_indicator;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->luld_price_band_effective_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_down_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_up_price[i]; }

  return at;
}

/* Limit Up Limit Down Price Band Message off the wire: 62 bytes from at, returning where the next byte lies */
static size_t decode_limit_up_limit_down_price_band_message(LimitUpLimitDownPriceBandMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = wire[at++]; }
  record->luld_price_band_indicator = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->luld_price_band_effective_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_down_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_up_price[i] = wire[at++]; }

  return at;
}

/* every field of Limit Up Limit Down Price Band Message lies on the wire at its own offset */
static void lies_limit_up_limit_down_price_band_message(const LimitUpLimitDownPriceBandMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 26 + i] == record->symbol_long[i]); }
  assert(wire[at + 37] == record->luld_price_band_indicator);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->luld_price_band_effective_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->limit_down_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 54 + i] == record->limit_up_price[i]); }
}

/* what was read of Limit Up Limit Down Price Band Message is what was written, byte for byte */
static void equal_limit_up_limit_down_price_band_message(const LimitUpLimitDownPriceBandMessage *read, const LimitUpLimitDownPriceBandMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->symbol_long[i] == written->symbol_long[i]); }
  assert(read->luld_price_band_indicator == written->luld_price_band_indicator);
  for (size_t i = 0; i < 8; i++) { assert(read->luld_price_band_effective_time[i] == written->luld_price_band_effective_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_down_price[i] == written->limit_down_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_up_price[i] == written->limit_up_price[i]); }
}

/* Limit Up Limit Down Price Band Message: written and read back, then read and written back */
static void check_limit_up_limit_down_price_band_message(void) {
  LimitUpLimitDownPriceBandMessage sent;
  LimitUpLimitDownPriceBandMessage got;
  uint8_t wire[62];
  uint8_t again[62];

  any_limit_up_limit_down_price_band_message(&sent);
  assert(encode_limit_up_limit_down_price_band_message(&sent, wire, 0) == 62);
  lies_limit_up_limit_down_price_band_message(&sent, wire, 0);
  assert(decode_limit_up_limit_down_price_band_message(&got, wire, 0) == 62);
  equal_limit_up_limit_down_price_band_message(&got, &sent);

  for (size_t i = 0; i < 62; i++) { wire[i] = arbitrary(); }
  assert(decode_limit_up_limit_down_price_band_message(&got, wire, 0) == 62);
  assert(encode_limit_up_limit_down_price_band_message(&got, again, 0) == 62);
  for (size_t i = 0; i < 62; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Wide Circuit Breaker Decline Level Message: 50 bytes ------------- */

/* MWCB Decline Message informing participants and UTP data recipients of the daily MWCB breach points */
typedef struct {
  uint8_t market_center_originator;  /* byte 0 */
  uint8_t sub_market_center_id;      /* byte 1 */
  uint8_t sip_timestamp[8];          /* bytes 2 to 9 */
  uint8_t timestamp_1[8];            /* bytes 10 to 17 */
  uint8_t participant_token[8];      /* bytes 18 to 25 */
  uint8_t mwcb_level_1[8];           /* bytes 26 to 33 */
  uint8_t mwcb_level_2[8];           /* bytes 34 to 41 */
  uint8_t mwcb_level_3[8];           /* bytes 42 to 49 */
} MarketWideCircuitBreakerDeclineLevelMessage;

/* any Market Wide Circuit Breaker Decline Level Message at all: every byte one the checker chooses */
static void any_market_wide_circuit_breaker_decline_level_message(MarketWideCircuitBreakerDeclineLevelMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->mwcb_level_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->mwcb_level_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->mwcb_level_3[i] = arbitrary(); }
}

/* Market Wide Circuit Breaker Decline Level Message to the wire: 50 bytes from at, returning where the next byte goes */
static size_t encode_market_wide_circuit_breaker_decline_level_message(const MarketWideCircuitBreakerDeclineLevelMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mwcb_level_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mwcb_level_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->mwcb_level_3[i]; }

  return at;
}

/* Market Wide Circuit Breaker Decline Level Message off the wire: 50 bytes from at, returning where the next byte lies */
static size_t decode_market_wide_circuit_breaker_decline_level_message(MarketWideCircuitBreakerDeclineLevelMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->mwcb_level_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->mwcb_level_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->mwcb_level_3[i] = wire[at++]; }

  return at;
}

/* every field of Market Wide Circuit Breaker Decline Level Message lies on the wire at its own offset */
static void lies_market_wide_circuit_breaker_decline_level_message(const MarketWideCircuitBreakerDeclineLevelMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->mwcb_level_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->mwcb_level_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->mwcb_level_3[i]); }
}

/* what was read of Market Wide Circuit Breaker Decline Level Message is what was written, byte for byte */
static void equal_market_wide_circuit_breaker_decline_level_message(const MarketWideCircuitBreakerDeclineLevelMessage *read, const MarketWideCircuitBreakerDeclineLevelMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->mwcb_level_1[i] == written->mwcb_level_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->mwcb_level_2[i] == written->mwcb_level_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->mwcb_level_3[i] == written->mwcb_level_3[i]); }
}

/* Market Wide Circuit Breaker Decline Level Message: written and read back, then read and written back */
static void check_market_wide_circuit_breaker_decline_level_message(void) {
  MarketWideCircuitBreakerDeclineLevelMessage sent;
  MarketWideCircuitBreakerDeclineLevelMessage got;
  uint8_t wire[50];
  uint8_t again[50];

  any_market_wide_circuit_breaker_decline_level_message(&sent);
  assert(encode_market_wide_circuit_breaker_decline_level_message(&sent, wire, 0) == 50);
  lies_market_wide_circuit_breaker_decline_level_message(&sent, wire, 0);
  assert(decode_market_wide_circuit_breaker_decline_level_message(&got, wire, 0) == 50);
  equal_market_wide_circuit_breaker_decline_level_message(&got, &sent);

  for (size_t i = 0; i < 50; i++) { wire[i] = arbitrary(); }
  assert(decode_market_wide_circuit_breaker_decline_level_message(&got, wire, 0) == 50);
  assert(encode_market_wide_circuit_breaker_decline_level_message(&got, again, 0) == 50);
  for (size_t i = 0; i < 50; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Wide Circuit Breaker Status Message: 27 bytes -------------------- */

/* MWCB Status Message informing participants when a MWCB has breached one of the established levels */
typedef struct {
  uint8_t market_center_originator;     /* byte 0 */
  uint8_t sub_market_center_id;         /* byte 1 */
  uint8_t sip_timestamp[8];             /* bytes 2 to 9 */
  uint8_t timestamp_1[8];               /* bytes 10 to 17 */
  uint8_t participant_token[8];         /* bytes 18 to 25 */
  uint8_t mwcb_status_level_indicator;  /* byte 26 */
} MarketWideCircuitBreakerStatusMessage;

/* any Market Wide Circuit Breaker Status Message at all: every byte one the checker chooses */
static void any_market_wide_circuit_breaker_status_message(MarketWideCircuitBreakerStatusMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
  record->mwcb_status_level_indicator = arbitrary();
}

/* Market Wide Circuit Breaker Status Message to the wire: 27 bytes from at, returning where the next byte goes */
static size_t encode_market_wide_circuit_breaker_status_message(const MarketWideCircuitBreakerStatusMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }
  wire[at++] = record->mwcb_status_level_indicator;

  return at;
}

/* Market Wide Circuit Breaker Status Message off the wire: 27 bytes from at, returning where the next byte lies */
static size_t decode_market_wide_circuit_breaker_status_message(MarketWideCircuitBreakerStatusMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }
  record->mwcb_status_level_indicator = wire[at++];

  return at;
}

/* every field of Market Wide Circuit Breaker Status Message lies on the wire at its own offset */
static void lies_market_wide_circuit_breaker_status_message(const MarketWideCircuitBreakerStatusMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
  assert(wire[at + 26] == record->mwcb_status_level_indicator);
}

/* what was read of Market Wide Circuit Breaker Status Message is what was written, byte for byte */
static void equal_market_wide_circuit_breaker_status_message(const MarketWideCircuitBreakerStatusMessage *read, const MarketWideCircuitBreakerStatusMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
  assert(read->mwcb_status_level_indicator == written->mwcb_status_level_indicator);
}

/* Market Wide Circuit Breaker Status Message: written and read back, then read and written back */
static void check_market_wide_circuit_breaker_status_message(void) {
  MarketWideCircuitBreakerStatusMessage sent;
  MarketWideCircuitBreakerStatusMessage got;
  uint8_t wire[27];
  uint8_t again[27];

  any_market_wide_circuit_breaker_status_message(&sent);
  assert(encode_market_wide_circuit_breaker_status_message(&sent, wire, 0) == 27);
  lies_market_wide_circuit_breaker_status_message(&sent, wire, 0);
  assert(decode_market_wide_circuit_breaker_status_message(&got, wire, 0) == 27);
  equal_market_wide_circuit_breaker_status_message(&got, &sent);

  for (size_t i = 0; i < 27; i++) { wire[i] = arbitrary(); }
  assert(decode_market_wide_circuit_breaker_status_message(&got, wire, 0) == 27);
  assert(encode_market_wide_circuit_breaker_status_message(&got, again, 0) == 27);
  for (size_t i = 0; i < 27; i++) { assert(again[i] == wire[i]); }
}

/* ---- Auction Collar Message: 66 bytes ---------------------------------------- */

/* Auction Collar Message published by primary markets using an automated reopening to communicate auction collars after a LULD Trading Pause */
typedef struct {
  uint8_t market_center_originator;           /* byte 0 */
  uint8_t sub_market_center_id;               /* byte 1 */
  uint8_t sip_timestamp[8];                   /* bytes 2 to 9 */
  uint8_t timestamp_1[8];                     /* bytes 10 to 17 */
  uint8_t participant_token[8];               /* bytes 18 to 25 */
  uint8_t symbol_long[11];                    /* bytes 26 to 36 */
  uint8_t trading_action_sequence_number[4];  /* bytes 37 to 40 */
  uint8_t collar_reference_price[8];          /* bytes 41 to 48 */
  uint8_t collar_up_price[8];                 /* bytes 49 to 56 */
  uint8_t collar_down_price[8];               /* bytes 57 to 64 */
  uint8_t collar_extension_indicator;         /* byte 65 */
} AuctionCollarMessage;

/* any Auction Collar Message at all: every byte one the checker chooses */
static void any_auction_collar_message(AuctionCollarMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trading_action_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->collar_reference_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->collar_up_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->collar_down_price[i] = arbitrary(); }
  record->collar_extension_indicator = arbitrary();
}

/* Auction Collar Message to the wire: 66 bytes from at, returning where the next byte goes */
static size_t encode_auction_collar_message(const AuctionCollarMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->symbol_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_action_sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->collar_reference_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->collar_up_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->collar_down_price[i]; }
  wire[at++] = record->collar_extension_indicator;

  return at;
}

/* Auction Collar Message off the wire: 66 bytes from at, returning where the next byte lies */
static size_t decode_auction_collar_message(AuctionCollarMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->symbol_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trading_action_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->collar_reference_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->collar_up_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->collar_down_price[i] = wire[at++]; }
  record->collar_extension_indicator = wire[at++];

  return at;
}

/* every field of Auction Collar Message lies on the wire at its own offset */
static void lies_auction_collar_message(const AuctionCollarMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 26 + i] == record->symbol_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->trading_action_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 41 + i] == record->collar_reference_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 49 + i] == record->collar_up_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 57 + i] == record->collar_down_price[i]); }
  assert(wire[at + 65] == record->collar_extension_indicator);
}

/* what was read of Auction Collar Message is what was written, byte for byte */
static void equal_auction_collar_message(const AuctionCollarMessage *read, const AuctionCollarMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->symbol_long[i] == written->symbol_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trading_action_sequence_number[i] == written->trading_action_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->collar_reference_price[i] == written->collar_reference_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->collar_up_price[i] == written->collar_up_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->collar_down_price[i] == written->collar_down_price[i]); }
  assert(read->collar_extension_indicator == written->collar_extension_indicator);
}

/* Auction Collar Message: written and read back, then read and written back */
static void check_auction_collar_message(void) {
  AuctionCollarMessage sent;
  AuctionCollarMessage got;
  uint8_t wire[66];
  uint8_t again[66];

  any_auction_collar_message(&sent);
  assert(encode_auction_collar_message(&sent, wire, 0) == 66);
  lies_auction_collar_message(&sent, wire, 0);
  assert(decode_auction_collar_message(&got, wire, 0) == 66);
  equal_auction_collar_message(&got, &sent);

  for (size_t i = 0; i < 66; i++) { wire[i] = arbitrary(); }
  assert(decode_auction_collar_message(&got, wire, 0) == 66);
  assert(encode_auction_collar_message(&got, again, 0) == 66);
  for (size_t i = 0; i < 66; i++) { assert(again[i] == wire[i]); }
}

/* ---- Start Of Day Message: 26 bytes ------------------------------------------ */

/* Signifies the beginning of each operational cycle for SIP Processing */
typedef struct {
  uint8_t market_center_originator;  /* byte 0 */
  uint8_t sub_market_center_id;      /* byte 1 */
  uint8_t sip_timestamp[8];          /* bytes 2 to 9 */
  uint8_t timestamp_1[8];            /* bytes 10 to 17 */
  uint8_t participant_token[8];      /* bytes 18 to 25 */
} StartOfDayMessage;

/* any Start Of Day Message at all: every byte one the checker chooses */
static void any_start_of_day_message(StartOfDayMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
}

/* Start Of Day Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_start_of_day_message(const StartOfDayMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }

  return at;
}

/* Start Of Day Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_start_of_day_message(StartOfDayMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }

  return at;
}

/* every field of Start Of Day Message lies on the wire at its own offset */
static void lies_start_of_day_message(const StartOfDayMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
}

/* what was read of Start Of Day Message is what was written, byte for byte */
static void equal_start_of_day_message(const StartOfDayMessage *read, const StartOfDayMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
}

/* Start Of Day Message: written and read back, then read and written back */
static void check_start_of_day_message(void) {
  StartOfDayMessage sent;
  StartOfDayMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_start_of_day_message(&sent);
  assert(encode_start_of_day_message(&sent, wire, 0) == 26);
  lies_start_of_day_message(&sent, wire, 0);
  assert(decode_start_of_day_message(&got, wire, 0) == 26);
  equal_start_of_day_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_start_of_day_message(&got, wire, 0) == 26);
  assert(encode_start_of_day_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- End Of Day Message: 26 bytes -------------------------------------------- */

/* Signals the end of active message dissemination for the UTP SIP operational cycle */
typedef struct {
  uint8_t market_center_originator;  /* byte 0 */
  uint8_t sub_market_center_id;      /* byte 1 */
  uint8_t sip_timestamp[8];          /* bytes 2 to 9 */
  uint8_t timestamp_1[8];            /* bytes 10 to 17 */
  uint8_t participant_token[8];      /* bytes 18 to 25 */
} EndOfDayMessage;

/* any End Of Day Message at all: every byte one the checker chooses */
static void any_end_of_day_message(EndOfDayMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
}

/* End Of Day Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_end_of_day_message(const EndOfDayMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }

  return at;
}

/* End Of Day Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_end_of_day_message(EndOfDayMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }

  return at;
}

/* every field of End Of Day Message lies on the wire at its own offset */
static void lies_end_of_day_message(const EndOfDayMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
}

/* what was read of End Of Day Message is what was written, byte for byte */
static void equal_end_of_day_message(const EndOfDayMessage *read, const EndOfDayMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
}

/* End Of Day Message: written and read back, then read and written back */
static void check_end_of_day_message(void) {
  EndOfDayMessage sent;
  EndOfDayMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_end_of_day_message(&sent);
  assert(encode_end_of_day_message(&sent, wire, 0) == 26);
  lies_end_of_day_message(&sent, wire, 0);
  assert(decode_end_of_day_message(&got, wire, 0) == 26);
  equal_end_of_day_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_end_of_day_message(&got, wire, 0) == 26);
  assert(encode_end_of_day_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Session Open Message: 26 bytes ----------------------------------- */

/* Signifies the opening of market systems for the session indicated in the Message Header */
typedef struct {
  uint8_t market_center_originator;  /* byte 0 */
  uint8_t sub_market_center_id;      /* byte 1 */
  uint8_t sip_timestamp[8];          /* bytes 2 to 9 */
  uint8_t timestamp_1[8];            /* bytes 10 to 17 */
  uint8_t participant_token[8];      /* bytes 18 to 25 */
} MarketSessionOpenMessage;

/* any Market Session Open Message at all: every byte one the checker chooses */
static void any_market_session_open_message(MarketSessionOpenMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
}

/* Market Session Open Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_market_session_open_message(const MarketSessionOpenMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }

  return at;
}

/* Market Session Open Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_market_session_open_message(MarketSessionOpenMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }

  return at;
}

/* every field of Market Session Open Message lies on the wire at its own offset */
static void lies_market_session_open_message(const MarketSessionOpenMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
}

/* what was read of Market Session Open Message is what was written, byte for byte */
static void equal_market_session_open_message(const MarketSessionOpenMessage *read, const MarketSessionOpenMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
}

/* Market Session Open Message: written and read back, then read and written back */
static void check_market_session_open_message(void) {
  MarketSessionOpenMessage sent;
  MarketSessionOpenMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_market_session_open_message(&sent);
  assert(encode_market_session_open_message(&sent, wire, 0) == 26);
  lies_market_session_open_message(&sent, wire, 0);
  assert(decode_market_session_open_message(&got, wire, 0) == 26);
  equal_market_session_open_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_market_session_open_message(&got, wire, 0) == 26);
  assert(encode_market_session_open_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Session Close Message: 26 bytes ---------------------------------- */

/* Signals the closing of market systems for the session indicated in the Message Header */
typedef struct {
  uint8_t market_center_originator;  /* byte 0 */
  uint8_t sub_market_center_id;      /* byte 1 */
  uint8_t sip_timestamp[8];          /* bytes 2 to 9 */
  uint8_t timestamp_1[8];            /* bytes 10 to 17 */
  uint8_t participant_token[8];      /* bytes 18 to 25 */
} MarketSessionCloseMessage;

/* any Market Session Close Message at all: every byte one the checker chooses */
static void any_market_session_close_message(MarketSessionCloseMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
}

/* Market Session Close Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_market_session_close_message(const MarketSessionCloseMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }

  return at;
}

/* Market Session Close Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_market_session_close_message(MarketSessionCloseMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }

  return at;
}

/* every field of Market Session Close Message lies on the wire at its own offset */
static void lies_market_session_close_message(const MarketSessionCloseMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
}

/* what was read of Market Session Close Message is what was written, byte for byte */
static void equal_market_session_close_message(const MarketSessionCloseMessage *read, const MarketSessionCloseMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
}

/* Market Session Close Message: written and read back, then read and written back */
static void check_market_session_close_message(void) {
  MarketSessionCloseMessage sent;
  MarketSessionCloseMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_market_session_close_message(&sent);
  assert(encode_market_session_close_message(&sent, wire, 0) == 26);
  lies_market_session_close_message(&sent, wire, 0);
  assert(decode_market_session_close_message(&got, wire, 0) == 26);
  equal_market_session_close_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_market_session_close_message(&got, wire, 0) == 26);
  assert(encode_market_session_close_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- End Of Transmissions Message: 26 bytes ---------------------------------- */

/* Signals that there will be no further transmissions of data sent through the UTP SIP line. Transmitted at the end of the day and will be the last message of the day */
typedef struct {
  uint8_t market_center_originator;  /* byte 0 */
  uint8_t sub_market_center_id;      /* byte 1 */
  uint8_t sip_timestamp[8];          /* bytes 2 to 9 */
  uint8_t timestamp_1[8];            /* bytes 10 to 17 */
  uint8_t participant_token[8];      /* bytes 18 to 25 */
} EndOfTransmissionsMessage;

/* any End Of Transmissions Message at all: every byte one the checker chooses */
static void any_end_of_transmissions_message(EndOfTransmissionsMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
}

/* End Of Transmissions Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_end_of_transmissions_message(const EndOfTransmissionsMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }

  return at;
}

/* End Of Transmissions Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_end_of_transmissions_message(EndOfTransmissionsMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }

  return at;
}

/* every field of End Of Transmissions Message lies on the wire at its own offset */
static void lies_end_of_transmissions_message(const EndOfTransmissionsMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
}

/* what was read of End Of Transmissions Message is what was written, byte for byte */
static void equal_end_of_transmissions_message(const EndOfTransmissionsMessage *read, const EndOfTransmissionsMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
}

/* End Of Transmissions Message: written and read back, then read and written back */
static void check_end_of_transmissions_message(void) {
  EndOfTransmissionsMessage sent;
  EndOfTransmissionsMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_end_of_transmissions_message(&sent);
  assert(encode_end_of_transmissions_message(&sent, wire, 0) == 26);
  lies_end_of_transmissions_message(&sent, wire, 0);
  assert(decode_end_of_transmissions_message(&got, wire, 0) == 26);
  equal_end_of_transmissions_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_end_of_transmissions_message(&got, wire, 0) == 26);
  assert(encode_end_of_transmissions_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Wipe Out Message: 26 bytes ---------------------------------------- */

/* Sent to indicate that a UTP Participant is experiencing a problem with their internal systems and is unable to update their UTP BBO quotation information. Disseminated only when a UTP participant is requesting the SIP to remove its quote from ALL NASDAQ-listed securities */
typedef struct {
  uint8_t market_center_originator;  /* byte 0 */
  uint8_t sub_market_center_id;      /* byte 1 */
  uint8_t sip_timestamp[8];          /* bytes 2 to 9 */
  uint8_t timestamp_1[8];            /* bytes 10 to 17 */
  uint8_t participant_token[8];      /* bytes 18 to 25 */
} QuoteWipeOutMessage;

/* any Quote Wipe Out Message at all: every byte one the checker chooses */
static void any_quote_wipe_out_message(QuoteWipeOutMessage *record) {
  record->market_center_originator = arbitrary();
  record->sub_market_center_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = arbitrary(); }
}

/* Quote Wipe Out Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_quote_wipe_out_message(const QuoteWipeOutMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_center_originator;
  wire[at++] = record->sub_market_center_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sip_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->participant_token[i]; }

  return at;
}

/* Quote Wipe Out Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_quote_wipe_out_message(QuoteWipeOutMessage *record, const uint8_t *wire, size_t at) {
  record->market_center_originator = wire[at++];
  record->sub_market_center_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sip_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->participant_token[i] = wire[at++]; }

  return at;
}

/* every field of Quote Wipe Out Message lies on the wire at its own offset */
static void lies_quote_wipe_out_message(const QuoteWipeOutMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_center_originator);
  assert(wire[at + 1] == record->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->participant_token[i]); }
}

/* what was read of Quote Wipe Out Message is what was written, byte for byte */
static void equal_quote_wipe_out_message(const QuoteWipeOutMessage *read, const QuoteWipeOutMessage *written) {
  assert(read->market_center_originator == written->market_center_originator);
  assert(read->sub_market_center_id == written->sub_market_center_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sip_timestamp[i] == written->sip_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp_1[i] == written->timestamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->participant_token[i] == written->participant_token[i]); }
}

/* Quote Wipe Out Message: written and read back, then read and written back */
static void check_quote_wipe_out_message(void) {
  QuoteWipeOutMessage sent;
  QuoteWipeOutMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_quote_wipe_out_message(&sent);
  assert(encode_quote_wipe_out_message(&sent, wire, 0) == 26);
  lies_quote_wipe_out_message(&sent, wire, 0);
  assert(decode_quote_wipe_out_message(&got, wire, 0) == 26);
  equal_quote_wipe_out_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_wipe_out_message(&got, wire, 0) == 26);
  assert(encode_quote_wipe_out_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_finra_adf_market_participant_quotation_message();
  check_cross_sro_trading_action_message();
  check_market_center_trading_action_message();
  check_current_symbol_directory_message();
  check_enhanced_symbol_directory_message();
  check_reg_sho_short_sale_price_test_restricted_indicator_message();
  check_limit_up_limit_down_price_band_message();
  check_market_wide_circuit_breaker_decline_level_message();
  check_market_wide_circuit_breaker_status_message();
  check_auction_collar_message();
  check_start_of_day_message();
  check_end_of_day_message();
  check_market_session_open_message();
  check_market_session_close_message();
  check_end_of_transmissions_message();
  check_quote_wipe_out_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
