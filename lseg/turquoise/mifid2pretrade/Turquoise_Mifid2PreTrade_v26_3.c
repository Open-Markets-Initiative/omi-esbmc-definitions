// lseg/turquoise/mifid2pretrade/Turquoise_Mifid2PreTrade_v26_3.c
/*
 * London Stock Exchange MiFID II Pre Trade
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
  uint8_t reserved_8[8];                          /* bytes 44 to 51 */
  uint8_t dynamic_circuit_breaker_tolerances[8];  /* bytes 52 to 59 */
  uint8_t static_circuit_breaker_tolerances[8];   /* bytes 60 to 67 */
  uint8_t segment[6];                             /* bytes 68 to 73 */
  uint8_t reserved_12[12];                        /* bytes 74 to 85 */
  uint8_t security_exchange[11];                  /* bytes 86 to 96 */
  uint8_t currency[3];                            /* bytes 97 to 99 */
  uint8_t partition_id;                           /* byte 100 */
  uint8_t reserved_4[4];                          /* bytes 101 to 104 */
  uint8_t average_daily_turnover_adt[8];          /* bytes 105 to 112 */
  uint8_t second_reserved_8[8];                   /* bytes 113 to 120 */
  uint8_t reserved_1;                             /* byte 121 */
  uint8_t third_reserved_8[8];                    /* bytes 122 to 129 */
  uint8_t fourth_reserved_8[8];                   /* bytes 130 to 137 */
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
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->dynamic_circuit_breaker_tolerances[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->static_circuit_breaker_tolerances[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->security_exchange[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->average_daily_turnover_adt[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fourth_reserved_8[i] = arbitrary(); }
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
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->dynamic_circuit_breaker_tolerances[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->static_circuit_breaker_tolerances[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->segment[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->reserved_12[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->security_exchange[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->average_daily_turnover_adt[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->second_reserved_8[i]; }
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->third_reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fourth_reserved_8[i]; }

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
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->dynamic_circuit_breaker_tolerances[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->static_circuit_breaker_tolerances[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->security_exchange[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->average_daily_turnover_adt[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fourth_reserved_8[i] = wire[at++]; }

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
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->dynamic_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->static_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 68 + i] == record->segment[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 74 + i] == record->reserved_12[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 86 + i] == record->security_exchange[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 97 + i] == record->currency[i]); }
  assert(wire[at + 100] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 101 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 105 + i] == record->average_daily_turnover_adt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 113 + i] == record->second_reserved_8[i]); }
  assert(wire[at + 121] == record->reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 122 + i] == record->third_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 130 + i] == record->fourth_reserved_8[i]); }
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
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->dynamic_circuit_breaker_tolerances[i] == written->dynamic_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->static_circuit_breaker_tolerances[i] == written->static_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->segment[i] == written->segment[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->reserved_12[i] == written->reserved_12[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->security_exchange[i] == written->security_exchange[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->average_daily_turnover_adt[i] == written->average_daily_turnover_adt[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->second_reserved_8[i] == written->second_reserved_8[i]); }
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(read->third_reserved_8[i] == written->third_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fourth_reserved_8[i] == written->fourth_reserved_8[i]); }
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

/* ---- Instrument Directory Extended Message: 310 bytes ------------------------ */

/* Reference data for equity instruments, published on the recovery channel in place of the real time Instrument Directory message */
typedef struct {
  uint8_t timestamp[8];                             /* bytes 0 to 7 */
  uint8_t instrument[8];                            /* bytes 8 to 15 */
  uint8_t isin[12];                                 /* bytes 16 to 27 */
  uint8_t sedol[8];                                 /* bytes 28 to 35 */
  uint8_t allowed_book_types;                       /* byte 36 */
  uint8_t source_venue[2];                          /* bytes 37 to 38 */
  uint8_t venue_instrument_id[11];                  /* bytes 39 to 49 */
  uint8_t segment[6];                               /* bytes 50 to 55 */
  uint8_t currency[3];                              /* bytes 56 to 58 */
  uint8_t tick_id[2];                               /* bytes 59 to 60 */
  uint8_t previous_days_closing_price[8];           /* bytes 61 to 68 */
  uint8_t reserved_8[8];                            /* bytes 69 to 76 */
  uint8_t dynamic_circuit_breaker_tolerances[8];    /* bytes 77 to 84 */
  uint8_t static_circuit_breaker_tolerances[8];     /* bytes 85 to 92 */
  uint8_t first_reserved_1;                         /* byte 93 */
  uint8_t second_reserved_1;                        /* byte 94 */
  uint8_t expiration_date[8];                       /* bytes 95 to 102 */
  uint8_t listing_start_date[8];                    /* bytes 103 to 110 */
  uint8_t listing_end_date[8];                      /* bytes 111 to 118 */
  uint8_t minimum_lot_minimum_execution_size[8];    /* bytes 119 to 126 */
  uint8_t last_price_in_preceding_session[8];       /* bytes 127 to 134 */
  uint8_t last_price_in_preceding_session_date[8];  /* bytes 135 to 142 */
  uint8_t third_reserved_1;                         /* byte 143 */
  uint8_t second_reserved_8[8];                     /* bytes 144 to 151 */
  uint8_t third_reserved_8[8];                      /* bytes 152 to 159 */
  uint8_t ex_marker_code[2];                        /* bytes 160 to 161 */
  uint8_t security_type;                            /* byte 162 */
  uint8_t country_of_register[3];                   /* bytes 163 to 165 */
  uint8_t exchange_market_size[8];                  /* bytes 166 to 173 */
  uint8_t minimum_peak_size_multiplier[8];          /* bytes 174 to 181 */
  uint8_t security_maximum_spread[8];               /* bytes 182 to 189 */
  uint8_t clearing_type;                            /* byte 190 */
  uint8_t strike_price[8];                          /* bytes 191 to 198 */
  uint8_t security_exchange[11];                    /* bytes 199 to 209 */
  uint8_t reserved_12[12];                          /* bytes 210 to 221 */
  uint8_t fourth_reserved_1;                        /* byte 222 */
  uint8_t fourth_reserved_8[8];                     /* bytes 223 to 230 */
  uint8_t fifth_reserved_8[8];                      /* bytes 231 to 238 */
  uint8_t partition_id;                             /* byte 239 */
  uint8_t sixth_reserved_8[8];                      /* bytes 240 to 247 */
  uint8_t seventh_reserved_8[8];                    /* bytes 248 to 255 */
  uint8_t reserved_4[4];                            /* bytes 256 to 259 */
  uint8_t reserved_2[2];                            /* bytes 260 to 261 */
  uint8_t symbol[8];                                /* bytes 262 to 269 */
  uint8_t description[40];                          /* bytes 270 to 309 */
} InstrumentDirectoryExtendedMessage;

/* any Instrument Directory Extended Message at all: every byte one the checker chooses */
static void any_instrument_directory_extended_message(InstrumentDirectoryExtendedMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sedol[i] = arbitrary(); }
  record->allowed_book_types = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->venue_instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tick_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->previous_days_closing_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->dynamic_circuit_breaker_tolerances[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->static_circuit_breaker_tolerances[i] = arbitrary(); }
  record->first_reserved_1 = arbitrary();
  record->second_reserved_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->expiration_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->listing_start_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->listing_end_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->minimum_lot_minimum_execution_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_price_in_preceding_session[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_price_in_preceding_session_date[i] = arbitrary(); }
  record->third_reserved_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ex_marker_code[i] = arbitrary(); }
  record->security_type = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->country_of_register[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->exchange_market_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->minimum_peak_size_multiplier[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->security_maximum_spread[i] = arbitrary(); }
  record->clearing_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->security_exchange[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = arbitrary(); }
  record->fourth_reserved_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->fourth_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fifth_reserved_8[i] = arbitrary(); }
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->sixth_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->seventh_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 40; i++) { record->description[i] = arbitrary(); }
}

