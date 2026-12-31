// miax/sapphireoptions/topofmarket/SapphireOptions_TopOfMarket_v2_0_a_Tcp.c
/*
 * Miami International Holdings Top of Market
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
 *   - a length prefix framing what follows
 *   - the dispatch that chooses a message by its type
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

/* ---- Sesm Packet Header: 3 bytes --------------------------------------------- */

/* SesM packet header */
typedef struct {
  uint8_t sesm_packet_length[2];  /* bytes 0 to 1 */
  uint8_t sesm_packet_type;       /* byte 2 */
} SesmPacketHeader;

/* any Sesm Packet Header at all: every byte one the checker chooses */
static void any_sesm_packet_header(SesmPacketHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->sesm_packet_length[i] = arbitrary(); }
  record->sesm_packet_type = arbitrary();
}

/* Sesm Packet Header to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_sesm_packet_header(const SesmPacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->sesm_packet_length[i]; }
  wire[at++] = record->sesm_packet_type;

  return at;
}

/* Sesm Packet Header off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_sesm_packet_header(SesmPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->sesm_packet_length[i] = wire[at++]; }
  record->sesm_packet_type = wire[at++];

  return at;
}

/* every field of Sesm Packet Header lies on the wire at its own offset */
static void lies_sesm_packet_header(const SesmPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->sesm_packet_length[i]); }
  assert(wire[at + 2] == record->sesm_packet_type);
}

/* what was read of Sesm Packet Header is what was written, byte for byte */
static void equal_sesm_packet_header(const SesmPacketHeader *read, const SesmPacketHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->sesm_packet_length[i] == written->sesm_packet_length[i]); }
  assert(read->sesm_packet_type == written->sesm_packet_type);
}

/* Sesm Packet Header: written and read back, then read and written back */
static void check_sesm_packet_header(void) {
  SesmPacketHeader sent;
  SesmPacketHeader got;
  uint8_t wire[3];
  uint8_t again[3];

  any_sesm_packet_header(&sent);
  assert(encode_sesm_packet_header(&sent, wire, 0) == 3);
  lies_sesm_packet_header(&sent, wire, 0);
  assert(decode_sesm_packet_header(&got, wire, 0) == 3);
  equal_sesm_packet_header(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_sesm_packet_header(&got, wire, 0) == 3);
  assert(encode_sesm_packet_header(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- End Of Refresh Notification Message: 1 byte ----------------------------- */

/* Sent by MIAX Sapphire over the ToM Retransmission Interface (SesM Unsequenced Data Packet) when the refresh response is complete. */
typedef struct {
  uint8_t refresh_message_type;  /* byte 0 */
} EndOfRefreshNotificationMessage;

/* any End Of Refresh Notification Message at all: every byte one the checker chooses */
static void any_end_of_refresh_notification_message(EndOfRefreshNotificationMessage *record) {
  record->refresh_message_type = arbitrary();
}

/* End Of Refresh Notification Message to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_end_of_refresh_notification_message(const EndOfRefreshNotificationMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->refresh_message_type;

  return at;
}

/* End Of Refresh Notification Message off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_end_of_refresh_notification_message(EndOfRefreshNotificationMessage *record, const uint8_t *wire, size_t at) {
  record->refresh_message_type = wire[at++];

  return at;
}

/* every field of End Of Refresh Notification Message lies on the wire at its own offset */
static void lies_end_of_refresh_notification_message(const EndOfRefreshNotificationMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->refresh_message_type);
}

/* what was read of End Of Refresh Notification Message is what was written, byte for byte */
static void equal_end_of_refresh_notification_message(const EndOfRefreshNotificationMessage *read, const EndOfRefreshNotificationMessage *written) {
  assert(read->refresh_message_type == written->refresh_message_type);
}

/* End Of Refresh Notification Message: written and read back, then read and written back */
static void check_end_of_refresh_notification_message(void) {
  EndOfRefreshNotificationMessage sent;
  EndOfRefreshNotificationMessage got;
  uint8_t wire[1];
  uint8_t again[1];

  any_end_of_refresh_notification_message(&sent);
  assert(encode_end_of_refresh_notification_message(&sent, wire, 0) == 1);
  lies_end_of_refresh_notification_message(&sent, wire, 0);
  assert(decode_end_of_refresh_notification_message(&got, wire, 0) == 1);
  equal_end_of_refresh_notification_message(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_end_of_refresh_notification_message(&got, wire, 0) == 1);
  assert(encode_end_of_refresh_notification_message(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Time Message: 4 bytes -------------------------------------------- */

/* This is the message format that will be used to disseminate the "seconds" part of the timestamp that is applicable to all messages that are sent in the current second. */
typedef struct {
  uint8_t seconds[4];  /* bytes 0 to 3 */
} SystemTimeMessage;

/* any System Time Message at all: every byte one the checker chooses */
static void any_system_time_message(SystemTimeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = arbitrary(); }
}

/* System Time Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_system_time_message(const SystemTimeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seconds[i]; }

  return at;
}

/* System Time Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_system_time_message(SystemTimeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = wire[at++]; }

  return at;
}

/* every field of System Time Message lies on the wire at its own offset */
static void lies_system_time_message(const SystemTimeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seconds[i]); }
}

/* what was read of System Time Message is what was written, byte for byte */
static void equal_system_time_message(const SystemTimeMessage *read, const SystemTimeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seconds[i] == written->seconds[i]); }
}

/* System Time Message: written and read back, then read and written back */
static void check_system_time_message(void) {
  SystemTimeMessage sent;
  SystemTimeMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_system_time_message(&sent);
  assert(encode_system_time_message(&sent, wire, 0) == 4);
  lies_system_time_message(&sent, wire, 0);
  assert(decode_system_time_message(&got, wire, 0) == 4);
  equal_system_time_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_system_time_message(&got, wire, 0) == 4);
  assert(encode_system_time_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Series Update Message: 72 bytes ----------------------------------------- */

/* This is the message format that will be used to disseminate all Option series traded on Sapphire for the current session. The product ID sent in this message is what will be disseminated in Top of Market BBO and Last Sale messages. */
typedef struct {
  uint8_t nanoseconds[4];                            /* bytes 0 to 3 */
  uint8_t product_id[4];                             /* bytes 4 to 7 */
  uint8_t underlying_symbol[11];                     /* bytes 8 to 18 */
  uint8_t security_symbol[6];                        /* bytes 19 to 24 */
  uint8_t expiration_date[8];                        /* bytes 25 to 32 */
  uint8_t strike_price[4];                           /* bytes 33 to 36 */
  uint8_t call_or_put;                               /* byte 37 */
  uint8_t opening_time[8];                           /* bytes 38 to 45 */
  uint8_t closing_time[8];                           /* bytes 46 to 53 */
  uint8_t restricted_option;                         /* byte 54 */
  uint8_t long_term_option;                          /* byte 55 */
  uint8_t active_on_sapphire;                        /* byte 56 */
  uint8_t sapphire_bbo_posting_increment_indicator;  /* byte 57 */
  uint8_t liquidity_acceptance_increment_indicator;  /* byte 58 */
  uint8_t opening_underlying_market_code;            /* byte 59 */
  uint8_t reserved_12[12];                           /* bytes 60 to 71 */
} SeriesUpdateMessage;

/* any Series Update Message at all: every byte one the checker chooses */
static void any_series_update_message(SeriesUpdateMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->underlying_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->security_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->expiration_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  record->call_or_put = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->opening_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->closing_time[i] = arbitrary(); }
  record->restricted_option = arbitrary();
  record->long_term_option = arbitrary();
  record->active_on_sapphire = arbitrary();
  record->sapphire_bbo_posting_increment_indicator = arbitrary();
  record->liquidity_acceptance_increment_indicator = arbitrary();
  record->opening_underlying_market_code = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = arbitrary(); }
}

/* Series Update Message to the wire: 72 bytes from at, returning where the next byte goes */
static size_t encode_series_update_message(const SeriesUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->underlying_symbol[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->security_symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expiration_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  wire[at++] = record->call_or_put;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->opening_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->closing_time[i]; }
  wire[at++] = record->restricted_option;
  wire[at++] = record->long_term_option;
  wire[at++] = record->active_on_sapphire;
  wire[at++] = record->sapphire_bbo_posting_increment_indicator;
  wire[at++] = record->liquidity_acceptance_increment_indicator;
  wire[at++] = record->opening_underlying_market_code;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->reserved_12[i]; }

  return at;
}

/* Series Update Message off the wire: 72 bytes from at, returning where the next byte lies */
static size_t decode_series_update_message(SeriesUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->underlying_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->security_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->expiration_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  record->call_or_put = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->opening_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->closing_time[i] = wire[at++]; }
  record->restricted_option = wire[at++];
  record->long_term_option = wire[at++];
  record->active_on_sapphire = wire[at++];
  record->sapphire_bbo_posting_increment_indicator = wire[at++];
  record->liquidity_acceptance_increment_indicator = wire[at++];
  record->opening_underlying_market_code = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = wire[at++]; }

  return at;
}

/* every field of Series Update Message lies on the wire at its own offset */
static void lies_series_update_message(const SeriesUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 8 + i] == record->underlying_symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 19 + i] == record->security_symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 25 + i] == record->expiration_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->strike_price[i]); }
  assert(wire[at + 37] == record->call_or_put);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->opening_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->closing_time[i]); }
  assert(wire[at + 54] == record->restricted_option);
  assert(wire[at + 55] == record->long_term_option);
  assert(wire[at + 56] == record->active_on_sapphire);
  assert(wire[at + 57] == record->sapphire_bbo_posting_increment_indicator);
  assert(wire[at + 58] == record->liquidity_acceptance_increment_indicator);
  assert(wire[at + 59] == record->opening_underlying_market_code);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 60 + i] == record->reserved_12[i]); }
}

