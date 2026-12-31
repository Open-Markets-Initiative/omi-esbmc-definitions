// miax/miaxoptions/ais/MiaxOptions_Ais_v2_6_a_Tcp.c
/*
 * Miami International Holdings Administrative Information Subscriber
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

/* Sent by MIAX Options over the AIS Retransmission Interface (SesM Unsequenced Data Packet) when the refresh response is complete. */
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

/* ---- Simple Series Update Message: 72 bytes ---------------------------------- */

/* This is the message format that will be used to disseminate all Option series traded on MIAX for the current session. */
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
  uint8_t active_on_miax;                            /* byte 56 */
  uint8_t miax_bbo_posting_increment_indicator;      /* byte 57 */
  uint8_t liquidity_acceptance_increment_indicator;  /* byte 58 */
  uint8_t opening_underlying_market_code;            /* byte 59 */
  uint8_t priority_quote_width[4];                   /* bytes 60 to 63 */
  uint8_t reserved_8[8];                             /* bytes 64 to 71 */
} SimpleSeriesUpdateMessage;

/* any Simple Series Update Message at all: every byte one the checker chooses */
static void any_simple_series_update_message(SimpleSeriesUpdateMessage *record) {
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
  record->active_on_miax = arbitrary();
  record->miax_bbo_posting_increment_indicator = arbitrary();
  record->liquidity_acceptance_increment_indicator = arbitrary();
  record->opening_underlying_market_code = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->priority_quote_width[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
}

/* Simple Series Update Message to the wire: 72 bytes from at, returning where the next byte goes */
static size_t encode_simple_series_update_message(const SimpleSeriesUpdateMessage *record, uint8_t *wire, size_t at) {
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
  wire[at++] = record->active_on_miax;
  wire[at++] = record->miax_bbo_posting_increment_indicator;
  wire[at++] = record->liquidity_acceptance_increment_indicator;
  wire[at++] = record->opening_underlying_market_code;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->priority_quote_width[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }

  return at;
}

/* Simple Series Update Message off the wire: 72 bytes from at, returning where the next byte lies */
static size_t decode_simple_series_update_message(SimpleSeriesUpdateMessage *record, const uint8_t *wire, size_t at) {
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
  record->active_on_miax = wire[at++];
  record->miax_bbo_posting_increment_indicator = wire[at++];
  record->liquidity_acceptance_increment_indicator = wire[at++];
  record->opening_underlying_market_code = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->priority_quote_width[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }

  return at;
}

/* every field of Simple Series Update Message lies on the wire at its own offset */
static void lies_simple_series_update_message(const SimpleSeriesUpdateMessage *record, const uint8_t *wire, size_t at) {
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
  assert(wire[at + 56] == record->active_on_miax);
  assert(wire[at + 57] == record->miax_bbo_posting_increment_indicator);
  assert(wire[at + 58] == record->liquidity_acceptance_increment_indicator);
  assert(wire[at + 59] == record->opening_underlying_market_code);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 60 + i] == record->priority_quote_width[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 64 + i] == record->reserved_8[i]); }
}

