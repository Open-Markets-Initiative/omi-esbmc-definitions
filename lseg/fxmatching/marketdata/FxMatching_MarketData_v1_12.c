// lseg/fxmatching/marketdata/FxMatching_MarketData_v1_12.c
/*
 * London Stock Exchange Market Data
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

/* ---- Binary Packet Header: 20 bytes ------------------------------------------ */

/* Standard technical header included in all packets sent */
typedef struct {
  uint8_t msg_seq_num[8];   /* bytes 0 to 7 */
  uint8_t sending_time[8];  /* bytes 8 to 15 */
  uint8_t hdr_len;          /* byte 16 */
  uint8_t hdr_ver;          /* byte 17 */
  uint8_t packet_len[2];    /* bytes 18 to 19 */
} BinaryPacketHeader;

/* any Binary Packet Header at all: every byte one the checker chooses */
static void any_binary_packet_header(BinaryPacketHeader *record) {
  for (size_t i = 0; i < 8; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  record->hdr_len = arbitrary();
  record->hdr_ver = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->packet_len[i] = arbitrary(); }
}

/* Binary Packet Header to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_binary_packet_header(const BinaryPacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  wire[at++] = record->hdr_len;
  wire[at++] = record->hdr_ver;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->packet_len[i]; }

  return at;
}

/* Binary Packet Header off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_binary_packet_header(BinaryPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  record->hdr_len = wire[at++];
  record->hdr_ver = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->packet_len[i] = wire[at++]; }

  return at;
}

/* every field of Binary Packet Header lies on the wire at its own offset */
static void lies_binary_packet_header(const BinaryPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->sending_time[i]); }
  assert(wire[at + 16] == record->hdr_len);
  assert(wire[at + 17] == record->hdr_ver);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->packet_len[i]); }
}

/* what was read of Binary Packet Header is what was written, byte for byte */
static void equal_binary_packet_header(const BinaryPacketHeader *read, const BinaryPacketHeader *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  assert(read->hdr_len == written->hdr_len);
  assert(read->hdr_ver == written->hdr_ver);
  for (size_t i = 0; i < 2; i++) { assert(read->packet_len[i] == written->packet_len[i]); }
}

/* Binary Packet Header: written and read back, then read and written back */
static void check_binary_packet_header(void) {
  BinaryPacketHeader sent;
  BinaryPacketHeader got;
  uint8_t wire[20];
  uint8_t again[20];

  any_binary_packet_header(&sent);
  assert(encode_binary_packet_header(&sent, wire, 0) == 20);
  lies_binary_packet_header(&sent, wire, 0);
  assert(decode_binary_packet_header(&got, wire, 0) == 20);
  equal_binary_packet_header(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_binary_packet_header(&got, wire, 0) == 20);
  assert(encode_binary_packet_header(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sbe Header: 8 bytes ----------------------------------------------------- */

/* Simple Binary Encoding Header */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t template_id[2];   /* bytes 2 to 3 */
  uint8_t schema_id[2];     /* bytes 4 to 5 */
  uint8_t version[2];       /* bytes 6 to 7 */
} SbeHeader;

/* any Sbe Header at all: every byte one the checker chooses */
static void any_sbe_header(SbeHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
}

/* Sbe Header to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_sbe_header(const SbeHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->template_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->schema_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }

  return at;
}

/* Sbe Header off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_sbe_header(SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->template_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->schema_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }

  return at;
}

/* every field of Sbe Header lies on the wire at its own offset */
static void lies_sbe_header(const SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->version[i]); }
}

/* what was read of Sbe Header is what was written, byte for byte */
static void equal_sbe_header(const SbeHeader *read, const SbeHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->template_id[i] == written->template_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->schema_id[i] == written->schema_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
}