/* what was read of Series Update Message is what was written, byte for byte */
static void equal_series_update_message(const SeriesUpdateMessage *read, const SeriesUpdateMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->underlying_symbol[i] == written->underlying_symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->security_symbol[i] == written->security_symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->expiration_date[i] == written->expiration_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  assert(read->call_or_put == written->call_or_put);
  for (size_t i = 0; i < 8; i++) { assert(read->opening_time[i] == written->opening_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->closing_time[i] == written->closing_time[i]); }
  assert(read->restricted_option == written->restricted_option);
  assert(read->long_term_option == written->long_term_option);
  assert(read->active_on_sapphire == written->active_on_sapphire);
  assert(read->sapphire_bbo_posting_increment_indicator == written->sapphire_bbo_posting_increment_indicator);
  assert(read->liquidity_acceptance_increment_indicator == written->liquidity_acceptance_increment_indicator);
  assert(read->opening_underlying_market_code == written->opening_underlying_market_code);
  for (size_t i = 0; i < 12; i++) { assert(read->reserved_12[i] == written->reserved_12[i]); }
}

/* Series Update Message: written and read back, then read and written back */
static void check_series_update_message(void) {
  SeriesUpdateMessage sent;
  SeriesUpdateMessage got;
  uint8_t wire[72];
  uint8_t again[72];

  any_series_update_message(&sent);
  assert(encode_series_update_message(&sent, wire, 0) == 72);
  lies_series_update_message(&sent, wire, 0);
  assert(decode_series_update_message(&got, wire, 0) == 72);
  equal_series_update_message(&got, &sent);

  for (size_t i = 0; i < 72; i++) { wire[i] = arbitrary(); }
  assert(decode_series_update_message(&got, wire, 0) == 72);
  assert(encode_series_update_message(&got, again, 0) == 72);
  for (size_t i = 0; i < 72; i++) { assert(again[i] == wire[i]); }
}

/* ---- System State Message: 17 bytes ------------------------------------------ */

/* This message format is used to notify the firms of the state changes of the system. This is a notification that applies to each Underlying group. Firms can use notifications as triggers in their system to ensure electronic synchronization of systems. */
typedef struct {
  uint8_t nanoseconds[4];   /* bytes 0 to 3 */
  uint8_t to_m_version[8];  /* bytes 4 to 11 */
  uint8_t session_id[4];    /* bytes 12 to 15 */
  uint8_t system_status;    /* byte 16 */
} SystemStateMessage;

/* any System State Message at all: every byte one the checker chooses */
static void any_system_state_message(SystemStateMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->to_m_version[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->session_id[i] = arbitrary(); }
  record->system_status = arbitrary();
}

/* System State Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_system_state_message(const SystemStateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->to_m_version[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->session_id[i]; }
  wire[at++] = record->system_status;

  return at;
}

/* System State Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_system_state_message(SystemStateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->to_m_version[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->session_id[i] = wire[at++]; }
  record->system_status = wire[at++];

  return at;
}

/* every field of System State Message lies on the wire at its own offset */
static void lies_system_state_message(const SystemStateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->to_m_version[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->session_id[i]); }
  assert(wire[at + 16] == record->system_status);
}

/* what was read of System State Message is what was written, byte for byte */
static void equal_system_state_message(const SystemStateMessage *read, const SystemStateMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->to_m_version[i] == written->to_m_version[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->session_id[i] == written->session_id[i]); }
  assert(read->system_status == written->system_status);
}

/* System State Message: written and read back, then read and written back */
static void check_system_state_message(void) {
  SystemStateMessage sent;
  SystemStateMessage got;
  uint8_t wire[17];
  uint8_t again[17];

  any_system_state_message(&sent);
  assert(encode_system_state_message(&sent, wire, 0) == 17);
  lies_system_state_message(&sent, wire, 0);
  assert(decode_system_state_message(&got, wire, 0) == 17);
  equal_system_state_message(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_system_state_message(&got, wire, 0) == 17);
  assert(encode_system_state_message(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- Simple Top Of Market Best Bid Or Offer Compact Format Bid Message: 15 bytes ---- */

/* This is the message format that will be used to disseminate each side of the Sapphire Top of Market for options with low premiums and small aggregate Sapphire Best Bid or Offer (SBBO) size. "B" = Top of Market on Bid side. */
typedef struct {
  uint8_t nanoseconds[4];                           /* bytes 0 to 3 */
  uint8_t product_id[4];                            /* bytes 4 to 7 */
  uint8_t s_b_b_o_price_short[2];                   /* bytes 8 to 9 */
  uint8_t s_b_b_o_size_short[2];                    /* bytes 10 to 11 */
  uint8_t s_b_b_o_priority_customer_size_short[2];  /* bytes 12 to 13 */
  uint8_t sbbo_condition;                           /* byte 14 */
} SimpleTopOfMarketBestBidOrOfferCompactFormatBidMessage;

/* any Simple Top Of Market Best Bid Or Offer Compact Format Bid Message at all: every byte one the checker chooses */
static void any_simple_top_of_market_best_bid_or_offer_compact_format_bid_message(SimpleTopOfMarketBestBidOrOfferCompactFormatBidMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_priority_customer_size_short[i] = arbitrary(); }
  record->sbbo_condition = arbitrary();
}

/* Simple Top Of Market Best Bid Or Offer Compact Format Bid Message to the wire: 15 bytes from at, returning where the next byte goes */
static size_t encode_simple_top_of_market_best_bid_or_offer_compact_format_bid_message(const SimpleTopOfMarketBestBidOrOfferCompactFormatBidMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->s_b_b_o_price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->s_b_b_o_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->s_b_b_o_priority_customer_size_short[i]; }
  wire[at++] = record->sbbo_condition;

  return at;
}

/* Simple Top Of Market Best Bid Or Offer Compact Format Bid Message off the wire: 15 bytes from at, returning where the next byte lies */
static size_t decode_simple_top_of_market_best_bid_or_offer_compact_format_bid_message(SimpleTopOfMarketBestBidOrOfferCompactFormatBidMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_priority_customer_size_short[i] = wire[at++]; }
  record->sbbo_condition = wire[at++];

  return at;
}

/* every field of Simple Top Of Market Best Bid Or Offer Compact Format Bid Message lies on the wire at its own offset */
static void lies_simple_top_of_market_best_bid_or_offer_compact_format_bid_message(const SimpleTopOfMarketBestBidOrOfferCompactFormatBidMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->s_b_b_o_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->s_b_b_o_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->s_b_b_o_priority_customer_size_short[i]); }
  assert(wire[at + 14] == record->sbbo_condition);
}

/* what was read of Simple Top Of Market Best Bid Or Offer Compact Format Bid Message is what was written, byte for byte */
static void equal_simple_top_of_market_best_bid_or_offer_compact_format_bid_message(const SimpleTopOfMarketBestBidOrOfferCompactFormatBidMessage *read, const SimpleTopOfMarketBestBidOrOfferCompactFormatBidMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->s_b_b_o_price_short[i] == written->s_b_b_o_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->s_b_b_o_size_short[i] == written->s_b_b_o_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->s_b_b_o_priority_customer_size_short[i] == written->s_b_b_o_priority_customer_size_short[i]); }
  assert(read->sbbo_condition == written->sbbo_condition);
}

/* Simple Top Of Market Best Bid Or Offer Compact Format Bid Message: written and read back, then read and written back */
static void check_simple_top_of_market_best_bid_or_offer_compact_format_bid_message(void) {
  SimpleTopOfMarketBestBidOrOfferCompactFormatBidMessage sent;
  SimpleTopOfMarketBestBidOrOfferCompactFormatBidMessage got;
  uint8_t wire[15];
  uint8_t again[15];

  any_simple_top_of_market_best_bid_or_offer_compact_format_bid_message(&sent);
  assert(encode_simple_top_of_market_best_bid_or_offer_compact_format_bid_message(&sent, wire, 0) == 15);
  lies_simple_top_of_market_best_bid_or_offer_compact_format_bid_message(&sent, wire, 0);
  assert(decode_simple_top_of_market_best_bid_or_offer_compact_format_bid_message(&got, wire, 0) == 15);
  equal_simple_top_of_market_best_bid_or_offer_compact_format_bid_message(&got, &sent);

  for (size_t i = 0; i < 15; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_top_of_market_best_bid_or_offer_compact_format_bid_message(&got, wire, 0) == 15);
  assert(encode_simple_top_of_market_best_bid_or_offer_compact_format_bid_message(&got, again, 0) == 15);
  for (size_t i = 0; i < 15; i++) { assert(again[i] == wire[i]); }
}

/* ---- Simple Top Of Market Best Bid Or Offer Compact Format Bid Priority Customer Message: 15 bytes ---- */

/* Simple Top of Market on Bid side with Priority Customer establishing new aggressive price. */
typedef struct {
  uint8_t nanoseconds[4];                           /* bytes 0 to 3 */
  uint8_t product_id[4];                            /* bytes 4 to 7 */
  uint8_t s_b_b_o_price_short[2];                   /* bytes 8 to 9 */
  uint8_t s_b_b_o_size_short[2];                    /* bytes 10 to 11 */
  uint8_t s_b_b_o_priority_customer_size_short[2];  /* bytes 12 to 13 */
  uint8_t sbbo_condition;                           /* byte 14 */
} SimpleTopOfMarketBestBidOrOfferCompactFormatBidPriorityCu_d9qcyn;

/* any Simple Top Of Market Best Bid Or Offer Compact Format Bid Priority Customer Message at all: every byte one the checker chooses */
static void any_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn(SimpleTopOfMarketBestBidOrOfferCompactFormatBidPriorityCu_d9qcyn *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_priority_customer_size_short[i] = arbitrary(); }
  record->sbbo_condition = arbitrary();
}

