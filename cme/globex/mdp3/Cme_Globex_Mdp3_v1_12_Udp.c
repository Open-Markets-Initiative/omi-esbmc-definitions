// cme/globex/mdp3/Cme_Globex_Mdp3_v1_12_Udp.c
/*
 * CME Group Market Data Platform 3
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
 *   - the dispatch that chooses a message by its type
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

/* ---- Binary Packet Header: 12 bytes ------------------------------------------ */

/* Cme Mdp Packet Header */
typedef struct {
  uint8_t packet_sequence_number[4];  /* bytes 0 to 3 */
  uint8_t sending_time[8];            /* bytes 4 to 11 */
} BinaryPacketHeader;

/* any Binary Packet Header at all: every byte one the checker chooses */
static void any_binary_packet_header(BinaryPacketHeader *record) {
  for (size_t i = 0; i < 4; i++) { record->packet_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
}

/* Binary Packet Header to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_binary_packet_header(const BinaryPacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->packet_sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }

  return at;
}

/* Binary Packet Header off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_binary_packet_header(BinaryPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->packet_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }

  return at;
}

/* every field of Binary Packet Header lies on the wire at its own offset */
static void lies_binary_packet_header(const BinaryPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->packet_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->sending_time[i]); }
}

/* what was read of Binary Packet Header is what was written, byte for byte */
static void equal_binary_packet_header(const BinaryPacketHeader *read, const BinaryPacketHeader *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->packet_sequence_number[i] == written->packet_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
}

/* Binary Packet Header: written and read back, then read and written back */
static void check_binary_packet_header(void) {
  BinaryPacketHeader sent;
  BinaryPacketHeader got;
  uint8_t wire[12];
  uint8_t again[12];

  any_binary_packet_header(&sent);
  assert(encode_binary_packet_header(&sent, wire, 0) == 12);
  lies_binary_packet_header(&sent, wire, 0);
  assert(decode_binary_packet_header(&got, wire, 0) == 12);
  equal_binary_packet_header(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_binary_packet_header(&got, wire, 0) == 12);
  assert(encode_binary_packet_header(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Simple Binary Header: 8 bytes ------------------------------------------- */

/* Template ID and length of message root */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t template_id[2];   /* bytes 2 to 3 */
  uint8_t schema_id[2];     /* bytes 4 to 5 */
  uint8_t version[2];       /* bytes 6 to 7 */
} SimpleBinaryHeader;

/* any Simple Binary Header at all: every byte one the checker chooses */
static void any_simple_binary_header(SimpleBinaryHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
}

/* Simple Binary Header to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_simple_binary_header(const SimpleBinaryHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->template_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->schema_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }

  return at;
}

/* Simple Binary Header off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_simple_binary_header(SimpleBinaryHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }

  return at;
}

/* every field of Simple Binary Header lies on the wire at its own offset */
static void lies_simple_binary_header(const SimpleBinaryHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->version[i]); }
}

/* what was read of Simple Binary Header is what was written, byte for byte */
static void equal_simple_binary_header(const SimpleBinaryHeader *read, const SimpleBinaryHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->template_id[i] == written->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->schema_id[i] == written->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
}