/* Sbe Header: written and read back, then read and written back */
static void check_sbe_header(void) {
  SbeHeader sent;
  SbeHeader got;
  uint8_t wire[8];
  uint8_t again[8];

  any_sbe_header(&sent);
  assert(encode_sbe_header(&sent, wire, 0) == 8);
  lies_sbe_header(&sent, wire, 0);
  assert(decode_sbe_header(&got, wire, 0) == 8);
  equal_sbe_header(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_sbe_header(&got, wire, 0) == 8);
  assert(encode_sbe_header(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Group Size: 4 bytes ----------------------------------------------------- */

/* Repeating group dimensions */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t num_in_group[2];  /* bytes 2 to 3 */
} GroupSize;

/* any Group Size at all: every byte one the checker chooses */
static void any_group_size(GroupSize *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->num_in_group[i] = arbitrary(); }
}

/* Group Size to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_group_size(const GroupSize *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->num_in_group[i]; }

  return at;
}

/* Group Size off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_group_size(GroupSize *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->num_in_group[i] = wire[at++]; }

  return at;
}

/* every field of Group Size lies on the wire at its own offset */
static void lies_group_size(const GroupSize *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->num_in_group[i]); }
}

/* what was read of Group Size is what was written, byte for byte */
static void equal_group_size(const GroupSize *read, const GroupSize *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->num_in_group[i] == written->num_in_group[i]); }
}

/* Group Size: written and read back, then read and written back */
static void check_group_size(void) {
  GroupSize sent;
  GroupSize got;
  uint8_t wire[4];
  uint8_t again[4];

  any_group_size(&sent);
  assert(encode_group_size(&sent, wire, 0) == 4);
  lies_group_size(&sent, wire, 0);
  assert(decode_group_size(&got, wire, 0) == 4);
  equal_group_size(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_group_size(&got, wire, 0) == 4);
  assert(encode_group_size(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Date: 4 bytes ----------------------------------------------------- */

/* Trade */
typedef struct {
  uint8_t year[2];  /* bytes 0 to 1 */
  uint8_t month;    /* byte 2 */
  uint8_t day;      /* byte 3 */
} TradeDate;

/* any Trade Date at all: every byte one the checker chooses */
static void any_trade_date(TradeDate *record) {
  for (size_t i = 0; i < 2; i++) { record->year[i] = arbitrary(); }
  record->month = arbitrary();
  record->day = arbitrary();
}

/* Trade Date to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_trade_date(const TradeDate *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->year[i]; }
  wire[at++] = record->month;
  wire[at++] = record->day;

  return at;
}

/* Trade Date off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_trade_date(TradeDate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->year[i] = wire[at++]; }
  record->month = wire[at++];
  record->day = wire[at++];

  return at;
}

/* every field of Trade Date lies on the wire at its own offset */
static void lies_trade_date(const TradeDate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->year[i]); }
  assert(wire[at + 2] == record->month);
  assert(wire[at + 3] == record->day);
}

/* what was read of Trade Date is what was written, byte for byte */
static void equal_trade_date(const TradeDate *read, const TradeDate *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->year[i] == written->year[i]); }
  assert(read->month == written->month);
  assert(read->day == written->day);
}

/* Trade Date: written and read back, then read and written back */
static void check_trade_date(void) {
  TradeDate sent;
  TradeDate got;
  uint8_t wire[4];
  uint8_t again[4];

  any_trade_date(&sent);
  assert(encode_trade_date(&sent, wire, 0) == 4);
  lies_trade_date(&sent, wire, 0);
  assert(decode_trade_date(&got, wire, 0) == 4);
  equal_trade_date(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_date(&got, wire, 0) == 4);
  assert(encode_trade_date(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Settl Date: 4 bytes ----------------------------------------------------- */

/* Instrument list and definition */
typedef struct {
  uint8_t year[2];  /* bytes 0 to 1 */
  uint8_t month;    /* byte 2 */
  uint8_t day;      /* byte 3 */
} SettlDate;

/* any Settl Date at all: every byte one the checker chooses */
static void any_settl_date(SettlDate *record) {
  for (size_t i = 0; i < 2; i++) { record->year[i] = arbitrary(); }
  record->month = arbitrary();
  record->day = arbitrary();
}

/* Settl Date to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_settl_date(const SettlDate *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->year[i]; }
  wire[at++] = record->month;
  wire[at++] = record->day;

  return at;
}

/* Settl Date off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_settl_date(SettlDate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->year[i] = wire[at++]; }
  record->month = wire[at++];
  record->day = wire[at++];

  return at;
}

/* every field of Settl Date lies on the wire at its own offset */
static void lies_settl_date(const SettlDate *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->year[i]); }
  assert(wire[at + 2] == record->month);
  assert(wire[at + 3] == record->day);
}

/* what was read of Settl Date is what was written, byte for byte */
static void equal_settl_date(const SettlDate *read, const SettlDate *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->year[i] == written->year[i]); }
  assert(read->month == written->month);
  assert(read->day == written->day);
}