/* Simple Top Of Market Best Bid Or Offer Compact Format Bid Priority Customer Message to the wire: 15 bytes from at, returning where the next byte goes */
static size_t encode_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn(const SimpleTopOfMarketBestBidOrOfferCompactFormatBidPriorityCu_d9qcyn *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->s_b_b_o_price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->s_b_b_o_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->s_b_b_o_priority_customer_size_short[i]; }
  wire[at++] = record->sbbo_condition;

  return at;
}

/* Simple Top Of Market Best Bid Or Offer Compact Format Bid Priority Customer Message off the wire: 15 bytes from at, returning where the next byte lies */
static size_t decode_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn(SimpleTopOfMarketBestBidOrOfferCompactFormatBidPriorityCu_d9qcyn *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_priority_customer_size_short[i] = wire[at++]; }
  record->sbbo_condition = wire[at++];

  return at;
}

/* every field of Simple Top Of Market Best Bid Or Offer Compact Format Bid Priority Customer Message lies on the wire at its own offset */
static void lies_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn(const SimpleTopOfMarketBestBidOrOfferCompactFormatBidPriorityCu_d9qcyn *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->s_b_b_o_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->s_b_b_o_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->s_b_b_o_priority_customer_size_short[i]); }
  assert(wire[at + 14] == record->sbbo_condition);
}

/* what was read of Simple Top Of Market Best Bid Or Offer Compact Format Bid Priority Customer Message is what was written, byte for byte */
static void equal_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn(const SimpleTopOfMarketBestBidOrOfferCompactFormatBidPriorityCu_d9qcyn *read, const SimpleTopOfMarketBestBidOrOfferCompactFormatBidPriorityCu_d9qcyn *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->s_b_b_o_price_short[i] == written->s_b_b_o_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->s_b_b_o_size_short[i] == written->s_b_b_o_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->s_b_b_o_priority_customer_size_short[i] == written->s_b_b_o_priority_customer_size_short[i]); }
  assert(read->sbbo_condition == written->sbbo_condition);
}

/* Simple Top Of Market Best Bid Or Offer Compact Format Bid Priority Customer Message: written and read back, then read and written back */
static void check_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn(void) {
  SimpleTopOfMarketBestBidOrOfferCompactFormatBidPriorityCu_d9qcyn sent;
  SimpleTopOfMarketBestBidOrOfferCompactFormatBidPriorityCu_d9qcyn got;
  uint8_t wire[15];
  uint8_t again[15];

  any_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn(&sent);
  assert(encode_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn(&sent, wire, 0) == 15);
  lies_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn(&sent, wire, 0);
  assert(decode_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn(&got, wire, 0) == 15);
  equal_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn(&got, &sent);

  for (size_t i = 0; i < 15; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn(&got, wire, 0) == 15);
  assert(encode_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn(&got, again, 0) == 15);
  for (size_t i = 0; i < 15; i++) { assert(again[i] == wire[i]); }
}

/* ---- Simple Top Of Market Best Bid Or Offer Compact Format Offer Message: 15 bytes ---- */

/* This is the message format that will be used to disseminate each side of the Sapphire Top of Market for options with low premiums and small aggregate Sapphire Best Bid or Offer (SBBO) size. "O" = Top of Market on Offer side. */
typedef struct {
  uint8_t nanoseconds[4];                           /* bytes 0 to 3 */
  uint8_t product_id[4];                            /* bytes 4 to 7 */
  uint8_t s_b_b_o_price_short[2];                   /* bytes 8 to 9 */
  uint8_t s_b_b_o_size_short[2];                    /* bytes 10 to 11 */
  uint8_t s_b_b_o_priority_customer_size_short[2];  /* bytes 12 to 13 */
  uint8_t sbbo_condition;                           /* byte 14 */
} SimpleTopOfMarketBestBidOrOfferCompactFormatOfferMessage;

/* any Simple Top Of Market Best Bid Or Offer Compact Format Offer Message at all: every byte one the checker chooses */
static void any_simple_top_of_market_best_bid_or_offer_compact_format_offer_message(SimpleTopOfMarketBestBidOrOfferCompactFormatOfferMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_priority_customer_size_short[i] = arbitrary(); }
  record->sbbo_condition = arbitrary();
}

/* Simple Top Of Market Best Bid Or Offer Compact Format Offer Message to the wire: 15 bytes from at, returning where the next byte goes */
static size_t encode_simple_top_of_market_best_bid_or_offer_compact_format_offer_message(const SimpleTopOfMarketBestBidOrOfferCompactFormatOfferMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->s_b_b_o_price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->s_b_b_o_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->s_b_b_o_priority_customer_size_short[i]; }
  wire[at++] = record->sbbo_condition;

  return at;
}

/* Simple Top Of Market Best Bid Or Offer Compact Format Offer Message off the wire: 15 bytes from at, returning where the next byte lies */
static size_t decode_simple_top_of_market_best_bid_or_offer_compact_format_offer_message(SimpleTopOfMarketBestBidOrOfferCompactFormatOfferMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_priority_customer_size_short[i] = wire[at++]; }
  record->sbbo_condition = wire[at++];

  return at;
}

/* every field of Simple Top Of Market Best Bid Or Offer Compact Format Offer Message lies on the wire at its own offset */
static void lies_simple_top_of_market_best_bid_or_offer_compact_format_offer_message(const SimpleTopOfMarketBestBidOrOfferCompactFormatOfferMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->s_b_b_o_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->s_b_b_o_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->s_b_b_o_priority_customer_size_short[i]); }
  assert(wire[at + 14] == record->sbbo_condition);
}

/* what was read of Simple Top Of Market Best Bid Or Offer Compact Format Offer Message is what was written, byte for byte */
static void equal_simple_top_of_market_best_bid_or_offer_compact_format_offer_message(const SimpleTopOfMarketBestBidOrOfferCompactFormatOfferMessage *read, const SimpleTopOfMarketBestBidOrOfferCompactFormatOfferMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->s_b_b_o_price_short[i] == written->s_b_b_o_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->s_b_b_o_size_short[i] == written->s_b_b_o_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->s_b_b_o_priority_customer_size_short[i] == written->s_b_b_o_priority_customer_size_short[i]); }
  assert(read->sbbo_condition == written->sbbo_condition);
}

/* Simple Top Of Market Best Bid Or Offer Compact Format Offer Message: written and read back, then read and written back */
static void check_simple_top_of_market_best_bid_or_offer_compact_format_offer_message(void) {
  SimpleTopOfMarketBestBidOrOfferCompactFormatOfferMessage sent;
  SimpleTopOfMarketBestBidOrOfferCompactFormatOfferMessage got;
  uint8_t wire[15];
  uint8_t again[15];

  any_simple_top_of_market_best_bid_or_offer_compact_format_offer_message(&sent);
  assert(encode_simple_top_of_market_best_bid_or_offer_compact_format_offer_message(&sent, wire, 0) == 15);
  lies_simple_top_of_market_best_bid_or_offer_compact_format_offer_message(&sent, wire, 0);
  assert(decode_simple_top_of_market_best_bid_or_offer_compact_format_offer_message(&got, wire, 0) == 15);
  equal_simple_top_of_market_best_bid_or_offer_compact_format_offer_message(&got, &sent);

  for (size_t i = 0; i < 15; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_top_of_market_best_bid_or_offer_compact_format_offer_message(&got, wire, 0) == 15);
  assert(encode_simple_top_of_market_best_bid_or_offer_compact_format_offer_message(&got, again, 0) == 15);
  for (size_t i = 0; i < 15; i++) { assert(again[i] == wire[i]); }
}

/* ---- Simple Top Of Market Best Bid Or Offer Compact Format Offer Priority Customer Message: 15 bytes ---- */

/* Simple Top of Market on Offer side with Priority Customer establishing new aggressive price. */
typedef struct {
  uint8_t nanoseconds[4];                           /* bytes 0 to 3 */
  uint8_t product_id[4];                            /* bytes 4 to 7 */
  uint8_t s_b_b_o_price_short[2];                   /* bytes 8 to 9 */
  uint8_t s_b_b_o_size_short[2];                    /* bytes 10 to 11 */
  uint8_t s_b_b_o_priority_customer_size_short[2];  /* bytes 12 to 13 */
  uint8_t sbbo_condition;                           /* byte 14 */
} SimpleTopOfMarketBestBidOrOfferCompactFormatOfferPriority_y8656s;

/* any Simple Top Of Market Best Bid Or Offer Compact Format Offer Priority Customer Message at all: every byte one the checker chooses */
static void any_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s(SimpleTopOfMarketBestBidOrOfferCompactFormatOfferPriority_y8656s *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_priority_customer_size_short[i] = arbitrary(); }
  record->sbbo_condition = arbitrary();
}

/* Simple Top Of Market Best Bid Or Offer Compact Format Offer Priority Customer Message to the wire: 15 bytes from at, returning where the next byte goes */
static size_t encode_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s(const SimpleTopOfMarketBestBidOrOfferCompactFormatOfferPriority_y8656s *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->s_b_b_o_price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->s_b_b_o_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->s_b_b_o_priority_customer_size_short[i]; }
  wire[at++] = record->sbbo_condition;

  return at;
}

/* Simple Top Of Market Best Bid Or Offer Compact Format Offer Priority Customer Message off the wire: 15 bytes from at, returning where the next byte lies */
static size_t decode_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s(SimpleTopOfMarketBestBidOrOfferCompactFormatOfferPriority_y8656s *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->s_b_b_o_priority_customer_size_short[i] = wire[at++]; }
  record->sbbo_condition = wire[at++];

  return at;
}