/* Simple Binary Header: written and read back, then read and written back */
static void check_simple_binary_header(void) {
  SimpleBinaryHeader sent;
  SimpleBinaryHeader got;
  uint8_t wire[8];
  uint8_t again[8];

  any_simple_binary_header(&sent);
  assert(encode_simple_binary_header(&sent, wire, 0) == 8);
  lies_simple_binary_header(&sent, wire, 0);
  assert(decode_simple_binary_header(&got, wire, 0) == 8);
  equal_simple_binary_header(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_simple_binary_header(&got, wire, 0) == 8);
  assert(encode_simple_binary_header(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 10 bytes ------------------------------------------------ */

/* Message Size followed by the Simple Binary Header */
typedef struct {
  uint8_t message_size[2];                  /* bytes 0 to 1 */
  SimpleBinaryHeader simple_binary_header;  /* bytes 2 to 9 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->message_size[i] = arbitrary(); }
  any_simple_binary_header(&record->simple_binary_header);
}

/* Message Header to the wire: 10 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_size[i]; }
  at = encode_simple_binary_header(&record->simple_binary_header, wire, at);

  return at;
}

/* Message Header off the wire: 10 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->message_size[i] = wire[at++]; }
  at = decode_simple_binary_header(&record->simple_binary_header, wire, at);

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->message_size[i]); }
  lies_simple_binary_header(&record->simple_binary_header, wire, at + 2);
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->message_size[i] == written->message_size[i]); }
  equal_simple_binary_header(&read->simple_binary_header, &written->simple_binary_header);
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[10];
  uint8_t again[10];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 10);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 10);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 10; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 10);
  assert(encode_message_header(&got, again, 0) == 10);
  for (size_t i = 0; i < 10; i++) { assert(again[i] == wire[i]); }
}

/* ---- Group Size: 3 bytes ----------------------------------------------------- */

/* Repeating group dimensions */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t num_in_group;     /* byte 2 */
} GroupSize;

/* any Group Size at all: every byte one the checker chooses */
static void any_group_size(GroupSize *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  record->num_in_group = arbitrary();
}

/* Group Size to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_group_size(const GroupSize *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  wire[at++] = record->num_in_group;

  return at;
}

/* Group Size off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_group_size(GroupSize *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  record->num_in_group = wire[at++];

  return at;
}

/* every field of Group Size lies on the wire at its own offset */
static void lies_group_size(const GroupSize *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  assert(wire[at + 2] == record->num_in_group);
}

/* what was read of Group Size is what was written, byte for byte */
static void equal_group_size(const GroupSize *read, const GroupSize *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  assert(read->num_in_group == written->num_in_group);
}

/* Group Size: written and read back, then read and written back */
static void check_group_size(void) {
  GroupSize sent;
  GroupSize got;
  uint8_t wire[3];
  uint8_t again[3];

  any_group_size(&sent);
  assert(encode_group_size(&sent, wire, 0) == 3);
  lies_group_size(&sent, wire, 0);
  assert(decode_group_size(&got, wire, 0) == 3);
  equal_group_size(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_group_size(&got, wire, 0) == 3);
  assert(encode_group_size(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Admin Login: 1 byte ----------------------------------------------------- */

/* AdminLogin */
typedef struct {
  uint8_t heart_bt_int;  /* byte 0 */
} AdminLogin;

/* any Admin Login at all: every byte one the checker chooses */
static void any_admin_login(AdminLogin *record) {
  record->heart_bt_int = arbitrary();
}

/* Admin Login to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_admin_login(const AdminLogin *record, uint8_t *wire, size_t at) {
  wire[at++] = record->heart_bt_int;

  return at;
}

/* Admin Login off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_admin_login(AdminLogin *record, const uint8_t *wire, size_t at) {
  record->heart_bt_int = wire[at++];

  return at;
}

/* every field of Admin Login lies on the wire at its own offset */
static void lies_admin_login(const AdminLogin *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->heart_bt_int);
}

/* what was read of Admin Login is what was written, byte for byte */
static void equal_admin_login(const AdminLogin *read, const AdminLogin *written) {
  assert(read->heart_bt_int == written->heart_bt_int);
}

/* Admin Login: written and read back, then read and written back */
static void check_admin_login(void) {
  AdminLogin sent;
  AdminLogin got;
  uint8_t wire[1];
  uint8_t again[1];

  any_admin_login(&sent);
  assert(encode_admin_login(&sent, wire, 0) == 1);
  lies_admin_login(&sent, wire, 0);
  assert(decode_admin_login(&got, wire, 0) == 1);
  equal_admin_login(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_admin_login(&got, wire, 0) == 1);
  assert(encode_admin_login(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- Admin Logout: 180 bytes ------------------------------------------------- */

/* AdminLogout */
typedef struct {
  uint8_t logout_text[180];  /* bytes 0 to 179 */
} AdminLogout;

/* any Admin Logout at all: every byte one the checker chooses */
static void any_admin_logout(AdminLogout *record) {
  for (size_t i = 0; i < 180; i++) { record->logout_text[i] = arbitrary(); }
}

/* Admin Logout to the wire: 180 bytes from at, returning where the next byte goes */
static size_t encode_admin_logout(const AdminLogout *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 180; i++) { wire[at++] = record->logout_text[i]; }

  return at;
}

/* Admin Logout off the wire: 180 bytes from at, returning where the next byte lies */
static size_t decode_admin_logout(AdminLogout *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 180; i++) { record->logout_text[i] = wire[at++]; }

  return at;
}

/* every field of Admin Logout lies on the wire at its own offset */
static void lies_admin_logout(const AdminLogout *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 180; i++) { assert(wire[at + 0 + i] == record->logout_text[i]); }
}

/* what was read of Admin Logout is what was written, byte for byte */
static void equal_admin_logout(const AdminLogout *read, const AdminLogout *written) {
  for (size_t i = 0; i < 180; i++) { assert(read->logout_text[i] == written->logout_text[i]); }
}

/* Admin Logout: written and read back, then read and written back */
static void check_admin_logout(void) {
  AdminLogout sent;
  AdminLogout got;
  uint8_t wire[180];
  uint8_t again[180];

  any_admin_logout(&sent);
  assert(encode_admin_logout(&sent, wire, 0) == 180);
  lies_admin_logout(&sent, wire, 0);
  assert(decode_admin_logout(&got, wire, 0) == 180);
  equal_admin_logout(&got, &sent);

  for (size_t i = 0; i < 180; i++) { wire[i] = arbitrary(); }
  assert(decode_admin_logout(&got, wire, 0) == 180);
  assert(encode_admin_logout(&got, again, 0) == 180);
  for (size_t i = 0; i < 180; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Status: 30 bytes ----------------------------------------------- */

/* SecurityStatus */
typedef struct {
  uint8_t transact_time[8];         /* bytes 0 to 7 */
  uint8_t security_group[6];        /* bytes 8 to 13 */
  uint8_t asset[6];                 /* bytes 14 to 19 */
  uint8_t security_id_optional[4];  /* bytes 20 to 23 */
  uint8_t trade_date[2];            /* bytes 24 to 25 */
  uint8_t match_event_indicator;    /* byte 26 */
  uint8_t security_trading_status;  /* byte 27 */
  uint8_t halt_reason;              /* byte 28 */
  uint8_t security_trading_event;   /* byte 29 */
} SecurityStatus;

/* any Security Status at all: every byte one the checker chooses */
static void any_security_status(SecurityStatus *record) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->security_group[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->asset[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->security_trading_status = arbitrary();
  record->halt_reason = arbitrary();
  record->security_trading_event = arbitrary();
}

/* Security Status to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_security_status(const SecurityStatus *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->security_group[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->asset[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id_optional[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->security_trading_status;
  wire[at++] = record->halt_reason;
  wire[at++] = record->security_trading_event;

  return at;
}

/* Security Status off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_security_status(SecurityStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->security_group[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->asset[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->security_trading_status = wire[at++];
  record->halt_reason = wire[at++];
  record->security_trading_event = wire[at++];

  return at;
}

/* every field of Security Status lies on the wire at its own offset */
static void lies_security_status(const SecurityStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 8 + i] == record->security_group[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 14 + i] == record->asset[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->security_id_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->trade_date[i]); }
  assert(wire[at + 26] == record->match_event_indicator);
  assert(wire[at + 27] == record->security_trading_status);
  assert(wire[at + 28] == record->halt_reason);
  assert(wire[at + 29] == record->security_trading_event);
}

/* what was read of Security Status is what was written, byte for byte */
static void equal_security_status(const SecurityStatus *read, const SecurityStatus *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->security_group[i] == written->security_group[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->asset[i] == written->asset[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id_optional[i] == written->security_id_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->security_trading_status == written->security_trading_status);
  assert(read->halt_reason == written->halt_reason);
  assert(read->security_trading_event == written->security_trading_event);
}

/* Security Status: written and read back, then read and written back */
static void check_security_status(void) {
  SecurityStatus sent;
  SecurityStatus got;
  uint8_t wire[30];
  uint8_t again[30];

  any_security_status(&sent);
  assert(encode_security_status(&sent, wire, 0) == 30);
  lies_security_status(&sent, wire, 0);
  assert(decode_security_status(&got, wire, 0) == 30);
  equal_security_status(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_security_status(&got, wire, 0) == 30);
  assert(encode_security_status(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Group Size 8 Byte: 8 bytes ---------------------------------------------- */

/* 8 Byte aligned repeating group dimensions */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t padding_5[5];     /* bytes 2 to 6 */
  uint8_t num_in_group;     /* byte 7 */
} GroupSize8Byte;

/* any Group Size 8 Byte at all: every byte one the checker chooses */
static void any_group_size8_byte(GroupSize8Byte *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->padding_5[i] = arbitrary(); }
  record->num_in_group = arbitrary();
}

/* Group Size 8 Byte to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_group_size8_byte(const GroupSize8Byte *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->padding_5[i]; }
  wire[at++] = record->num_in_group;

  return at;
}

/* Group Size 8 Byte off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_group_size8_byte(GroupSize8Byte *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->padding_5[i] = wire[at++]; }
  record->num_in_group = wire[at++];

  return at;
}

/* every field of Group Size 8 Byte lies on the wire at its own offset */
static void lies_group_size8_byte(const GroupSize8Byte *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 2 + i] == record->padding_5[i]); }
  assert(wire[at + 7] == record->num_in_group);
}

/* what was read of Group Size 8 Byte is what was written, byte for byte */
static void equal_group_size8_byte(const GroupSize8Byte *read, const GroupSize8Byte *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->padding_5[i] == written->padding_5[i]); }
  assert(read->num_in_group == written->num_in_group);
}

/* Group Size 8 Byte: written and read back, then read and written back */
static void check_group_size8_byte(void) {
  GroupSize8Byte sent;
  GroupSize8Byte got;
  uint8_t wire[8];
  uint8_t again[8];

  any_group_size8_byte(&sent);
  assert(encode_group_size8_byte(&sent, wire, 0) == 8);
  lies_group_size8_byte(&sent, wire, 0);
  assert(decode_group_size8_byte(&got, wire, 0) == 8);
  equal_group_size8_byte(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_group_size8_byte(&got, wire, 0) == 8);
  assert(encode_group_size8_byte(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Maturity Month Year: 5 bytes -------------------------------------------- */

/* MDInstrumentDefinitionFuture */
typedef struct {
  uint8_t year[2];  /* bytes 0 to 1 */
  uint8_t month;    /* byte 2 */
  uint8_t day;      /* byte 3 */
  uint8_t week;     /* byte 4 */
} MaturityMonthYear;

/* any Maturity Month Year at all: every byte one the checker chooses */
static void any_maturity_month_year(MaturityMonthYear *record) {
  for (size_t i = 0; i < 2; i++) { record->year[i] = arbitrary(); }
  record->month = arbitrary();
  record->day = arbitrary();
  record->week = arbitrary();
}

/* Maturity Month Year to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_maturity_month_year(const MaturityMonthYear *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->year[i]; }
  wire[at++] = record->month;
  wire[at++] = record->day;
  wire[at++] = record->week;

  return at;
}

/* Maturity Month Year off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_maturity_month_year(MaturityMonthYear *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->year[i] = wire[at++]; }
  record->month = wire[at++];
  record->day = wire[at++];
  record->week = wire[at++];

  return at;
}

/* every field of Maturity Month Year lies on the wire at its own offset */
static void lies_maturity_month_year(const MaturityMonthYear *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->year[i]); }
  assert(wire[at + 2] == record->month);
  assert(wire[at + 3] == record->day);
  assert(wire[at + 4] == record->week);
}

/* what was read of Maturity Month Year is what was written, byte for byte */
static void equal_maturity_month_year(const MaturityMonthYear *read, const MaturityMonthYear *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->year[i] == written->year[i]); }
  assert(read->month == written->month);
  assert(read->day == written->day);
  assert(read->week == written->week);
}

/* Maturity Month Year: written and read back, then read and written back */
static void check_maturity_month_year(void) {
  MaturityMonthYear sent;
  MaturityMonthYear got;
  uint8_t wire[5];
  uint8_t again[5];

  any_maturity_month_year(&sent);
  assert(encode_maturity_month_year(&sent, wire, 0) == 5);
  lies_maturity_month_year(&sent, wire, 0);
  assert(decode_maturity_month_year(&got, wire, 0) == 5);
  equal_maturity_month_year(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_maturity_month_year(&got, wire, 0) == 5);
  assert(encode_maturity_month_year(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Negotiate: 78 bytes ----------------------------------------------------- */

/* Negotiate */
typedef struct {
  uint8_t hmac_signature[32];    /* bytes 0 to 31 */
  uint8_t access_key_id[20];     /* bytes 32 to 51 */
  uint8_t uuid[8];               /* bytes 52 to 59 */
  uint8_t request_timestamp[8];  /* bytes 60 to 67 */
  uint8_t session[5];            /* bytes 68 to 72 */
  uint8_t firm[5];               /* bytes 73 to 77 */
} Negotiate;

/* any Negotiate at all: every byte one the checker chooses */
static void any_negotiate(Negotiate *record) {
  for (size_t i = 0; i < 32; i++) { record->hmac_signature[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->access_key_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->session[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->firm[i] = arbitrary(); }
}

/* Negotiate to the wire: 78 bytes from at, returning where the next byte goes */
static size_t encode_negotiate(const Negotiate *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->hmac_signature[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->access_key_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_timestamp[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->session[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->firm[i]; }

  return at;
}

/* Negotiate off the wire: 78 bytes from at, returning where the next byte lies */
static size_t decode_negotiate(Negotiate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { record->hmac_signature[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->access_key_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->session[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->firm[i] = wire[at++]; }

  return at;
}

/* every field of Negotiate lies on the wire at its own offset */
static void lies_negotiate(const Negotiate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 0 + i] == record->hmac_signature[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 32 + i] == record->access_key_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->request_timestamp[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 68 + i] == record->session[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 73 + i] == record->firm[i]); }
}

/* what was read of Negotiate is what was written, byte for byte */
static void equal_negotiate(const Negotiate *read, const Negotiate *written) {
  for (size_t i = 0; i < 32; i++) { assert(read->hmac_signature[i] == written->hmac_signature[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->access_key_id[i] == written->access_key_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_timestamp[i] == written->request_timestamp[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->session[i] == written->session[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->firm[i] == written->firm[i]); }
}

/* Negotiate: written and read back, then read and written back */
static void check_negotiate(void) {
  Negotiate sent;
  Negotiate got;
  uint8_t wire[78];
  uint8_t again[78];

  any_negotiate(&sent);
  assert(encode_negotiate(&sent, wire, 0) == 78);
  lies_negotiate(&sent, wire, 0);
  assert(decode_negotiate(&got, wire, 0) == 78);
  equal_negotiate(&got, &sent);

  for (size_t i = 0; i < 78; i++) { wire[i] = arbitrary(); }
  assert(decode_negotiate(&got, wire, 0) == 78);
  assert(encode_negotiate(&got, again, 0) == 78);
  for (size_t i = 0; i < 78; i++) { assert(again[i] == wire[i]); }
}

/* ---- Negotiation Reject: 70 bytes -------------------------------------------- */

/* NegotiationReject */
typedef struct {
  uint8_t reason[48];            /* bytes 0 to 47 */
  uint8_t uuid[8];               /* bytes 48 to 55 */
  uint8_t request_timestamp[8];  /* bytes 56 to 63 */
  uint8_t error_codes;           /* byte 64 */
  uint8_t padding_5[5];          /* bytes 65 to 69 */
} NegotiationReject;

/* any Negotiation Reject at all: every byte one the checker chooses */
static void any_negotiation_reject(NegotiationReject *record) {
  for (size_t i = 0; i < 48; i++) { record->reason[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = arbitrary(); }
  record->error_codes = arbitrary();
  for (size_t i = 0; i < 5; i++) { record->padding_5[i] = arbitrary(); }
}

/* Negotiation Reject to the wire: 70 bytes from at, returning where the next byte goes */
static size_t encode_negotiation_reject(const NegotiationReject *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { wire[at++] = record->reason[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_timestamp[i]; }
  wire[at++] = record->error_codes;
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->padding_5[i]; }

  return at;
}

/* Negotiation Reject off the wire: 70 bytes from at, returning where the next byte lies */
static size_t decode_negotiation_reject(NegotiationReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { record->reason[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = wire[at++]; }
  record->error_codes = wire[at++];
  for (size_t i = 0; i < 5; i++) { record->padding_5[i] = wire[at++]; }

  return at;
}

/* every field of Negotiation Reject lies on the wire at its own offset */
static void lies_negotiation_reject(const NegotiationReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { assert(wire[at + 0 + i] == record->reason[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->request_timestamp[i]); }
  assert(wire[at + 64] == record->error_codes);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 65 + i] == record->padding_5[i]); }
}

/* what was read of Negotiation Reject is what was written, byte for byte */
static void equal_negotiation_reject(const NegotiationReject *read, const NegotiationReject *written) {
  for (size_t i = 0; i < 48; i++) { assert(read->reason[i] == written->reason[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_timestamp[i] == written->request_timestamp[i]); }
  assert(read->error_codes == written->error_codes);
  for (size_t i = 0; i < 5; i++) { assert(read->padding_5[i] == written->padding_5[i]); }
}

/* Negotiation Reject: written and read back, then read and written back */
static void check_negotiation_reject(void) {
  NegotiationReject sent;
  NegotiationReject got;
  uint8_t wire[70];
  uint8_t again[70];

  any_negotiation_reject(&sent);
  assert(encode_negotiation_reject(&sent, wire, 0) == 70);
  lies_negotiation_reject(&sent, wire, 0);
  assert(decode_negotiation_reject(&got, wire, 0) == 70);
  equal_negotiation_reject(&got, &sent);

  for (size_t i = 0; i < 70; i++) { wire[i] = arbitrary(); }
  assert(decode_negotiation_reject(&got, wire, 0) == 70);
  assert(encode_negotiation_reject(&got, again, 0) == 70);
  for (size_t i = 0; i < 70; i++) { assert(again[i] == wire[i]); }
}

/* ---- Negotiation Response: 22 bytes ------------------------------------------ */

/* NegotiationResponse */
typedef struct {
  uint8_t uuid[8];                             /* bytes 0 to 7 */
  uint8_t request_timestamp[8];                /* bytes 8 to 15 */
  uint8_t secret_key_secure_id_expiration[2];  /* bytes 16 to 17 */
  uint8_t padding_4[4];                        /* bytes 18 to 21 */
} NegotiationResponse;

/* any Negotiation Response at all: every byte one the checker chooses */
static void any_negotiation_response(NegotiationResponse *record) {
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->secret_key_secure_id_expiration[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->padding_4[i] = arbitrary(); }
}

/* Negotiation Response to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_negotiation_response(const NegotiationResponse *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_timestamp[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->secret_key_secure_id_expiration[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->padding_4[i]; }

  return at;
}

/* Negotiation Response off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_negotiation_response(NegotiationResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->secret_key_secure_id_expiration[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->padding_4[i] = wire[at++]; }

  return at;
}

/* every field of Negotiation Response lies on the wire at its own offset */
static void lies_negotiation_response(const NegotiationResponse *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->request_timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->secret_key_secure_id_expiration[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->padding_4[i]); }
}

/* what was read of Negotiation Response is what was written, byte for byte */
static void equal_negotiation_response(const NegotiationResponse *read, const NegotiationResponse *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_timestamp[i] == written->request_timestamp[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->secret_key_secure_id_expiration[i] == written->secret_key_secure_id_expiration[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->padding_4[i] == written->padding_4[i]); }
}

/* Negotiation Response: written and read back, then read and written back */
static void check_negotiation_response(void) {
  NegotiationResponse sent;
  NegotiationResponse got;
  uint8_t wire[22];
  uint8_t again[22];

  any_negotiation_response(&sent);
  assert(encode_negotiation_response(&sent, wire, 0) == 22);
  lies_negotiation_response(&sent, wire, 0);
  assert(decode_negotiation_response(&got, wire, 0) == 22);
  equal_negotiation_response(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_negotiation_response(&got, wire, 0) == 22);
  assert(encode_negotiation_response(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- Terminate: 70 bytes ----------------------------------------------------- */

/* Terminate */
typedef struct {
  uint8_t reason[48];            /* bytes 0 to 47 */
  uint8_t uuid[8];               /* bytes 48 to 55 */
  uint8_t request_timestamp[8];  /* bytes 56 to 63 */
  uint8_t error_codes;           /* byte 64 */
  uint8_t padding_5[5];          /* bytes 65 to 69 */
} Terminate;

/* any Terminate at all: every byte one the checker chooses */
static void any_terminate(Terminate *record) {
  for (size_t i = 0; i < 48; i++) { record->reason[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = arbitrary(); }
  record->error_codes = arbitrary();
  for (size_t i = 0; i < 5; i++) { record->padding_5[i] = arbitrary(); }
}

/* Terminate to the wire: 70 bytes from at, returning where the next byte goes */
static size_t encode_terminate(const Terminate *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { wire[at++] = record->reason[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->uuid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->request_timestamp[i]; }
  wire[at++] = record->error_codes;
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->padding_5[i]; }

  return at;
}

/* Terminate off the wire: 70 bytes from at, returning where the next byte lies */
static size_t decode_terminate(Terminate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { record->reason[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->uuid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->request_timestamp[i] = wire[at++]; }
  record->error_codes = wire[at++];
  for (size_t i = 0; i < 5; i++) { record->padding_5[i] = wire[at++]; }

  return at;
}

/* every field of Terminate lies on the wire at its own offset */
static void lies_terminate(const Terminate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 48; i++) { assert(wire[at + 0 + i] == record->reason[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->request_timestamp[i]); }
  assert(wire[at + 64] == record->error_codes);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 65 + i] == record->padding_5[i]); }
}

/* what was read of Terminate is what was written, byte for byte */
static void equal_terminate(const Terminate *read, const Terminate *written) {
  for (size_t i = 0; i < 48; i++) { assert(read->reason[i] == written->reason[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->uuid[i] == written->uuid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->request_timestamp[i] == written->request_timestamp[i]); }
  assert(read->error_codes == written->error_codes);
  for (size_t i = 0; i < 5; i++) { assert(read->padding_5[i] == written->padding_5[i]); }
}

/* Terminate: written and read back, then read and written back */
static void check_terminate(void) {
  Terminate sent;
  Terminate got;
  uint8_t wire[70];
  uint8_t again[70];

  any_terminate(&sent);
  assert(encode_terminate(&sent, wire, 0) == 70);
  lies_terminate(&sent, wire, 0);
  assert(decode_terminate(&got, wire, 0) == 70);
  equal_terminate(&got, &sent);

  for (size_t i = 0; i < 70; i++) { wire[i] = arbitrary(); }
  assert(decode_terminate(&got, wire, 0) == 70);
  assert(encode_terminate(&got, again, 0) == 70);
  for (size_t i = 0; i < 70; i++) { assert(again[i] == wire[i]); }
}

/* ---- Request Reject: 105 bytes ----------------------------------------------- */

/* RequestReject */
typedef struct {
  uint8_t md_req_id_optional[4];  /* bytes 0 to 3 */
  uint8_t md_req_rej_reason;      /* byte 4 */
  uint8_t session_text[100];      /* bytes 5 to 104 */
} RequestReject;

/* any Request Reject at all: every byte one the checker chooses */
static void any_request_reject(RequestReject *record) {
  for (size_t i = 0; i < 4; i++) { record->md_req_id_optional[i] = arbitrary(); }
  record->md_req_rej_reason = arbitrary();
  for (size_t i = 0; i < 100; i++) { record->session_text[i] = arbitrary(); }
}

/* Request Reject to the wire: 105 bytes from at, returning where the next byte goes */
static size_t encode_request_reject(const RequestReject *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->md_req_id_optional[i]; }
  wire[at++] = record->md_req_rej_reason;
  for (size_t i = 0; i < 100; i++) { wire[at++] = record->session_text[i]; }

  return at;
}

/* Request Reject off the wire: 105 bytes from at, returning where the next byte lies */
static size_t decode_request_reject(RequestReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->md_req_id_optional[i] = wire[at++]; }
  record->md_req_rej_reason = wire[at++];
  for (size_t i = 0; i < 100; i++) { record->session_text[i] = wire[at++]; }

  return at;
}

/* every field of Request Reject lies on the wire at its own offset */
static void lies_request_reject(const RequestReject *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->md_req_id_optional[i]); }
  assert(wire[at + 4] == record->md_req_rej_reason);
  for (size_t i = 0; i < 100; i++) { assert(wire[at + 5 + i] == record->session_text[i]); }
}

/* what was read of Request Reject is what was written, byte for byte */
static void equal_request_reject(const RequestReject *read, const RequestReject *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->md_req_id_optional[i] == written->md_req_id_optional[i]); }
  assert(read->md_req_rej_reason == written->md_req_rej_reason);
  for (size_t i = 0; i < 100; i++) { assert(read->session_text[i] == written->session_text[i]); }
}

/* Request Reject: written and read back, then read and written back */
static void check_request_reject(void) {
  RequestReject sent;
  RequestReject got;
  uint8_t wire[105];
  uint8_t again[105];

  any_request_reject(&sent);
  assert(encode_request_reject(&sent, wire, 0) == 105);
  lies_request_reject(&sent, wire, 0);
  assert(decode_request_reject(&got, wire, 0) == 105);
  equal_request_reject(&got, &sent);

  for (size_t i = 0; i < 105; i++) { wire[i] = arbitrary(); }
  assert(decode_request_reject(&got, wire, 0) == 105);
  assert(encode_request_reject(&got, again, 0) == 105);
  for (size_t i = 0; i < 105; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_binary_packet_header();
  check_simple_binary_header();
  check_message_header();
  check_group_size();
  check_admin_login();
  check_admin_logout();
  check_security_status();
  check_group_size8_byte();
  check_maturity_month_year();
  check_negotiate();
  check_negotiation_reject();
  check_negotiation_response();
  check_terminate();
  check_request_reject();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
