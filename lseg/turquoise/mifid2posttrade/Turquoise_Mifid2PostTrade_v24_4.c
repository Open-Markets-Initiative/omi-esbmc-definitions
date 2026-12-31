// lseg/turquoise/mifid2posttrade/Turquoise_Mifid2PostTrade_v24_4.c
/*
 * London Stock Exchange MiFID II Post Trade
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

/* ---- Unit Header: 8 bytes ---------------------------------------------------- */

typedef struct {
  uint8_t length[2];           /* bytes 0 to 1 */
  uint8_t message_count;       /* byte 2 */
  uint8_t market_data_group;   /* byte 3 */
  uint8_t sequence_number[4];  /* bytes 4 to 7 */
} UnitHeader;

/* any Unit Header at all: every byte one the checker chooses */
static void any_unit_header(UnitHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->length[i] = arbitrary(); }
  record->message_count = arbitrary();
  record->market_data_group = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
}

/* Unit Header to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_unit_header(const UnitHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->length[i]; }
  wire[at++] = record->message_count;
  wire[at++] = record->market_data_group;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }

  return at;
}

/* Unit Header off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_unit_header(UnitHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->length[i] = wire[at++]; }
  record->message_count = wire[at++];
  record->market_data_group = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Unit Header lies on the wire at its own offset */
static void lies_unit_header(const UnitHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->length[i]); }
  assert(wire[at + 2] == record->message_count);
  assert(wire[at + 3] == record->market_data_group);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->sequence_number[i]); }
}

/* what was read of Unit Header is what was written, byte for byte */
static void equal_unit_header(const UnitHeader *read, const UnitHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->length[i] == written->length[i]); }
  assert(read->message_count == written->message_count);
  assert(read->market_data_group == written->market_data_group);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
}

/* Unit Header: written and read back, then read and written back */
static void check_unit_header(void) {
  UnitHeader sent;
  UnitHeader got;
  uint8_t wire[8];
  uint8_t again[8];

  any_unit_header(&sent);
  assert(encode_unit_header(&sent, wire, 0) == 8);
  lies_unit_header(&sent, wire, 0);
  assert(decode_unit_header(&got, wire, 0) == 8);
  equal_unit_header(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_unit_header(&got, wire, 0) == 8);
  assert(encode_unit_header(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 3 bytes ------------------------------------------------- */

/* Gtp Udp Message Header */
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

/* ---- System Event Message: 11 bytes ------------------------------------------ */

/* Sent to indicate the start and end of the day. */
typedef struct {
  uint8_t timestamp[8];     /* bytes 0 to 7 */
  uint8_t event_code;       /* byte 8 */
  uint8_t source_venue[2];  /* bytes 9 to 10 */
} SystemEventMessage;

/* any System Event Message at all: every byte one the checker chooses */
static void any_system_event_message(SystemEventMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  record->event_code = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
}

/* System Event Message to the wire: 11 bytes from at, returning where the next byte goes */
static size_t encode_system_event_message(const SystemEventMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  wire[at++] = record->event_code;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }

  return at;
}

/* System Event Message off the wire: 11 bytes from at, returning where the next byte lies */
static size_t decode_system_event_message(SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  record->event_code = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }

  return at;
}

/* every field of System Event Message lies on the wire at its own offset */
static void lies_system_event_message(const SystemEventMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  assert(wire[at + 8] == record->event_code);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 9 + i] == record->source_venue[i]); }
}

/* what was read of System Event Message is what was written, byte for byte */
static void equal_system_event_message(const SystemEventMessage *read, const SystemEventMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  assert(read->event_code == written->event_code);
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
}