/* Settl Date: written and read back, then read and written back */
static void check_settl_date(void) {
  SettlDate sent;
  SettlDate got;
  uint8_t wire[4];
  uint8_t again[4];

  any_settl_date(&sent);
  assert(encode_settl_date(&sent, wire, 0) == 4);
  lies_settl_date(&sent, wire, 0);
  assert(decode_settl_date(&got, wire, 0) == 4);
  equal_settl_date(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_settl_date(&got, wire, 0) == 4);
  assert(encode_settl_date(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Snapshot Conflation Interval: 5 bytes ----------------------------------- */

/* Instrument list and definition */
typedef struct {
  uint8_t hour;            /* byte 0 */
  uint8_t minute;          /* byte 1 */
  uint8_t second;          /* byte 2 */
  uint8_t millisecond[2];  /* bytes 3 to 4 */
} SnapshotConflationInterval;

/* any Snapshot Conflation Interval at all: every byte one the checker chooses */
static void any_snapshot_conflation_interval(SnapshotConflationInterval *record) {
  record->hour = arbitrary();
  record->minute = arbitrary();
  record->second = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->millisecond[i] = arbitrary(); }
}

/* Snapshot Conflation Interval to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_snapshot_conflation_interval(const SnapshotConflationInterval *record, uint8_t *wire, size_t at) {
  wire[at++] = record->hour;
  wire[at++] = record->minute;
  wire[at++] = record->second;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->millisecond[i]; }

  return at;
}

/* Snapshot Conflation Interval off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_snapshot_conflation_interval(SnapshotConflationInterval *record, const uint8_t *wire, size_t at) {
  record->hour = wire[at++];
  record->minute = wire[at++];
  record->second = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->millisecond[i] = wire[at++]; }

  return at;
}

/* every field of Snapshot Conflation Interval lies on the wire at its own offset */
static void lies_snapshot_conflation_interval(const SnapshotConflationInterval *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->hour);
  assert(wire[at + 1] == record->minute);
  assert(wire[at + 2] == record->second);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 3 + i] == record->millisecond[i]); }
}

/* what was read of Snapshot Conflation Interval is what was written, byte for byte */
static void equal_snapshot_conflation_interval(const SnapshotConflationInterval *read, const SnapshotConflationInterval *written) {
  assert(read->hour == written->hour);
  assert(read->minute == written->minute);
  assert(read->second == written->second);
  for (size_t i = 0; i < 2; i++) { assert(read->millisecond[i] == written->millisecond[i]); }
}

