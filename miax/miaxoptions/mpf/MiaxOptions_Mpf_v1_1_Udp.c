// miax/miaxoptions/mpf/MiaxOptions_Mpf_v1_1_Udp.c
/*
 * Miami International Holdings MIAX Product Feed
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

/* ---- Mach Packet Header: 12 bytes -------------------------------------------- */

/* Mach packet header (12 bytes) */
typedef struct {
  uint8_t sequence_number[8];  /* bytes 0 to 7 */
  uint8_t packet_length[2];    /* bytes 8 to 9 */
  uint8_t packet_type;         /* byte 10 */
  uint8_t session_number;      /* byte 11 */
} MachPacketHeader;

/* any Mach Packet Header at all: every byte one the checker chooses */
static void any_mach_packet_header(MachPacketHeader *record) {
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->packet_length[i] = arbitrary(); }
  record->packet_type = arbitrary();
  record->session_number = arbitrary();
}

/* Mach Packet Header to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_mach_packet_header(const MachPacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->packet_length[i]; }
  wire[at++] = record->packet_type;
  wire[at++] = record->session_number;

  return at;
}

/* Mach Packet Header off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_mach_packet_header(MachPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->packet_length[i] = wire[at++]; }
  record->packet_type = wire[at++];
  record->session_number = wire[at++];

  return at;
}

/* every field of Mach Packet Header lies on the wire at its own offset */
static void lies_mach_packet_header(const MachPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->packet_length[i]); }
  assert(wire[at + 10] == record->packet_type);
  assert(wire[at + 11] == record->session_number);
}

/* what was read of Mach Packet Header is what was written, byte for byte */
static void equal_mach_packet_header(const MachPacketHeader *read, const MachPacketHeader *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->packet_length[i] == written->packet_length[i]); }
  assert(read->packet_type == written->packet_type);
  assert(read->session_number == written->session_number);
}

/* Mach Packet Header: written and read back, then read and written back */
static void check_mach_packet_header(void) {
  MachPacketHeader sent;
  MachPacketHeader got;
  uint8_t wire[12];
  uint8_t again[12];

  any_mach_packet_header(&sent);
  assert(encode_mach_packet_header(&sent, wire, 0) == 12);
  lies_mach_packet_header(&sent, wire, 0);
  assert(decode_mach_packet_header(&got, wire, 0) == 12);
  equal_mach_packet_header(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_mach_packet_header(&got, wire, 0) == 12);
  assert(encode_mach_packet_header(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Time Message: 4 bytes -------------------------------------------- */

/* This is the message format that will be used to disseminate the “seconds” part of the timestamp that is applicable to all messages that are sent in the current second. */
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

/* ---- Symbol Definition Message: 37 bytes ------------------------------------- */

/* This is the message format that will be used to disseminate all Synthetic Future symbol definitions for the current session. */
typedef struct {
  uint8_t nanoseconds[4];              /* bytes 0 to 3 */
  uint8_t synthetic_future_symbol[8];  /* bytes 4 to 11 */
  uint8_t settlement_date[8];          /* bytes 12 to 19 */
  uint8_t symbol_status;               /* byte 20 */
  uint8_t reserved_16[16];             /* bytes 21 to 36 */
} SymbolDefinitionMessage;

/* any Symbol Definition Message at all: every byte one the checker chooses */
static void any_symbol_definition_message(SymbolDefinitionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->synthetic_future_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->settlement_date[i] = arbitrary(); }
  record->symbol_status = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->reserved_16[i] = arbitrary(); }
}

/* Symbol Definition Message to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_symbol_definition_message(const SymbolDefinitionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->synthetic_future_symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->settlement_date[i]; }
  wire[at++] = record->symbol_status;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->reserved_16[i]; }

  return at;
}

/* Symbol Definition Message off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_symbol_definition_message(SymbolDefinitionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->synthetic_future_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->settlement_date[i] = wire[at++]; }
  record->symbol_status = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->reserved_16[i] = wire[at++]; }

  return at;
}

/* every field of Symbol Definition Message lies on the wire at its own offset */
static void lies_symbol_definition_message(const SymbolDefinitionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->synthetic_future_symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->settlement_date[i]); }
  assert(wire[at + 20] == record->symbol_status);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 21 + i] == record->reserved_16[i]); }
}

/* what was read of Symbol Definition Message is what was written, byte for byte */
static void equal_symbol_definition_message(const SymbolDefinitionMessage *read, const SymbolDefinitionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->synthetic_future_symbol[i] == written->synthetic_future_symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->settlement_date[i] == written->settlement_date[i]); }
  assert(read->symbol_status == written->symbol_status);
  for (size_t i = 0; i < 16; i++) { assert(read->reserved_16[i] == written->reserved_16[i]); }
}