/* what was read of Simple Series Update Message is what was written, byte for byte */
static void equal_simple_series_update_message(const SimpleSeriesUpdateMessage *read, const SimpleSeriesUpdateMessage *written) {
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
  assert(read->active_on_miax == written->active_on_miax);
  assert(read->miax_bbo_posting_increment_indicator == written->miax_bbo_posting_increment_indicator);
  assert(read->liquidity_acceptance_increment_indicator == written->liquidity_acceptance_increment_indicator);
  assert(read->opening_underlying_market_code == written->opening_underlying_market_code);
  for (size_t i = 0; i < 4; i++) { assert(read->priority_quote_width[i] == written->priority_quote_width[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
}

/* Simple Series Update Message: written and read back, then read and written back */
static void check_simple_series_update_message(void) {
  SimpleSeriesUpdateMessage sent;
  SimpleSeriesUpdateMessage got;
  uint8_t wire[72];
  uint8_t again[72];

  any_simple_series_update_message(&sent);
  assert(encode_simple_series_update_message(&sent, wire, 0) == 72);
  lies_simple_series_update_message(&sent, wire, 0);
  assert(decode_simple_series_update_message(&got, wire, 0) == 72);
  equal_simple_series_update_message(&got, &sent);

  for (size_t i = 0; i < 72; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_series_update_message(&got, wire, 0) == 72);
  assert(encode_simple_series_update_message(&got, again, 0) == 72);
  for (size_t i = 0; i < 72; i++) { assert(again[i] == wire[i]); }
}

/* ---- System State Message: 17 bytes ------------------------------------------ */

/* This message format is used to notify the firms of the state changes of the system. This is a notification that applies to each Underlying group. Firms can use notifications as triggers in their system to ensure electronic synchronization of systems. */
typedef struct {
  uint8_t nanoseconds[4];  /* bytes 0 to 3 */
  uint8_t ais_version[8];  /* bytes 4 to 11 */
  uint8_t session_id[4];   /* bytes 12 to 15 */
  uint8_t system_status;   /* byte 16 */
} SystemStateMessage;

/* any System State Message at all: every byte one the checker chooses */
static void any_system_state_message(SystemStateMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ais_version[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->session_id[i] = arbitrary(); }
  record->system_status = arbitrary();
}

/* System State Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_system_state_message(const SystemStateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ais_version[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->session_id[i]; }
  wire[at++] = record->system_status;

  return at;
}

/* System State Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_system_state_message(SystemStateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ais_version[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->session_id[i] = wire[at++]; }
  record->system_status = wire[at++];

  return at;
}

/* every field of System State Message lies on the wire at its own offset */
static void lies_system_state_message(const SystemStateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->ais_version[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->session_id[i]); }
  assert(wire[at + 16] == record->system_status);
}

/* what was read of System State Message is what was written, byte for byte */
static void equal_system_state_message(const SystemStateMessage *read, const SystemStateMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ais_version[i] == written->ais_version[i]); }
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

/* ---- Simple Liquidity Seeking Event Notification Message: 46 bytes ----------- */

/* This is the message format that will be used to disseminate information each time a Liquidity seeking event (defined in Event Type field below) starts at MIAX. */
typedef struct {
  uint8_t nanoseconds[4];      /* bytes 0 to 3 */
  uint8_t product_id[4];       /* bytes 4 to 7 */
  uint8_t event_type;          /* byte 8 */
  uint8_t event_id[4];         /* bytes 9 to 12 */
  uint8_t price_short[4];      /* bytes 13 to 16 */
  uint8_t imbalance_side;      /* byte 17 */
  uint8_t quantity_1[4];       /* bytes 18 to 21 */
  uint8_t quantity_2[4];       /* bytes 22 to 25 */
  uint8_t quantity_3[4];       /* bytes 26 to 29 */
  uint8_t quantity_4[4];       /* bytes 30 to 33 */
  uint8_t attributable_id[4];  /* bytes 34 to 37 */
  uint8_t origin;              /* byte 38 */
  uint8_t reserved_7[7];       /* bytes 39 to 45 */
} SimpleLiquiditySeekingEventNotificationMessage;

/* any Simple Liquidity Seeking Event Notification Message at all: every byte one the checker chooses */
static void any_simple_liquidity_seeking_event_notification_message(SimpleLiquiditySeekingEventNotificationMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  record->event_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->event_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_short[i] = arbitrary(); }
  record->imbalance_side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity_1[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity_3[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity_4[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->attributable_id[i] = arbitrary(); }
  record->origin = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = arbitrary(); }
}

/* Simple Liquidity Seeking Event Notification Message to the wire: 46 bytes from at, returning where the next byte goes */
static size_t encode_simple_liquidity_seeking_event_notification_message(const SimpleLiquiditySeekingEventNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  wire[at++] = record->event_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->event_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_short[i]; }
  wire[at++] = record->imbalance_side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity_1[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity_3[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity_4[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->attributable_id[i]; }
  wire[at++] = record->origin;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->reserved_7[i]; }

  return at;
}

/* Simple Liquidity Seeking Event Notification Message off the wire: 46 bytes from at, returning where the next byte lies */
static size_t decode_simple_liquidity_seeking_event_notification_message(SimpleLiquiditySeekingEventNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  record->event_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->event_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_short[i] = wire[at++]; }
  record->imbalance_side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity_1[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity_3[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity_4[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->attributable_id[i] = wire[at++]; }
  record->origin = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = wire[at++]; }

  return at;
}

/* every field of Simple Liquidity Seeking Event Notification Message lies on the wire at its own offset */
static void lies_simple_liquidity_seeking_event_notification_message(const SimpleLiquiditySeekingEventNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  assert(wire[at + 8] == record->event_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 9 + i] == record->event_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 13 + i] == record->price_short[i]); }
  assert(wire[at + 17] == record->imbalance_side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->quantity_1[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->quantity_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->quantity_3[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->quantity_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->attributable_id[i]); }
  assert(wire[at + 38] == record->origin);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 39 + i] == record->reserved_7[i]); }
}

