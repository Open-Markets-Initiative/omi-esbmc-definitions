// euronext/optiq/streampro/Euronext_Optiq_StreamPro_v6_67.c
/*
 * Euronext Stream Pro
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

/* ---- Start Of Day Message: 10 bytes ------------------------------------------ */

/* StartOfDayMessage */
typedef struct {
  uint8_t md_seq_num[8];           /* bytes 0 to 7 */
  uint8_t session_trading_day[2];  /* bytes 8 to 9 */
} StartOfDayMessage;

/* any Start Of Day Message at all: every byte one the checker chooses */
static void any_start_of_day_message(StartOfDayMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->md_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->session_trading_day[i] = arbitrary(); }
}

/* Start Of Day Message to the wire: 10 bytes from at, returning where the next byte goes */
static size_t encode_start_of_day_message(const StartOfDayMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_seq_num[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->session_trading_day[i]; }

  return at;
}

/* Start Of Day Message off the wire: 10 bytes from at, returning where the next byte lies */
static size_t decode_start_of_day_message(StartOfDayMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->md_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->session_trading_day[i] = wire[at++]; }

  return at;
}

/* every field of Start Of Day Message lies on the wire at its own offset */
static void lies_start_of_day_message(const StartOfDayMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->md_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->session_trading_day[i]); }
}

/* what was read of Start Of Day Message is what was written, byte for byte */
static void equal_start_of_day_message(const StartOfDayMessage *read, const StartOfDayMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->md_seq_num[i] == written->md_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->session_trading_day[i] == written->session_trading_day[i]); }
}

/* Start Of Day Message: written and read back, then read and written back */
static void check_start_of_day_message(void) {
  StartOfDayMessage sent;
  StartOfDayMessage got;
  uint8_t wire[10];
  uint8_t again[10];

  any_start_of_day_message(&sent);
  assert(encode_start_of_day_message(&sent, wire, 0) == 10);
  lies_start_of_day_message(&sent, wire, 0);
  assert(decode_start_of_day_message(&got, wire, 0) == 10);
  equal_start_of_day_message(&got, &sent);

  for (size_t i = 0; i < 10; i++) { wire[i] = arbitrary(); }
  assert(decode_start_of_day_message(&got, wire, 0) == 10);
  assert(encode_start_of_day_message(&got, again, 0) == 10);
  for (size_t i = 0; i < 10; i++) { assert(again[i] == wire[i]); }
}

/* ---- End Of Day Message: 10 bytes -------------------------------------------- */

/* EndOfDayMessage */
typedef struct {
  uint8_t md_seq_num[8];           /* bytes 0 to 7 */
  uint8_t session_trading_day[2];  /* bytes 8 to 9 */
} EndOfDayMessage;

/* any End Of Day Message at all: every byte one the checker chooses */
static void any_end_of_day_message(EndOfDayMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->md_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->session_trading_day[i] = arbitrary(); }
}

/* End Of Day Message to the wire: 10 bytes from at, returning where the next byte goes */
static size_t encode_end_of_day_message(const EndOfDayMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_seq_num[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->session_trading_day[i]; }

  return at;
}

/* End Of Day Message off the wire: 10 bytes from at, returning where the next byte lies */
static size_t decode_end_of_day_message(EndOfDayMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->md_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->session_trading_day[i] = wire[at++]; }

  return at;
}

/* every field of End Of Day Message lies on the wire at its own offset */
static void lies_end_of_day_message(const EndOfDayMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->md_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->session_trading_day[i]); }
}

/* what was read of End Of Day Message is what was written, byte for byte */
static void equal_end_of_day_message(const EndOfDayMessage *read, const EndOfDayMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->md_seq_num[i] == written->md_seq_num[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->session_trading_day[i] == written->session_trading_day[i]); }
}

/* End Of Day Message: written and read back, then read and written back */
static void check_end_of_day_message(void) {
  EndOfDayMessage sent;
  EndOfDayMessage got;
  uint8_t wire[10];
  uint8_t again[10];

  any_end_of_day_message(&sent);
  assert(encode_end_of_day_message(&sent, wire, 0) == 10);
  lies_end_of_day_message(&sent, wire, 0);
  assert(decode_end_of_day_message(&got, wire, 0) == 10);
  equal_end_of_day_message(&got, &sent);

  for (size_t i = 0; i < 10; i++) { wire[i] = arbitrary(); }
  assert(decode_end_of_day_message(&got, wire, 0) == 10);
  assert(encode_end_of_day_message(&got, again, 0) == 10);
  for (size_t i = 0; i < 10; i++) { assert(again[i] == wire[i]); }
}