/* every field of Simple Top Of Market Best Bid Or Offer Compact Format Offer Priority Customer Message lies on the wire at its own offset */
static void lies_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s(const SimpleTopOfMarketBestBidOrOfferCompactFormatOfferPriority_y8656s *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->s_b_b_o_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->s_b_b_o_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->s_b_b_o_priority_customer_size_short[i]); }
  assert(wire[at + 14] == record->sbbo_condition);
}

/* what was read of Simple Top Of Market Best Bid Or Offer Compact Format Offer Priority Customer Message is what was written, byte for byte */
static void equal_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s(const SimpleTopOfMarketBestBidOrOfferCompactFormatOfferPriority_y8656s *read, const SimpleTopOfMarketBestBidOrOfferCompactFormatOfferPriority_y8656s *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->s_b_b_o_price_short[i] == written->s_b_b_o_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->s_b_b_o_size_short[i] == written->s_b_b_o_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->s_b_b_o_priority_customer_size_short[i] == written->s_b_b_o_priority_customer_size_short[i]); }
  assert(read->sbbo_condition == written->sbbo_condition);
}

/* Simple Top Of Market Best Bid Or Offer Compact Format Offer Priority Customer Message: written and read back, then read and written back */
static void check_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s(void) {
  SimpleTopOfMarketBestBidOrOfferCompactFormatOfferPriority_y8656s sent;
  SimpleTopOfMarketBestBidOrOfferCompactFormatOfferPriority_y8656s got;
  uint8_t wire[15];
  uint8_t again[15];

  any_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s(&sent);
  assert(encode_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s(&sent, wire, 0) == 15);
  lies_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s(&sent, wire, 0);
  assert(decode_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s(&got, wire, 0) == 15);
  equal_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s(&got, &sent);

  for (size_t i = 0; i < 15; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s(&got, wire, 0) == 15);
  assert(encode_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s(&got, again, 0) == 15);
  for (size_t i = 0; i < 15; i++) { assert(again[i] == wire[i]); }
}

/* ---- Simple Top Of Market Best Bid Or Offer Wide Format Bid Message: 21 bytes ---- */

/* This is the message format that will be used to disseminate Sapphire Top of Market for options with high premiums or large aggregate Sapphire Best Bid or Offer (SBBO) size. "W" = Simple Top of Market on Bid side. */
typedef struct {
  uint8_t nanoseconds[4];                          /* bytes 0 to 3 */
  uint8_t product_id[4];                           /* bytes 4 to 7 */
  uint8_t s_b_b_o_price_long[4];                   /* bytes 8 to 11 */
  uint8_t s_b_b_o_size_long[4];                    /* bytes 12 to 15 */
  uint8_t s_b_b_o_priority_customer_size_long[4];  /* bytes 16 to 19 */
  uint8_t sbbo_condition;                          /* byte 20 */
} SimpleTopOfMarketBestBidOrOfferWideFormatBidMessage;

/* any Simple Top Of Market Best Bid Or Offer Wide Format Bid Message at all: every byte one the checker chooses */
static void any_simple_top_of_market_best_bid_or_offer_wide_format_bid_message(SimpleTopOfMarketBestBidOrOfferWideFormatBidMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_priority_customer_size_long[i] = arbitrary(); }
  record->sbbo_condition = arbitrary();
}

/* Simple Top Of Market Best Bid Or Offer Wide Format Bid Message to the wire: 21 bytes from at, returning where the next byte goes */
static size_t encode_simple_top_of_market_best_bid_or_offer_wide_format_bid_message(const SimpleTopOfMarketBestBidOrOfferWideFormatBidMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->s_b_b_o_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->s_b_b_o_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->s_b_b_o_priority_customer_size_long[i]; }
  wire[at++] = record->sbbo_condition;

  return at;
}

/* Simple Top Of Market Best Bid Or Offer Wide Format Bid Message off the wire: 21 bytes from at, returning where the next byte lies */
static size_t decode_simple_top_of_market_best_bid_or_offer_wide_format_bid_message(SimpleTopOfMarketBestBidOrOfferWideFormatBidMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_priority_customer_size_long[i] = wire[at++]; }
  record->sbbo_condition = wire[at++];

  return at;
}

/* every field of Simple Top Of Market Best Bid Or Offer Wide Format Bid Message lies on the wire at its own offset */
static void lies_simple_top_of_market_best_bid_or_offer_wide_format_bid_message(const SimpleTopOfMarketBestBidOrOfferWideFormatBidMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->s_b_b_o_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->s_b_b_o_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->s_b_b_o_priority_customer_size_long[i]); }
  assert(wire[at + 20] == record->sbbo_condition);
}

/* what was read of Simple Top Of Market Best Bid Or Offer Wide Format Bid Message is what was written, byte for byte */
static void equal_simple_top_of_market_best_bid_or_offer_wide_format_bid_message(const SimpleTopOfMarketBestBidOrOfferWideFormatBidMessage *read, const SimpleTopOfMarketBestBidOrOfferWideFormatBidMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->s_b_b_o_price_long[i] == written->s_b_b_o_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->s_b_b_o_size_long[i] == written->s_b_b_o_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->s_b_b_o_priority_customer_size_long[i] == written->s_b_b_o_priority_customer_size_long[i]); }
  assert(read->sbbo_condition == written->sbbo_condition);
}

/* Simple Top Of Market Best Bid Or Offer Wide Format Bid Message: written and read back, then read and written back */
static void check_simple_top_of_market_best_bid_or_offer_wide_format_bid_message(void) {
  SimpleTopOfMarketBestBidOrOfferWideFormatBidMessage sent;
  SimpleTopOfMarketBestBidOrOfferWideFormatBidMessage got;
  uint8_t wire[21];
  uint8_t again[21];

  any_simple_top_of_market_best_bid_or_offer_wide_format_bid_message(&sent);
  assert(encode_simple_top_of_market_best_bid_or_offer_wide_format_bid_message(&sent, wire, 0) == 21);
  lies_simple_top_of_market_best_bid_or_offer_wide_format_bid_message(&sent, wire, 0);
  assert(decode_simple_top_of_market_best_bid_or_offer_wide_format_bid_message(&got, wire, 0) == 21);
  equal_simple_top_of_market_best_bid_or_offer_wide_format_bid_message(&got, &sent);

  for (size_t i = 0; i < 21; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_top_of_market_best_bid_or_offer_wide_format_bid_message(&got, wire, 0) == 21);
  assert(encode_simple_top_of_market_best_bid_or_offer_wide_format_bid_message(&got, again, 0) == 21);
  for (size_t i = 0; i < 21; i++) { assert(again[i] == wire[i]); }
}

/* ---- Simple Top Of Market Best Bid Or Offer Wide Format Bid Priority Customer Message: 21 bytes ---- */

/* Simple Top of Market on Bid side with Priority Customer establishing new aggressive price. */
typedef struct {
  uint8_t nanoseconds[4];                          /* bytes 0 to 3 */
  uint8_t product_id[4];                           /* bytes 4 to 7 */
  uint8_t s_b_b_o_price_long[4];                   /* bytes 8 to 11 */
  uint8_t s_b_b_o_size_long[4];                    /* bytes 12 to 15 */
  uint8_t s_b_b_o_priority_customer_size_long[4];  /* bytes 16 to 19 */
  uint8_t sbbo_condition;                          /* byte 20 */
} SimpleTopOfMarketBestBidOrOfferWideFormatBidPriorityCusto_halmqr;

/* any Simple Top Of Market Best Bid Or Offer Wide Format Bid Priority Customer Message at all: every byte one the checker chooses */
static void any_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr(SimpleTopOfMarketBestBidOrOfferWideFormatBidPriorityCusto_halmqr *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_priority_customer_size_long[i] = arbitrary(); }
  record->sbbo_condition = arbitrary();
}

/* Simple Top Of Market Best Bid Or Offer Wide Format Bid Priority Customer Message to the wire: 21 bytes from at, returning where the next byte goes */
static size_t encode_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr(const SimpleTopOfMarketBestBidOrOfferWideFormatBidPriorityCusto_halmqr *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->s_b_b_o_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->s_b_b_o_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->s_b_b_o_priority_customer_size_long[i]; }
  wire[at++] = record->sbbo_condition;

  return at;
}

/* Simple Top Of Market Best Bid Or Offer Wide Format Bid Priority Customer Message off the wire: 21 bytes from at, returning where the next byte lies */
static size_t decode_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr(SimpleTopOfMarketBestBidOrOfferWideFormatBidPriorityCusto_halmqr *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_priority_customer_size_long[i] = wire[at++]; }
  record->sbbo_condition = wire[at++];

  return at;
}

/* every field of Simple Top Of Market Best Bid Or Offer Wide Format Bid Priority Customer Message lies on the wire at its own offset */
static void lies_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr(const SimpleTopOfMarketBestBidOrOfferWideFormatBidPriorityCusto_halmqr *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->s_b_b_o_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->s_b_b_o_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->s_b_b_o_priority_customer_size_long[i]); }
  assert(wire[at + 20] == record->sbbo_condition);
}

/* what was read of Simple Top Of Market Best Bid Or Offer Wide Format Bid Priority Customer Message is what was written, byte for byte */
static void equal_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr(const SimpleTopOfMarketBestBidOrOfferWideFormatBidPriorityCusto_halmqr *read, const SimpleTopOfMarketBestBidOrOfferWideFormatBidPriorityCusto_halmqr *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->s_b_b_o_price_long[i] == written->s_b_b_o_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->s_b_b_o_size_long[i] == written->s_b_b_o_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->s_b_b_o_priority_customer_size_long[i] == written->s_b_b_o_priority_customer_size_long[i]); }
  assert(read->sbbo_condition == written->sbbo_condition);
}