/* what was read of Simple Liquidity Seeking Event Notification Message is what was written, byte for byte */
static void equal_simple_liquidity_seeking_event_notification_message(const SimpleLiquiditySeekingEventNotificationMessage *read, const SimpleLiquiditySeekingEventNotificationMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  assert(read->event_type == written->event_type);
  for (size_t i = 0; i < 4; i++) { assert(read->event_id[i] == written->event_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_short[i] == written->price_short[i]); }
  assert(read->imbalance_side == written->imbalance_side);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity_1[i] == written->quantity_1[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity_2[i] == written->quantity_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity_3[i] == written->quantity_3[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity_4[i] == written->quantity_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->attributable_id[i] == written->attributable_id[i]); }
  assert(read->origin == written->origin);
  for (size_t i = 0; i < 7; i++) { assert(read->reserved_7[i] == written->reserved_7[i]); }
}

/* Simple Liquidity Seeking Event Notification Message: written and read back, then read and written back */
static void check_simple_liquidity_seeking_event_notification_message(void) {
  SimpleLiquiditySeekingEventNotificationMessage sent;
  SimpleLiquiditySeekingEventNotificationMessage got;
  uint8_t wire[46];
  uint8_t again[46];

  any_simple_liquidity_seeking_event_notification_message(&sent);
  assert(encode_simple_liquidity_seeking_event_notification_message(&sent, wire, 0) == 46);
  lies_simple_liquidity_seeking_event_notification_message(&sent, wire, 0);
  assert(decode_simple_liquidity_seeking_event_notification_message(&got, wire, 0) == 46);
  equal_simple_liquidity_seeking_event_notification_message(&got, &sent);

  for (size_t i = 0; i < 46; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_liquidity_seeking_event_notification_message(&got, wire, 0) == 46);
  assert(encode_simple_liquidity_seeking_event_notification_message(&got, again, 0) == 46);
  for (size_t i = 0; i < 46; i++) { assert(again[i] == wire[i]); }
}

/* ---- Complex Liquidity Seeking Event Notification Message: 42 bytes ---------- */

/* This is the message format that will be used to disseminate information each time a Liquidity seeking event (defined in Event Type field below) starts at MIAX */
typedef struct {
  uint8_t nanoseconds[4];                /* bytes 0 to 3 */
  uint8_t strategy_id[4];                /* bytes 4 to 7 */
  uint8_t event_type;                    /* byte 8 */
  uint8_t event_id[4];                   /* bytes 9 to 12 */
  uint8_t side;                          /* byte 13 */
  uint8_t price_long[8];                 /* bytes 14 to 21 */
  uint8_t matched_quantity[4];           /* bytes 22 to 25 */
  uint8_t imbalance_quantity_signed[4];  /* bytes 26 to 29 */
  uint8_t attributable_id[4];            /* bytes 30 to 33 */
  uint8_t origin;                        /* byte 34 */
  uint8_t reserved_7[7];                 /* bytes 35 to 41 */
} ComplexLiquiditySeekingEventNotificationMessage;

/* any Complex Liquidity Seeking Event Notification Message at all: every byte one the checker chooses */
static void any_complex_liquidity_seeking_event_notification_message(ComplexLiquiditySeekingEventNotificationMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = arbitrary(); }
  record->event_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->event_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->matched_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->imbalance_quantity_signed[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->attributable_id[i] = arbitrary(); }
  record->origin = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = arbitrary(); }
}