/* Snapshot Conflation Interval: written and read back, then read and written back */
static void check_snapshot_conflation_interval(void) {
  SnapshotConflationInterval sent;
  SnapshotConflationInterval got;
  uint8_t wire[5];
  uint8_t again[5];

  any_snapshot_conflation_interval(&sent);
  assert(encode_snapshot_conflation_interval(&sent, wire, 0) == 5);
  lies_snapshot_conflation_interval(&sent, wire, 0);
  assert(decode_snapshot_conflation_interval(&got, wire, 0) == 5);
  equal_snapshot_conflation_interval(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_snapshot_conflation_interval(&got, wire, 0) == 5);
  assert(encode_snapshot_conflation_interval(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Inc Refresh Conflation Interval: 5 bytes -------------------------------- */

/* Instrument list and definition */
typedef struct {
  uint8_t hour;            /* byte 0 */
  uint8_t minute;          /* byte 1 */
  uint8_t second;          /* byte 2 */
  uint8_t millisecond[2];  /* bytes 3 to 4 */
} IncRefreshConflationInterval;

/* any Inc Refresh Conflation Interval at all: every byte one the checker chooses */
static void any_inc_refresh_conflation_interval(IncRefreshConflationInterval *record) {
  record->hour = arbitrary();
  record->minute = arbitrary();
  record->second = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->millisecond[i] = arbitrary(); }
}

/* Inc Refresh Conflation Interval to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_inc_refresh_conflation_interval(const IncRefreshConflationInterval *record, uint8_t *wire, size_t at) {
  wire[at++] = record->hour;
  wire[at++] = record->minute;
  wire[at++] = record->second;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->millisecond[i]; }

  return at;
}

/* Inc Refresh Conflation Interval off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_inc_refresh_conflation_interval(IncRefreshConflationInterval *record, const uint8_t *wire, size_t at) {
  record->hour = wire[at++];
  record->minute = wire[at++];
  record->second = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->millisecond[i] = wire[at++]; }

  return at;
}

/* every field of Inc Refresh Conflation Interval lies on the wire at its own offset */
static void lies_inc_refresh_conflation_interval(const IncRefreshConflationInterval *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->hour);
  assert(wire[at + 1] == record->minute);
  assert(wire[at + 2] == record->second);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 3 + i] == record->millisecond[i]); }
}

/* what was read of Inc Refresh Conflation Interval is what was written, byte for byte */
static void equal_inc_refresh_conflation_interval(const IncRefreshConflationInterval *read, const IncRefreshConflationInterval *written) {
  assert(read->hour == written->hour);
  assert(read->minute == written->minute);
  assert(read->second == written->second);
  for (size_t i = 0; i < 2; i++) { assert(read->millisecond[i] == written->millisecond[i]); }
}

/* Inc Refresh Conflation Interval: written and read back, then read and written back */
static void check_inc_refresh_conflation_interval(void) {
  IncRefreshConflationInterval sent;
  IncRefreshConflationInterval got;
  uint8_t wire[5];
  uint8_t again[5];

  any_inc_refresh_conflation_interval(&sent);
  assert(encode_inc_refresh_conflation_interval(&sent, wire, 0) == 5);
  lies_inc_refresh_conflation_interval(&sent, wire, 0);
  assert(decode_inc_refresh_conflation_interval(&got, wire, 0) == 5);
  equal_inc_refresh_conflation_interval(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_inc_refresh_conflation_interval(&got, wire, 0) == 5);
  assert(encode_inc_refresh_conflation_interval(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trades Feed Conflation Interval: 5 bytes -------------------------------- */

/* Instrument list and definition */
typedef struct {
  uint8_t hour;            /* byte 0 */
  uint8_t minute;          /* byte 1 */
  uint8_t second;          /* byte 2 */
  uint8_t millisecond[2];  /* bytes 3 to 4 */
} TradesFeedConflationInterval;

/* any Trades Feed Conflation Interval at all: every byte one the checker chooses */
static void any_trades_feed_conflation_interval(TradesFeedConflationInterval *record) {
  record->hour = arbitrary();
  record->minute = arbitrary();
  record->second = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->millisecond[i] = arbitrary(); }
}

/* Trades Feed Conflation Interval to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_trades_feed_conflation_interval(const TradesFeedConflationInterval *record, uint8_t *wire, size_t at) {
  wire[at++] = record->hour;
  wire[at++] = record->minute;
  wire[at++] = record->second;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->millisecond[i]; }

  return at;
}

/* Trades Feed Conflation Interval off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_trades_feed_conflation_interval(TradesFeedConflationInterval *record, const uint8_t *wire, size_t at) {
  record->hour = wire[at++];
  record->minute = wire[at++];
  record->second = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->millisecond[i] = wire[at++]; }

  return at;
}

/* every field of Trades Feed Conflation Interval lies on the wire at its own offset */
static void lies_trades_feed_conflation_interval(const TradesFeedConflationInterval *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->hour);
  assert(wire[at + 1] == record->minute);
  assert(wire[at + 2] == record->second);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 3 + i] == record->millisecond[i]); }
}