/* Instrument Directory Extended Message to the wire: 310 bytes from at, returning where the next byte goes */
static size_t encode_instrument_directory_extended_message(const InstrumentDirectoryExtendedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->isin[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sedol[i]; }
  wire[at++] = record->allowed_book_types;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->venue_instrument_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->segment[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tick_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->previous_days_closing_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->dynamic_circuit_breaker_tolerances[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->static_circuit_breaker_tolerances[i]; }
  wire[at++] = record->first_reserved_1;
  wire[at++] = record->second_reserved_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expiration_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->listing_start_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->listing_end_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->minimum_lot_minimum_execution_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_price_in_preceding_session[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_price_in_preceding_session_date[i]; }
  wire[at++] = record->third_reserved_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->second_reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->third_reserved_8[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ex_marker_code[i]; }
  wire[at++] = record->security_type;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->country_of_register[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->exchange_market_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->minimum_peak_size_multiplier[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_maximum_spread[i]; }
  wire[at++] = record->clearing_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->security_exchange[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->reserved_12[i]; }
  wire[at++] = record->fourth_reserved_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fourth_reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fifth_reserved_8[i]; }
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sixth_reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->seventh_reserved_8[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 40; i++) { wire[at++] = record->description[i]; }

  return at;
}

/* Instrument Directory Extended Message off the wire: 310 bytes from at, returning where the next byte lies */
static size_t decode_instrument_directory_extended_message(InstrumentDirectoryExtendedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->isin[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sedol[i] = wire[at++]; }
  record->allowed_book_types = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->venue_instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->segment[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tick_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->previous_days_closing_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->dynamic_circuit_breaker_tolerances[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->static_circuit_breaker_tolerances[i] = wire[at++]; }
  record->first_reserved_1 = wire[at++];
  record->second_reserved_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->expiration_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->listing_start_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->listing_end_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->minimum_lot_minimum_execution_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_price_in_preceding_session[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_price_in_preceding_session_date[i] = wire[at++]; }
  record->third_reserved_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ex_marker_code[i] = wire[at++]; }
  record->security_type = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->country_of_register[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->exchange_market_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->minimum_peak_size_multiplier[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->security_maximum_spread[i] = wire[at++]; }
  record->clearing_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->security_exchange[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = wire[at++]; }
  record->fourth_reserved_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->fourth_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fifth_reserved_8[i] = wire[at++]; }
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->sixth_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->seventh_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 40; i++) { record->description[i] = wire[at++]; }

  return at;
}