/* Simple Top Of Market Best Bid Or Offer Wide Format Bid Priority Customer Message: written and read back, then read and written back */
static void check_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr(void) {
  SimpleTopOfMarketBestBidOrOfferWideFormatBidPriorityCusto_halmqr sent;
  SimpleTopOfMarketBestBidOrOfferWideFormatBidPriorityCusto_halmqr got;
  uint8_t wire[21];
  uint8_t again[21];

  any_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr(&sent);
  assert(encode_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr(&sent, wire, 0) == 21);
  lies_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr(&sent, wire, 0);
  assert(decode_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr(&got, wire, 0) == 21);
  equal_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr(&got, &sent);

  for (size_t i = 0; i < 21; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr(&got, wire, 0) == 21);
  assert(encode_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr(&got, again, 0) == 21);
  for (size_t i = 0; i < 21; i++) { assert(again[i] == wire[i]); }
}

/* ---- Simple Top Of Market Best Bid Or Offer Wide Format Offer Message: 21 bytes ---- */

/* This is the message format that will be used to disseminate Sapphire Top of Market for options with high premiums or large aggregate Sapphire Best Bid or Offer (SBBO) size. "A" = Simple Top of Market on Offer side. */
typedef struct {
  uint8_t nanoseconds[4];                          /* bytes 0 to 3 */
  uint8_t product_id[4];                           /* bytes 4 to 7 */
  uint8_t s_b_b_o_price_long[4];                   /* bytes 8 to 11 */
  uint8_t s_b_b_o_size_long[4];                    /* bytes 12 to 15 */
  uint8_t s_b_b_o_priority_customer_size_long[4];  /* bytes 16 to 19 */
  uint8_t sbbo_condition;                          /* byte 20 */
} SimpleTopOfMarketBestBidOrOfferWideFormatOfferMessage;

/* any Simple Top Of Market Best Bid Or Offer Wide Format Offer Message at all: every byte one the checker chooses */
static void any_simple_top_of_market_best_bid_or_offer_wide_format_offer_message(SimpleTopOfMarketBestBidOrOfferWideFormatOfferMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_priority_customer_size_long[i] = arbitrary(); }
  record->sbbo_condition = arbitrary();
}

/* Simple Top Of Market Best Bid Or Offer Wide Format Offer Message to the wire: 21 bytes from at, returning where the next byte goes */
static size_t encode_simple_top_of_market_best_bid_or_offer_wide_format_offer_message(const SimpleTopOfMarketBestBidOrOfferWideFormatOfferMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->s_b_b_o_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->s_b_b_o_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->s_b_b_o_priority_customer_size_long[i]; }
  wire[at++] = record->sbbo_condition;

  return at;
}

/* Simple Top Of Market Best Bid Or Offer Wide Format Offer Message off the wire: 21 bytes from at, returning where the next byte lies */
static size_t decode_simple_top_of_market_best_bid_or_offer_wide_format_offer_message(SimpleTopOfMarketBestBidOrOfferWideFormatOfferMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_priority_customer_size_long[i] = wire[at++]; }
  record->sbbo_condition = wire[at++];

  return at;
}

/* every field of Simple Top Of Market Best Bid Or Offer Wide Format Offer Message lies on the wire at its own offset */
static void lies_simple_top_of_market_best_bid_or_offer_wide_format_offer_message(const SimpleTopOfMarketBestBidOrOfferWideFormatOfferMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->s_b_b_o_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->s_b_b_o_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->s_b_b_o_priority_customer_size_long[i]); }
  assert(wire[at + 20] == record->sbbo_condition);
}

/* what was read of Simple Top Of Market Best Bid Or Offer Wide Format Offer Message is what was written, byte for byte */
static void equal_simple_top_of_market_best_bid_or_offer_wide_format_offer_message(const SimpleTopOfMarketBestBidOrOfferWideFormatOfferMessage *read, const SimpleTopOfMarketBestBidOrOfferWideFormatOfferMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->s_b_b_o_price_long[i] == written->s_b_b_o_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->s_b_b_o_size_long[i] == written->s_b_b_o_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->s_b_b_o_priority_customer_size_long[i] == written->s_b_b_o_priority_customer_size_long[i]); }
  assert(read->sbbo_condition == written->sbbo_condition);
}

/* Simple Top Of Market Best Bid Or Offer Wide Format Offer Message: written and read back, then read and written back */
static void check_simple_top_of_market_best_bid_or_offer_wide_format_offer_message(void) {
  SimpleTopOfMarketBestBidOrOfferWideFormatOfferMessage sent;
  SimpleTopOfMarketBestBidOrOfferWideFormatOfferMessage got;
  uint8_t wire[21];
  uint8_t again[21];

  any_simple_top_of_market_best_bid_or_offer_wide_format_offer_message(&sent);
  assert(encode_simple_top_of_market_best_bid_or_offer_wide_format_offer_message(&sent, wire, 0) == 21);
  lies_simple_top_of_market_best_bid_or_offer_wide_format_offer_message(&sent, wire, 0);
  assert(decode_simple_top_of_market_best_bid_or_offer_wide_format_offer_message(&got, wire, 0) == 21);
  equal_simple_top_of_market_best_bid_or_offer_wide_format_offer_message(&got, &sent);

  for (size_t i = 0; i < 21; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_top_of_market_best_bid_or_offer_wide_format_offer_message(&got, wire, 0) == 21);
  assert(encode_simple_top_of_market_best_bid_or_offer_wide_format_offer_message(&got, again, 0) == 21);
  for (size_t i = 0; i < 21; i++) { assert(again[i] == wire[i]); }
}

/* ---- Simple Top Of Market Best Bid Or Offer Wide Format Offer Priority Customer Message: 21 bytes ---- */

/* Simple Top of Market on Offer side with Priority Customer establishing new aggressive price. */
typedef struct {
  uint8_t nanoseconds[4];                          /* bytes 0 to 3 */
  uint8_t product_id[4];                           /* bytes 4 to 7 */
  uint8_t s_b_b_o_price_long[4];                   /* bytes 8 to 11 */
  uint8_t s_b_b_o_size_long[4];                    /* bytes 12 to 15 */
  uint8_t s_b_b_o_priority_customer_size_long[4];  /* bytes 16 to 19 */
  uint8_t sbbo_condition;                          /* byte 20 */
} SimpleTopOfMarketBestBidOrOfferWideFormatOfferPriorityCus_csoaog;

/* any Simple Top Of Market Best Bid Or Offer Wide Format Offer Priority Customer Message at all: every byte one the checker chooses */
static void any_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog(SimpleTopOfMarketBestBidOrOfferWideFormatOfferPriorityCus_csoaog *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_priority_customer_size_long[i] = arbitrary(); }
  record->sbbo_condition = arbitrary();
}

/* Simple Top Of Market Best Bid Or Offer Wide Format Offer Priority Customer Message to the wire: 21 bytes from at, returning where the next byte goes */
static size_t encode_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog(const SimpleTopOfMarketBestBidOrOfferWideFormatOfferPriorityCus_csoaog *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->s_b_b_o_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->s_b_b_o_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->s_b_b_o_priority_customer_size_long[i]; }
  wire[at++] = record->sbbo_condition;

  return at;
}

/* Simple Top Of Market Best Bid Or Offer Wide Format Offer Priority Customer Message off the wire: 21 bytes from at, returning where the next byte lies */
static size_t decode_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog(SimpleTopOfMarketBestBidOrOfferWideFormatOfferPriorityCus_csoaog *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->s_b_b_o_priority_customer_size_long[i] = wire[at++]; }
  record->sbbo_condition = wire[at++];

  return at;
}

/* every field of Simple Top Of Market Best Bid Or Offer Wide Format Offer Priority Customer Message lies on the wire at its own offset */
static void lies_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog(const SimpleTopOfMarketBestBidOrOfferWideFormatOfferPriorityCus_csoaog *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->s_b_b_o_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->s_b_b_o_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->s_b_b_o_priority_customer_size_long[i]); }
  assert(wire[at + 20] == record->sbbo_condition);
}

/* what was read of Simple Top Of Market Best Bid Or Offer Wide Format Offer Priority Customer Message is what was written, byte for byte */
static void equal_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog(const SimpleTopOfMarketBestBidOrOfferWideFormatOfferPriorityCus_csoaog *read, const SimpleTopOfMarketBestBidOrOfferWideFormatOfferPriorityCus_csoaog *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->s_b_b_o_price_long[i] == written->s_b_b_o_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->s_b_b_o_size_long[i] == written->s_b_b_o_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->s_b_b_o_priority_customer_size_long[i] == written->s_b_b_o_priority_customer_size_long[i]); }
  assert(read->sbbo_condition == written->sbbo_condition);
}

/* Simple Top Of Market Best Bid Or Offer Wide Format Offer Priority Customer Message: written and read back, then read and written back */
static void check_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog(void) {
  SimpleTopOfMarketBestBidOrOfferWideFormatOfferPriorityCus_csoaog sent;
  SimpleTopOfMarketBestBidOrOfferWideFormatOfferPriorityCus_csoaog got;
  uint8_t wire[21];
  uint8_t again[21];

  any_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog(&sent);
  assert(encode_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog(&sent, wire, 0) == 21);
  lies_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog(&sent, wire, 0);
  assert(decode_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog(&got, wire, 0) == 21);
  equal_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog(&got, &sent);

  for (size_t i = 0; i < 21; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog(&got, wire, 0) == 21);
  assert(encode_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog(&got, again, 0) == 21);
  for (size_t i = 0; i < 21; i++) { assert(again[i] == wire[i]); }
}