/* what was read of Trades Feed Conflation Interval is what was written, byte for byte */
static void equal_trades_feed_conflation_interval(const TradesFeedConflationInterval *read, const TradesFeedConflationInterval *written) {
  assert(read->hour == written->hour);
  assert(read->minute == written->minute);
  assert(read->second == written->second);
  for (size_t i = 0; i < 2; i++) { assert(read->millisecond[i] == written->millisecond[i]); }
}

/* Trades Feed Conflation Interval: written and read back, then read and written back */
static void check_trades_feed_conflation_interval(void) {
  TradesFeedConflationInterval sent;
  TradesFeedConflationInterval got;
  uint8_t wire[5];
  uint8_t again[5];

  any_trades_feed_conflation_interval(&sent);
  assert(encode_trades_feed_conflation_interval(&sent, wire, 0) == 5);
  lies_trades_feed_conflation_interval(&sent, wire, 0);
  assert(decode_trades_feed_conflation_interval(&got, wire, 0) == 5);
  equal_trades_feed_conflation_interval(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_trades_feed_conflation_interval(&got, wire, 0) == 5);
  assert(encode_trades_feed_conflation_interval(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Definition Conflation Interval: 5 bytes ------------------------ */

/* Instrument list and definition */
typedef struct {
  uint8_t hour;            /* byte 0 */
  uint8_t minute;          /* byte 1 */
  uint8_t second;          /* byte 2 */
  uint8_t millisecond[2];  /* bytes 3 to 4 */
} SecurityDefinitionConflationInterval;

/* any Security Definition Conflation Interval at all: every byte one the checker chooses */
static void any_security_definition_conflation_interval(SecurityDefinitionConflationInterval *record) {
  record->hour = arbitrary();
  record->minute = arbitrary();
  record->second = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->millisecond[i] = arbitrary(); }
}

/* Security Definition Conflation Interval to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_security_definition_conflation_interval(const SecurityDefinitionConflationInterval *record, uint8_t *wire, size_t at) {
  wire[at++] = record->hour;
  wire[at++] = record->minute;
  wire[at++] = record->second;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->millisecond[i]; }

  return at;
}

/* Security Definition Conflation Interval off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_security_definition_conflation_interval(SecurityDefinitionConflationInterval *record, const uint8_t *wire, size_t at) {
  record->hour = wire[at++];
  record->minute = wire[at++];
  record->second = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->millisecond[i] = wire[at++]; }

  return at;
}

/* every field of Security Definition Conflation Interval lies on the wire at its own offset */
static void lies_security_definition_conflation_interval(const SecurityDefinitionConflationInterval *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->hour);
  assert(wire[at + 1] == record->minute);
  assert(wire[at + 2] == record->second);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 3 + i] == record->millisecond[i]); }
}

/* what was read of Security Definition Conflation Interval is what was written, byte for byte */
static void equal_security_definition_conflation_interval(const SecurityDefinitionConflationInterval *read, const SecurityDefinitionConflationInterval *written) {
  assert(read->hour == written->hour);
  assert(read->minute == written->minute);
  assert(read->second == written->second);
  for (size_t i = 0; i < 2; i++) { assert(read->millisecond[i] == written->millisecond[i]); }
}