/* Complex Liquidity Seeking Event Notification Message to the wire: 42 bytes from at, returning where the next byte goes */
static size_t encode_complex_liquidity_seeking_event_notification_message(const ComplexLiquiditySeekingEventNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strategy_id[i]; }
  wire[at++] = record->event_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->event_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->matched_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->imbalance_quantity_signed[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->attributable_id[i]; }
  wire[at++] = record->origin;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->reserved_7[i]; }

  return at;
}

/* Complex Liquidity Seeking Event Notification Message off the wire: 42 bytes from at, returning where the next byte lies */
static size_t decode_complex_liquidity_seeking_event_notification_message(ComplexLiquiditySeekingEventNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strategy_id[i] = wire[at++]; }
  record->event_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->event_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->matched_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->imbalance_quantity_signed[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->attributable_id[i] = wire[at++]; }
  record->origin = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = wire[at++]; }

  return at;
}

/* every field of Complex Liquidity Seeking Event Notification Message lies on the wire at its own offset */
static void lies_complex_liquidity_seeking_event_notification_message(const ComplexLiquiditySeekingEventNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->strategy_id[i]); }
  assert(wire[at + 8] == record->event_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 9 + i] == record->event_id[i]); }
  assert(wire[at + 13] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->matched_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->imbalance_quantity_signed[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->attributable_id[i]); }
  assert(wire[at + 34] == record->origin);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 35 + i] == record->reserved_7[i]); }
}

/* what was read of Complex Liquidity Seeking Event Notification Message is what was written, byte for byte */
static void equal_complex_liquidity_seeking_event_notification_message(const ComplexLiquiditySeekingEventNotificationMessage *read, const ComplexLiquiditySeekingEventNotificationMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strategy_id[i] == written->strategy_id[i]); }
  assert(read->event_type == written->event_type);
  for (size_t i = 0; i < 4; i++) { assert(read->event_id[i] == written->event_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->price_long[i] == written->price_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->matched_quantity[i] == written->matched_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->imbalance_quantity_signed[i] == written->imbalance_quantity_signed[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->attributable_id[i] == written->attributable_id[i]); }
  assert(read->origin == written->origin);
  for (size_t i = 0; i < 7; i++) { assert(read->reserved_7[i] == written->reserved_7[i]); }
}

