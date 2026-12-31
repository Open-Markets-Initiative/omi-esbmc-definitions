// hkex/chinaconnect/orderentry/Hkex_ChinaConnect_OrderEntry_v1_4.c
/*
 * Hong Kong Exchanges and Clearing Order Entry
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

/* ---- Body Fields Presence Map: 32 bytes -------------------------------------- */

/* Bitmap of the fields and repeating blocks present in the body of the message */
typedef struct {
  uint8_t body_field_presence_byte_0;    /* byte 0 */
  uint8_t body_field_presence_byte_1;    /* byte 1 */
  uint8_t body_field_presence_byte_2;    /* byte 2 */
  uint8_t body_field_presence_byte_3;    /* byte 3 */
  uint8_t body_field_presence_byte_4;    /* byte 4 */
  uint8_t body_field_presence_byte_5;    /* byte 5 */
  uint8_t unassigned_presence_bits[26];  /* bytes 6 to 31 */
} BodyFieldsPresenceMap;

/* any Body Fields Presence Map at all: every byte one the checker chooses */
static void any_body_fields_presence_map(BodyFieldsPresenceMap *record) {
  record->body_field_presence_byte_0 = arbitrary();
  record->body_field_presence_byte_1 = arbitrary();
  record->body_field_presence_byte_2 = arbitrary();
  record->body_field_presence_byte_3 = arbitrary();
  record->body_field_presence_byte_4 = arbitrary();
  record->body_field_presence_byte_5 = arbitrary();
  for (size_t i = 0; i < 26; i++) { record->unassigned_presence_bits[i] = arbitrary(); }
}

/* Body Fields Presence Map to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_body_fields_presence_map(const BodyFieldsPresenceMap *record, uint8_t *wire, size_t at) {
  wire[at++] = record->body_field_presence_byte_0;
  wire[at++] = record->body_field_presence_byte_1;
  wire[at++] = record->body_field_presence_byte_2;
  wire[at++] = record->body_field_presence_byte_3;
  wire[at++] = record->body_field_presence_byte_4;
  wire[at++] = record->body_field_presence_byte_5;
  for (size_t i = 0; i < 26; i++) { wire[at++] = record->unassigned_presence_bits[i]; }

  return at;
}

/* Body Fields Presence Map off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_body_fields_presence_map(BodyFieldsPresenceMap *record, const uint8_t *wire, size_t at) {
  record->body_field_presence_byte_0 = wire[at++];
  record->body_field_presence_byte_1 = wire[at++];
  record->body_field_presence_byte_2 = wire[at++];
  record->body_field_presence_byte_3 = wire[at++];
  record->body_field_presence_byte_4 = wire[at++];
  record->body_field_presence_byte_5 = wire[at++];
  for (size_t i = 0; i < 26; i++) { record->unassigned_presence_bits[i] = wire[at++]; }

  return at;
}

/* every field of Body Fields Presence Map lies on the wire at its own offset */
static void lies_body_fields_presence_map(const BodyFieldsPresenceMap *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->body_field_presence_byte_0);
  assert(wire[at + 1] == record->body_field_presence_byte_1);
  assert(wire[at + 2] == record->body_field_presence_byte_2);
  assert(wire[at + 3] == record->body_field_presence_byte_3);
  assert(wire[at + 4] == record->body_field_presence_byte_4);
  assert(wire[at + 5] == record->body_field_presence_byte_5);
  for (size_t i = 0; i < 26; i++) { assert(wire[at + 6 + i] == record->unassigned_presence_bits[i]); }
}

/* what was read of Body Fields Presence Map is what was written, byte for byte */
static void equal_body_fields_presence_map(const BodyFieldsPresenceMap *read, const BodyFieldsPresenceMap *written) {
  assert(read->body_field_presence_byte_0 == written->body_field_presence_byte_0);
  assert(read->body_field_presence_byte_1 == written->body_field_presence_byte_1);
  assert(read->body_field_presence_byte_2 == written->body_field_presence_byte_2);
  assert(read->body_field_presence_byte_3 == written->body_field_presence_byte_3);
  assert(read->body_field_presence_byte_4 == written->body_field_presence_byte_4);
  assert(read->body_field_presence_byte_5 == written->body_field_presence_byte_5);
  for (size_t i = 0; i < 26; i++) { assert(read->unassigned_presence_bits[i] == written->unassigned_presence_bits[i]); }
}