/* Symbol Definition Message: written and read back, then read and written back */
static void check_symbol_definition_message(void) {
  SymbolDefinitionMessage sent;
  SymbolDefinitionMessage got;
  uint8_t wire[37];
  uint8_t again[37];

  any_symbol_definition_message(&sent);
  assert(encode_symbol_definition_message(&sent, wire, 0) == 37);
  lies_symbol_definition_message(&sent, wire, 0);
  assert(decode_symbol_definition_message(&got, wire, 0) == 37);
  equal_symbol_definition_message(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_symbol_definition_message(&got, wire, 0) == 37);
  assert(encode_symbol_definition_message(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
}

/* ---- Index Value Message: 13 bytes ------------------------------------------- */

/* This is the message format that will be used to disseminate current index value. The index value may be the index cash value or the index settlement value, as identified by the Index Symbol. */
typedef struct {
  uint8_t nanoseconds[4];  /* bytes 0 to 3 */
  uint8_t symbol[5];       /* bytes 4 to 8 */
  uint8_t value[4];        /* bytes 9 to 12 */
} IndexValueMessage;

/* any Index Value Message at all: every byte one the checker chooses */
static void any_index_value_message(IndexValueMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->value[i] = arbitrary(); }
}

/* Index Value Message to the wire: 13 bytes from at, returning where the next byte goes */
static size_t encode_index_value_message(const IndexValueMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->value[i]; }

  return at;
}

/* Index Value Message off the wire: 13 bytes from at, returning where the next byte lies */
static size_t decode_index_value_message(IndexValueMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->value[i] = wire[at++]; }

  return at;
}

/* every field of Index Value Message lies on the wire at its own offset */
static void lies_index_value_message(const IndexValueMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 9 + i] == record->value[i]); }
}

/* what was read of Index Value Message is what was written, byte for byte */
static void equal_index_value_message(const IndexValueMessage *read, const IndexValueMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->value[i] == written->value[i]); }
}

/* Index Value Message: written and read back, then read and written back */
static void check_index_value_message(void) {
  IndexValueMessage sent;
  IndexValueMessage got;
  uint8_t wire[13];
  uint8_t again[13];

  any_index_value_message(&sent);
  assert(encode_index_value_message(&sent, wire, 0) == 13);
  lies_index_value_message(&sent, wire, 0);
  assert(decode_index_value_message(&got, wire, 0) == 13);
  equal_index_value_message(&got, &sent);

  for (size_t i = 0; i < 13; i++) { wire[i] = arbitrary(); }
  assert(decode_index_value_message(&got, wire, 0) == 13);
  assert(encode_index_value_message(&got, again, 0) == 13);
  for (size_t i = 0; i < 13; i++) { assert(again[i] == wire[i]); }
}

/* ---- Synthetic Future Value Message: 24 bytes -------------------------------- */

/* This is the message format that will be used to disseminate current Synthetic Future values. The specific Synthetic Future value is identified by the Synthetic Future Symbol. */
typedef struct {
  uint8_t nanoseconds[4];              /* bytes 0 to 3 */
  uint8_t synthetic_future_symbol[8];  /* bytes 4 to 11 */
  uint8_t value[4];                    /* bytes 12 to 15 */
  uint8_t reserved_8[8];               /* bytes 16 to 23 */
} SyntheticFutureValueMessage;

/* any Synthetic Future Value Message at all: every byte one the checker chooses */
static void any_synthetic_future_value_message(SyntheticFutureValueMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->synthetic_future_symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->value[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
}

/* Synthetic Future Value Message to the wire: 24 bytes from at, returning where the next byte goes */
static size_t encode_synthetic_future_value_message(const SyntheticFutureValueMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->synthetic_future_symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->value[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }

  return at;
}

/* Synthetic Future Value Message off the wire: 24 bytes from at, returning where the next byte lies */
static size_t decode_synthetic_future_value_message(SyntheticFutureValueMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->synthetic_future_symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->value[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }

  return at;
}

/* every field of Synthetic Future Value Message lies on the wire at its own offset */
static void lies_synthetic_future_value_message(const SyntheticFutureValueMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->synthetic_future_symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->reserved_8[i]); }
}

/* what was read of Synthetic Future Value Message is what was written, byte for byte */
static void equal_synthetic_future_value_message(const SyntheticFutureValueMessage *read, const SyntheticFutureValueMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->synthetic_future_symbol[i] == written->synthetic_future_symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->value[i] == written->value[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
}

/* Synthetic Future Value Message: written and read back, then read and written back */
static void check_synthetic_future_value_message(void) {
  SyntheticFutureValueMessage sent;
  SyntheticFutureValueMessage got;
  uint8_t wire[24];
  uint8_t again[24];

  any_synthetic_future_value_message(&sent);
  assert(encode_synthetic_future_value_message(&sent, wire, 0) == 24);
  lies_synthetic_future_value_message(&sent, wire, 0);
  assert(decode_synthetic_future_value_message(&got, wire, 0) == 24);
  equal_synthetic_future_value_message(&got, &sent);

  for (size_t i = 0; i < 24; i++) { wire[i] = arbitrary(); }
  assert(decode_synthetic_future_value_message(&got, wire, 0) == 24);
  assert(encode_synthetic_future_value_message(&got, again, 0) == 24);
  for (size_t i = 0; i < 24; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_mach_packet_header();
  check_system_time_message();
  check_symbol_definition_message();
  check_index_value_message();
  check_synthetic_future_value_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
