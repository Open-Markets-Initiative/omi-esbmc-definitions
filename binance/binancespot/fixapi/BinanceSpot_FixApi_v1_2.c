// binance/binancespot/fixapi/BinanceSpot_FixApi_v1_2.c
/*
 * Binance Fix Api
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
 *   - a field present only on a condition
 *   - a block whose stated length holds more than its fields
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

/* ---- Simple Open Framing Header: 6 bytes ------------------------------------- */

/* Framing header so that FIX SBE servers and clients know the length of each message */
typedef struct {
  uint8_t message_length[4];  /* bytes 0 to 3 */
  uint8_t encoding_type[2];   /* bytes 4 to 5 */
} SimpleOpenFramingHeader;

/* any Simple Open Framing Header at all: every byte one the checker chooses */
static void any_simple_open_framing_header(SimpleOpenFramingHeader *record) {
  for (size_t i = 0; i < 4; i++) { record->message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->encoding_type[i] = arbitrary(); }
}

/* Simple Open Framing Header to the wire: 6 bytes from at, returning where the next byte goes */
static size_t encode_simple_open_framing_header(const SimpleOpenFramingHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->message_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->encoding_type[i]; }

  return at;
}

/* Simple Open Framing Header off the wire: 6 bytes from at, returning where the next byte lies */
static size_t decode_simple_open_framing_header(SimpleOpenFramingHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->encoding_type[i] = wire[at++]; }

  return at;
}

/* every field of Simple Open Framing Header lies on the wire at its own offset */
static void lies_simple_open_framing_header(const SimpleOpenFramingHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->encoding_type[i]); }
}

/* what was read of Simple Open Framing Header is what was written, byte for byte */
static void equal_simple_open_framing_header(const SimpleOpenFramingHeader *read, const SimpleOpenFramingHeader *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->message_length[i] == written->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->encoding_type[i] == written->encoding_type[i]); }
}

/* Simple Open Framing Header: written and read back, then read and written back */
static void check_simple_open_framing_header(void) {
  SimpleOpenFramingHeader sent;
  SimpleOpenFramingHeader got;
  uint8_t wire[6];
  uint8_t again[6];

  any_simple_open_framing_header(&sent);
  assert(encode_simple_open_framing_header(&sent, wire, 0) == 6);
  lies_simple_open_framing_header(&sent, wire, 0);
  assert(decode_simple_open_framing_header(&got, wire, 0) == 6);
  equal_simple_open_framing_header(&got, &sent);

  for (size_t i = 0; i < 6; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_open_framing_header(&got, wire, 0) == 6);
  assert(encode_simple_open_framing_header(&got, again, 0) == 6);
  for (size_t i = 0; i < 6; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 20 bytes ------------------------------------------------ */

/* Template ID and length of message root */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t template_id[2];   /* bytes 2 to 3 */
  uint8_t schema_id[2];     /* bytes 4 to 5 */
  uint8_t version[2];       /* bytes 6 to 7 */
  uint8_t seq_num[4];       /* bytes 8 to 11 */
  uint8_t sending_time[8];  /* bytes 12 to 19 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
}

/* Message Header to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->template_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->schema_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }

  return at;
}

/* Message Header off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->version[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->template_id[i] == written->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->schema_id[i] == written->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[20];
  uint8_t again[20];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 20);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 20);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 20);
  assert(encode_message_header(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Small Group Size 16 Encoding: 3 bytes ----------------------------------- */

/* smallGroupSize16Encoding */
typedef struct {
  uint8_t block_length_uint_8;      /* byte 0 */
  uint8_t num_in_group_uint_16[2];  /* bytes 1 to 2 */
} SmallGroupSize16Encoding;

/* any Small Group Size 16 Encoding at all: every byte one the checker chooses */
static void any_small_group_size16_encoding(SmallGroupSize16Encoding *record) {
  record->block_length_uint_8 = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->num_in_group_uint_16[i] = arbitrary(); }
}

/* Small Group Size 16 Encoding to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_small_group_size16_encoding(const SmallGroupSize16Encoding *record, uint8_t *wire, size_t at) {
  wire[at++] = record->block_length_uint_8;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->num_in_group_uint_16[i]; }

  return at;
}

/* Small Group Size 16 Encoding off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_small_group_size16_encoding(SmallGroupSize16Encoding *record, const uint8_t *wire, size_t at) {
  record->block_length_uint_8 = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->num_in_group_uint_16[i] = wire[at++]; }

  return at;
}

/* every field of Small Group Size 16 Encoding lies on the wire at its own offset */
static void lies_small_group_size16_encoding(const SmallGroupSize16Encoding *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->block_length_uint_8);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 1 + i] == record->num_in_group_uint_16[i]); }
}

/* what was read of Small Group Size 16 Encoding is what was written, byte for byte */
static void equal_small_group_size16_encoding(const SmallGroupSize16Encoding *read, const SmallGroupSize16Encoding *written) {
  assert(read->block_length_uint_8 == written->block_length_uint_8);
  for (size_t i = 0; i < 2; i++) { assert(read->num_in_group_uint_16[i] == written->num_in_group_uint_16[i]); }
}