/* System Event Message: written and read back, then read and written back */
static void check_system_event_message(void) {
  SystemEventMessage sent;
  SystemEventMessage got;
  uint8_t wire[11];
  uint8_t again[11];

  any_system_event_message(&sent);
  assert(encode_system_event_message(&sent, wire, 0) == 11);
  lies_system_event_message(&sent, wire, 0);
  assert(decode_system_event_message(&got, wire, 0) == 11);
  equal_system_event_message(&got, &sent);

  for (size_t i = 0; i < 11; i++) { wire[i] = arbitrary(); }
  assert(decode_system_event_message(&got, wire, 0) == 11);
  assert(encode_system_event_message(&got, again, 0) == 11);
  for (size_t i = 0; i < 11; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instrument Directory Message: 138 bytes --------------------------------- */

/* Used to disseminate a common and limited set of data for all configured instrument types, except strategy instruments, on the real-time channels */
typedef struct {
  uint8_t timestamp[8];                           /* bytes 0 to 7 */
  uint8_t instrument[8];                          /* bytes 8 to 15 */
  uint8_t isin[12];                               /* bytes 16 to 27 */
  uint8_t allowed_book_types;                     /* byte 28 */
  uint8_t source_venue[2];                        /* bytes 29 to 30 */
  uint8_t venue_instrument_id[11];                /* bytes 31 to 41 */
  uint8_t tick_id[2];                             /* bytes 42 to 43 */
  uint8_t price_band_tolerances[8];               /* bytes 44 to 51 */
  uint8_t dynamic_circuit_breaker_tolerances[8];  /* bytes 52 to 59 */
  uint8_t static_circuit_breaker_tolerances[8];   /* bytes 60 to 67 */
  uint8_t segment[6];                             /* bytes 68 to 73 */
  uint8_t reserved_12[12];                        /* bytes 74 to 85 */
  uint8_t reserved_11[11];                        /* bytes 86 to 96 */
  uint8_t currency[3];                            /* bytes 97 to 99 */
  uint8_t reserved_1;                             /* byte 100 */
  uint8_t reserved_4[4];                          /* bytes 101 to 104 */
  uint8_t average_daily_turnover_adt[8];          /* bytes 105 to 112 */
  uint8_t reserved_8[8];                          /* bytes 113 to 120 */
  uint8_t second_reserved_1;                      /* byte 121 */
  uint8_t second_reserved_8[8];                   /* bytes 122 to 129 */
  uint8_t third_reserved_8[8];                    /* bytes 130 to 137 */
} InstrumentDirectoryMessage;

/* any Instrument Directory Message at all: every byte one the checker chooses */
static void any_instrument_directory_message(InstrumentDirectoryMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  record->allowed_book_types = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->venue_instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tick_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_band_tolerances[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->dynamic_circuit_breaker_tolerances[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->static_circuit_breaker_tolerances[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->reserved_11[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->average_daily_turnover_adt[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  record->second_reserved_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = arbitrary(); }
}

/* Instrument Directory Message to the wire: 138 bytes from at, returning where the next byte goes */
static size_t encode_instrument_directory_message(const InstrumentDirectoryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  wire[at++] = record->allowed_book_types;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->venue_instrument_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tick_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_band_tolerances[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->dynamic_circuit_breaker_tolerances[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->static_circuit_breaker_tolerances[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->segment[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->reserved_12[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->reserved_11[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->average_daily_turnover_adt[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  wire[at++] = record->second_reserved_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->second_reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->third_reserved_8[i]; }

  return at;
}

/* Instrument Directory Message off the wire: 138 bytes from at, returning where the next byte lies */
static size_t decode_instrument_directory_message(InstrumentDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  record->allowed_book_types = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->venue_instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tick_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_band_tolerances[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->dynamic_circuit_breaker_tolerances[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->static_circuit_breaker_tolerances[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->reserved_11[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->average_daily_turnover_adt[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  record->second_reserved_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = wire[at++]; }

  return at;
}

/* every field of Instrument Directory Message lies on the wire at its own offset */
static void lies_instrument_directory_message(const InstrumentDirectoryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 16 + i] == record->isin[i]); }
  assert(wire[at + 28] == record->allowed_book_types);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 29 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 31 + i] == record->venue_instrument_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 42 + i] == record->tick_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->price_band_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->dynamic_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->static_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 68 + i] == record->segment[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 74 + i] == record->reserved_12[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 86 + i] == record->reserved_11[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 97 + i] == record->currency[i]); }
  assert(wire[at + 100] == record->reserved_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 101 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 105 + i] == record->average_daily_turnover_adt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 113 + i] == record->reserved_8[i]); }
  assert(wire[at + 121] == record->second_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 122 + i] == record->second_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 130 + i] == record->third_reserved_8[i]); }
}

/* what was read of Instrument Directory Message is what was written, byte for byte */
static void equal_instrument_directory_message(const InstrumentDirectoryMessage *read, const InstrumentDirectoryMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  assert(read->allowed_book_types == written->allowed_book_types);
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->venue_instrument_id[i] == written->venue_instrument_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tick_id[i] == written->tick_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_band_tolerances[i] == written->price_band_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->dynamic_circuit_breaker_tolerances[i] == written->dynamic_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->static_circuit_breaker_tolerances[i] == written->static_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->segment[i] == written->segment[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->reserved_12[i] == written->reserved_12[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->reserved_11[i] == written->reserved_11[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->average_daily_turnover_adt[i] == written->average_daily_turnover_adt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  assert(read->second_reserved_1 == written->second_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(read->second_reserved_8[i] == written->second_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->third_reserved_8[i] == written->third_reserved_8[i]); }
}

/* Instrument Directory Message: written and read back, then read and written back */
static void check_instrument_directory_message(void) {
  InstrumentDirectoryMessage sent;
  InstrumentDirectoryMessage got;
  uint8_t wire[138];
  uint8_t again[138];

  any_instrument_directory_message(&sent);
  assert(encode_instrument_directory_message(&sent, wire, 0) == 138);
  lies_instrument_directory_message(&sent, wire, 0);
  assert(decode_instrument_directory_message(&got, wire, 0) == 138);
  equal_instrument_directory_message(&got, &sent);

  for (size_t i = 0; i < 138; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_directory_message(&got, wire, 0) == 138);
  assert(encode_instrument_directory_message(&got, again, 0) == 138);
  for (size_t i = 0; i < 138; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instrument Status Message: 27 bytes ------------------------------------- */

/* Used to communicate scheduled and unscheduled session changes */
typedef struct {
  uint8_t timestamp[8];           /* bytes 0 to 7 */
  uint8_t instrument[8];          /* bytes 8 to 15 */
  uint8_t source_venue[2];        /* bytes 16 to 17 */
  uint8_t trading_status;         /* byte 18 */
  uint8_t session_change_reason;  /* byte 19 */
  uint8_t new_end_time[6];        /* bytes 20 to 25 */
  uint8_t order_book_type;        /* byte 26 */
} InstrumentStatusMessage;

/* any Instrument Status Message at all: every byte one the checker chooses */
static void any_instrument_status_message(InstrumentStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  record->trading_status = arbitrary();
  record->session_change_reason = arbitrary();
  for (size_t i = 0; i < 6; i++) { record->new_end_time[i] = arbitrary(); }
  record->order_book_type = arbitrary();
}

/* Instrument Status Message to the wire: 27 bytes from at, returning where the next byte goes */
static size_t encode_instrument_status_message(const InstrumentStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  wire[at++] = record->trading_status;
  wire[at++] = record->session_change_reason;
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->new_end_time[i]; }
  wire[at++] = record->order_book_type;

  return at;
}

/* Instrument Status Message off the wire: 27 bytes from at, returning where the next byte lies */
static size_t decode_instrument_status_message(InstrumentStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  record->trading_status = wire[at++];
  record->session_change_reason = wire[at++];
  for (size_t i = 0; i < 6; i++) { record->new_end_time[i] = wire[at++]; }
  record->order_book_type = wire[at++];

  return at;
}

/* every field of Instrument Status Message lies on the wire at its own offset */
static void lies_instrument_status_message(const InstrumentStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->source_venue[i]); }
  assert(wire[at + 18] == record->trading_status);
  assert(wire[at + 19] == record->session_change_reason);
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 20 + i] == record->new_end_time[i]); }
  assert(wire[at + 26] == record->order_book_type);
}

/* what was read of Instrument Status Message is what was written, byte for byte */
static void equal_instrument_status_message(const InstrumentStatusMessage *read, const InstrumentStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  assert(read->trading_status == written->trading_status);
  assert(read->session_change_reason == written->session_change_reason);
  for (size_t i = 0; i < 6; i++) { assert(read->new_end_time[i] == written->new_end_time[i]); }
  assert(read->order_book_type == written->order_book_type);
}

/* Instrument Status Message: written and read back, then read and written back */
static void check_instrument_status_message(void) {
  InstrumentStatusMessage sent;
  InstrumentStatusMessage got;
  uint8_t wire[27];
  uint8_t again[27];

  any_instrument_status_message(&sent);
  assert(encode_instrument_status_message(&sent, wire, 0) == 27);
  lies_instrument_status_message(&sent, wire, 0);
  assert(decode_instrument_status_message(&got, wire, 0) == 27);
  equal_instrument_status_message(&got, &sent);

  for (size_t i = 0; i < 27; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_status_message(&got, wire, 0) == 27);
  assert(encode_instrument_status_message(&got, again, 0) == 27);
  for (size_t i = 0; i < 27; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mifid Ii Trade Message: 283 bytes --------------------------------------- */

/* Sent to represent different types of MiFID compliant trades published by markets */
typedef struct {
  uint8_t timestamp[8];                            /* bytes 0 to 7 */
  uint8_t source_venue[2];                         /* bytes 8 to 9 */
  uint8_t instrument[8];                           /* bytes 10 to 17 */
  uint8_t transaction_identification_code[52];     /* bytes 18 to 69 */
  uint8_t trade_type;                              /* byte 70 */
  uint8_t auction_type;                            /* byte 71 */
  uint8_t mi_fid_price[20];                        /* bytes 72 to 91 */
  uint8_t mi_fid_quantity[20];                     /* bytes 92 to 111 */
  uint8_t trading_date_and_time[27];               /* bytes 112 to 138 */
  uint8_t instrument_identification_code_type[4];  /* bytes 139 to 142 */
  uint8_t instrument_identification_code[12];      /* bytes 143 to 154 */
  uint8_t price_notation[4];                       /* bytes 155 to 158 */
  uint8_t price_major_currency[3];                 /* bytes 159 to 161 */
  uint8_t notional_amount[20];                     /* bytes 162 to 181 */
  uint8_t notional_currency[3];                    /* bytes 182 to 184 */
  uint8_t venue_of_execution[4];                   /* bytes 185 to 188 */
  uint8_t publication_date_and_time[27];           /* bytes 189 to 215 */
  uint8_t pt_ref_price_waiver_flag[4];             /* bytes 216 to 219 */
  uint8_t reserved_4[4];                           /* bytes 220 to 223 */
  uint8_t market_closing_price_flag[4];            /* bytes 224 to 227 */
  uint8_t pt_algo_trade[4];                        /* bytes 228 to 231 */
  uint8_t pt_cancellation_flag[4];                 /* bytes 232 to 235 */
  uint8_t pt_amendment_flag[4];                    /* bytes 236 to 239 */
  uint8_t reserved_1;                              /* byte 240 */
  uint8_t reserved_3[3];                           /* bytes 241 to 243 */
  uint8_t reserved_20[20];                         /* bytes 244 to 263 */
  uint8_t second_reserved_4[4];                    /* bytes 264 to 267 */
  uint8_t trade_qualifier;                         /* byte 268 */
  uint8_t market_mechanism;                        /* byte 269 */
  uint8_t trading_mode;                            /* byte 270 */
  uint8_t transaction_category;                    /* byte 271 */
  uint8_t negotiation_indicator;                   /* byte 272 */
  uint8_t agency_cross_indicator;                  /* byte 273 */
  uint8_t modification_indicator;                  /* byte 274 */
  uint8_t reference_price_indicator;               /* byte 275 */
  uint8_t special_dividend_indicator;              /* byte 276 */
  uint8_t off_book_automated_indicator;            /* byte 277 */
  uint8_t price_formation_indicator;               /* byte 278 */
  uint8_t algorithmic_indicator;                   /* byte 279 */
  uint8_t post_trade_deferral_reason;              /* byte 280 */
  uint8_t deferral_enrichment_type;                /* byte 281 */
  uint8_t duplicative_indicator;                   /* byte 282 */
} MifidIiTradeMessage;

/* any Mifid Ii Trade Message at all: every byte one the checker chooses */
static void any_mifid_ii_trade_message(MifidIiTradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = arbitrary(); }
  record->trade_type = arbitrary();
  record->auction_type = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->mi_fid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->mi_fid_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 27; i++) { record->trading_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_identification_code_type[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->price_major_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution[i] = arbitrary(); }
  for (size_t i = 0; i < 27; i++) { record->publication_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_ref_price_waiver_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_closing_price_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_algo_trade[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_cancellation_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_amendment_flag[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->reserved_20[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->second_reserved_4[i] = arbitrary(); }
  record->trade_qualifier = arbitrary();
  record->market_mechanism = arbitrary();
  record->trading_mode = arbitrary();
  record->transaction_category = arbitrary();
  record->negotiation_indicator = arbitrary();
  record->agency_cross_indicator = arbitrary();
  record->modification_indicator = arbitrary();
  record->reference_price_indicator = arbitrary();
  record->special_dividend_indicator = arbitrary();
  record->off_book_automated_indicator = arbitrary();
  record->price_formation_indicator = arbitrary();
  record->algorithmic_indicator = arbitrary();
  record->post_trade_deferral_reason = arbitrary();
  record->deferral_enrichment_type = arbitrary();
  record->duplicative_indicator = arbitrary();
}

/* Mifid Ii Trade Message to the wire: 283 bytes from at, returning where the next byte goes */
static size_t encode_mifid_ii_trade_message(const MifidIiTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 52; i++) { wire[at++] = record->transaction_identification_code[i]; }
  wire[at++] = record->trade_type;
  wire[at++] = record->auction_type;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mi_fid_price[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mi_fid_quantity[i]; }
  for (size_t i = 0; i < 27; i++) { wire[at++] = record->trading_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_identification_code_type[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->instrument_identification_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_notation[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->price_major_currency[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->notional_amount[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->notional_currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->venue_of_execution[i]; }
  for (size_t i = 0; i < 27; i++) { wire[at++] = record->publication_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_ref_price_waiver_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_closing_price_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_algo_trade[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_cancellation_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_amendment_flag[i]; }
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->reserved_3[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->reserved_20[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->second_reserved_4[i]; }
  wire[at++] = record->trade_qualifier;
  wire[at++] = record->market_mechanism;
  wire[at++] = record->trading_mode;
  wire[at++] = record->transaction_category;
  wire[at++] = record->negotiation_indicator;
  wire[at++] = record->agency_cross_indicator;
  wire[at++] = record->modification_indicator;
  wire[at++] = record->reference_price_indicator;
  wire[at++] = record->special_dividend_indicator;
  wire[at++] = record->off_book_automated_indicator;
  wire[at++] = record->price_formation_indicator;
  wire[at++] = record->algorithmic_indicator;
  wire[at++] = record->post_trade_deferral_reason;
  wire[at++] = record->deferral_enrichment_type;
  wire[at++] = record->duplicative_indicator;

  return at;
}

/* Mifid Ii Trade Message off the wire: 283 bytes from at, returning where the next byte lies */
static size_t decode_mifid_ii_trade_message(MifidIiTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = wire[at++]; }
  record->trade_type = wire[at++];
  record->auction_type = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->mi_fid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->mi_fid_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 27; i++) { record->trading_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_identification_code_type[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->price_major_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution[i] = wire[at++]; }
  for (size_t i = 0; i < 27; i++) { record->publication_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_ref_price_waiver_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_closing_price_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_algo_trade[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_cancellation_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_amendment_flag[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->reserved_20[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->second_reserved_4[i] = wire[at++]; }
  record->trade_qualifier = wire[at++];
  record->market_mechanism = wire[at++];
  record->trading_mode = wire[at++];
  record->transaction_category = wire[at++];
  record->negotiation_indicator = wire[at++];
  record->agency_cross_indicator = wire[at++];
  record->modification_indicator = wire[at++];
  record->reference_price_indicator = wire[at++];
  record->special_dividend_indicator = wire[at++];
  record->off_book_automated_indicator = wire[at++];
  record->price_formation_indicator = wire[at++];
  record->algorithmic_indicator = wire[at++];
  record->post_trade_deferral_reason = wire[at++];
  record->deferral_enrichment_type = wire[at++];
  record->duplicative_indicator = wire[at++];

  return at;
}

/* every field of Mifid Ii Trade Message lies on the wire at its own offset */
static void lies_mifid_ii_trade_message(const MifidIiTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 52; i++) { assert(wire[at + 18 + i] == record->transaction_identification_code[i]); }
  assert(wire[at + 70] == record->trade_type);
  assert(wire[at + 71] == record->auction_type);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 72 + i] == record->mi_fid_price[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 92 + i] == record->mi_fid_quantity[i]); }
  for (size_t i = 0; i < 27; i++) { assert(wire[at + 112 + i] == record->trading_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 139 + i] == record->instrument_identification_code_type[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 143 + i] == record->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 155 + i] == record->price_notation[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 159 + i] == record->price_major_currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 162 + i] == record->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 182 + i] == record->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 185 + i] == record->venue_of_execution[i]); }
  for (size_t i = 0; i < 27; i++) { assert(wire[at + 189 + i] == record->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 216 + i] == record->pt_ref_price_waiver_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 220 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 224 + i] == record->market_closing_price_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 228 + i] == record->pt_algo_trade[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 232 + i] == record->pt_cancellation_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 236 + i] == record->pt_amendment_flag[i]); }
  assert(wire[at + 240] == record->reserved_1);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 241 + i] == record->reserved_3[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 244 + i] == record->reserved_20[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 264 + i] == record->second_reserved_4[i]); }
  assert(wire[at + 268] == record->trade_qualifier);
  assert(wire[at + 269] == record->market_mechanism);
  assert(wire[at + 270] == record->trading_mode);
  assert(wire[at + 271] == record->transaction_category);
  assert(wire[at + 272] == record->negotiation_indicator);
  assert(wire[at + 273] == record->agency_cross_indicator);
  assert(wire[at + 274] == record->modification_indicator);
  assert(wire[at + 275] == record->reference_price_indicator);
  assert(wire[at + 276] == record->special_dividend_indicator);
  assert(wire[at + 277] == record->off_book_automated_indicator);
  assert(wire[at + 278] == record->price_formation_indicator);
  assert(wire[at + 279] == record->algorithmic_indicator);
  assert(wire[at + 280] == record->post_trade_deferral_reason);
  assert(wire[at + 281] == record->deferral_enrichment_type);
  assert(wire[at + 282] == record->duplicative_indicator);
}