/* every field of Instrument Directory Extended Message lies on the wire at its own offset */
static void lies_instrument_directory_extended_message(const InstrumentDirectoryExtendedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 16 + i] == record->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->sedol[i]); }
  assert(wire[at + 36] == record->allowed_book_types);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 37 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 39 + i] == record->venue_instrument_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 50 + i] == record->segment[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 56 + i] == record->currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 59 + i] == record->tick_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 61 + i] == record->previous_days_closing_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 69 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 77 + i] == record->dynamic_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 85 + i] == record->static_circuit_breaker_tolerances[i]); }
  assert(wire[at + 93] == record->first_reserved_1);
  assert(wire[at + 94] == record->second_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 95 + i] == record->expiration_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 103 + i] == record->listing_start_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 111 + i] == record->listing_end_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 119 + i] == record->minimum_lot_minimum_execution_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 127 + i] == record->last_price_in_preceding_session[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 135 + i] == record->last_price_in_preceding_session_date[i]); }
  assert(wire[at + 143] == record->third_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 144 + i] == record->second_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 152 + i] == record->third_reserved_8[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 160 + i] == record->ex_marker_code[i]); }
  assert(wire[at + 162] == record->security_type);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 163 + i] == record->country_of_register[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 166 + i] == record->exchange_market_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 174 + i] == record->minimum_peak_size_multiplier[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 182 + i] == record->security_maximum_spread[i]); }
  assert(wire[at + 190] == record->clearing_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 191 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 199 + i] == record->security_exchange[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 210 + i] == record->reserved_12[i]); }
  assert(wire[at + 222] == record->fourth_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 223 + i] == record->fourth_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 231 + i] == record->fifth_reserved_8[i]); }
  assert(wire[at + 239] == record->partition_id);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 240 + i] == record->sixth_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 248 + i] == record->seventh_reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 256 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 260 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 262 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 40; i++) { assert(wire[at + 270 + i] == record->description[i]); }
}