/* Small Group Size 16 Encoding: written and read back, then read and written back */
static void check_small_group_size16_encoding(void) {
  SmallGroupSize16Encoding sent;
  SmallGroupSize16Encoding got;
  uint8_t wire[3];
  uint8_t again[3];

  any_small_group_size16_encoding(&sent);
  assert(encode_small_group_size16_encoding(&sent, wire, 0) == 3);
  lies_small_group_size16_encoding(&sent, wire, 0);
  assert(decode_small_group_size16_encoding(&got, wire, 0) == 3);
  equal_small_group_size16_encoding(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_small_group_size16_encoding(&got, wire, 0) == 3);
  assert(encode_small_group_size16_encoding(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Group Size 8 Encoding: 3 bytes ------------------------------------------ */

/* groupSize8Encoding */
typedef struct {
  uint8_t block_length_uint_16[2];  /* bytes 0 to 1 */
  uint8_t num_in_group_uint_8;      /* byte 2 */
} GroupSize8Encoding;

/* any Group Size 8 Encoding at all: every byte one the checker chooses */
static void any_group_size8_encoding(GroupSize8Encoding *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length_uint_16[i] = arbitrary(); }
  record->num_in_group_uint_8 = arbitrary();
}

/* Group Size 8 Encoding to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_group_size8_encoding(const GroupSize8Encoding *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length_uint_16[i]; }
  wire[at++] = record->num_in_group_uint_8;

  return at;
}

/* Group Size 8 Encoding off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_group_size8_encoding(GroupSize8Encoding *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length_uint_16[i] = wire[at++]; }
  record->num_in_group_uint_8 = wire[at++];

  return at;
}

/* every field of Group Size 8 Encoding lies on the wire at its own offset */
static void lies_group_size8_encoding(const GroupSize8Encoding *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length_uint_16[i]); }
  assert(wire[at + 2] == record->num_in_group_uint_8);
}

/* what was read of Group Size 8 Encoding is what was written, byte for byte */
static void equal_group_size8_encoding(const GroupSize8Encoding *read, const GroupSize8Encoding *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length_uint_16[i] == written->block_length_uint_16[i]); }
  assert(read->num_in_group_uint_8 == written->num_in_group_uint_8);
}