/* Complex Liquidity Seeking Event Notification Message: written and read back, then read and written back */
static void check_complex_liquidity_seeking_event_notification_message(void) {
  ComplexLiquiditySeekingEventNotificationMessage sent;
  ComplexLiquiditySeekingEventNotificationMessage got;
  uint8_t wire[42];
  uint8_t again[42];

  any_complex_liquidity_seeking_event_notification_message(&sent);
  assert(encode_complex_liquidity_seeking_event_notification_message(&sent, wire, 0) == 42);
  lies_complex_liquidity_seeking_event_notification_message(&sent, wire, 0);
  assert(decode_complex_liquidity_seeking_event_notification_message(&got, wire, 0) == 42);
  equal_complex_liquidity_seeking_event_notification_message(&got, &sent);

  for (size_t i = 0; i < 42; i++) { wire[i] = arbitrary(); }
  assert(decode_complex_liquidity_seeking_event_notification_message(&got, wire, 0) == 42);
  assert(encode_complex_liquidity_seeking_event_notification_message(&got, again, 0) == 42);
  for (size_t i = 0; i < 42; i++) { assert(again[i] == wire[i]); }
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

/* ---- Theoretical Settlement Reference Price Notification Message: 110 bytes ---- */

/* This message format will be used to notify firms of the current state and Theoretical Settlement Reference Price (TSRP) or Final Settlement Reference Price (FSRP) of each option involved in settlement, on the settlement day, until the Final Settlement Price is determined. */
typedef struct {
  uint8_t nanoseconds[4];                   /* bytes 0 to 3 */
  uint8_t product_id[4];                    /* bytes 4 to 7 */
  uint8_t underlying_symbol[11];            /* bytes 8 to 18 */
  uint8_t security_symbol[6];               /* bytes 19 to 24 */
  uint8_t expiration_date[8];               /* bytes 25 to 32 */
  uint8_t strike_price[4];                  /* bytes 33 to 36 */
  uint8_t call_or_put;                      /* byte 37 */
  uint8_t option_state;                     /* byte 38 */
  uint8_t prior_day_reference_price[4];     /* bytes 39 to 42 */
  uint8_t settlement_reference_price[4];    /* bytes 43 to 46 */
  uint8_t settlement_reference_price_type;  /* byte 47 */
  uint8_t sao_buy_quantity_1[4];            /* bytes 48 to 51 */
  uint8_t sao_sell_quantity_1[4];           /* bytes 52 to 55 */
  uint8_t sao_buy_quantity_2[4];            /* bytes 56 to 59 */
  uint8_t sao_sell_quantity_2[4];           /* bytes 60 to 63 */
  uint8_t non_sao_buy_quantity[4];          /* bytes 64 to 67 */
  uint8_t non_sao_sell_quantity[4];         /* bytes 68 to 71 */
  uint8_t total_buy_quantity[4];            /* bytes 72 to 75 */
  uint8_t total_sell_quantity[4];           /* bytes 76 to 79 */
  uint8_t imbalance_side;                   /* byte 80 */
  uint8_t imbalance_quantity_unsigned[4];   /* bytes 81 to 84 */
  uint8_t must_fill_quantity[4];            /* bytes 85 to 88 */
  uint8_t matched_quantity[4];              /* bytes 89 to 92 */
  uint8_t opening_condition;                /* byte 93 */
  uint8_t mbb[4];                           /* bytes 94 to 97 */
  uint8_t mbo[4];                           /* bytes 98 to 101 */
  uint8_t reserved_8[8];                    /* bytes 102 to 109 */
} TheoreticalSettlementReferencePriceNotificationMessage;

/* any Theoretical Settlement Reference Price Notification Message at all: every byte one the checker chooses */
static void any_theoretical_settlement_reference_price_notification_message(TheoreticalSettlementReferencePriceNotificationMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->underlying_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->security_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->expiration_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  record->call_or_put = arbitrary();
  record->option_state = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->prior_day_reference_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->settlement_reference_price[i] = arbitrary(); }
  record->settlement_reference_price_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sao_buy_quantity_1[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sao_sell_quantity_1[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sao_buy_quantity_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sao_sell_quantity_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->non_sao_buy_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->non_sao_sell_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_buy_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_sell_quantity[i] = arbitrary(); }
  record->imbalance_side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->imbalance_quantity_unsigned[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->must_fill_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->matched_quantity[i] = arbitrary(); }
  record->opening_condition = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->mbb[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mbo[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
}

/* Theoretical Settlement Reference Price Notification Message to the wire: 110 bytes from at, returning where the next byte goes */
static size_t encode_theoretical_settlement_reference_price_notification_message(const TheoreticalSettlementReferencePriceNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->underlying_symbol[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->security_symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expiration_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  wire[at++] = record->call_or_put;
  wire[at++] = record->option_state;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->prior_day_reference_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->settlement_reference_price[i]; }
  wire[at++] = record->settlement_reference_price_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sao_buy_quantity_1[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sao_sell_quantity_1[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sao_buy_quantity_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sao_sell_quantity_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->non_sao_buy_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->non_sao_sell_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_buy_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_sell_quantity[i]; }
  wire[at++] = record->imbalance_side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->imbalance_quantity_unsigned[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->must_fill_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->matched_quantity[i]; }
  wire[at++] = record->opening_condition;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mbb[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mbo[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }

  return at;
}

/* Theoretical Settlement Reference Price Notification Message off the wire: 110 bytes from at, returning where the next byte lies */
static size_t decode_theoretical_settlement_reference_price_notification_message(TheoreticalSettlementReferencePriceNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->underlying_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->security_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->expiration_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  record->call_or_put = wire[at++];
  record->option_state = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->prior_day_reference_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->settlement_reference_price[i] = wire[at++]; }
  record->settlement_reference_price_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sao_buy_quantity_1[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sao_sell_quantity_1[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sao_buy_quantity_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sao_sell_quantity_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->non_sao_buy_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->non_sao_sell_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_buy_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_sell_quantity[i] = wire[at++]; }
  record->imbalance_side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->imbalance_quantity_unsigned[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->must_fill_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->matched_quantity[i] = wire[at++]; }
  record->opening_condition = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->mbb[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mbo[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }

  return at;
}

/* every field of Theoretical Settlement Reference Price Notification Message lies on the wire at its own offset */
static void lies_theoretical_settlement_reference_price_notification_message(const TheoreticalSettlementReferencePriceNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 8 + i] == record->underlying_symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 19 + i] == record->security_symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 25 + i] == record->expiration_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->strike_price[i]); }
  assert(wire[at + 37] == record->call_or_put);
  assert(wire[at + 38] == record->option_state);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 39 + i] == record->prior_day_reference_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 43 + i] == record->settlement_reference_price[i]); }
  assert(wire[at + 47] == record->settlement_reference_price_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 48 + i] == record->sao_buy_quantity_1[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->sao_sell_quantity_1[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 56 + i] == record->sao_buy_quantity_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 60 + i] == record->sao_sell_quantity_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 64 + i] == record->non_sao_buy_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 68 + i] == record->non_sao_sell_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 72 + i] == record->total_buy_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 76 + i] == record->total_sell_quantity[i]); }
  assert(wire[at + 80] == record->imbalance_side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 81 + i] == record->imbalance_quantity_unsigned[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 85 + i] == record->must_fill_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 89 + i] == record->matched_quantity[i]); }
  assert(wire[at + 93] == record->opening_condition);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 94 + i] == record->mbb[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 98 + i] == record->mbo[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 102 + i] == record->reserved_8[i]); }
}

