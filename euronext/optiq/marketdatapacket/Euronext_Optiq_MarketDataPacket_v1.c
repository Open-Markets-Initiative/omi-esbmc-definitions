// euronext/optiq/marketdatapacket/Euronext_Optiq_MarketDataPacket_v1.c
/*
 * Euronext Market Data Packet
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

/* Optiq Udp Market Data Packet Header */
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

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_market_data_packet_header();
  check_message_header();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