/* ---- Health Status Message: 16 bytes ----------------------------------------- */

/* HealthStatusMessage */
typedef struct {
  uint8_t md_seq_num[8];  /* bytes 0 to 7 */
  uint8_t event_time[8];  /* bytes 8 to 15 */
} HealthStatusMessage;

/* any Health Status Message at all: every byte one the checker chooses */
static void any_health_status_message(HealthStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->md_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->event_time[i] = arbitrary(); }
}

/* Health Status Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_health_status_message(const HealthStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->event_time[i]; }

  return at;
}

/* Health Status Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_health_status_message(HealthStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->md_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->event_time[i] = wire[at++]; }

  return at;
}

/* every field of Health Status Message lies on the wire at its own offset */
static void lies_health_status_message(const HealthStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->md_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->event_time[i]); }
}

/* what was read of Health Status Message is what was written, byte for byte */
static void equal_health_status_message(const HealthStatusMessage *read, const HealthStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->md_seq_num[i] == written->md_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->event_time[i] == written->event_time[i]); }
}

/* Health Status Message: written and read back, then read and written back */
static void check_health_status_message(void) {
  HealthStatusMessage sent;
  HealthStatusMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_health_status_message(&sent);
  assert(encode_health_status_message(&sent, wire, 0) == 16);
  lies_health_status_message(&sent, wire, 0);
  assert(decode_health_status_message(&got, wire, 0) == 16);
  equal_health_status_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_health_status_message(&got, wire, 0) == 16);
  assert(encode_health_status_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Technical Notification Message: 30 bytes -------------------------------- */

/* TechnicalNotificationMessage */
typedef struct {
  uint8_t md_seq_num_optional[8];        /* bytes 0 to 7 */
  uint8_t technical_notification_type;   /* byte 8 */
  uint8_t rebroadcast_indicator;         /* byte 9 */
  uint8_t retransmission_start_time[8];  /* bytes 10 to 17 */
  uint8_t retransmission_end_time[8];    /* bytes 18 to 25 */
  uint8_t symbol_index_optional[4];      /* bytes 26 to 29 */
} TechnicalNotificationMessage;

/* any Technical Notification Message at all: every byte one the checker chooses */
static void any_technical_notification_message(TechnicalNotificationMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->md_seq_num_optional[i] = arbitrary(); }
  record->technical_notification_type = arbitrary();
  record->rebroadcast_indicator = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->retransmission_start_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->retransmission_end_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index_optional[i] = arbitrary(); }
}

/* Technical Notification Message to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_technical_notification_message(const TechnicalNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_seq_num_optional[i]; }
  wire[at++] = record->technical_notification_type;
  wire[at++] = record->rebroadcast_indicator;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->retransmission_start_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->retransmission_end_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index_optional[i]; }

  return at;
}

/* Technical Notification Message off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_technical_notification_message(TechnicalNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->md_seq_num_optional[i] = wire[at++]; }
  record->technical_notification_type = wire[at++];
  record->rebroadcast_indicator = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->retransmission_start_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->retransmission_end_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index_optional[i] = wire[at++]; }

  return at;
}

/* every field of Technical Notification Message lies on the wire at its own offset */
static void lies_technical_notification_message(const TechnicalNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->md_seq_num_optional[i]); }
  assert(wire[at + 8] == record->technical_notification_type);
  assert(wire[at + 9] == record->rebroadcast_indicator);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->retransmission_start_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->retransmission_end_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->symbol_index_optional[i]); }
}

/* what was read of Technical Notification Message is what was written, byte for byte */
static void equal_technical_notification_message(const TechnicalNotificationMessage *read, const TechnicalNotificationMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->md_seq_num_optional[i] == written->md_seq_num_optional[i]); }
  assert(read->technical_notification_type == written->technical_notification_type);
  assert(read->rebroadcast_indicator == written->rebroadcast_indicator);
  for (size_t i = 0; i < 8; i++) { assert(read->retransmission_start_time[i] == written->retransmission_start_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->retransmission_end_time[i] == written->retransmission_end_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index_optional[i] == written->symbol_index_optional[i]); }
}