/* what was read of Theoretical Settlement Reference Price Notification Message is what was written, byte for byte */
static void equal_theoretical_settlement_reference_price_notification_message(const TheoreticalSettlementReferencePriceNotificationMessage *read, const TheoreticalSettlementReferencePriceNotificationMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->underlying_symbol[i] == written->underlying_symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->security_symbol[i] == written->security_symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->expiration_date[i] == written->expiration_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  assert(read->call_or_put == written->call_or_put);
  assert(read->option_state == written->option_state);
  for (size_t i = 0; i < 4; i++) { assert(read->prior_day_reference_price[i] == written->prior_day_reference_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->settlement_reference_price[i] == written->settlement_reference_price[i]); }
  assert(read->settlement_reference_price_type == written->settlement_reference_price_type);
  for (size_t i = 0; i < 4; i++) { assert(read->sao_buy_quantity_1[i] == written->sao_buy_quantity_1[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sao_sell_quantity_1[i] == written->sao_sell_quantity_1[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sao_buy_quantity_2[i] == written->sao_buy_quantity_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sao_sell_quantity_2[i] == written->sao_sell_quantity_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->non_sao_buy_quantity[i] == written->non_sao_buy_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->non_sao_sell_quantity[i] == written->non_sao_sell_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_buy_quantity[i] == written->total_buy_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_sell_quantity[i] == written->total_sell_quantity[i]); }
  assert(read->imbalance_side == written->imbalance_side);
  for (size_t i = 0; i < 4; i++) { assert(read->imbalance_quantity_unsigned[i] == written->imbalance_quantity_unsigned[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->must_fill_quantity[i] == written->must_fill_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->matched_quantity[i] == written->matched_quantity[i]); }
  assert(read->opening_condition == written->opening_condition);
  for (size_t i = 0; i < 4; i++) { assert(read->mbb[i] == written->mbb[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mbo[i] == written->mbo[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
}

/* Theoretical Settlement Reference Price Notification Message: written and read back, then read and written back */
static void check_theoretical_settlement_reference_price_notification_message(void) {
  TheoreticalSettlementReferencePriceNotificationMessage sent;
  TheoreticalSettlementReferencePriceNotificationMessage got;
  uint8_t wire[110];
  uint8_t again[110];

  any_theoretical_settlement_reference_price_notification_message(&sent);
  assert(encode_theoretical_settlement_reference_price_notification_message(&sent, wire, 0) == 110);
  lies_theoretical_settlement_reference_price_notification_message(&sent, wire, 0);
  assert(decode_theoretical_settlement_reference_price_notification_message(&got, wire, 0) == 110);
  equal_theoretical_settlement_reference_price_notification_message(&got, &sent);

  for (size_t i = 0; i < 110; i++) { wire[i] = arbitrary(); }
  assert(decode_theoretical_settlement_reference_price_notification_message(&got, wire, 0) == 110);
  assert(encode_theoretical_settlement_reference_price_notification_message(&got, again, 0) == 110);
  for (size_t i = 0; i < 110; i++) { assert(again[i] == wire[i]); }
}

/* ---- Theoretical Settlement Price Notification Message: 32 bytes ------------- */

/* This message format will be used to notify firms of the Theoretical Settlement Price, on the settlement day, until the Final Settlement Price is determined. */
typedef struct {
  uint8_t nanoseconds[4];                   /* bytes 0 to 3 */
  uint8_t settlement_symbol[8];             /* bytes 4 to 11 */
  uint8_t theoretical_settlement_price[4];  /* bytes 12 to 15 */
  uint8_t reserved_16[16];                  /* bytes 16 to 31 */
} TheoreticalSettlementPriceNotificationMessage;

/* any Theoretical Settlement Price Notification Message at all: every byte one the checker chooses */
static void any_theoretical_settlement_price_notification_message(TheoreticalSettlementPriceNotificationMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->settlement_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->theoretical_settlement_price[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->reserved_16[i] = arbitrary(); }
}

/* Theoretical Settlement Price Notification Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_theoretical_settlement_price_notification_message(const TheoreticalSettlementPriceNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->theoretical_settlement_price[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->reserved_16[i]; }

  return at;
}

/* Theoretical Settlement Price Notification Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_theoretical_settlement_price_notification_message(TheoreticalSettlementPriceNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->settlement_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->theoretical_settlement_price[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->reserved_16[i] = wire[at++]; }

  return at;
}

/* every field of Theoretical Settlement Price Notification Message lies on the wire at its own offset */
static void lies_theoretical_settlement_price_notification_message(const TheoreticalSettlementPriceNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->settlement_symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->theoretical_settlement_price[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 16 + i] == record->reserved_16[i]); }
}

/* what was read of Theoretical Settlement Price Notification Message is what was written, byte for byte */
static void equal_theoretical_settlement_price_notification_message(const TheoreticalSettlementPriceNotificationMessage *read, const TheoreticalSettlementPriceNotificationMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_symbol[i] == written->settlement_symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->theoretical_settlement_price[i] == written->theoretical_settlement_price[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->reserved_16[i] == written->reserved_16[i]); }
}

/* Theoretical Settlement Price Notification Message: written and read back, then read and written back */
static void check_theoretical_settlement_price_notification_message(void) {
  TheoreticalSettlementPriceNotificationMessage sent;
  TheoreticalSettlementPriceNotificationMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_theoretical_settlement_price_notification_message(&sent);
  assert(encode_theoretical_settlement_price_notification_message(&sent, wire, 0) == 32);
  lies_theoretical_settlement_price_notification_message(&sent, wire, 0);
  assert(decode_theoretical_settlement_price_notification_message(&got, wire, 0) == 32);
  equal_theoretical_settlement_price_notification_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_theoretical_settlement_price_notification_message(&got, wire, 0) == 32);
  assert(encode_theoretical_settlement_price_notification_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Refresh Request Message: 1 byte ----------------------------------------- */

/* Sent by the firm over the AIS Retransmission Interface (SesM Unsequenced Data Packet) to request a Last Value Refresh of a particular data set identified by Refresh Message Type. */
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
  check_simple_series_update_message();
  check_system_state_message();
  check_simple_liquidity_seeking_event_notification_message();
  check_complex_liquidity_seeking_event_notification_message();
  check_underlying_trading_status_notification_message();
  check_theoretical_settlement_reference_price_notification_message();
  check_theoretical_settlement_price_notification_message();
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