/* Group Size 8 Encoding: written and read back, then read and written back */
static void check_group_size8_encoding(void) {
  GroupSize8Encoding sent;
  GroupSize8Encoding got;
  uint8_t wire[3];
  uint8_t again[3];

  any_group_size8_encoding(&sent);
  assert(encode_group_size8_encoding(&sent, wire, 0) == 3);
  lies_group_size8_encoding(&sent, wire, 0);
  assert(decode_group_size8_encoding(&got, wire, 0) == 3);
  equal_group_size8_encoding(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_group_size8_encoding(&got, wire, 0) == 3);
  assert(encode_group_size8_encoding(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Small Group Size 8 Encoding: 2 bytes ------------------------------------ */

/* smallGroupSize8Encoding */
typedef struct {
  uint8_t block_length_uint_8;  /* byte 0 */
  uint8_t num_in_group_uint_8;  /* byte 1 */
} SmallGroupSize8Encoding;

/* any Small Group Size 8 Encoding at all: every byte one the checker chooses */
static void any_small_group_size8_encoding(SmallGroupSize8Encoding *record) {
  record->block_length_uint_8 = arbitrary();
  record->num_in_group_uint_8 = arbitrary();
}

/* Small Group Size 8 Encoding to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_small_group_size8_encoding(const SmallGroupSize8Encoding *record, uint8_t *wire, size_t at) {
  wire[at++] = record->block_length_uint_8;
  wire[at++] = record->num_in_group_uint_8;

  return at;
}

/* Small Group Size 8 Encoding off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_small_group_size8_encoding(SmallGroupSize8Encoding *record, const uint8_t *wire, size_t at) {
  record->block_length_uint_8 = wire[at++];
  record->num_in_group_uint_8 = wire[at++];

  return at;
}

/* every field of Small Group Size 8 Encoding lies on the wire at its own offset */
static void lies_small_group_size8_encoding(const SmallGroupSize8Encoding *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->block_length_uint_8);
  assert(wire[at + 1] == record->num_in_group_uint_8);
}

/* what was read of Small Group Size 8 Encoding is what was written, byte for byte */
static void equal_small_group_size8_encoding(const SmallGroupSize8Encoding *read, const SmallGroupSize8Encoding *written) {
  assert(read->block_length_uint_8 == written->block_length_uint_8);
  assert(read->num_in_group_uint_8 == written->num_in_group_uint_8);
}

/* Small Group Size 8 Encoding: written and read back, then read and written back */
static void check_small_group_size8_encoding(void) {
  SmallGroupSize8Encoding sent;
  SmallGroupSize8Encoding got;
  uint8_t wire[2];
  uint8_t again[2];

  any_small_group_size8_encoding(&sent);
  assert(encode_small_group_size8_encoding(&sent, wire, 0) == 2);
  lies_small_group_size8_encoding(&sent, wire, 0);
  assert(decode_small_group_size8_encoding(&got, wire, 0) == 2);
  equal_small_group_size8_encoding(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_small_group_size8_encoding(&got, wire, 0) == 2);
  assert(encode_small_group_size8_encoding(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Group Size 16 Encoding: 4 bytes ----------------------------------------- */

/* groupSize16Encoding */
typedef struct {
  uint8_t block_length_uint_16[2];  /* bytes 0 to 1 */
  uint8_t num_in_group_uint_16[2];  /* bytes 2 to 3 */
} GroupSize16Encoding;

/* any Group Size 16 Encoding at all: every byte one the checker chooses */
static void any_group_size16_encoding(GroupSize16Encoding *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length_uint_16[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->num_in_group_uint_16[i] = arbitrary(); }
}

/* Group Size 16 Encoding to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_group_size16_encoding(const GroupSize16Encoding *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length_uint_16[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->num_in_group_uint_16[i]; }

  return at;
}

/* Group Size 16 Encoding off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_group_size16_encoding(GroupSize16Encoding *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length_uint_16[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->num_in_group_uint_16[i] = wire[at++]; }

  return at;
}

/* every field of Group Size 16 Encoding lies on the wire at its own offset */
static void lies_group_size16_encoding(const GroupSize16Encoding *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length_uint_16[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->num_in_group_uint_16[i]); }
}

/* what was read of Group Size 16 Encoding is what was written, byte for byte */
static void equal_group_size16_encoding(const GroupSize16Encoding *read, const GroupSize16Encoding *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length_uint_16[i] == written->block_length_uint_16[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->num_in_group_uint_16[i] == written->num_in_group_uint_16[i]); }
}

/* Group Size 16 Encoding: written and read back, then read and written back */
static void check_group_size16_encoding(void) {
  GroupSize16Encoding sent;
  GroupSize16Encoding got;
  uint8_t wire[4];
  uint8_t again[4];

  any_group_size16_encoding(&sent);
  assert(encode_group_size16_encoding(&sent, wire, 0) == 4);
  lies_group_size16_encoding(&sent, wire, 0);
  assert(decode_group_size16_encoding(&got, wire, 0) == 4);
  equal_group_size16_encoding(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_group_size16_encoding(&got, wire, 0) == 4);
  assert(encode_group_size16_encoding(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Group Size 32 Encoding: 6 bytes ----------------------------------------- */

/* groupSize32Encoding */
typedef struct {
  uint8_t block_length_uint_16[2];  /* bytes 0 to 1 */
  uint8_t num_in_group_uint_32[4];  /* bytes 2 to 5 */
} GroupSize32Encoding;

/* any Group Size 32 Encoding at all: every byte one the checker chooses */
static void any_group_size32_encoding(GroupSize32Encoding *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length_uint_16[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->num_in_group_uint_32[i] = arbitrary(); }
}

/* Group Size 32 Encoding to the wire: 6 bytes from at, returning where the next byte goes */
static size_t encode_group_size32_encoding(const GroupSize32Encoding *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length_uint_16[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->num_in_group_uint_32[i]; }

  return at;
}

/* Group Size 32 Encoding off the wire: 6 bytes from at, returning where the next byte lies */
static size_t decode_group_size32_encoding(GroupSize32Encoding *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length_uint_16[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->num_in_group_uint_32[i] = wire[at++]; }

  return at;
}

/* every field of Group Size 32 Encoding lies on the wire at its own offset */
static void lies_group_size32_encoding(const GroupSize32Encoding *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length_uint_16[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->num_in_group_uint_32[i]); }
}

/* what was read of Group Size 32 Encoding is what was written, byte for byte */
static void equal_group_size32_encoding(const GroupSize32Encoding *read, const GroupSize32Encoding *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length_uint_16[i] == written->block_length_uint_16[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->num_in_group_uint_32[i] == written->num_in_group_uint_32[i]); }
}

/* Group Size 32 Encoding: written and read back, then read and written back */
static void check_group_size32_encoding(void) {
  GroupSize32Encoding sent;
  GroupSize32Encoding got;
  uint8_t wire[6];
  uint8_t again[6];

  any_group_size32_encoding(&sent);
  assert(encode_group_size32_encoding(&sent, wire, 0) == 6);
  lies_group_size32_encoding(&sent, wire, 0);
  assert(decode_group_size32_encoding(&got, wire, 0) == 6);
  equal_group_size32_encoding(&got, &sent);

  for (size_t i = 0; i < 6; i++) { wire[i] = arbitrary(); }
  assert(decode_group_size32_encoding(&got, wire, 0) == 6);
  assert(encode_group_size32_encoding(&got, again, 0) == 6);
  for (size_t i = 0; i < 6; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_simple_open_framing_header();
  check_message_header();
  check_small_group_size16_encoding();
  check_group_size8_encoding();
  check_small_group_size8_encoding();
  check_group_size16_encoding();
  check_group_size32_encoding();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