/* Technical Notification Message: written and read back, then read and written back */
static void check_technical_notification_message(void) {
  TechnicalNotificationMessage sent;
  TechnicalNotificationMessage got;
  uint8_t wire[30];
  uint8_t again[30];

  any_technical_notification_message(&sent);
  assert(encode_technical_notification_message(&sent, wire, 0) == 30);
  lies_technical_notification_message(&sent, wire, 0);
  assert(decode_technical_notification_message(&got, wire, 0) == 30);
  equal_technical_notification_message(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_technical_notification_message(&got, wire, 0) == 30);
  assert(encode_technical_notification_message(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Group Size Encoding: 2 bytes -------------------------------------------- */

/* groupSizeEncoding */
typedef struct {
  uint8_t block_length_uint_8;  /* byte 0 */
  uint8_t num_in_group;         /* byte 1 */
} GroupSizeEncoding;

/* any Group Size Encoding at all: every byte one the checker chooses */
static void any_group_size_encoding(GroupSizeEncoding *record) {
  record->block_length_uint_8 = arbitrary();
  record->num_in_group = arbitrary();
}

/* Group Size Encoding to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_group_size_encoding(const GroupSizeEncoding *record, uint8_t *wire, size_t at) {
  wire[at++] = record->block_length_uint_8;
  wire[at++] = record->num_in_group;

  return at;
}

/* Group Size Encoding off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_group_size_encoding(GroupSizeEncoding *record, const uint8_t *wire, size_t at) {
  record->block_length_uint_8 = wire[at++];
  record->num_in_group = wire[at++];

  return at;
}

/* every field of Group Size Encoding lies on the wire at its own offset */
static void lies_group_size_encoding(const GroupSizeEncoding *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->block_length_uint_8);
  assert(wire[at + 1] == record->num_in_group);
}

/* what was read of Group Size Encoding is what was written, byte for byte */
static void equal_group_size_encoding(const GroupSizeEncoding *read, const GroupSizeEncoding *written) {
  assert(read->block_length_uint_8 == written->block_length_uint_8);
  assert(read->num_in_group == written->num_in_group);
}

/* Group Size Encoding: written and read back, then read and written back */
static void check_group_size_encoding(void) {
  GroupSizeEncoding sent;
  GroupSizeEncoding got;
  uint8_t wire[2];
  uint8_t again[2];

  any_group_size_encoding(&sent);
  assert(encode_group_size_encoding(&sent, wire, 0) == 2);
  lies_group_size_encoding(&sent, wire, 0);
  assert(decode_group_size_encoding(&got, wire, 0) == 2);
  equal_group_size_encoding(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_group_size_encoding(&got, wire, 0) == 2);
  assert(encode_group_size_encoding(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Real Time Index Message: 50 bytes --------------------------------------- */

/* RealTimeIndexMessage */
typedef struct {
  uint8_t md_seq_num[8];               /* bytes 0 to 7 */
  uint8_t rebroadcast_indicator;       /* byte 8 */
  uint8_t emm;                         /* byte 9 */
  uint8_t event_time[8];               /* bytes 10 to 17 */
  uint8_t symbol_index[4];             /* bytes 18 to 21 */
  uint8_t index_level[8];              /* bytes 22 to 29 */
  uint8_t pctg_of_capitalization[8];   /* bytes 30 to 37 */
  uint8_t prct_varfrom_prev_close[8];  /* bytes 38 to 45 */
  uint8_t num_traded_instruments[2];   /* bytes 46 to 47 */
  uint8_t index_level_type;            /* byte 48 */
  uint8_t index_price_code;            /* byte 49 */
} RealTimeIndexMessage;

/* any Real Time Index Message at all: every byte one the checker chooses */
static void any_real_time_index_message(RealTimeIndexMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->md_seq_num[i] = arbitrary(); }
  record->rebroadcast_indicator = arbitrary();
  record->emm = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->event_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->index_level[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->pctg_of_capitalization[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->prct_varfrom_prev_close[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->num_traded_instruments[i] = arbitrary(); }
  record->index_level_type = arbitrary();
  record->index_price_code = arbitrary();
}

/* Real Time Index Message to the wire: 50 bytes from at, returning where the next byte goes */
static size_t encode_real_time_index_message(const RealTimeIndexMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_seq_num[i]; }
  wire[at++] = record->rebroadcast_indicator;
  wire[at++] = record->emm;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->event_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->index_level[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->pctg_of_capitalization[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->prct_varfrom_prev_close[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->num_traded_instruments[i]; }
  wire[at++] = record->index_level_type;
  wire[at++] = record->index_price_code;

  return at;
}

/* Real Time Index Message off the wire: 50 bytes from at, returning where the next byte lies */
static size_t decode_real_time_index_message(RealTimeIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->md_seq_num[i] = wire[at++]; }
  record->rebroadcast_indicator = wire[at++];
  record->emm = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->event_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->index_level[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->pctg_of_capitalization[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->prct_varfrom_prev_close[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->num_traded_instruments[i] = wire[at++]; }
  record->index_level_type = wire[at++];
  record->index_price_code = wire[at++];

  return at;
}

/* every field of Real Time Index Message lies on the wire at its own offset */
static void lies_real_time_index_message(const RealTimeIndexMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->md_seq_num[i]); }
  assert(wire[at + 8] == record->rebroadcast_indicator);
  assert(wire[at + 9] == record->emm);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->event_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->symbol_index[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->index_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->pctg_of_capitalization[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->prct_varfrom_prev_close[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 46 + i] == record->num_traded_instruments[i]); }
  assert(wire[at + 48] == record->index_level_type);
  assert(wire[at + 49] == record->index_price_code);
}

/* what was read of Real Time Index Message is what was written, byte for byte */
static void equal_real_time_index_message(const RealTimeIndexMessage *read, const RealTimeIndexMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->md_seq_num[i] == written->md_seq_num[i]); }
  assert(read->rebroadcast_indicator == written->rebroadcast_indicator);
  assert(read->emm == written->emm);
  for (size_t i = 0; i < 8; i++) { assert(read->event_time[i] == written->event_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->index_level[i] == written->index_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->pctg_of_capitalization[i] == written->pctg_of_capitalization[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->prct_varfrom_prev_close[i] == written->prct_varfrom_prev_close[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->num_traded_instruments[i] == written->num_traded_instruments[i]); }
  assert(read->index_level_type == written->index_level_type);
  assert(read->index_price_code == written->index_price_code);
}

/* Real Time Index Message: written and read back, then read and written back */
static void check_real_time_index_message(void) {
  RealTimeIndexMessage sent;
  RealTimeIndexMessage got;
  uint8_t wire[50];
  uint8_t again[50];

  any_real_time_index_message(&sent);
  assert(encode_real_time_index_message(&sent, wire, 0) == 50);
  lies_real_time_index_message(&sent, wire, 0);
  assert(decode_real_time_index_message(&got, wire, 0) == 50);
  equal_real_time_index_message(&got, &sent);

  for (size_t i = 0; i < 50; i++) { wire[i] = arbitrary(); }
  assert(decode_real_time_index_message(&got, wire, 0) == 50);
  assert(encode_real_time_index_message(&got, again, 0) == 50);
  for (size_t i = 0; i < 50; i++) { assert(again[i] == wire[i]); }
}

/* ---- Index Summary Message: 126 bytes ---------------------------------------- */

/* IndexSummaryMessage */
typedef struct {
  uint8_t md_seq_num[8];                 /* bytes 0 to 7 */
  uint8_t rebroadcast_indicator;         /* byte 8 */
  uint8_t emm;                           /* byte 9 */
  uint8_t event_time[8];                 /* bytes 10 to 17 */
  uint8_t symbol_index[4];               /* bytes 18 to 21 */
  uint8_t opening_level[8];              /* bytes 22 to 29 */
  uint8_t opening_time[8];               /* bytes 30 to 37 */
  uint8_t confirmed_reference_level[8];  /* bytes 38 to 45 */
  uint8_t confirmed_reference_time[8];   /* bytes 46 to 53 */
  uint8_t closing_reference_level[8];    /* bytes 54 to 61 */
  uint8_t closing_reference_time[8];     /* bytes 62 to 69 */
  uint8_t prct_varfrom_prev_close[8];    /* bytes 70 to 77 */
  uint8_t high_level[8];                 /* bytes 78 to 85 */
  uint8_t high_time[8];                  /* bytes 86 to 93 */
  uint8_t low_level[8];                  /* bytes 94 to 101 */
  uint8_t low_time[8];                   /* bytes 102 to 109 */
  uint8_t liquidation_level[8];          /* bytes 110 to 117 */
  uint8_t liquidation_time[8];           /* bytes 118 to 125 */
} IndexSummaryMessage;

/* any Index Summary Message at all: every byte one the checker chooses */
static void any_index_summary_message(IndexSummaryMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->md_seq_num[i] = arbitrary(); }
  record->rebroadcast_indicator = arbitrary();
  record->emm = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->event_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->opening_level[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->opening_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->confirmed_reference_level[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->confirmed_reference_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->closing_reference_level[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->closing_reference_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->prct_varfrom_prev_close[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->high_level[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->high_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->low_level[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->low_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->liquidation_level[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->liquidation_time[i] = arbitrary(); }
}

/* Index Summary Message to the wire: 126 bytes from at, returning where the next byte goes */
static size_t encode_index_summary_message(const IndexSummaryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_seq_num[i]; }
  wire[at++] = record->rebroadcast_indicator;
  wire[at++] = record->emm;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->event_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->opening_level[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->opening_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->confirmed_reference_level[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->confirmed_reference_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->closing_reference_level[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->closing_reference_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->prct_varfrom_prev_close[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high_level[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low_level[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->liquidation_level[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->liquidation_time[i]; }

  return at;
}

/* Index Summary Message off the wire: 126 bytes from at, returning where the next byte lies */
static size_t decode_index_summary_message(IndexSummaryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->md_seq_num[i] = wire[at++]; }
  record->rebroadcast_indicator = wire[at++];
  record->emm = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->event_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->opening_level[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->opening_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->confirmed_reference_level[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->confirmed_reference_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->closing_reference_level[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->closing_reference_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->prct_varfrom_prev_close[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->high_level[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->high_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->low_level[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->low_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->liquidation_level[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->liquidation_time[i] = wire[at++]; }

  return at;
}

/* every field of Index Summary Message lies on the wire at its own offset */
static void lies_index_summary_message(const IndexSummaryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->md_seq_num[i]); }
  assert(wire[at + 8] == record->rebroadcast_indicator);
  assert(wire[at + 9] == record->emm);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->event_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->symbol_index[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->opening_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->opening_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->confirmed_reference_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->confirmed_reference_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 54 + i] == record->closing_reference_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 62 + i] == record->closing_reference_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 70 + i] == record->prct_varfrom_prev_close[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 78 + i] == record->high_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 86 + i] == record->high_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 94 + i] == record->low_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 102 + i] == record->low_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 110 + i] == record->liquidation_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 118 + i] == record->liquidation_time[i]); }
}

/* what was read of Index Summary Message is what was written, byte for byte */
static void equal_index_summary_message(const IndexSummaryMessage *read, const IndexSummaryMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->md_seq_num[i] == written->md_seq_num[i]); }
  assert(read->rebroadcast_indicator == written->rebroadcast_indicator);
  assert(read->emm == written->emm);
  for (size_t i = 0; i < 8; i++) { assert(read->event_time[i] == written->event_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->opening_level[i] == written->opening_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->opening_time[i] == written->opening_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->confirmed_reference_level[i] == written->confirmed_reference_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->confirmed_reference_time[i] == written->confirmed_reference_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->closing_reference_level[i] == written->closing_reference_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->closing_reference_time[i] == written->closing_reference_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->prct_varfrom_prev_close[i] == written->prct_varfrom_prev_close[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->high_level[i] == written->high_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->high_time[i] == written->high_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->low_level[i] == written->low_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->low_time[i] == written->low_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->liquidation_level[i] == written->liquidation_level[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->liquidation_time[i] == written->liquidation_time[i]); }
}

/* Index Summary Message: written and read back, then read and written back */
static void check_index_summary_message(void) {
  IndexSummaryMessage sent;
  IndexSummaryMessage got;
  uint8_t wire[126];
  uint8_t again[126];

  any_index_summary_message(&sent);
  assert(encode_index_summary_message(&sent, wire, 0) == 126);
  lies_index_summary_message(&sent, wire, 0);
  assert(decode_index_summary_message(&got, wire, 0) == 126);
  equal_index_summary_message(&got, &sent);

  for (size_t i = 0; i < 126; i++) { wire[i] = arbitrary(); }
  assert(decode_index_summary_message(&got, wire, 0) == 126);
  assert(encode_index_summary_message(&got, again, 0) == 126);
  for (size_t i = 0; i < 126; i++) { assert(again[i] == wire[i]); }
}

/* ---- Start Of Snapshot Message: 16 bytes ------------------------------------- */

/* StartOfSnapshotMessage */
typedef struct {
  uint8_t last_md_seq_num[8];  /* bytes 0 to 7 */
  uint8_t snapshot_time[8];    /* bytes 8 to 15 */
} StartOfSnapshotMessage;

/* any Start Of Snapshot Message at all: every byte one the checker chooses */
static void any_start_of_snapshot_message(StartOfSnapshotMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->last_md_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->snapshot_time[i] = arbitrary(); }
}

/* Start Of Snapshot Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_start_of_snapshot_message(const StartOfSnapshotMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_md_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->snapshot_time[i]; }

  return at;
}

/* Start Of Snapshot Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_start_of_snapshot_message(StartOfSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->last_md_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->snapshot_time[i] = wire[at++]; }

  return at;
}

/* every field of Start Of Snapshot Message lies on the wire at its own offset */
static void lies_start_of_snapshot_message(const StartOfSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->last_md_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->snapshot_time[i]); }
}

/* what was read of Start Of Snapshot Message is what was written, byte for byte */
static void equal_start_of_snapshot_message(const StartOfSnapshotMessage *read, const StartOfSnapshotMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->last_md_seq_num[i] == written->last_md_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->snapshot_time[i] == written->snapshot_time[i]); }
}

/* Start Of Snapshot Message: written and read back, then read and written back */
static void check_start_of_snapshot_message(void) {
  StartOfSnapshotMessage sent;
  StartOfSnapshotMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_start_of_snapshot_message(&sent);
  assert(encode_start_of_snapshot_message(&sent, wire, 0) == 16);
  lies_start_of_snapshot_message(&sent, wire, 0);
  assert(decode_start_of_snapshot_message(&got, wire, 0) == 16);
  equal_start_of_snapshot_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_start_of_snapshot_message(&got, wire, 0) == 16);
  assert(encode_start_of_snapshot_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- End Of Snapshot Message: 16 bytes --------------------------------------- */

/* EndOfSnapshotMessage */
typedef struct {
  uint8_t last_md_seq_num[8];  /* bytes 0 to 7 */
  uint8_t snapshot_time[8];    /* bytes 8 to 15 */
} EndOfSnapshotMessage;

/* any End Of Snapshot Message at all: every byte one the checker chooses */
static void any_end_of_snapshot_message(EndOfSnapshotMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->last_md_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->snapshot_time[i] = arbitrary(); }
}

/* End Of Snapshot Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_end_of_snapshot_message(const EndOfSnapshotMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_md_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->snapshot_time[i]; }

  return at;
}

/* End Of Snapshot Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_end_of_snapshot_message(EndOfSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->last_md_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->snapshot_time[i] = wire[at++]; }

  return at;
}

/* every field of End Of Snapshot Message lies on the wire at its own offset */
static void lies_end_of_snapshot_message(const EndOfSnapshotMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->last_md_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->snapshot_time[i]); }
}

/* what was read of End Of Snapshot Message is what was written, byte for byte */
static void equal_end_of_snapshot_message(const EndOfSnapshotMessage *read, const EndOfSnapshotMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->last_md_seq_num[i] == written->last_md_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->snapshot_time[i] == written->snapshot_time[i]); }
}

/* End Of Snapshot Message: written and read back, then read and written back */
static void check_end_of_snapshot_message(void) {
  EndOfSnapshotMessage sent;
  EndOfSnapshotMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_end_of_snapshot_message(&sent);
  assert(encode_end_of_snapshot_message(&sent, wire, 0) == 16);
  lies_end_of_snapshot_message(&sent, wire, 0);
  assert(decode_end_of_snapshot_message(&got, wire, 0) == 16);
  equal_end_of_snapshot_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_end_of_snapshot_message(&got, wire, 0) == 16);
  assert(encode_end_of_snapshot_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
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
  uint8_t optiq_segment_optional;          /* byte 789 */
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
  record->optiq_segment_optional = arbitrary();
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
  wire[at++] = record->optiq_segment_optional;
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
  record->optiq_segment_optional = wire[at++];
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
  assert(wire[at + 789] == record->optiq_segment_optional);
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
  assert(read->optiq_segment_optional == written->optiq_segment_optional);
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
  check_start_of_day_message();
  check_end_of_day_message();
  check_health_status_message();
  check_technical_notification_message();
  check_group_size_encoding();
  check_real_time_index_message();
  check_index_summary_message();
  check_start_of_snapshot_message();
  check_end_of_snapshot_message();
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