/* Security Definition Conflation Interval: written and read back, then read and written back */
static void check_security_definition_conflation_interval(void) {
  SecurityDefinitionConflationInterval sent;
  SecurityDefinitionConflationInterval got;
  uint8_t wire[5];
  uint8_t again[5];

  any_security_definition_conflation_interval(&sent);
  assert(encode_security_definition_conflation_interval(&sent, wire, 0) == 5);
  lies_security_definition_conflation_interval(&sent, wire, 0);
  assert(decode_security_definition_conflation_interval(&got, wire, 0) == 5);
  equal_security_definition_conflation_interval(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_security_definition_conflation_interval(&got, wire, 0) == 5);
  assert(encode_security_definition_conflation_interval(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Definition: 74 bytes ------------------------------------------- */

/* Instrument list and definition */
typedef struct {
  uint8_t security_update_action;                                                /* byte 0 */
  uint8_t last_update_time[8];                                                   /* bytes 1 to 8 */
  uint8_t symbol[16];                                                            /* bytes 9 to 24 */
  uint8_t security_id[4];                                                        /* bytes 25 to 28 */
  uint8_t security_id_source;                                                    /* byte 29 */
  uint8_t security_type;                                                         /* byte 30 */
  SettlDate settl_date;                                                          /* bytes 31 to 34 */
  uint8_t currency_1[3];                                                         /* bytes 35 to 37 */
  uint8_t currency_2[3];                                                         /* bytes 38 to 40 */
  uint8_t rate_precision;                                                        /* byte 41 */
  uint8_t left_dps;                                                              /* byte 42 */
  uint8_t right_dps;                                                             /* byte 43 */
  uint8_t cls;                                                                   /* byte 44 */
  uint8_t book_depth_price_threshold[8];                                         /* bytes 45 to 52 */
  SnapshotConflationInterval snapshot_conflation_interval;                       /* bytes 53 to 57 */
  IncRefreshConflationInterval inc_refresh_conflation_interval;                  /* bytes 58 to 62 */
  TradesFeedConflationInterval trades_feed_conflation_interval;                  /* bytes 63 to 67 */
  SecurityDefinitionConflationInterval security_definition_conflation_interval;  /* bytes 68 to 72 */
  uint8_t depth_of_book;                                                         /* byte 73 */
} SecurityDefinition;

/* any Security Definition at all: every byte one the checker chooses */
static void any_security_definition(SecurityDefinition *record) {
  record->security_update_action = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->last_update_time[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->security_id_source = arbitrary();
  record->security_type = arbitrary();
  any_settl_date(&record->settl_date);
  for (size_t i = 0; i < 3; i++) { record->currency_1[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->currency_2[i] = arbitrary(); }
  record->rate_precision = arbitrary();
  record->left_dps = arbitrary();
  record->right_dps = arbitrary();
  record->cls = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->book_depth_price_threshold[i] = arbitrary(); }
  any_snapshot_conflation_interval(&record->snapshot_conflation_interval);
  any_inc_refresh_conflation_interval(&record->inc_refresh_conflation_interval);
  any_trades_feed_conflation_interval(&record->trades_feed_conflation_interval);
  any_security_definition_conflation_interval(&record->security_definition_conflation_interval);
  record->depth_of_book = arbitrary();
}

/* Security Definition to the wire: 74 bytes from at, returning where the next byte goes */
static size_t encode_security_definition(const SecurityDefinition *record, uint8_t *wire, size_t at) {
  wire[at++] = record->security_update_action;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_update_time[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->security_id_source;
  wire[at++] = record->security_type;
  at = encode_settl_date(&record->settl_date, wire, at);
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency_1[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->currency_2[i]; }
  wire[at++] = record->rate_precision;
  wire[at++] = record->left_dps;
  wire[at++] = record->right_dps;
  wire[at++] = record->cls;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->book_depth_price_threshold[i]; }
  at = encode_snapshot_conflation_interval(&record->snapshot_conflation_interval, wire, at);
  at = encode_inc_refresh_conflation_interval(&record->inc_refresh_conflation_interval, wire, at);
  at = encode_trades_feed_conflation_interval(&record->trades_feed_conflation_interval, wire, at);
  at = encode_security_definition_conflation_interval(&record->security_definition_conflation_interval, wire, at);
  wire[at++] = record->depth_of_book;

  return at;
}

/* Security Definition off the wire: 74 bytes from at, returning where the next byte lies */
static size_t decode_security_definition(SecurityDefinition *record, const uint8_t *wire, size_t at) {
  record->security_update_action = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->last_update_time[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->security_id_source = wire[at++];
  record->security_type = wire[at++];
  at = decode_settl_date(&record->settl_date, wire, at);
  for (size_t i = 0; i < 3; i++) { record->currency_1[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->currency_2[i] = wire[at++]; }
  record->rate_precision = wire[at++];
  record->left_dps = wire[at++];
  record->right_dps = wire[at++];
  record->cls = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->book_depth_price_threshold[i] = wire[at++]; }
  at = decode_snapshot_conflation_interval(&record->snapshot_conflation_interval, wire, at);
  at = decode_inc_refresh_conflation_interval(&record->inc_refresh_conflation_interval, wire, at);
  at = decode_trades_feed_conflation_interval(&record->trades_feed_conflation_interval, wire, at);
  at = decode_security_definition_conflation_interval(&record->security_definition_conflation_interval, wire, at);
  record->depth_of_book = wire[at++];

  return at;
}

/* every field of Security Definition lies on the wire at its own offset */
static void lies_security_definition(const SecurityDefinition *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->security_update_action);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 1 + i] == record->last_update_time[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 9 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->security_id[i]); }
  assert(wire[at + 29] == record->security_id_source);
  assert(wire[at + 30] == record->security_type);
  lies_settl_date(&record->settl_date, wire, at + 31);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 35 + i] == record->currency_1[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 38 + i] == record->currency_2[i]); }
  assert(wire[at + 41] == record->rate_precision);
  assert(wire[at + 42] == record->left_dps);
  assert(wire[at + 43] == record->right_dps);
  assert(wire[at + 44] == record->cls);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 45 + i] == record->book_depth_price_threshold[i]); }
  lies_snapshot_conflation_interval(&record->snapshot_conflation_interval, wire, at + 53);
  lies_inc_refresh_conflation_interval(&record->inc_refresh_conflation_interval, wire, at + 58);
  lies_trades_feed_conflation_interval(&record->trades_feed_conflation_interval, wire, at + 63);
  lies_security_definition_conflation_interval(&record->security_definition_conflation_interval, wire, at + 68);
  assert(wire[at + 73] == record->depth_of_book);
}