/* what was read of Instrument Directory Extended Message is what was written, byte for byte */
static void equal_instrument_directory_extended_message(const InstrumentDirectoryExtendedMessage *read, const InstrumentDirectoryExtendedMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->isin[i] == written->isin[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sedol[i] == written->sedol[i]); }
  assert(read->allowed_book_types == written->allowed_book_types);
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->venue_instrument_id[i] == written->venue_instrument_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->segment[i] == written->segment[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency[i] == written->currency[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tick_id[i] == written->tick_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->previous_days_closing_price[i] == written->previous_days_closing_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->dynamic_circuit_breaker_tolerances[i] == written->dynamic_circuit_breaker_tolerances[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->static_circuit_breaker_tolerances[i] == written->static_circuit_breaker_tolerances[i]); }
  assert(read->first_reserved_1 == written->first_reserved_1);
  assert(read->second_reserved_1 == written->second_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(read->expiration_date[i] == written->expiration_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->listing_start_date[i] == written->listing_start_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->listing_end_date[i] == written->listing_end_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->minimum_lot_minimum_execution_size[i] == written->minimum_lot_minimum_execution_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_price_in_preceding_session[i] == written->last_price_in_preceding_session[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_price_in_preceding_session_date[i] == written->last_price_in_preceding_session_date[i]); }
  assert(read->third_reserved_1 == written->third_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(read->second_reserved_8[i] == written->second_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->third_reserved_8[i] == written->third_reserved_8[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ex_marker_code[i] == written->ex_marker_code[i]); }
  assert(read->security_type == written->security_type);
  for (size_t i = 0; i < 3; i++) { assert(read->country_of_register[i] == written->country_of_register[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->exchange_market_size[i] == written->exchange_market_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->minimum_peak_size_multiplier[i] == written->minimum_peak_size_multiplier[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->security_maximum_spread[i] == written->security_maximum_spread[i]); }
  assert(read->clearing_type == written->clearing_type);
  for (size_t i = 0; i < 8; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->security_exchange[i] == written->security_exchange[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->reserved_12[i] == written->reserved_12[i]); }
  assert(read->fourth_reserved_1 == written->fourth_reserved_1);
  for (size_t i = 0; i < 8; i++) { assert(read->fourth_reserved_8[i] == written->fourth_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fifth_reserved_8[i] == written->fifth_reserved_8[i]); }
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 8; i++) { assert(read->sixth_reserved_8[i] == written->sixth_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->seventh_reserved_8[i] == written->seventh_reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 40; i++) { assert(read->description[i] == written->description[i]); }
}

/* Instrument Directory Extended Message: written and read back, then read and written back */
static void check_instrument_directory_extended_message(void) {
  InstrumentDirectoryExtendedMessage sent;
  InstrumentDirectoryExtendedMessage got;
  uint8_t wire[310];
  uint8_t again[310];

  any_instrument_directory_extended_message(&sent);
  assert(encode_instrument_directory_extended_message(&sent, wire, 0) == 310);
  lies_instrument_directory_extended_message(&sent, wire, 0);
  assert(decode_instrument_directory_extended_message(&got, wire, 0) == 310);
  equal_instrument_directory_extended_message(&got, &sent);

  for (size_t i = 0; i < 310; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_directory_extended_message(&got, wire, 0) == 310);
  assert(encode_instrument_directory_extended_message(&got, again, 0) == 310);
  for (size_t i = 0; i < 310; i++) { assert(again[i] == wire[i]); }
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

/* ---- Order Book Clear Message: 19 bytes -------------------------------------- */

/* Sent to instruct recipients to remove all orders from the order book for the specified instrument */
typedef struct {
  uint8_t timestamp[8];     /* bytes 0 to 7 */
  uint8_t source_venue[2];  /* bytes 8 to 9 */
  uint8_t instrument[8];    /* bytes 10 to 17 */
  uint8_t order_book_type;  /* byte 18 */
} OrderBookClearMessage;

/* any Order Book Clear Message at all: every byte one the checker chooses */
static void any_order_book_clear_message(OrderBookClearMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  record->order_book_type = arbitrary();
}

/* Order Book Clear Message to the wire: 19 bytes from at, returning where the next byte goes */
static size_t encode_order_book_clear_message(const OrderBookClearMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  wire[at++] = record->order_book_type;

  return at;
}

/* Order Book Clear Message off the wire: 19 bytes from at, returning where the next byte lies */
static size_t decode_order_book_clear_message(OrderBookClearMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  record->order_book_type = wire[at++];

  return at;
}

/* every field of Order Book Clear Message lies on the wire at its own offset */
static void lies_order_book_clear_message(const OrderBookClearMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->instrument[i]); }
  assert(wire[at + 18] == record->order_book_type);
}

/* what was read of Order Book Clear Message is what was written, byte for byte */
static void equal_order_book_clear_message(const OrderBookClearMessage *read, const OrderBookClearMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  assert(read->order_book_type == written->order_book_type);
}

/* Order Book Clear Message: written and read back, then read and written back */
static void check_order_book_clear_message(void) {
  OrderBookClearMessage sent;
  OrderBookClearMessage got;
  uint8_t wire[19];
  uint8_t again[19];

  any_order_book_clear_message(&sent);
  assert(encode_order_book_clear_message(&sent, wire, 0) == 19);
  lies_order_book_clear_message(&sent, wire, 0);
  assert(decode_order_book_clear_message(&got, wire, 0) == 19);
  equal_order_book_clear_message(&got, &sent);

  for (size_t i = 0; i < 19; i++) { wire[i] = arbitrary(); }
  assert(decode_order_book_clear_message(&got, wire, 0) == 19);
  assert(encode_order_book_clear_message(&got, again, 0) == 19);
  for (size_t i = 0; i < 19; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mifid Ii Order Book Update Message: 175 bytes --------------------------- */

/* Aggregated order book price level update published on the MiFID II Pre Trade service */
typedef struct {
  uint8_t timestamp[8];                            /* bytes 0 to 7 */
  uint8_t instrument[8];                           /* bytes 8 to 15 */
  uint8_t source_venue[2];                         /* bytes 16 to 17 */
  uint8_t level_identifier;                        /* byte 18 */
  uint8_t update_date_and_time[30];                /* bytes 19 to 48 */
  uint8_t instrument_identification_code[12];      /* bytes 49 to 60 */
  uint8_t order_book_side[4];                      /* bytes 61 to 64 */
  uint8_t price[20];                               /* bytes 65 to 84 */
  uint8_t price_currency[3];                       /* bytes 85 to 87 */
  uint8_t price_notation[4];                       /* bytes 88 to 91 */
  uint8_t quantity[20];                            /* bytes 92 to 111 */
  uint8_t aggregated_no_of_orders_and_quotes[20];  /* bytes 112 to 131 */
  uint8_t venue[4];                                /* bytes 132 to 135 */
  uint8_t trading_system[4];                       /* bytes 136 to 139 */
  uint8_t trading_system_phase[4];                 /* bytes 140 to 143 */
  uint8_t publication_date_and_time[30];           /* bytes 144 to 173 */
  uint8_t order_book_update;                       /* byte 174 */
} MifidIiOrderBookUpdateMessage;

/* any Mifid Ii Order Book Update Message at all: every byte one the checker chooses */
static void any_mifid_ii_order_book_update_message(MifidIiOrderBookUpdateMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = arbitrary(); }
  record->level_identifier = arbitrary();
  for (size_t i = 0; i < 30; i++) { record->update_date_and_time[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_book_side[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->price_currency[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->aggregated_no_of_orders_and_quotes[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->venue[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trading_system[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trading_system_phase[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->publication_date_and_time[i] = arbitrary(); }
  record->order_book_update = arbitrary();
}

/* Mifid Ii Order Book Update Message to the wire: 175 bytes from at, returning where the next byte goes */
static size_t encode_mifid_ii_order_book_update_message(const MifidIiOrderBookUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->source_venue[i]; }
  wire[at++] = record->level_identifier;
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->update_date_and_time[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->instrument_identification_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_book_side[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->price_currency[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_notation[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->aggregated_no_of_orders_and_quotes[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->venue[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_system[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trading_system_phase[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->publication_date_and_time[i]; }
  wire[at++] = record->order_book_update;

  return at;
}

/* Mifid Ii Order Book Update Message off the wire: 175 bytes from at, returning where the next byte lies */
static size_t decode_mifid_ii_order_book_update_message(MifidIiOrderBookUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->source_venue[i] = wire[at++]; }
  record->level_identifier = wire[at++];
  for (size_t i = 0; i < 30; i++) { record->update_date_and_time[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->instrument_identification_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_book_side[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->price_currency[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_notation[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->aggregated_no_of_orders_and_quotes[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->venue[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trading_system[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trading_system_phase[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->publication_date_and_time[i] = wire[at++]; }
  record->order_book_update = wire[at++];

  return at;
}

/* every field of Mifid Ii Order Book Update Message lies on the wire at its own offset */
static void lies_mifid_ii_order_book_update_message(const MifidIiOrderBookUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->source_venue[i]); }
  assert(wire[at + 18] == record->level_identifier);
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 19 + i] == record->update_date_and_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 49 + i] == record->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 61 + i] == record->order_book_side[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 65 + i] == record->price[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 85 + i] == record->price_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 88 + i] == record->price_notation[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 92 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 112 + i] == record->aggregated_no_of_orders_and_quotes[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 132 + i] == record->venue[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 136 + i] == record->trading_system[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 140 + i] == record->trading_system_phase[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 144 + i] == record->publication_date_and_time[i]); }
  assert(wire[at + 174] == record->order_book_update);
}

/* what was read of Mifid Ii Order Book Update Message is what was written, byte for byte */
static void equal_mifid_ii_order_book_update_message(const MifidIiOrderBookUpdateMessage *read, const MifidIiOrderBookUpdateMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->source_venue[i] == written->source_venue[i]); }
  assert(read->level_identifier == written->level_identifier);
  for (size_t i = 0; i < 30; i++) { assert(read->update_date_and_time[i] == written->update_date_and_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->instrument_identification_code[i] == written->instrument_identification_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_book_side[i] == written->order_book_side[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->price_currency[i] == written->price_currency[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_notation[i] == written->price_notation[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->aggregated_no_of_orders_and_quotes[i] == written->aggregated_no_of_orders_and_quotes[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->venue[i] == written->venue[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trading_system[i] == written->trading_system[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trading_system_phase[i] == written->trading_system_phase[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->publication_date_and_time[i] == written->publication_date_and_time[i]); }
  assert(read->order_book_update == written->order_book_update);
}

/* Mifid Ii Order Book Update Message: written and read back, then read and written back */
static void check_mifid_ii_order_book_update_message(void) {
  MifidIiOrderBookUpdateMessage sent;
  MifidIiOrderBookUpdateMessage got;
  uint8_t wire[175];
  uint8_t again[175];

  any_mifid_ii_order_book_update_message(&sent);
  assert(encode_mifid_ii_order_book_update_message(&sent, wire, 0) == 175);
  lies_mifid_ii_order_book_update_message(&sent, wire, 0);
  assert(decode_mifid_ii_order_book_update_message(&got, wire, 0) == 175);
  equal_mifid_ii_order_book_update_message(&got, &sent);

  for (size_t i = 0; i < 175; i++) { wire[i] = arbitrary(); }
  assert(decode_mifid_ii_order_book_update_message(&got, wire, 0) == 175);
  assert(encode_mifid_ii_order_book_update_message(&got, again, 0) == 175);
  for (size_t i = 0; i < 175; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_unit_header();
  check_message_header();
  check_system_event_message();
  check_instrument_directory_message();
  check_instrument_directory_extended_message();
  check_instrument_status_message();
  check_order_book_clear_message();
  check_mifid_ii_order_book_update_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