/* what was read of Mifid Ii Trade Message is what was written, byte for byte */
static void equal_mifid_ii_trade_message(const MifidIiTradeMessage *read, const MifidIiTradeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 52; i++) { assert(read->transaction_identification_code[i] == written->transaction_identification_code[i]); }
  assert(read->trade_type == written->trade_type);
  assert(read->auction_type == written->auction_type);
  for (size_t i = 0; i < 20; i++) { assert(read->mi_fid_price[i] == written->mi_fid_price[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->mi_fid_quantity[i] == written->mi_fid_quantity[i]); }
  for (size_t i = 0; i < 27; i++) { assert(read->trading_date_and_time[i] == written->trading_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_identification_code_type[i] == written->instrument_identification_code_type[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->instrument_identification_code[i] == written->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_notation[i] == written->price_notation[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->price_major_currency[i] == written->price_major_currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->notional_amount[i] == written->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->notional_currency[i] == written->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->venue_of_execution[i] == written->venue_of_execution[i]); }
  for (size_t i = 0; i < 27; i++) { assert(read->publication_date_and_time[i] == written->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_ref_price_waiver_flag[i] == written->pt_ref_price_waiver_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_closing_price_flag[i] == written->market_closing_price_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_algo_trade[i] == written->pt_algo_trade[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_cancellation_flag[i] == written->pt_cancellation_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_amendment_flag[i] == written->pt_amendment_flag[i]); }
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 3; i++) { assert(read->reserved_3[i] == written->reserved_3[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->reserved_20[i] == written->reserved_20[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->second_reserved_4[i] == written->second_reserved_4[i]); }
  assert(read->trade_qualifier == written->trade_qualifier);
  assert(read->market_mechanism == written->market_mechanism);
  assert(read->trading_mode == written->trading_mode);
  assert(read->transaction_category == written->transaction_category);
  assert(read->negotiation_indicator == written->negotiation_indicator);
  assert(read->agency_cross_indicator == written->agency_cross_indicator);
  assert(read->modification_indicator == written->modification_indicator);
  assert(read->reference_price_indicator == written->reference_price_indicator);
  assert(read->special_dividend_indicator == written->special_dividend_indicator);
  assert(read->off_book_automated_indicator == written->off_book_automated_indicator);
  assert(read->price_formation_indicator == written->price_formation_indicator);
  assert(read->algorithmic_indicator == written->algorithmic_indicator);
  assert(read->post_trade_deferral_reason == written->post_trade_deferral_reason);
  assert(read->deferral_enrichment_type == written->deferral_enrichment_type);
  assert(read->duplicative_indicator == written->duplicative_indicator);
}

/* Mifid Ii Trade Message: written and read back, then read and written back */
static void check_mifid_ii_trade_message(void) {
  MifidIiTradeMessage sent;
  MifidIiTradeMessage got;
  uint8_t wire[283];
  uint8_t again[283];

  any_mifid_ii_trade_message(&sent);
  assert(encode_mifid_ii_trade_message(&sent, wire, 0) == 283);
  lies_mifid_ii_trade_message(&sent, wire, 0);
  assert(decode_mifid_ii_trade_message(&got, wire, 0) == 283);
  equal_mifid_ii_trade_message(&got, &sent);

  for (size_t i = 0; i < 283; i++) { wire[i] = arbitrary(); }
  assert(decode_mifid_ii_trade_message(&got, wire, 0) == 283);
  assert(encode_mifid_ii_trade_message(&got, again, 0) == 283);
  for (size_t i = 0; i < 283; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mi Fid Ii Trade Cross Message: 301 bytes -------------------------------- */

/* Sent to indicate a MiFID compliant cross trade */
typedef struct {
  uint8_t timestamp[8];                            /* bytes 0 to 7 */
  uint8_t source_venue[2];                         /* bytes 8 to 9 */
  uint8_t instrument[8];                           /* bytes 10 to 17 */
  uint8_t transaction_identification_code[52];     /* bytes 18 to 69 */
  uint8_t cross_id[20];                            /* bytes 70 to 89 */
  uint8_t cross_type;                              /* byte 90 */
  uint8_t mi_fid_price[20];                        /* bytes 91 to 110 */
  uint8_t mi_fid_quantity[20];                     /* bytes 111 to 130 */
  uint8_t trading_date_and_time[27];               /* bytes 131 to 157 */
  uint8_t instrument_identification_code_type[4];  /* bytes 158 to 161 */
  uint8_t instrument_identification_code[12];      /* bytes 162 to 173 */
  uint8_t price_notation[4];                       /* bytes 174 to 177 */
  uint8_t price_major_currency[3];                 /* bytes 178 to 180 */
  uint8_t notional_amount[20];                     /* bytes 181 to 200 */
  uint8_t notional_currency[3];                    /* bytes 201 to 203 */
  uint8_t venue_of_execution[4];                   /* bytes 204 to 207 */
  uint8_t publication_date_and_time[27];           /* bytes 208 to 234 */
  uint8_t reserved_4[4];                           /* bytes 235 to 238 */
  uint8_t nt_pre_trade_waiver_flag[4];             /* bytes 239 to 242 */
  uint8_t pt_algo_trade[4];                        /* bytes 243 to 246 */
  uint8_t second_reserved_4[4];                    /* bytes 247 to 250 */
  uint8_t pt_cancellation_flag[4];                 /* bytes 251 to 254 */
  uint8_t pt_amendment_flag[4];                    /* bytes 255 to 258 */
  uint8_t reserved_1;                              /* byte 259 */
  uint8_t reserved_3[3];                           /* bytes 260 to 262 */
  uint8_t reserved_20[20];                         /* bytes 263 to 282 */
  uint8_t third_reserved_4[4];                     /* bytes 283 to 286 */
  uint8_t market_mechanism;                        /* byte 287 */
  uint8_t trading_mode;                            /* byte 288 */
  uint8_t transaction_category;                    /* byte 289 */
  uint8_t negotiation_indicator;                   /* byte 290 */
  uint8_t agency_cross_indicator;                  /* byte 291 */
  uint8_t modification_indicator;                  /* byte 292 */
  uint8_t reference_price_indicator;               /* byte 293 */
  uint8_t special_dividend_indicator;              /* byte 294 */
  uint8_t off_book_automated_indicator;            /* byte 295 */
  uint8_t price_formation_indicator;               /* byte 296 */
  uint8_t algorithmic_indicator;                   /* byte 297 */
  uint8_t post_trade_deferral_reason;              /* byte 298 */
  uint8_t deferral_enrichment_type;                /* byte 299 */
  uint8_t duplicative_indicator;                   /* byte 300 */
} MiFidIiTradeCrossMessage;

/* any Mi Fid Ii Trade Cross Message at all: every byte one the checker chooses */
static void any_mi_fid_ii_trade_cross_message(MiFidIiTradeCrossMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->cross_id[i] = arbitrary(); }
  record->cross_type = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->mi_fid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->mi_fid_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 27; i++) { record->trading_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_identification_code_type[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->price_major_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution[i] = arbitrary(); }
  for (size_t i = 0; i < 27; i++) { record->publication_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->nt_pre_trade_waiver_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_algo_trade[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->second_reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_cancellation_flag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->pt_amendment_flag[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->reserved_20[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->third_reserved_4[i] = arbitrary(); }
  record->market_mechanism = arbitrary();
  record->trading_mode = arbitrary();
  record->transaction_category = arbitrary();
  record->negotiation_indicator = arbitrary();
  record->agency_cross_indicator = arbitrary();
  record->modification_indicator = arbitrary();
  record->reference_price_indicator = arbitrary();
  record->special_dividend_indicator = arbitrary();
  record->off_book_automated_indicator = arbitrary();
  record->price_formation_indicator = arbitrary();
  record->algorithmic_indicator = arbitrary();
  record->post_trade_deferral_reason = arbitrary();
  record->deferral_enrichment_type = arbitrary();
  record->duplicative_indicator = arbitrary();
}

/* Mi Fid Ii Trade Cross Message to the wire: 301 bytes from at, returning where the next byte goes */
static size_t encode_mi_fid_ii_trade_cross_message(const MiFidIiTradeCrossMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 52; i++) { wire[at++] = record->transaction_identification_code[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->cross_id[i]; }
  wire[at++] = record->cross_type;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mi_fid_price[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->mi_fid_quantity[i]; }
  for (size_t i = 0; i < 27; i++) { wire[at++] = record->trading_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_identification_code_type[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->instrument_identification_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_notation[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->price_major_currency[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->notional_amount[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->notional_currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->venue_of_execution[i]; }
  for (size_t i = 0; i < 27; i++) { wire[at++] = record->publication_date_and_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nt_pre_trade_waiver_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_algo_trade[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->second_reserved_4[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_cancellation_flag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->pt_amendment_flag[i]; }
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->reserved_3[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->reserved_20[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->third_reserved_4[i]; }
  wire[at++] = record->market_mechanism;
  wire[at++] = record->trading_mode;
  wire[at++] = record->transaction_category;
  wire[at++] = record->negotiation_indicator;
  wire[at++] = record->agency_cross_indicator;
  wire[at++] = record->modification_indicator;
  wire[at++] = record->reference_price_indicator;
  wire[at++] = record->special_dividend_indicator;
  wire[at++] = record->off_book_automated_indicator;
  wire[at++] = record->price_formation_indicator;
  wire[at++] = record->algorithmic_indicator;
  wire[at++] = record->post_trade_deferral_reason;
  wire[at++] = record->deferral_enrichment_type;
  wire[at++] = record->duplicative_indicator;

  return at;
}

/* Mi Fid Ii Trade Cross Message off the wire: 301 bytes from at, returning where the next byte lies */
static size_t decode_mi_fid_ii_trade_cross_message(MiFidIiTradeCrossMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 52; i++) { record->transaction_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->cross_id[i] = wire[at++]; }
  record->cross_type = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->mi_fid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->mi_fid_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 27; i++) { record->trading_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_identification_code_type[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->price_major_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->notional_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->notional_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->venue_of_execution[i] = wire[at++]; }
  for (size_t i = 0; i < 27; i++) { record->publication_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->nt_pre_trade_waiver_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_algo_trade[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->second_reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_cancellation_flag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->pt_amendment_flag[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->reserved_3[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->reserved_20[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->third_reserved_4[i] = wire[at++]; }
  record->market_mechanism = wire[at++];
  record->trading_mode = wire[at++];
  record->transaction_category = wire[at++];
  record->negotiation_indicator = wire[at++];
  record->agency_cross_indicator = wire[at++];
  record->modification_indicator = wire[at++];
  record->reference_price_indicator = wire[at++];
  record->special_dividend_indicator = wire[at++];
  record->off_book_automated_indicator = wire[at++];
  record->price_formation_indicator = wire[at++];
  record->algorithmic_indicator = wire[at++];
  record->post_trade_deferral_reason = wire[at++];
  record->deferral_enrichment_type = wire[at++];
  record->duplicative_indicator = wire[at++];

  return at;
}

/* every field of Mi Fid Ii Trade Cross Message lies on the wire at its own offset */
static void lies_mi_fid_ii_trade_cross_message(const MiFidIiTradeCrossMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 52; i++) { assert(wire[at + 18 + i] == record->transaction_identification_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 70 + i] == record->cross_id[i]); }
  assert(wire[at + 90] == record->cross_type);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 91 + i] == record->mi_fid_price[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 111 + i] == record->mi_fid_quantity[i]); }
  for (size_t i = 0; i < 27; i++) { assert(wire[at + 131 + i] == record->trading_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 158 + i] == record->instrument_identification_code_type[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 162 + i] == record->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 174 + i] == record->price_notation[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 178 + i] == record->price_major_currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 181 + i] == record->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 201 + i] == record->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 204 + i] == record->venue_of_execution[i]); }
  for (size_t i = 0; i < 27; i++) { assert(wire[at + 208 + i] == record->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 235 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 239 + i] == record->nt_pre_trade_waiver_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 243 + i] == record->pt_algo_trade[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 247 + i] == record->second_reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 251 + i] == record->pt_cancellation_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 255 + i] == record->pt_amendment_flag[i]); }
  assert(wire[at + 259] == record->reserved_1);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 260 + i] == record->reserved_3[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 263 + i] == record->reserved_20[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 283 + i] == record->third_reserved_4[i]); }
  assert(wire[at + 287] == record->market_mechanism);
  assert(wire[at + 288] == record->trading_mode);
  assert(wire[at + 289] == record->transaction_category);
  assert(wire[at + 290] == record->negotiation_indicator);
  assert(wire[at + 291] == record->agency_cross_indicator);
  assert(wire[at + 292] == record->modification_indicator);
  assert(wire[at + 293] == record->reference_price_indicator);
  assert(wire[at + 294] == record->special_dividend_indicator);
  assert(wire[at + 295] == record->off_book_automated_indicator);
  assert(wire[at + 296] == record->price_formation_indicator);
  assert(wire[at + 297] == record->algorithmic_indicator);
  assert(wire[at + 298] == record->post_trade_deferral_reason);
  assert(wire[at + 299] == record->deferral_enrichment_type);
  assert(wire[at + 300] == record->duplicative_indicator);
}

/* what was read of Mi Fid Ii Trade Cross Message is what was written, byte for byte */
static void equal_mi_fid_ii_trade_cross_message(const MiFidIiTradeCrossMessage *read, const MiFidIiTradeCrossMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 52; i++) { assert(read->transaction_identification_code[i] == written->transaction_identification_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->cross_id[i] == written->cross_id[i]); }
  assert(read->cross_type == written->cross_type);
  for (size_t i = 0; i < 20; i++) { assert(read->mi_fid_price[i] == written->mi_fid_price[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->mi_fid_quantity[i] == written->mi_fid_quantity[i]); }
  for (size_t i = 0; i < 27; i++) { assert(read->trading_date_and_time[i] == written->trading_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_identification_code_type[i] == written->instrument_identification_code_type[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->instrument_identification_code[i] == written->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_notation[i] == written->price_notation[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->price_major_currency[i] == written->price_major_currency[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->notional_amount[i] == written->notional_amount[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->notional_currency[i] == written->notional_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->venue_of_execution[i] == written->venue_of_execution[i]); }
  for (size_t i = 0; i < 27; i++) { assert(read->publication_date_and_time[i] == written->publication_date_and_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->nt_pre_trade_waiver_flag[i] == written->nt_pre_trade_waiver_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_algo_trade[i] == written->pt_algo_trade[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->second_reserved_4[i] == written->second_reserved_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_cancellation_flag[i] == written->pt_cancellation_flag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->pt_amendment_flag[i] == written->pt_amendment_flag[i]); }
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 3; i++) { assert(read->reserved_3[i] == written->reserved_3[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->reserved_20[i] == written->reserved_20[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->third_reserved_4[i] == written->third_reserved_4[i]); }
  assert(read->market_mechanism == written->market_mechanism);
  assert(read->trading_mode == written->trading_mode);
  assert(read->transaction_category == written->transaction_category);
  assert(read->negotiation_indicator == written->negotiation_indicator);
  assert(read->agency_cross_indicator == written->agency_cross_indicator);
  assert(read->modification_indicator == written->modification_indicator);
  assert(read->reference_price_indicator == written->reference_price_indicator);
  assert(read->special_dividend_indicator == written->special_dividend_indicator);
  assert(read->off_book_automated_indicator == written->off_book_automated_indicator);
  assert(read->price_formation_indicator == written->price_formation_indicator);
  assert(read->algorithmic_indicator == written->algorithmic_indicator);
  assert(read->post_trade_deferral_reason == written->post_trade_deferral_reason);
  assert(read->deferral_enrichment_type == written->deferral_enrichment_type);
  assert(read->duplicative_indicator == written->duplicative_indicator);
}

/* Mi Fid Ii Trade Cross Message: written and read back, then read and written back */
static void check_mi_fid_ii_trade_cross_message(void) {
  MiFidIiTradeCrossMessage sent;
  MiFidIiTradeCrossMessage got;
  uint8_t wire[301];
  uint8_t again[301];

  any_mi_fid_ii_trade_cross_message(&sent);
  assert(encode_mi_fid_ii_trade_cross_message(&sent, wire, 0) == 301);
  lies_mi_fid_ii_trade_cross_message(&sent, wire, 0);
  assert(decode_mi_fid_ii_trade_cross_message(&got, wire, 0) == 301);
  equal_mi_fid_ii_trade_cross_message(&got, &sent);

  for (size_t i = 0; i < 301; i++) { wire[i] = arbitrary(); }
  assert(decode_mi_fid_ii_trade_cross_message(&got, wire, 0) == 301);
  assert(encode_mi_fid_ii_trade_cross_message(&got, again, 0) == 301);
  for (size_t i = 0; i < 301; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_unit_header();
  check_message_header();
  check_system_event_message();
  check_instrument_directory_message();
  check_instrument_status_message();
  check_mifid_ii_trade_message();
  check_mi_fid_ii_trade_cross_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