/* ---- Simple Double Sided Top Of Market Best Bid Or Offer Compact Format Message: 22 bytes ---- */

/* This is the message format that will be used, in the refresh service and during trading hours, to disseminate both sides of the Sapphire Top of Market for options with low premiums and small aggregate Sapphire Best Bid or Offer (SBBO) size. */
typedef struct {
  uint8_t nanoseconds[4];                         /* bytes 0 to 3 */
  uint8_t product_id[4];                          /* bytes 4 to 7 */
  uint8_t bid_price_short[2];                     /* bytes 8 to 9 */
  uint8_t bid_size_short[2];                      /* bytes 10 to 11 */
  uint8_t bid_priority_customer_size_short[2];    /* bytes 12 to 13 */
  uint8_t bid_condition;                          /* byte 14 */
  uint8_t offer_price_short[2];                   /* bytes 15 to 16 */
  uint8_t offer_size_short[2];                    /* bytes 17 to 18 */
  uint8_t offer_priority_customer_size_short[2];  /* bytes 19 to 20 */
  uint8_t offer_condition;                        /* byte 21 */
} SimpleDoubleSidedTopOfMarketBestBidOrOfferCompactFormatMessage;

/* any Simple Double Sided Top Of Market Best Bid Or Offer Compact Format Message at all: every byte one the checker chooses */
static void any_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message(SimpleDoubleSidedTopOfMarketBestBidOrOfferCompactFormatMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->bid_price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->bid_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->bid_priority_customer_size_short[i] = arbitrary(); }
  record->bid_condition = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->offer_price_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->offer_size_short[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->offer_priority_customer_size_short[i] = arbitrary(); }
  record->offer_condition = arbitrary();
}

/* Simple Double Sided Top Of Market Best Bid Or Offer Compact Format Message to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message(const SimpleDoubleSidedTopOfMarketBestBidOrOfferCompactFormatMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->bid_price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->bid_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->bid_priority_customer_size_short[i]; }
  wire[at++] = record->bid_condition;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->offer_price_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->offer_size_short[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->offer_priority_customer_size_short[i]; }
  wire[at++] = record->offer_condition;

  return at;
}

/* Simple Double Sided Top Of Market Best Bid Or Offer Compact Format Message off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message(SimpleDoubleSidedTopOfMarketBestBidOrOfferCompactFormatMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->bid_price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->bid_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->bid_priority_customer_size_short[i] = wire[at++]; }
  record->bid_condition = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->offer_price_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->offer_size_short[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->offer_priority_customer_size_short[i] = wire[at++]; }
  record->offer_condition = wire[at++];

  return at;
}

/* every field of Simple Double Sided Top Of Market Best Bid Or Offer Compact Format Message lies on the wire at its own offset */
static void lies_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message(const SimpleDoubleSidedTopOfMarketBestBidOrOfferCompactFormatMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->bid_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->bid_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->bid_priority_customer_size_short[i]); }
  assert(wire[at + 14] == record->bid_condition);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 15 + i] == record->offer_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 17 + i] == record->offer_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 19 + i] == record->offer_priority_customer_size_short[i]); }
  assert(wire[at + 21] == record->offer_condition);
}

/* what was read of Simple Double Sided Top Of Market Best Bid Or Offer Compact Format Message is what was written, byte for byte */
static void equal_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message(const SimpleDoubleSidedTopOfMarketBestBidOrOfferCompactFormatMessage *read, const SimpleDoubleSidedTopOfMarketBestBidOrOfferCompactFormatMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->bid_price_short[i] == written->bid_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->bid_size_short[i] == written->bid_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->bid_priority_customer_size_short[i] == written->bid_priority_customer_size_short[i]); }
  assert(read->bid_condition == written->bid_condition);
  for (size_t i = 0; i < 2; i++) { assert(read->offer_price_short[i] == written->offer_price_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->offer_size_short[i] == written->offer_size_short[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->offer_priority_customer_size_short[i] == written->offer_priority_customer_size_short[i]); }
  assert(read->offer_condition == written->offer_condition);
}

/* Simple Double Sided Top Of Market Best Bid Or Offer Compact Format Message: written and read back, then read and written back */
static void check_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message(void) {
  SimpleDoubleSidedTopOfMarketBestBidOrOfferCompactFormatMessage sent;
  SimpleDoubleSidedTopOfMarketBestBidOrOfferCompactFormatMessage got;
  uint8_t wire[22];
  uint8_t again[22];

  any_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message(&sent);
  assert(encode_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message(&sent, wire, 0) == 22);
  lies_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message(&sent, wire, 0);
  assert(decode_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message(&got, wire, 0) == 22);
  equal_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message(&got, wire, 0) == 22);
  assert(encode_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- Simple Double Sided Top Of Market Best Bid Or Offer Wide Format Message: 34 bytes ---- */

/* This is the message format that will be used, in the refresh service and during trading hours, to disseminate both sides of the Sapphire Top of Market for options with high premiums or large aggregate Sapphire Best Bid or Offer (SBBO) sizes. */
typedef struct {
  uint8_t nanoseconds[4];                        /* bytes 0 to 3 */
  uint8_t product_id[4];                         /* bytes 4 to 7 */
  uint8_t bid_price_long[4];                     /* bytes 8 to 11 */
  uint8_t bid_size_long[4];                      /* bytes 12 to 15 */
  uint8_t bid_priority_customer_size_long[4];    /* bytes 16 to 19 */
  uint8_t bid_condition;                         /* byte 20 */
  uint8_t offer_price_long[4];                   /* bytes 21 to 24 */
  uint8_t offer_size_long[4];                    /* bytes 25 to 28 */
  uint8_t offer_priority_customer_size_long[4];  /* bytes 29 to 32 */
  uint8_t offer_condition;                       /* byte 33 */
} SimpleDoubleSidedTopOfMarketBestBidOrOfferWideFormatMessage;

/* any Simple Double Sided Top Of Market Best Bid Or Offer Wide Format Message at all: every byte one the checker chooses */
static void any_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message(SimpleDoubleSidedTopOfMarketBestBidOrOfferWideFormatMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_priority_customer_size_long[i] = arbitrary(); }
  record->bid_condition = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->offer_price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->offer_size_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->offer_priority_customer_size_long[i] = arbitrary(); }
  record->offer_condition = arbitrary();
}

/* Simple Double Sided Top Of Market Best Bid Or Offer Wide Format Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message(const SimpleDoubleSidedTopOfMarketBestBidOrOfferWideFormatMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_priority_customer_size_long[i]; }
  wire[at++] = record->bid_condition;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->offer_price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->offer_size_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->offer_priority_customer_size_long[i]; }
  wire[at++] = record->offer_condition;

  return at;
}

/* Simple Double Sided Top Of Market Best Bid Or Offer Wide Format Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message(SimpleDoubleSidedTopOfMarketBestBidOrOfferWideFormatMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_priority_customer_size_long[i] = wire[at++]; }
  record->bid_condition = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->offer_price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->offer_size_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->offer_priority_customer_size_long[i] = wire[at++]; }
  record->offer_condition = wire[at++];

  return at;
}

/* every field of Simple Double Sided Top Of Market Best Bid Or Offer Wide Format Message lies on the wire at its own offset */
static void lies_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message(const SimpleDoubleSidedTopOfMarketBestBidOrOfferWideFormatMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->bid_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->bid_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->bid_priority_customer_size_long[i]); }
  assert(wire[at + 20] == record->bid_condition);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 21 + i] == record->offer_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->offer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->offer_priority_customer_size_long[i]); }
  assert(wire[at + 33] == record->offer_condition);
}

/* what was read of Simple Double Sided Top Of Market Best Bid Or Offer Wide Format Message is what was written, byte for byte */
static void equal_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message(const SimpleDoubleSidedTopOfMarketBestBidOrOfferWideFormatMessage *read, const SimpleDoubleSidedTopOfMarketBestBidOrOfferWideFormatMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_price_long[i] == written->bid_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size_long[i] == written->bid_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_priority_customer_size_long[i] == written->bid_priority_customer_size_long[i]); }
  assert(read->bid_condition == written->bid_condition);
  for (size_t i = 0; i < 4; i++) { assert(read->offer_price_long[i] == written->offer_price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->offer_size_long[i] == written->offer_size_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->offer_priority_customer_size_long[i] == written->offer_priority_customer_size_long[i]); }
  assert(read->offer_condition == written->offer_condition);
}

/* Simple Double Sided Top Of Market Best Bid Or Offer Wide Format Message: written and read back, then read and written back */
static void check_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message(void) {
  SimpleDoubleSidedTopOfMarketBestBidOrOfferWideFormatMessage sent;
  SimpleDoubleSidedTopOfMarketBestBidOrOfferWideFormatMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message(&sent);
  assert(encode_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message(&sent, wire, 0) == 34);
  lies_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message(&sent, wire, 0);
  assert(decode_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message(&got, wire, 0) == 34);
  equal_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message(&got, wire, 0) == 34);
  assert(encode_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Last Sale Message: 27 bytes --------------------------------------------- */

/* This is the message format that will be used to disseminate Trades that are resulting from executions on Sapphire during the current trading session. */
typedef struct {
  uint8_t nanoseconds[4];               /* bytes 0 to 3 */
  uint8_t product_id[4];                /* bytes 4 to 7 */
  uint8_t trade_id[4];                  /* bytes 8 to 11 */
  uint8_t correction_number;            /* byte 12 */
  uint8_t reference_trade_id[4];        /* bytes 13 to 16 */
  uint8_t reference_correction_number;  /* byte 17 */
  uint8_t trade_price[4];               /* bytes 18 to 21 */
  uint8_t trade_size[4];                /* bytes 22 to 25 */
  uint8_t trade_condition;              /* byte 26 */
} LastSaleMessage;

/* any Last Sale Message at all: every byte one the checker chooses */
static void any_last_sale_message(LastSaleMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = arbitrary(); }
  record->correction_number = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reference_trade_id[i] = arbitrary(); }
  record->reference_correction_number = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_size[i] = arbitrary(); }
  record->trade_condition = arbitrary();
}