/* what was read of Security Definition is what was written, byte for byte */
static void equal_security_definition(const SecurityDefinition *read, const SecurityDefinition *written) {
  assert(read->security_update_action == written->security_update_action);
  for (size_t i = 0; i < 8; i++) { assert(read->last_update_time[i] == written->last_update_time[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->security_id_source == written->security_id_source);
  assert(read->security_type == written->security_type);
  equal_settl_date(&read->settl_date, &written->settl_date);
  for (size_t i = 0; i < 3; i++) { assert(read->currency_1[i] == written->currency_1[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->currency_2[i] == written->currency_2[i]); }
  assert(read->rate_precision == written->rate_precision);
  assert(read->left_dps == written->left_dps);
  assert(read->right_dps == written->right_dps);
  assert(read->cls == written->cls);
  for (size_t i = 0; i < 8; i++) { assert(read->book_depth_price_threshold[i] == written->book_depth_price_threshold[i]); }
  equal_snapshot_conflation_interval(&read->snapshot_conflation_interval, &written->snapshot_conflation_interval);
  equal_inc_refresh_conflation_interval(&read->inc_refresh_conflation_interval, &written->inc_refresh_conflation_interval);
  equal_trades_feed_conflation_interval(&read->trades_feed_conflation_interval, &written->trades_feed_conflation_interval);
  equal_security_definition_conflation_interval(&read->security_definition_conflation_interval, &written->security_definition_conflation_interval);
  assert(read->depth_of_book == written->depth_of_book);
}

/* Security Definition: written and read back, then read and written back */
static void check_security_definition(void) {
  SecurityDefinition sent;
  SecurityDefinition got;
  uint8_t wire[74];
  uint8_t again[74];

  any_security_definition(&sent);
  assert(encode_security_definition(&sent, wire, 0) == 74);
  lies_security_definition(&sent, wire, 0);
  assert(decode_security_definition(&got, wire, 0) == 74);
  equal_security_definition(&got, &sent);

  for (size_t i = 0; i < 74; i++) { wire[i] = arbitrary(); }
  assert(decode_security_definition(&got, wire, 0) == 74);
  assert(encode_security_definition(&got, again, 0) == 74);
  for (size_t i = 0; i < 74; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_binary_packet_header();
  check_sbe_header();
  check_group_size();
  check_trade_date();
  check_settl_date();
  check_snapshot_conflation_interval();
  check_inc_refresh_conflation_interval();
  check_trades_feed_conflation_interval();
  check_security_definition_conflation_interval();
  check_security_definition();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