/* Body Fields Presence Map: written and read back, then read and written back */
static void check_body_fields_presence_map(void) {
  BodyFieldsPresenceMap sent;
  BodyFieldsPresenceMap got;
  uint8_t wire[32];
  uint8_t again[32];

  any_body_fields_presence_map(&sent);
  assert(encode_body_fields_presence_map(&sent, wire, 0) == 32);
  lies_body_fields_presence_map(&sent, wire, 0);
  assert(decode_body_fields_presence_map(&got, wire, 0) == 32);
  equal_body_fields_presence_map(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_body_fields_presence_map(&got, wire, 0) == 32);
  assert(encode_body_fields_presence_map(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 54 bytes ------------------------------------------------ */

/* Header of every message, all of whose fields are mandatory */
typedef struct {
  uint8_t start_of_message;                        /* byte 0 */
  uint8_t length[2];                               /* bytes 1 to 2 */
  uint8_t message_type;                            /* byte 3 */
  uint8_t sequence_number[4];                      /* bytes 4 to 7 */
  uint8_t possdup;                                 /* byte 8 */
  uint8_t possresend;                              /* byte 9 */
  uint8_t comp_i_d[12];                            /* bytes 10 to 21 */
  BodyFieldsPresenceMap body_fields_presence_map;  /* bytes 22 to 53 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  record->start_of_message = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->length[i] = arbitrary(); }
  record->message_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  record->possdup = arbitrary();
  record->possresend = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->comp_i_d[i] = arbitrary(); }
  any_body_fields_presence_map(&record->body_fields_presence_map);
}

/* Message Header to the wire: 54 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  wire[at++] = record->start_of_message;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->length[i]; }
  wire[at++] = record->message_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  wire[at++] = record->possdup;
  wire[at++] = record->possresend;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->comp_i_d[i]; }
  at = encode_body_fields_presence_map(&record->body_fields_presence_map, wire, at);

  return at;
}

/* Message Header off the wire: 54 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  record->start_of_message = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->length[i] = wire[at++]; }
  record->message_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  record->possdup = wire[at++];
  record->possresend = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->comp_i_d[i] = wire[at++]; }
  at = decode_body_fields_presence_map(&record->body_fields_presence_map, wire, at);

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->start_of_message);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 1 + i] == record->length[i]); }
  assert(wire[at + 3] == record->message_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->sequence_number[i]); }
  assert(wire[at + 8] == record->possdup);
  assert(wire[at + 9] == record->possresend);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 10 + i] == record->comp_i_d[i]); }
  lies_body_fields_presence_map(&record->body_fields_presence_map, wire, at + 22);
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  assert(read->start_of_message == written->start_of_message);
  for (size_t i = 0; i < 2; i++) { assert(read->length[i] == written->length[i]); }
  assert(read->message_type == written->message_type);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  assert(read->possdup == written->possdup);
  assert(read->possresend == written->possresend);
  for (size_t i = 0; i < 12; i++) { assert(read->comp_i_d[i] == written->comp_i_d[i]); }
  equal_body_fields_presence_map(&read->body_fields_presence_map, &written->body_fields_presence_map);
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[54];
  uint8_t again[54];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 54);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 54);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 54; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 54);
  assert(encode_message_header(&got, again, 0) == 54);
  for (size_t i = 0; i < 54; i++) { assert(again[i] == wire[i]); }
}

/* ---- No Entitlements Body Fields Presence Map: 2 bytes ----------------------- */

/* Bitmap of the fields and nested repeating blocks present in this entry */
typedef struct {
  uint8_t entitlement_presence_byte_0;  /* byte 0 */
  uint8_t entitlement_presence_byte_1;  /* byte 1 */
} NoEntitlementsBodyFieldsPresenceMap;

/* any No Entitlements Body Fields Presence Map at all: every byte one the checker chooses */
static void any_no_entitlements_body_fields_presence_map(NoEntitlementsBodyFieldsPresenceMap *record) {
  record->entitlement_presence_byte_0 = arbitrary();
  record->entitlement_presence_byte_1 = arbitrary();
}

/* No Entitlements Body Fields Presence Map to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_no_entitlements_body_fields_presence_map(const NoEntitlementsBodyFieldsPresenceMap *record, uint8_t *wire, size_t at) {
  wire[at++] = record->entitlement_presence_byte_0;
  wire[at++] = record->entitlement_presence_byte_1;

  return at;
}

/* No Entitlements Body Fields Presence Map off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_no_entitlements_body_fields_presence_map(NoEntitlementsBodyFieldsPresenceMap *record, const uint8_t *wire, size_t at) {
  record->entitlement_presence_byte_0 = wire[at++];
  record->entitlement_presence_byte_1 = wire[at++];

  return at;
}

/* every field of No Entitlements Body Fields Presence Map lies on the wire at its own offset */
static void lies_no_entitlements_body_fields_presence_map(const NoEntitlementsBodyFieldsPresenceMap *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->entitlement_presence_byte_0);
  assert(wire[at + 1] == record->entitlement_presence_byte_1);
}

/* what was read of No Entitlements Body Fields Presence Map is what was written, byte for byte */
static void equal_no_entitlements_body_fields_presence_map(const NoEntitlementsBodyFieldsPresenceMap *read, const NoEntitlementsBodyFieldsPresenceMap *written) {
  assert(read->entitlement_presence_byte_0 == written->entitlement_presence_byte_0);
  assert(read->entitlement_presence_byte_1 == written->entitlement_presence_byte_1);
}

/* No Entitlements Body Fields Presence Map: written and read back, then read and written back */
static void check_no_entitlements_body_fields_presence_map(void) {
  NoEntitlementsBodyFieldsPresenceMap sent;
  NoEntitlementsBodyFieldsPresenceMap got;
  uint8_t wire[2];
  uint8_t again[2];

  any_no_entitlements_body_fields_presence_map(&sent);
  assert(encode_no_entitlements_body_fields_presence_map(&sent, wire, 0) == 2);
  lies_no_entitlements_body_fields_presence_map(&sent, wire, 0);
  assert(decode_no_entitlements_body_fields_presence_map(&got, wire, 0) == 2);
  equal_no_entitlements_body_fields_presence_map(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_no_entitlements_body_fields_presence_map(&got, wire, 0) == 2);
  assert(encode_no_entitlements_body_fields_presence_map(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- No Market Segment Scope Group Presence Map: 2 bytes --------------------- */

/* Bitmap of the fields and nested repeating blocks present in this entry */
typedef struct {
  uint8_t market_segment_presence_byte_0;  /* byte 0 */
  uint8_t market_segment_presence_byte_1;  /* byte 1 */
} NoMarketSegmentScopeGroupPresenceMap;

/* any No Market Segment Scope Group Presence Map at all: every byte one the checker chooses */
static void any_no_market_segment_scope_group_presence_map(NoMarketSegmentScopeGroupPresenceMap *record) {
  record->market_segment_presence_byte_0 = arbitrary();
  record->market_segment_presence_byte_1 = arbitrary();
}

/* No Market Segment Scope Group Presence Map to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_no_market_segment_scope_group_presence_map(const NoMarketSegmentScopeGroupPresenceMap *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_segment_presence_byte_0;
  wire[at++] = record->market_segment_presence_byte_1;

  return at;
}

/* No Market Segment Scope Group Presence Map off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_no_market_segment_scope_group_presence_map(NoMarketSegmentScopeGroupPresenceMap *record, const uint8_t *wire, size_t at) {
  record->market_segment_presence_byte_0 = wire[at++];
  record->market_segment_presence_byte_1 = wire[at++];

  return at;
}

/* every field of No Market Segment Scope Group Presence Map lies on the wire at its own offset */
static void lies_no_market_segment_scope_group_presence_map(const NoMarketSegmentScopeGroupPresenceMap *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_segment_presence_byte_0);
  assert(wire[at + 1] == record->market_segment_presence_byte_1);
}

/* what was read of No Market Segment Scope Group Presence Map is what was written, byte for byte */
static void equal_no_market_segment_scope_group_presence_map(const NoMarketSegmentScopeGroupPresenceMap *read, const NoMarketSegmentScopeGroupPresenceMap *written) {
  assert(read->market_segment_presence_byte_0 == written->market_segment_presence_byte_0);
  assert(read->market_segment_presence_byte_1 == written->market_segment_presence_byte_1);
}

/* No Market Segment Scope Group Presence Map: written and read back, then read and written back */
static void check_no_market_segment_scope_group_presence_map(void) {
  NoMarketSegmentScopeGroupPresenceMap sent;
  NoMarketSegmentScopeGroupPresenceMap got;
  uint8_t wire[2];
  uint8_t again[2];

  any_no_market_segment_scope_group_presence_map(&sent);
  assert(encode_no_market_segment_scope_group_presence_map(&sent, wire, 0) == 2);
  lies_no_market_segment_scope_group_presence_map(&sent, wire, 0);
  assert(decode_no_market_segment_scope_group_presence_map(&got, wire, 0) == 2);
  equal_no_market_segment_scope_group_presence_map(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_no_market_segment_scope_group_presence_map(&got, wire, 0) == 2);
  assert(encode_no_market_segment_scope_group_presence_map(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- No Throttles Body Fields Presence Map: 2 bytes -------------------------- */

/* Bitmap of the fields and nested repeating blocks present in this entry */
typedef struct {
  uint8_t throttle_presence_byte_0;  /* byte 0 */
  uint8_t throttle_presence_byte_1;  /* byte 1 */
} NoThrottlesBodyFieldsPresenceMap;

/* any No Throttles Body Fields Presence Map at all: every byte one the checker chooses */
static void any_no_throttles_body_fields_presence_map(NoThrottlesBodyFieldsPresenceMap *record) {
  record->throttle_presence_byte_0 = arbitrary();
  record->throttle_presence_byte_1 = arbitrary();
}

/* No Throttles Body Fields Presence Map to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_no_throttles_body_fields_presence_map(const NoThrottlesBodyFieldsPresenceMap *record, uint8_t *wire, size_t at) {
  wire[at++] = record->throttle_presence_byte_0;
  wire[at++] = record->throttle_presence_byte_1;

  return at;
}

/* No Throttles Body Fields Presence Map off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_no_throttles_body_fields_presence_map(NoThrottlesBodyFieldsPresenceMap *record, const uint8_t *wire, size_t at) {
  record->throttle_presence_byte_0 = wire[at++];
  record->throttle_presence_byte_1 = wire[at++];

  return at;
}

/* every field of No Throttles Body Fields Presence Map lies on the wire at its own offset */
static void lies_no_throttles_body_fields_presence_map(const NoThrottlesBodyFieldsPresenceMap *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->throttle_presence_byte_0);
  assert(wire[at + 1] == record->throttle_presence_byte_1);
}

/* what was read of No Throttles Body Fields Presence Map is what was written, byte for byte */
static void equal_no_throttles_body_fields_presence_map(const NoThrottlesBodyFieldsPresenceMap *read, const NoThrottlesBodyFieldsPresenceMap *written) {
  assert(read->throttle_presence_byte_0 == written->throttle_presence_byte_0);
  assert(read->throttle_presence_byte_1 == written->throttle_presence_byte_1);
}

/* No Throttles Body Fields Presence Map: written and read back, then read and written back */
static void check_no_throttles_body_fields_presence_map(void) {
  NoThrottlesBodyFieldsPresenceMap sent;
  NoThrottlesBodyFieldsPresenceMap got;
  uint8_t wire[2];
  uint8_t again[2];

  any_no_throttles_body_fields_presence_map(&sent);
  assert(encode_no_throttles_body_fields_presence_map(&sent, wire, 0) == 2);
  lies_no_throttles_body_fields_presence_map(&sent, wire, 0);
  assert(decode_no_throttles_body_fields_presence_map(&got, wire, 0) == 2);
  equal_no_throttles_body_fields_presence_map(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_no_throttles_body_fields_presence_map(&got, wire, 0) == 2);
  assert(encode_no_throttles_body_fields_presence_map(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_body_fields_presence_map();
  check_message_header();
  check_no_entitlements_body_fields_presence_map();
  check_no_market_segment_scope_group_presence_map();
  check_no_throttles_body_fields_presence_map();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