/* Last Sale Message to the wire: 27 bytes from at, returning where the next byte goes */
static size_t encode_last_sale_message(const LastSaleMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id[i]; }
  wire[at++] = record->correction_number;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reference_trade_id[i]; }
  wire[at++] = record->reference_correction_number;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_size[i]; }
  wire[at++] = record->trade_condition;

  return at;
}

/* Last Sale Message off the wire: 27 bytes from at, returning where the next byte lies */
static size_t decode_last_sale_message(LastSaleMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = wire[at++]; }
  record->correction_number = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reference_trade_id[i] = wire[at++]; }
  record->reference_correction_number = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_size[i] = wire[at++]; }
  record->trade_condition = wire[at++];

  return at;
}

/* every field of Last Sale Message lies on the wire at its own offset */
static void lies_last_sale_message(const LastSaleMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->trade_id[i]); }
  assert(wire[at + 12] == record->correction_number);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 13 + i] == record->reference_trade_id[i]); }
  assert(wire[at + 17] == record->reference_correction_number);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->trade_size[i]); }
  assert(wire[at + 26] == record->trade_condition);
}

/* what was read of Last Sale Message is what was written, byte for byte */
static void equal_last_sale_message(const LastSaleMessage *read, const LastSaleMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  assert(read->correction_number == written->correction_number);
  for (size_t i = 0; i < 4; i++) { assert(read->reference_trade_id[i] == written->reference_trade_id[i]); }
  assert(read->reference_correction_number == written->reference_correction_number);
  for (size_t i = 0; i < 4; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_size[i] == written->trade_size[i]); }
  assert(read->trade_condition == written->trade_condition);
}

/* Last Sale Message: written and read back, then read and written back */
static void check_last_sale_message(void) {
  LastSaleMessage sent;
  LastSaleMessage got;
  uint8_t wire[27];
  uint8_t again[27];

  any_last_sale_message(&sent);
  assert(encode_last_sale_message(&sent, wire, 0) == 27);
  lies_last_sale_message(&sent, wire, 0);
  assert(decode_last_sale_message(&got, wire, 0) == 27);
  equal_last_sale_message(&got, &sent);

  for (size_t i = 0; i < 27; i++) { wire[i] = arbitrary(); }
  assert(decode_last_sale_message(&got, wire, 0) == 27);
  assert(encode_last_sale_message(&got, again, 0) == 27);
  for (size_t i = 0; i < 27; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Cancel Message: 22 bytes ------------------------------------------ */

/* This is the message format that will be used to disseminate canceled Trades that are resulting from Trade cancellations or corrections on Sapphire during the current trading session. */
typedef struct {
  uint8_t nanoseconds[4];     /* bytes 0 to 3 */
  uint8_t product_id[4];      /* bytes 4 to 7 */
  uint8_t trade_id[4];        /* bytes 8 to 11 */
  uint8_t correction_number;  /* byte 12 */
  uint8_t trade_price[4];     /* bytes 13 to 16 */
  uint8_t trade_size[4];      /* bytes 17 to 20 */
  uint8_t trade_condition;    /* byte 21 */
} TradeCancelMessage;

/* any Trade Cancel Message at all: every byte one the checker chooses */
static void any_trade_cancel_message(TradeCancelMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = arbitrary(); }
  record->correction_number = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_size[i] = arbitrary(); }
  record->trade_condition = arbitrary();
}

/* Trade Cancel Message to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_trade_cancel_message(const TradeCancelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id[i]; }
  wire[at++] = record->correction_number;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_size[i]; }
  wire[at++] = record->trade_condition;

  return at;
}

/* Trade Cancel Message off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_trade_cancel_message(TradeCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = wire[at++]; }
  record->correction_number = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_size[i] = wire[at++]; }
  record->trade_condition = wire[at++];

  return at;
}

/* every field of Trade Cancel Message lies on the wire at its own offset */
static void lies_trade_cancel_message(const TradeCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->trade_id[i]); }
  assert(wire[at + 12] == record->correction_number);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 13 + i] == record->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->trade_size[i]); }
  assert(wire[at + 21] == record->trade_condition);
}

/* what was read of Trade Cancel Message is what was written, byte for byte */
static void equal_trade_cancel_message(const TradeCancelMessage *read, const TradeCancelMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  assert(read->correction_number == written->correction_number);
  for (size_t i = 0; i < 4; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_size[i] == written->trade_size[i]); }
  assert(read->trade_condition == written->trade_condition);
}

/* Trade Cancel Message: written and read back, then read and written back */
static void check_trade_cancel_message(void) {
  TradeCancelMessage sent;
  TradeCancelMessage got;
  uint8_t wire[22];
  uint8_t again[22];

  any_trade_cancel_message(&sent);
  assert(encode_trade_cancel_message(&sent, wire, 0) == 22);
  lies_trade_cancel_message(&sent, wire, 0);
  assert(decode_trade_cancel_message(&got, wire, 0) == 22);
  equal_trade_cancel_message(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_cancel_message(&got, wire, 0) == 22);
  assert(encode_trade_cancel_message(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- Underlying Trading Status Notification Message: 25 bytes ---------------- */

/* This message format will be used to notify firms of changes to the trading status of all the options of an underlying. */
typedef struct {
  uint8_t nanoseconds[4];                            /* bytes 0 to 3 */
  uint8_t underlying_symbol[11];                     /* bytes 4 to 14 */
  uint8_t trading_status;                            /* byte 15 */
  uint8_t event_reason;                              /* byte 16 */
  uint8_t expected_event_time_seconds_part[4];       /* bytes 17 to 20 */
  uint8_t expected_event_time_nano_seconds_part[4];  /* bytes 21 to 24 */
} UnderlyingTradingStatusNotificationMessage;

/* any Underlying Trading Status Notification Message at all: every byte one the checker chooses */
static void any_underlying_trading_status_notification_message(UnderlyingTradingStatusNotificationMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->underlying_symbol[i] = arbitrary(); }
  record->trading_status = arbitrary();
  record->event_reason = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->expected_event_time_seconds_part[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->expected_event_time_nano_seconds_part[i] = arbitrary(); }
}

/* Underlying Trading Status Notification Message to the wire: 25 bytes from at, returning where the next byte goes */
static size_t encode_underlying_trading_status_notification_message(const UnderlyingTradingStatusNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->underlying_symbol[i]; }
  wire[at++] = record->trading_status;
  wire[at++] = record->event_reason;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expected_event_time_seconds_part[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expected_event_time_nano_seconds_part[i]; }

  return at;
}

/* Underlying Trading Status Notification Message off the wire: 25 bytes from at, returning where the next byte lies */
static size_t decode_underlying_trading_status_notification_message(UnderlyingTradingStatusNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->underlying_symbol[i] = wire[at++]; }
  record->trading_status = wire[at++];
  record->event_reason = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->expected_event_time_seconds_part[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->expected_event_time_nano_seconds_part[i] = wire[at++]; }

  return at;
}

/* every field of Underlying Trading Status Notification Message lies on the wire at its own offset */
static void lies_underlying_trading_status_notification_message(const UnderlyingTradingStatusNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 4 + i] == record->underlying_symbol[i]); }
  assert(wire[at + 15] == record->trading_status);
  assert(wire[at + 16] == record->event_reason);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->expected_event_time_seconds_part[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 21 + i] == record->expected_event_time_nano_seconds_part[i]); }
}

/* what was read of Underlying Trading Status Notification Message is what was written, byte for byte */
static void equal_underlying_trading_status_notification_message(const UnderlyingTradingStatusNotificationMessage *read, const UnderlyingTradingStatusNotificationMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->underlying_symbol[i] == written->underlying_symbol[i]); }
  assert(read->trading_status == written->trading_status);
  assert(read->event_reason == written->event_reason);
  for (size_t i = 0; i < 4; i++) { assert(read->expected_event_time_seconds_part[i] == written->expected_event_time_seconds_part[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->expected_event_time_nano_seconds_part[i] == written->expected_event_time_nano_seconds_part[i]); }
}

/* Underlying Trading Status Notification Message: written and read back, then read and written back */
static void check_underlying_trading_status_notification_message(void) {
  UnderlyingTradingStatusNotificationMessage sent;
  UnderlyingTradingStatusNotificationMessage got;
  uint8_t wire[25];
  uint8_t again[25];

  any_underlying_trading_status_notification_message(&sent);
  assert(encode_underlying_trading_status_notification_message(&sent, wire, 0) == 25);
  lies_underlying_trading_status_notification_message(&sent, wire, 0);
  assert(decode_underlying_trading_status_notification_message(&got, wire, 0) == 25);
  equal_underlying_trading_status_notification_message(&got, &sent);

  for (size_t i = 0; i < 25; i++) { wire[i] = arbitrary(); }
  assert(decode_underlying_trading_status_notification_message(&got, wire, 0) == 25);
  assert(encode_underlying_trading_status_notification_message(&got, again, 0) == 25);
  for (size_t i = 0; i < 25; i++) { assert(again[i] == wire[i]); }
}

/* ---- Refresh Request Message: 1 byte ----------------------------------------- */

/* Sent by the firm over the ToM Retransmission Interface (SesM Unsequenced Data Packet) to request a Last Value Refresh of a particular data set identified by Refresh Message Type. */
typedef struct {
  uint8_t refresh_message_type;  /* byte 0 */
} RefreshRequestMessage;

/* any Refresh Request Message at all: every byte one the checker chooses */
static void any_refresh_request_message(RefreshRequestMessage *record) {
  record->refresh_message_type = arbitrary();
}

/* Refresh Request Message to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_refresh_request_message(const RefreshRequestMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->refresh_message_type;

  return at;
}

/* Refresh Request Message off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_refresh_request_message(RefreshRequestMessage *record, const uint8_t *wire, size_t at) {
  record->refresh_message_type = wire[at++];

  return at;
}

/* every field of Refresh Request Message lies on the wire at its own offset */
static void lies_refresh_request_message(const RefreshRequestMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->refresh_message_type);
}

/* what was read of Refresh Request Message is what was written, byte for byte */
static void equal_refresh_request_message(const RefreshRequestMessage *read, const RefreshRequestMessage *written) {
  assert(read->refresh_message_type == written->refresh_message_type);
}

/* Refresh Request Message: written and read back, then read and written back */
static void check_refresh_request_message(void) {
  RefreshRequestMessage sent;
  RefreshRequestMessage got;
  uint8_t wire[1];
  uint8_t again[1];

  any_refresh_request_message(&sent);
  assert(encode_refresh_request_message(&sent, wire, 0) == 1);
  lies_refresh_request_message(&sent, wire, 0);
  assert(decode_refresh_request_message(&got, wire, 0) == 1);
  equal_refresh_request_message(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_refresh_request_message(&got, wire, 0) == 1);
  assert(encode_refresh_request_message(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Request: 35 bytes ------------------------------------------------- */

/* The SesM client uses this packet to allow the server to authenticate the client and to convey to the server the last sequenced packet that the client received */
typedef struct {
  uint8_t sesm_version[5];               /* bytes 0 to 4 */
  uint8_t username[5];                   /* bytes 5 to 9 */
  uint8_t computer_id[8];                /* bytes 10 to 17 */
  uint8_t application_protocol[8];       /* bytes 18 to 25 */
  uint8_t requested_session;             /* byte 26 */
  uint8_t requested_sequence_number[8];  /* bytes 27 to 34 */
} LoginRequest;

/* any Login Request at all: every byte one the checker chooses */
static void any_login_request(LoginRequest *record) {
  for (size_t i = 0; i < 5; i++) { record->sesm_version[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->username[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->computer_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->application_protocol[i] = arbitrary(); }
  record->requested_session = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->requested_sequence_number[i] = arbitrary(); }
}

/* Login Request to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_login_request(const LoginRequest *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->sesm_version[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->username[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->computer_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->application_protocol[i]; }
  wire[at++] = record->requested_session;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->requested_sequence_number[i]; }

  return at;
}

/* Login Request off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_login_request(LoginRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 5; i++) { record->sesm_version[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->username[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->computer_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->application_protocol[i] = wire[at++]; }
  record->requested_session = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->requested_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Login Request lies on the wire at its own offset */
static void lies_login_request(const LoginRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 0 + i] == record->sesm_version[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 5 + i] == record->username[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->computer_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->application_protocol[i]); }
  assert(wire[at + 26] == record->requested_session);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 27 + i] == record->requested_sequence_number[i]); }
}

/* what was read of Login Request is what was written, byte for byte */
static void equal_login_request(const LoginRequest *read, const LoginRequest *written) {
  for (size_t i = 0; i < 5; i++) { assert(read->sesm_version[i] == written->sesm_version[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->username[i] == written->username[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->computer_id[i] == written->computer_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->application_protocol[i] == written->application_protocol[i]); }
  assert(read->requested_session == written->requested_session);
  for (size_t i = 0; i < 8; i++) { assert(read->requested_sequence_number[i] == written->requested_sequence_number[i]); }
}

/* Login Request: written and read back, then read and written back */
static void check_login_request(void) {
  LoginRequest sent;
  LoginRequest got;
  uint8_t wire[35];
  uint8_t again[35];

  any_login_request(&sent);
  assert(encode_login_request(&sent, wire, 0) == 35);
  lies_login_request(&sent, wire, 0);
  assert(decode_login_request(&got, wire, 0) == 35);
  equal_login_request(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_login_request(&got, wire, 0) == 35);
  assert(encode_login_request(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Response: 10 bytes ------------------------------------------------ */

/* The SesM server sends a Login response packet in response to a Login request packet from the client */
typedef struct {
  uint8_t login_status;                /* byte 0 */
  uint8_t sesm_session_id;             /* byte 1 */
  uint8_t highest_sequence_number[8];  /* bytes 2 to 9 */
} LoginResponse;

/* any Login Response at all: every byte one the checker chooses */
static void any_login_response(LoginResponse *record) {
  record->login_status = arbitrary();
  record->sesm_session_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->highest_sequence_number[i] = arbitrary(); }
}

/* Login Response to the wire: 10 bytes from at, returning where the next byte goes */
static size_t encode_login_response(const LoginResponse *record, uint8_t *wire, size_t at) {
  wire[at++] = record->login_status;
  wire[at++] = record->sesm_session_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->highest_sequence_number[i]; }

  return at;
}

/* Login Response off the wire: 10 bytes from at, returning where the next byte lies */
static size_t decode_login_response(LoginResponse *record, const uint8_t *wire, size_t at) {
  record->login_status = wire[at++];
  record->sesm_session_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->highest_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Login Response lies on the wire at its own offset */
static void lies_login_response(const LoginResponse *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->login_status);
  assert(wire[at + 1] == record->sesm_session_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 2 + i] == record->highest_sequence_number[i]); }
}

/* what was read of Login Response is what was written, byte for byte */
static void equal_login_response(const LoginResponse *read, const LoginResponse *written) {
  assert(read->login_status == written->login_status);
  assert(read->sesm_session_id == written->sesm_session_id);
  for (size_t i = 0; i < 8; i++) { assert(read->highest_sequence_number[i] == written->highest_sequence_number[i]); }
}

/* Login Response: written and read back, then read and written back */
static void check_login_response(void) {
  LoginResponse sent;
  LoginResponse got;
  uint8_t wire[10];
  uint8_t again[10];

  any_login_response(&sent);
  assert(encode_login_response(&sent, wire, 0) == 10);
  lies_login_response(&sent, wire, 0);
  assert(decode_login_response(&got, wire, 0) == 10);
  equal_login_response(&got, &sent);

  for (size_t i = 0; i < 10; i++) { wire[i] = arbitrary(); }
  assert(decode_login_response(&got, wire, 0) == 10);
  assert(encode_login_response(&got, again, 0) == 10);
  for (size_t i = 0; i < 10; i++) { assert(again[i] == wire[i]); }
}

/* ---- Retransmission Request: 16 bytes ---------------------------------------- */

/* The SesM client uses this packet to request the server to retransmit a range of packets */
typedef struct {
  uint8_t start_sequence_number[8];  /* bytes 0 to 7 */
  uint8_t end_sequence_number[8];    /* bytes 8 to 15 */
} RetransmissionRequest;

/* any Retransmission Request at all: every byte one the checker chooses */
static void any_retransmission_request(RetransmissionRequest *record) {
  for (size_t i = 0; i < 8; i++) { record->start_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->end_sequence_number[i] = arbitrary(); }
}

/* Retransmission Request to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_retransmission_request(const RetransmissionRequest *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->start_sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->end_sequence_number[i]; }

  return at;
}

/* Retransmission Request off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_retransmission_request(RetransmissionRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->start_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->end_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Retransmission Request lies on the wire at its own offset */
static void lies_retransmission_request(const RetransmissionRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->start_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->end_sequence_number[i]); }
}

/* what was read of Retransmission Request is what was written, byte for byte */
static void equal_retransmission_request(const RetransmissionRequest *read, const RetransmissionRequest *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->start_sequence_number[i] == written->start_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->end_sequence_number[i] == written->end_sequence_number[i]); }
}

/* Retransmission Request: written and read back, then read and written back */
static void check_retransmission_request(void) {
  RetransmissionRequest sent;
  RetransmissionRequest got;
  uint8_t wire[16];
  uint8_t again[16];

  any_retransmission_request(&sent);
  assert(encode_retransmission_request(&sent, wire, 0) == 16);
  lies_retransmission_request(&sent, wire, 0);
  assert(decode_retransmission_request(&got, wire, 0) == 16);
  equal_retransmission_request(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_retransmission_request(&got, wire, 0) == 16);
  assert(encode_retransmission_request(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_sesm_packet_header();
  check_end_of_refresh_notification_message();
  check_system_time_message();
  check_series_update_message();
  check_system_state_message();
  check_simple_top_of_market_best_bid_or_offer_compact_format_bid_message();
  check_simple_top_of_market_best_bid_or_offer_compact_format_bid_priority_cu_d9qcyn();
  check_simple_top_of_market_best_bid_or_offer_compact_format_offer_message();
  check_simple_top_of_market_best_bid_or_offer_compact_format_offer_priority_y8656s();
  check_simple_top_of_market_best_bid_or_offer_wide_format_bid_message();
  check_simple_top_of_market_best_bid_or_offer_wide_format_bid_priority_custo_halmqr();
  check_simple_top_of_market_best_bid_or_offer_wide_format_offer_message();
  check_simple_top_of_market_best_bid_or_offer_wide_format_offer_priority_cus_csoaog();
  check_simple_double_sided_top_of_market_best_bid_or_offer_compact_format_message();
  check_simple_double_sided_top_of_market_best_bid_or_offer_wide_format_message();
  check_last_sale_message();
  check_trade_cancel_message();
  check_underlying_trading_status_notification_message();
  check_refresh_request_message();
  check_login_request();
  check_login_response();
  check_retransmission_request();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
