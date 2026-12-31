// otcmarkets/linkats/multicast/LinkAts_Multicast_v4_13.c
/*
 * OTC Markets Group OTC Markets Multicast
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
 *   - the dispatch that chooses a message by its type
 *   - a run counted by a field
 *   - a field present only on a condition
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

/* ---- Packet Header: 12 bytes ------------------------------------------------- */

typedef struct {
  uint8_t packet_size[2];   /* bytes 0 to 1 */
  uint8_t seq_num[4];       /* bytes 2 to 5 */
  uint8_t packet_flag;      /* byte 6 */
  uint8_t message_count;    /* byte 7 */
  uint8_t packet_milli[4];  /* bytes 8 to 11 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->packet_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = arbitrary(); }
  record->packet_flag = arbitrary();
  record->message_count = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->packet_milli[i] = arbitrary(); }
}

/* Packet Header to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->packet_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seq_num[i]; }
  wire[at++] = record->packet_flag;
  wire[at++] = record->message_count;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->packet_milli[i]; }

  return at;
}

/* Packet Header off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->packet_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->seq_num[i] = wire[at++]; }
  record->packet_flag = wire[at++];
  record->message_count = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->packet_milli[i] = wire[at++]; }

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->packet_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->seq_num[i]); }
  assert(wire[at + 6] == record->packet_flag);
  assert(wire[at + 7] == record->message_count);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->packet_milli[i]); }
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->packet_size[i] == written->packet_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->seq_num[i] == written->seq_num[i]); }
  assert(read->packet_flag == written->packet_flag);
  assert(read->message_count == written->message_count);
  for (size_t i = 0; i < 4; i++) { assert(read->packet_milli[i] == written->packet_milli[i]); }
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[12];
  uint8_t again[12];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 12);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 12);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 12);
  assert(encode_packet_header(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 3 bytes ------------------------------------------------- */

/* Otc Udp Message Header */
typedef struct {
  uint8_t message_size[2];  /* bytes 0 to 1 */
  uint8_t message_type;     /* byte 2 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->message_size[i] = arbitrary(); }
  record->message_type = arbitrary();
}

/* Message Header to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_size[i]; }
  wire[at++] = record->message_type;

  return at;
}

/* Message Header off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->message_size[i] = wire[at++]; }
  record->message_type = wire[at++];

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->message_size[i]); }
  assert(wire[at + 2] == record->message_type);
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->message_size[i] == written->message_size[i]); }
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

/* ---- Start Of Spin Message: 17 bytes ----------------------------------------- */

/* This message appears on all quote channels and indicates the beginning of a spin message cycle. */
typedef struct {
  uint8_t channel_seq_num[4];        /* bytes 0 to 3 */
  uint8_t spin_type;                 /* byte 4 */
  uint8_t spin_start_time_milli[8];  /* bytes 5 to 12 */
  uint8_t spin_last_seq_num[4];      /* bytes 13 to 16 */
} StartOfSpinMessage;

/* any Start Of Spin Message at all: every byte one the checker chooses */
static void any_start_of_spin_message(StartOfSpinMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  record->spin_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->spin_start_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->spin_last_seq_num[i] = arbitrary(); }
}

/* Start Of Spin Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_start_of_spin_message(const StartOfSpinMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  wire[at++] = record->spin_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->spin_start_time_milli[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->spin_last_seq_num[i]; }

  return at;
}

/* Start Of Spin Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_start_of_spin_message(StartOfSpinMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  record->spin_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->spin_start_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->spin_last_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of Start Of Spin Message lies on the wire at its own offset */
static void lies_start_of_spin_message(const StartOfSpinMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  assert(wire[at + 4] == record->spin_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 5 + i] == record->spin_start_time_milli[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 13 + i] == record->spin_last_seq_num[i]); }
}

/* what was read of Start Of Spin Message is what was written, byte for byte */
static void equal_start_of_spin_message(const StartOfSpinMessage *read, const StartOfSpinMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  assert(read->spin_type == written->spin_type);
  for (size_t i = 0; i < 8; i++) { assert(read->spin_start_time_milli[i] == written->spin_start_time_milli[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->spin_last_seq_num[i] == written->spin_last_seq_num[i]); }
}

/* Start Of Spin Message: written and read back, then read and written back */
static void check_start_of_spin_message(void) {
  StartOfSpinMessage sent;
  StartOfSpinMessage got;
  uint8_t wire[17];
  uint8_t again[17];

  any_start_of_spin_message(&sent);
  assert(encode_start_of_spin_message(&sent, wire, 0) == 17);
  lies_start_of_spin_message(&sent, wire, 0);
  assert(decode_start_of_spin_message(&got, wire, 0) == 17);
  equal_start_of_spin_message(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_start_of_spin_message(&got, wire, 0) == 17);
  assert(encode_start_of_spin_message(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- End Of Spin Message: 21 bytes ------------------------------------------- */

/* This message appears on all quote channels and indicates the end of a spin message cycle. */
typedef struct {
  uint8_t channel_seq_num[4];      /* bytes 0 to 3 */
  uint8_t spin_type;               /* byte 4 */
  uint8_t spin_msg_ct[4];          /* bytes 5 to 8 */
  uint8_t spin_end_time_milli[8];  /* bytes 9 to 16 */
  uint8_t spin_last_seq_num[4];    /* bytes 17 to 20 */
} EndOfSpinMessage;

/* any End Of Spin Message at all: every byte one the checker chooses */
static void any_end_of_spin_message(EndOfSpinMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  record->spin_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->spin_msg_ct[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->spin_end_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->spin_last_seq_num[i] = arbitrary(); }
}

/* End Of Spin Message to the wire: 21 bytes from at, returning where the next byte goes */
static size_t encode_end_of_spin_message(const EndOfSpinMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  wire[at++] = record->spin_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->spin_msg_ct[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->spin_end_time_milli[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->spin_last_seq_num[i]; }

  return at;
}

/* End Of Spin Message off the wire: 21 bytes from at, returning where the next byte lies */
static size_t decode_end_of_spin_message(EndOfSpinMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  record->spin_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->spin_msg_ct[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->spin_end_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->spin_last_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of End Of Spin Message lies on the wire at its own offset */
static void lies_end_of_spin_message(const EndOfSpinMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  assert(wire[at + 4] == record->spin_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->spin_msg_ct[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->spin_end_time_milli[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->spin_last_seq_num[i]); }
}

/* what was read of End Of Spin Message is what was written, byte for byte */
static void equal_end_of_spin_message(const EndOfSpinMessage *read, const EndOfSpinMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  assert(read->spin_type == written->spin_type);
  for (size_t i = 0; i < 4; i++) { assert(read->spin_msg_ct[i] == written->spin_msg_ct[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->spin_end_time_milli[i] == written->spin_end_time_milli[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->spin_last_seq_num[i] == written->spin_last_seq_num[i]); }
}

/* End Of Spin Message: written and read back, then read and written back */
static void check_end_of_spin_message(void) {
  EndOfSpinMessage sent;
  EndOfSpinMessage got;
  uint8_t wire[21];
  uint8_t again[21];

  any_end_of_spin_message(&sent);
  assert(encode_end_of_spin_message(&sent, wire, 0) == 21);
  lies_end_of_spin_message(&sent, wire, 0);
  assert(decode_end_of_spin_message(&got, wire, 0) == 21);
  equal_end_of_spin_message(&got, &sent);

  for (size_t i = 0; i < 21; i++) { wire[i] = arbitrary(); }
  assert(decode_end_of_spin_message(&got, wire, 0) == 21);
  assert(encode_end_of_spin_message(&got, again, 0) == 21);
  for (size_t i = 0; i < 21; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Open Message: 20 bytes ------------------------------------------- */

/* This message is sent out at 6 AM on all channels. The message can also be sent mid-day if a technical outage caused a temporary closure of the market. */
typedef struct {
  uint8_t channel_seq_num[4];  /* bytes 0 to 3 */
  uint8_t market_open[8];      /* bytes 4 to 11 */
  uint8_t market_close[8];     /* bytes 12 to 19 */
} MarketOpenMessage;

/* any Market Open Message at all: every byte one the checker chooses */
static void any_market_open_message(MarketOpenMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->market_open[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->market_close[i] = arbitrary(); }
}

/* Market Open Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_market_open_message(const MarketOpenMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->market_open[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->market_close[i]; }

  return at;
}

/* Market Open Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_market_open_message(MarketOpenMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->market_open[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->market_close[i] = wire[at++]; }

  return at;
}

/* every field of Market Open Message lies on the wire at its own offset */
static void lies_market_open_message(const MarketOpenMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->market_open[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->market_close[i]); }
}

/* what was read of Market Open Message is what was written, byte for byte */
static void equal_market_open_message(const MarketOpenMessage *read, const MarketOpenMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->market_open[i] == written->market_open[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->market_close[i] == written->market_close[i]); }
}

/* Market Open Message: written and read back, then read and written back */
static void check_market_open_message(void) {
  MarketOpenMessage sent;
  MarketOpenMessage got;
  uint8_t wire[20];
  uint8_t again[20];

  any_market_open_message(&sent);
  assert(encode_market_open_message(&sent, wire, 0) == 20);
  lies_market_open_message(&sent, wire, 0);
  assert(decode_market_open_message(&got, wire, 0) == 20);
  equal_market_open_message(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_market_open_message(&got, wire, 0) == 20);
  assert(encode_market_open_message(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Close Message: 16 bytes ------------------------------------------ */

/* This message is sent out at 5 PM on all channels. The message can also be sent mid-day if a technical outage causes a temporary closure of the market. */
typedef struct {
  uint8_t channel_seq_num[4];          /* bytes 0 to 3 */
  uint8_t market_close_time_milli[8];  /* bytes 4 to 11 */
  uint8_t market_msg_ct[4];            /* bytes 12 to 15 */
} MarketCloseMessage;

/* any Market Close Message at all: every byte one the checker chooses */
static void any_market_close_message(MarketCloseMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->market_close_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_msg_ct[i] = arbitrary(); }
}

/* Market Close Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_market_close_message(const MarketCloseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->market_close_time_milli[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_msg_ct[i]; }

  return at;
}

/* Market Close Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_market_close_message(MarketCloseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->market_close_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_msg_ct[i] = wire[at++]; }

  return at;
}

/* every field of Market Close Message lies on the wire at its own offset */
static void lies_market_close_message(const MarketCloseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->market_close_time_milli[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->market_msg_ct[i]); }
}

/* what was read of Market Close Message is what was written, byte for byte */
static void equal_market_close_message(const MarketCloseMessage *read, const MarketCloseMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->market_close_time_milli[i] == written->market_close_time_milli[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_msg_ct[i] == written->market_msg_ct[i]); }
}

/* Market Close Message: written and read back, then read and written back */
static void check_market_close_message(void) {
  MarketCloseMessage sent;
  MarketCloseMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_market_close_message(&sent);
  assert(encode_market_close_message(&sent, wire, 0) == 16);
  lies_market_close_message(&sent, wire, 0);
  assert(decode_market_close_message(&got, wire, 0) == 16);
  equal_market_close_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_market_close_message(&got, wire, 0) == 16);
  assert(encode_market_close_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Message: 32 bytes ---------------------------------------------- */

/* The Security Message is included in all quote channels and provides basic security attribute information. */
typedef struct {
  uint8_t channel_seq_num[4];    /* bytes 0 to 3 */
  uint8_t symbol[10];            /* bytes 4 to 13 */
  uint8_t last_update_milli[8];  /* bytes 14 to 21 */
  uint8_t security_action;       /* byte 22 */
  uint8_t asset_class;           /* byte 23 */
  uint8_t security_id[4];        /* bytes 24 to 27 */
  uint8_t security_flags;        /* byte 28 */
  uint8_t tier;                  /* byte 29 */
  uint8_t reporting_status;      /* byte 30 */
  uint8_t security_status;       /* byte 31 */
} SecurityMessage;

/* any Security Message at all: every byte one the checker chooses */
static void any_security_message(SecurityMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_update_milli[i] = arbitrary(); }
  record->security_action = arbitrary();
  record->asset_class = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->security_flags = arbitrary();
  record->tier = arbitrary();
  record->reporting_status = arbitrary();
  record->security_status = arbitrary();
}

/* Security Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_security_message(const SecurityMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_update_milli[i]; }
  wire[at++] = record->security_action;
  wire[at++] = record->asset_class;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->security_flags;
  wire[at++] = record->tier;
  wire[at++] = record->reporting_status;
  wire[at++] = record->security_status;

  return at;
}

/* Security Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_security_message(SecurityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_update_milli[i] = wire[at++]; }
  record->security_action = wire[at++];
  record->asset_class = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->security_flags = wire[at++];
  record->tier = wire[at++];
  record->reporting_status = wire[at++];
  record->security_status = wire[at++];

  return at;
}

/* every field of Security Message lies on the wire at its own offset */
static void lies_security_message(const SecurityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->last_update_milli[i]); }
  assert(wire[at + 22] == record->security_action);
  assert(wire[at + 23] == record->asset_class);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->security_id[i]); }
  assert(wire[at + 28] == record->security_flags);
  assert(wire[at + 29] == record->tier);
  assert(wire[at + 30] == record->reporting_status);
  assert(wire[at + 31] == record->security_status);
}

/* what was read of Security Message is what was written, byte for byte */
static void equal_security_message(const SecurityMessage *read, const SecurityMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_update_milli[i] == written->last_update_milli[i]); }
  assert(read->security_action == written->security_action);
  assert(read->asset_class == written->asset_class);
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->security_flags == written->security_flags);
  assert(read->tier == written->tier);
  assert(read->reporting_status == written->reporting_status);
  assert(read->security_status == written->security_status);
}

/* Security Message: written and read back, then read and written back */
static void check_security_message(void) {
  SecurityMessage sent;
  SecurityMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_security_message(&sent);
  assert(encode_security_message(&sent, wire, 0) == 32);
  lies_security_message(&sent, wire, 0);
  assert(decode_security_message(&got, wire, 0) == 32);
  equal_security_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_security_message(&got, wire, 0) == 32);
  assert(encode_security_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Message: 63 bytes ------------------------------------------------- */

/* This message is sent on the Quote Book channel and the Quote Book with Global OTC data channel. */
typedef struct {
  uint8_t channel_seq_num[4];              /* bytes 0 to 3 */
  uint8_t quote_id[4];                     /* bytes 4 to 7 */
  uint8_t quote_action;                    /* byte 8 */
  uint8_t quote_flags;                     /* byte 9 */
  uint8_t security_id[4];                  /* bytes 10 to 13 */
  uint8_t mpid[4];                         /* bytes 14 to 17 */
  uint8_t ask_price[8];                    /* bytes 18 to 25 */
  uint8_t ask_size_unsigned_integer_4[4];  /* bytes 26 to 29 */
  uint8_t ask_qap;                         /* byte 30 */
  uint8_t ask_time_milli[8];               /* bytes 31 to 38 */
  uint8_t bid_price[8];                    /* bytes 39 to 46 */
  uint8_t bid_size_unsigned_integer_4[4];  /* bytes 47 to 50 */
  uint8_t bid_qap;                         /* byte 51 */
  uint8_t bid_time_milli[8];               /* bytes 52 to 59 */
  uint8_t quote_reference_id[2];           /* bytes 60 to 61 */
  uint8_t extended_quote_flags;            /* byte 62 */
} QuoteMessage;

/* any Quote Message at all: every byte one the checker chooses */
static void any_quote_message(QuoteMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quote_id[i] = arbitrary(); }
  record->quote_action = arbitrary();
  record->quote_flags = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_size_unsigned_integer_4[i] = arbitrary(); }
  record->ask_qap = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->ask_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size_unsigned_integer_4[i] = arbitrary(); }
  record->bid_qap = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->bid_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->quote_reference_id[i] = arbitrary(); }
  record->extended_quote_flags = arbitrary();
}

/* Quote Message to the wire: 63 bytes from at, returning where the next byte goes */
static size_t encode_quote_message(const QuoteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quote_id[i]; }
  wire[at++] = record->quote_action;
  wire[at++] = record->quote_flags;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_size_unsigned_integer_4[i]; }
  wire[at++] = record->ask_qap;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_time_milli[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size_unsigned_integer_4[i]; }
  wire[at++] = record->bid_qap;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_time_milli[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->quote_reference_id[i]; }
  wire[at++] = record->extended_quote_flags;

  return at;
}

/* Quote Message off the wire: 63 bytes from at, returning where the next byte lies */
static size_t decode_quote_message(QuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quote_id[i] = wire[at++]; }
  record->quote_action = wire[at++];
  record->quote_flags = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_size_unsigned_integer_4[i] = wire[at++]; }
  record->ask_qap = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->ask_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size_unsigned_integer_4[i] = wire[at++]; }
  record->bid_qap = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->bid_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->quote_reference_id[i] = wire[at++]; }
  record->extended_quote_flags = wire[at++];

  return at;
}

/* every field of Quote Message lies on the wire at its own offset */
static void lies_quote_message(const QuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->quote_id[i]); }
  assert(wire[at + 8] == record->quote_action);
  assert(wire[at + 9] == record->quote_flags);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->ask_size_unsigned_integer_4[i]); }
  assert(wire[at + 30] == record->ask_qap);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 31 + i] == record->ask_time_milli[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 39 + i] == record->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 47 + i] == record->bid_size_unsigned_integer_4[i]); }
  assert(wire[at + 51] == record->bid_qap);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->bid_time_milli[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 60 + i] == record->quote_reference_id[i]); }
  assert(wire[at + 62] == record->extended_quote_flags);
}

/* what was read of Quote Message is what was written, byte for byte */
static void equal_quote_message(const QuoteMessage *read, const QuoteMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quote_id[i] == written->quote_id[i]); }
  assert(read->quote_action == written->quote_action);
  assert(read->quote_flags == written->quote_flags);
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_price[i] == written->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_size_unsigned_integer_4[i] == written->ask_size_unsigned_integer_4[i]); }
  assert(read->ask_qap == written->ask_qap);
  for (size_t i = 0; i < 8; i++) { assert(read->ask_time_milli[i] == written->ask_time_milli[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_price[i] == written->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size_unsigned_integer_4[i] == written->bid_size_unsigned_integer_4[i]); }
  assert(read->bid_qap == written->bid_qap);
  for (size_t i = 0; i < 8; i++) { assert(read->bid_time_milli[i] == written->bid_time_milli[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->quote_reference_id[i] == written->quote_reference_id[i]); }
  assert(read->extended_quote_flags == written->extended_quote_flags);
}

/* Quote Message: written and read back, then read and written back */
static void check_quote_message(void) {
  QuoteMessage sent;
  QuoteMessage got;
  uint8_t wire[63];
  uint8_t again[63];

  any_quote_message(&sent);
  assert(encode_quote_message(&sent, wire, 0) == 63);
  lies_quote_message(&sent, wire, 0);
  assert(decode_quote_message(&got, wire, 0) == 63);
  equal_quote_message(&got, &sent);

  for (size_t i = 0; i < 63; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_message(&got, wire, 0) == 63);
  assert(encode_quote_message(&got, again, 0) == 63);
  for (size_t i = 0; i < 63; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Update Message: 33 bytes ------------------------------------------ */

/* Quote update information for the Quote Book channel and the Quote Book with Global OTC data channel. */
typedef struct {
  uint8_t channel_seq_num[4];          /* bytes 0 to 3 */
  uint8_t quote_id[4];                 /* bytes 4 to 7 */
  uint8_t quote_flags;                 /* byte 8 */
  uint8_t price[8];                    /* bytes 9 to 16 */
  uint8_t size_unsigned_integer_4[4];  /* bytes 17 to 20 */
  uint8_t qap;                         /* byte 21 */
  uint8_t quote_time_milli[8];         /* bytes 22 to 29 */
  uint8_t quote_reference_id[2];       /* bytes 30 to 31 */
  uint8_t extended_quote_flags;        /* byte 32 */
} QuoteUpdateMessage;

/* any Quote Update Message at all: every byte one the checker chooses */
static void any_quote_update_message(QuoteUpdateMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quote_id[i] = arbitrary(); }
  record->quote_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size_unsigned_integer_4[i] = arbitrary(); }
  record->qap = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->quote_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->quote_reference_id[i] = arbitrary(); }
  record->extended_quote_flags = arbitrary();
}

/* Quote Update Message to the wire: 33 bytes from at, returning where the next byte goes */
static size_t encode_quote_update_message(const QuoteUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quote_id[i]; }
  wire[at++] = record->quote_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size_unsigned_integer_4[i]; }
  wire[at++] = record->qap;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quote_time_milli[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->quote_reference_id[i]; }
  wire[at++] = record->extended_quote_flags;

  return at;
}

/* Quote Update Message off the wire: 33 bytes from at, returning where the next byte lies */
static size_t decode_quote_update_message(QuoteUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quote_id[i] = wire[at++]; }
  record->quote_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size_unsigned_integer_4[i] = wire[at++]; }
  record->qap = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->quote_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->quote_reference_id[i] = wire[at++]; }
  record->extended_quote_flags = wire[at++];

  return at;
}

/* every field of Quote Update Message lies on the wire at its own offset */
static void lies_quote_update_message(const QuoteUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->quote_id[i]); }
  assert(wire[at + 8] == record->quote_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->size_unsigned_integer_4[i]); }
  assert(wire[at + 21] == record->qap);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->quote_time_milli[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->quote_reference_id[i]); }
  assert(wire[at + 32] == record->extended_quote_flags);
}

/* what was read of Quote Update Message is what was written, byte for byte */
static void equal_quote_update_message(const QuoteUpdateMessage *read, const QuoteUpdateMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quote_id[i] == written->quote_id[i]); }
  assert(read->quote_flags == written->quote_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size_unsigned_integer_4[i] == written->size_unsigned_integer_4[i]); }
  assert(read->qap == written->qap);
  for (size_t i = 0; i < 8; i++) { assert(read->quote_time_milli[i] == written->quote_time_milli[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->quote_reference_id[i] == written->quote_reference_id[i]); }
  assert(read->extended_quote_flags == written->extended_quote_flags);
}

/* Quote Update Message: written and read back, then read and written back */
static void check_quote_update_message(void) {
  QuoteUpdateMessage sent;
  QuoteUpdateMessage got;
  uint8_t wire[33];
  uint8_t again[33];

  any_quote_update_message(&sent);
  assert(encode_quote_update_message(&sent, wire, 0) == 33);
  lies_quote_update_message(&sent, wire, 0);
  assert(decode_quote_update_message(&got, wire, 0) == 33);
  equal_quote_update_message(&got, &sent);

  for (size_t i = 0; i < 33; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_update_message(&got, wire, 0) == 33);
  assert(encode_quote_update_message(&got, again, 0) == 33);
  for (size_t i = 0; i < 33; i++) { assert(again[i] == wire[i]); }
}

/* ---- Inside Message: 56 bytes ------------------------------------------------ */

/* This message is sent on the Quote Inside Channel and the Quote Inside with Global OTC data channel. */
typedef struct {
  uint8_t channel_seq_num[4];              /* bytes 0 to 3 */
  uint8_t inside_id[4];                    /* bytes 4 to 7 */
  uint8_t inside_action;                   /* byte 8 */
  uint8_t quote_flags;                     /* byte 9 */
  uint8_t security_id[4];                  /* bytes 10 to 13 */
  uint8_t ask_price[8];                    /* bytes 14 to 21 */
  uint8_t ask_size_unsigned_integer_4[4];  /* bytes 22 to 25 */
  uint8_t ask_time_milli[8];               /* bytes 26 to 33 */
  uint8_t bid_price[8];                    /* bytes 34 to 41 */
  uint8_t bid_size_unsigned_integer_4[4];  /* bytes 42 to 45 */
  uint8_t bid_time_milli[8];               /* bytes 46 to 53 */
  uint8_t ask_num_priced_mp;               /* byte 54 */
  uint8_t bid_num_priced_mp;               /* byte 55 */
} InsideMessage;

/* any Inside Message at all: every byte one the checker chooses */
static void any_inside_message(InsideMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->inside_id[i] = arbitrary(); }
  record->inside_action = arbitrary();
  record->quote_flags = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_size_unsigned_integer_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size_unsigned_integer_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_time_milli[i] = arbitrary(); }
  record->ask_num_priced_mp = arbitrary();
  record->bid_num_priced_mp = arbitrary();
}

/* Inside Message to the wire: 56 bytes from at, returning where the next byte goes */
static size_t encode_inside_message(const InsideMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->inside_id[i]; }
  wire[at++] = record->inside_action;
  wire[at++] = record->quote_flags;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_size_unsigned_integer_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_time_milli[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size_unsigned_integer_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_time_milli[i]; }
  wire[at++] = record->ask_num_priced_mp;
  wire[at++] = record->bid_num_priced_mp;

  return at;
}

/* Inside Message off the wire: 56 bytes from at, returning where the next byte lies */
static size_t decode_inside_message(InsideMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->inside_id[i] = wire[at++]; }
  record->inside_action = wire[at++];
  record->quote_flags = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_size_unsigned_integer_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size_unsigned_integer_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_time_milli[i] = wire[at++]; }
  record->ask_num_priced_mp = wire[at++];
  record->bid_num_priced_mp = wire[at++];

  return at;
}

/* every field of Inside Message lies on the wire at its own offset */
static void lies_inside_message(const InsideMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->inside_id[i]); }
  assert(wire[at + 8] == record->inside_action);
  assert(wire[at + 9] == record->quote_flags);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->ask_size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->ask_time_milli[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 42 + i] == record->bid_size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->bid_time_milli[i]); }
  assert(wire[at + 54] == record->ask_num_priced_mp);
  assert(wire[at + 55] == record->bid_num_priced_mp);
}

/* what was read of Inside Message is what was written, byte for byte */
static void equal_inside_message(const InsideMessage *read, const InsideMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->inside_id[i] == written->inside_id[i]); }
  assert(read->inside_action == written->inside_action);
  assert(read->quote_flags == written->quote_flags);
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_price[i] == written->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_size_unsigned_integer_4[i] == written->ask_size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_time_milli[i] == written->ask_time_milli[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_price[i] == written->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size_unsigned_integer_4[i] == written->bid_size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_time_milli[i] == written->bid_time_milli[i]); }
  assert(read->ask_num_priced_mp == written->ask_num_priced_mp);
  assert(read->bid_num_priced_mp == written->bid_num_priced_mp);
}

/* Inside Message: written and read back, then read and written back */
static void check_inside_message(void) {
  InsideMessage sent;
  InsideMessage got;
  uint8_t wire[56];
  uint8_t again[56];

  any_inside_message(&sent);
  assert(encode_inside_message(&sent, wire, 0) == 56);
  lies_inside_message(&sent, wire, 0);
  assert(decode_inside_message(&got, wire, 0) == 56);
  equal_inside_message(&got, &sent);

  for (size_t i = 0; i < 56; i++) { wire[i] = arbitrary(); }
  assert(decode_inside_message(&got, wire, 0) == 56);
  assert(encode_inside_message(&got, again, 0) == 56);
  for (size_t i = 0; i < 56; i++) { assert(again[i] == wire[i]); }
}

/* ---- Inside Update Message: 30 bytes ----------------------------------------- */

/* Quote update information for the Quote Inside channel and the Quote Inside with Global OTC data channel. */
typedef struct {
  uint8_t channel_seq_num[4];          /* bytes 0 to 3 */
  uint8_t inside_id[4];                /* bytes 4 to 7 */
  uint8_t quote_flags;                 /* byte 8 */
  uint8_t price[8];                    /* bytes 9 to 16 */
  uint8_t size_unsigned_integer_4[4];  /* bytes 17 to 20 */
  uint8_t inside_time_milli[8];        /* bytes 21 to 28 */
  uint8_t num_priced_mp;               /* byte 29 */
} InsideUpdateMessage;

/* any Inside Update Message at all: every byte one the checker chooses */
static void any_inside_update_message(InsideUpdateMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->inside_id[i] = arbitrary(); }
  record->quote_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size_unsigned_integer_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->inside_time_milli[i] = arbitrary(); }
  record->num_priced_mp = arbitrary();
}

/* Inside Update Message to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_inside_update_message(const InsideUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->inside_id[i]; }
  wire[at++] = record->quote_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size_unsigned_integer_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->inside_time_milli[i]; }
  wire[at++] = record->num_priced_mp;

  return at;
}

/* Inside Update Message off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_inside_update_message(InsideUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->inside_id[i] = wire[at++]; }
  record->quote_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size_unsigned_integer_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->inside_time_milli[i] = wire[at++]; }
  record->num_priced_mp = wire[at++];

  return at;
}

/* every field of Inside Update Message lies on the wire at its own offset */
static void lies_inside_update_message(const InsideUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->inside_id[i]); }
  assert(wire[at + 8] == record->quote_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->inside_time_milli[i]); }
  assert(wire[at + 29] == record->num_priced_mp);
}

/* what was read of Inside Update Message is what was written, byte for byte */
static void equal_inside_update_message(const InsideUpdateMessage *read, const InsideUpdateMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->inside_id[i] == written->inside_id[i]); }
  assert(read->quote_flags == written->quote_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size_unsigned_integer_4[i] == written->size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->inside_time_milli[i] == written->inside_time_milli[i]); }
  assert(read->num_priced_mp == written->num_priced_mp);
}

/* Inside Update Message: written and read back, then read and written back */
static void check_inside_update_message(void) {
  InsideUpdateMessage sent;
  InsideUpdateMessage got;
  uint8_t wire[30];
  uint8_t again[30];

  any_inside_update_message(&sent);
  assert(encode_inside_update_message(&sent, wire, 0) == 30);
  lies_inside_update_message(&sent, wire, 0);
  assert(decode_inside_update_message(&got, wire, 0) == 30);
  equal_inside_update_message(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_inside_update_message(&got, wire, 0) == 30);
  assert(encode_inside_update_message(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Reference Price Message: 54 bytes --------------------------------------- */

/* This message is sent on the Reference Prices Channel. Size fields will always be set to 1. */
typedef struct {
  uint8_t channel_seq_num[4];              /* bytes 0 to 3 */
  uint8_t reference_price_id[4];           /* bytes 4 to 7 */
  uint8_t reference_price_action;          /* byte 8 */
  uint8_t quote_flags;                     /* byte 9 */
  uint8_t security_id[4];                  /* bytes 10 to 13 */
  uint8_t ask_price[8];                    /* bytes 14 to 21 */
  uint8_t ask_size_unsigned_integer_4[4];  /* bytes 22 to 25 */
  uint8_t ask_time_milli[8];               /* bytes 26 to 33 */
  uint8_t bid_price[8];                    /* bytes 34 to 41 */
  uint8_t bid_size_unsigned_integer_4[4];  /* bytes 42 to 45 */
  uint8_t bid_time_milli[8];               /* bytes 46 to 53 */
} ReferencePriceMessage;

/* any Reference Price Message at all: every byte one the checker chooses */
static void any_reference_price_message(ReferencePriceMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reference_price_id[i] = arbitrary(); }
  record->reference_price_action = arbitrary();
  record->quote_flags = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_size_unsigned_integer_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size_unsigned_integer_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_time_milli[i] = arbitrary(); }
}

/* Reference Price Message to the wire: 54 bytes from at, returning where the next byte goes */
static size_t encode_reference_price_message(const ReferencePriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reference_price_id[i]; }
  wire[at++] = record->reference_price_action;
  wire[at++] = record->quote_flags;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_size_unsigned_integer_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_time_milli[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size_unsigned_integer_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_time_milli[i]; }

  return at;
}

/* Reference Price Message off the wire: 54 bytes from at, returning where the next byte lies */
static size_t decode_reference_price_message(ReferencePriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reference_price_id[i] = wire[at++]; }
  record->reference_price_action = wire[at++];
  record->quote_flags = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_size_unsigned_integer_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size_unsigned_integer_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_time_milli[i] = wire[at++]; }

  return at;
}

/* every field of Reference Price Message lies on the wire at its own offset */
static void lies_reference_price_message(const ReferencePriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->reference_price_id[i]); }
  assert(wire[at + 8] == record->reference_price_action);
  assert(wire[at + 9] == record->quote_flags);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->ask_size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->ask_time_milli[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 42 + i] == record->bid_size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->bid_time_milli[i]); }
}

/* what was read of Reference Price Message is what was written, byte for byte */
static void equal_reference_price_message(const ReferencePriceMessage *read, const ReferencePriceMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reference_price_id[i] == written->reference_price_id[i]); }
  assert(read->reference_price_action == written->reference_price_action);
  assert(read->quote_flags == written->quote_flags);
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_price[i] == written->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_size_unsigned_integer_4[i] == written->ask_size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_time_milli[i] == written->ask_time_milli[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_price[i] == written->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size_unsigned_integer_4[i] == written->bid_size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_time_milli[i] == written->bid_time_milli[i]); }
}

/* Reference Price Message: written and read back, then read and written back */
static void check_reference_price_message(void) {
  ReferencePriceMessage sent;
  ReferencePriceMessage got;
  uint8_t wire[54];
  uint8_t again[54];

  any_reference_price_message(&sent);
  assert(encode_reference_price_message(&sent, wire, 0) == 54);
  lies_reference_price_message(&sent, wire, 0);
  assert(decode_reference_price_message(&got, wire, 0) == 54);
  equal_reference_price_message(&got, &sent);

  for (size_t i = 0; i < 54; i++) { wire[i] = arbitrary(); }
  assert(decode_reference_price_message(&got, wire, 0) == 54);
  assert(encode_reference_price_message(&got, again, 0) == 54);
  for (size_t i = 0; i < 54; i++) { assert(again[i] == wire[i]); }
}

/* ---- Reference Price Update Message: 29 bytes -------------------------------- */

/* Quote update information for the Reference Price channel. */
typedef struct {
  uint8_t channel_seq_num[4];          /* bytes 0 to 3 */
  uint8_t reference_price_id[4];       /* bytes 4 to 7 */
  uint8_t quote_flags;                 /* byte 8 */
  uint8_t price[8];                    /* bytes 9 to 16 */
  uint8_t size_unsigned_integer_4[4];  /* bytes 17 to 20 */
  uint8_t time_milli[8];               /* bytes 21 to 28 */
} ReferencePriceUpdateMessage;

/* any Reference Price Update Message at all: every byte one the checker chooses */
static void any_reference_price_update_message(ReferencePriceUpdateMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reference_price_id[i] = arbitrary(); }
  record->quote_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size_unsigned_integer_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time_milli[i] = arbitrary(); }
}

/* Reference Price Update Message to the wire: 29 bytes from at, returning where the next byte goes */
static size_t encode_reference_price_update_message(const ReferencePriceUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reference_price_id[i]; }
  wire[at++] = record->quote_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size_unsigned_integer_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time_milli[i]; }

  return at;
}

/* Reference Price Update Message off the wire: 29 bytes from at, returning where the next byte lies */
static size_t decode_reference_price_update_message(ReferencePriceUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reference_price_id[i] = wire[at++]; }
  record->quote_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size_unsigned_integer_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time_milli[i] = wire[at++]; }

  return at;
}

/* every field of Reference Price Update Message lies on the wire at its own offset */
static void lies_reference_price_update_message(const ReferencePriceUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->reference_price_id[i]); }
  assert(wire[at + 8] == record->quote_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->time_milli[i]); }
}

/* what was read of Reference Price Update Message is what was written, byte for byte */
static void equal_reference_price_update_message(const ReferencePriceUpdateMessage *read, const ReferencePriceUpdateMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reference_price_id[i] == written->reference_price_id[i]); }
  assert(read->quote_flags == written->quote_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size_unsigned_integer_4[i] == written->size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time_milli[i] == written->time_milli[i]); }
}

/* Reference Price Update Message: written and read back, then read and written back */
static void check_reference_price_update_message(void) {
  ReferencePriceUpdateMessage sent;
  ReferencePriceUpdateMessage got;
  uint8_t wire[29];
  uint8_t again[29];

  any_reference_price_update_message(&sent);
  assert(encode_reference_price_update_message(&sent, wire, 0) == 29);
  lies_reference_price_update_message(&sent, wire, 0);
  assert(decode_reference_price_update_message(&got, wire, 0) == 29);
  equal_reference_price_update_message(&got, &sent);

  for (size_t i = 0; i < 29; i++) { wire[i] = arbitrary(); }
  assert(decode_reference_price_update_message(&got, wire, 0) == 29);
  assert(encode_reference_price_update_message(&got, again, 0) == 29);
  for (size_t i = 0; i < 29; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 43 bytes ------------------------------------------------- */

/* A Trade Message is created for every trade that occurs on OTC Markets OTC Link ATS. */
typedef struct {
  uint8_t channel_seq_num[4];                /* bytes 0 to 3 */
  uint8_t trade_id_unsigned_integer_4[4];    /* bytes 4 to 7 */
  uint8_t trade_action;                      /* byte 8 */
  uint8_t trade_flags;                       /* byte 9 */
  uint8_t security_id[4];                    /* bytes 10 to 13 */
  uint8_t trade_status;                      /* byte 14 */
  uint8_t venue[3];                          /* bytes 15 to 17 */
  uint8_t deprecated_utf_85[5];              /* bytes 18 to 22 */
  uint8_t trade_price[8];                    /* bytes 23 to 30 */
  uint8_t trade_size_unsigned_integer_4[4];  /* bytes 31 to 34 */
  uint8_t trade_time_milli[8];               /* bytes 35 to 42 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_id_unsigned_integer_4[i] = arbitrary(); }
  record->trade_action = arbitrary();
  record->trade_flags = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->trade_status = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->venue[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->deprecated_utf_85[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_size_unsigned_integer_4[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_time_milli[i] = arbitrary(); }
}

/* Trade Message to the wire: 43 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id_unsigned_integer_4[i]; }
  wire[at++] = record->trade_action;
  wire[at++] = record->trade_flags;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->trade_status;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->venue[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->deprecated_utf_85[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_size_unsigned_integer_4[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_time_milli[i]; }

  return at;
}

/* Trade Message off the wire: 43 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_id_unsigned_integer_4[i] = wire[at++]; }
  record->trade_action = wire[at++];
  record->trade_flags = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->trade_status = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->venue[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->deprecated_utf_85[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_size_unsigned_integer_4[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_time_milli[i] = wire[at++]; }

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->trade_id_unsigned_integer_4[i]); }
  assert(wire[at + 8] == record->trade_action);
  assert(wire[at + 9] == record->trade_flags);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->security_id[i]); }
  assert(wire[at + 14] == record->trade_status);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 15 + i] == record->venue[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 18 + i] == record->deprecated_utf_85[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 23 + i] == record->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->trade_size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 35 + i] == record->trade_time_milli[i]); }
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id_unsigned_integer_4[i] == written->trade_id_unsigned_integer_4[i]); }
  assert(read->trade_action == written->trade_action);
  assert(read->trade_flags == written->trade_flags);
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->trade_status == written->trade_status);
  for (size_t i = 0; i < 3; i++) { assert(read->venue[i] == written->venue[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->deprecated_utf_85[i] == written->deprecated_utf_85[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_size_unsigned_integer_4[i] == written->trade_size_unsigned_integer_4[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_time_milli[i] == written->trade_time_milli[i]); }
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[43];
  uint8_t again[43];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 43);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 43);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 43; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 43);
  assert(encode_trade_message(&got, again, 0) == 43);
  for (size_t i = 0; i < 43; i++) { assert(again[i] == wire[i]); }
}

/* ---- Extended Trade Message: 51 bytes ---------------------------------------- */

/* Extended Trade Channel message. Created for every trade that occurs on OTC Markets OTC Link ATS, OTC Link ECN, and OTC Link NQB platforms. Differs from Trade in that TradeID is 8 bytes, and TradeSize and TradePrice are 8 bytes with 8 decimal places assumed for fractional shares. */
typedef struct {
  uint8_t channel_seq_num[4];                /* bytes 0 to 3 */
  uint8_t trade_id_unsigned_integer_8[8];    /* bytes 4 to 11 */
  uint8_t trade_action;                      /* byte 12 */
  uint8_t trade_flags;                       /* byte 13 */
  uint8_t security_id[4];                    /* bytes 14 to 17 */
  uint8_t trade_status;                      /* byte 18 */
  uint8_t venue[3];                          /* bytes 19 to 21 */
  uint8_t deprecated_utf_85[5];              /* bytes 22 to 26 */
  uint8_t extended_trade_price[8];           /* bytes 27 to 34 */
  uint8_t trade_size_unsigned_integer_8[8];  /* bytes 35 to 42 */
  uint8_t trade_time_milli[8];               /* bytes 43 to 50 */
} ExtendedTradeMessage;

/* any Extended Trade Message at all: every byte one the checker chooses */
static void any_extended_trade_message(ExtendedTradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id_unsigned_integer_8[i] = arbitrary(); }
  record->trade_action = arbitrary();
  record->trade_flags = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->trade_status = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->venue[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->deprecated_utf_85[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->extended_trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_size_unsigned_integer_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_time_milli[i] = arbitrary(); }
}

/* Extended Trade Message to the wire: 51 bytes from at, returning where the next byte goes */
static size_t encode_extended_trade_message(const ExtendedTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id_unsigned_integer_8[i]; }
  wire[at++] = record->trade_action;
  wire[at++] = record->trade_flags;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->trade_status;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->venue[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->deprecated_utf_85[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->extended_trade_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_size_unsigned_integer_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_time_milli[i]; }

  return at;
}

/* Extended Trade Message off the wire: 51 bytes from at, returning where the next byte lies */
static size_t decode_extended_trade_message(ExtendedTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id_unsigned_integer_8[i] = wire[at++]; }
  record->trade_action = wire[at++];
  record->trade_flags = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->trade_status = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->venue[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->deprecated_utf_85[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->extended_trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_size_unsigned_integer_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_time_milli[i] = wire[at++]; }

  return at;
}

/* every field of Extended Trade Message lies on the wire at its own offset */
static void lies_extended_trade_message(const ExtendedTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->trade_id_unsigned_integer_8[i]); }
  assert(wire[at + 12] == record->trade_action);
  assert(wire[at + 13] == record->trade_flags);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->security_id[i]); }
  assert(wire[at + 18] == record->trade_status);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 19 + i] == record->venue[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 22 + i] == record->deprecated_utf_85[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 27 + i] == record->extended_trade_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 35 + i] == record->trade_size_unsigned_integer_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 43 + i] == record->trade_time_milli[i]); }
}

/* what was read of Extended Trade Message is what was written, byte for byte */
static void equal_extended_trade_message(const ExtendedTradeMessage *read, const ExtendedTradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id_unsigned_integer_8[i] == written->trade_id_unsigned_integer_8[i]); }
  assert(read->trade_action == written->trade_action);
  assert(read->trade_flags == written->trade_flags);
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->trade_status == written->trade_status);
  for (size_t i = 0; i < 3; i++) { assert(read->venue[i] == written->venue[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->deprecated_utf_85[i] == written->deprecated_utf_85[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->extended_trade_price[i] == written->extended_trade_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_size_unsigned_integer_8[i] == written->trade_size_unsigned_integer_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_time_milli[i] == written->trade_time_milli[i]); }
}

/* Extended Trade Message: written and read back, then read and written back */
static void check_extended_trade_message(void) {
  ExtendedTradeMessage sent;
  ExtendedTradeMessage got;
  uint8_t wire[51];
  uint8_t again[51];

  any_extended_trade_message(&sent);
  assert(encode_extended_trade_message(&sent, wire, 0) == 51);
  lies_extended_trade_message(&sent, wire, 0);
  assert(decode_extended_trade_message(&got, wire, 0) == 51);
  equal_extended_trade_message(&got, &sent);

  for (size_t i = 0; i < 51; i++) { wire[i] = arbitrary(); }
  assert(decode_extended_trade_message(&got, wire, 0) == 51);
  assert(encode_extended_trade_message(&got, again, 0) == 51);
  for (size_t i = 0; i < 51; i++) { assert(again[i] == wire[i]); }
}

/* ---- Fractional Quote Message: 71 bytes -------------------------------------- */

/* This message is sent on the Quote Book channel and the Quote Book with Global OTC data channel. */
typedef struct {
  uint8_t channel_seq_num[4];              /* bytes 0 to 3 */
  uint8_t quote_id[4];                     /* bytes 4 to 7 */
  uint8_t quote_action;                    /* byte 8 */
  uint8_t quote_flags;                     /* byte 9 */
  uint8_t security_id[4];                  /* bytes 10 to 13 */
  uint8_t mpid[4];                         /* bytes 14 to 17 */
  uint8_t fractional_ask_price[8];         /* bytes 18 to 25 */
  uint8_t ask_size_unsigned_integer_8[8];  /* bytes 26 to 33 */
  uint8_t ask_qap;                         /* byte 34 */
  uint8_t ask_time_milli[8];               /* bytes 35 to 42 */
  uint8_t fractional_bid_price[8];         /* bytes 43 to 50 */
  uint8_t bid_size_unsigned_integer_8[8];  /* bytes 51 to 58 */
  uint8_t bid_qap;                         /* byte 59 */
  uint8_t bid_time_milli[8];               /* bytes 60 to 67 */
  uint8_t quote_reference_id[2];           /* bytes 68 to 69 */
  uint8_t extended_quote_flags;            /* byte 70 */
} FractionalQuoteMessage;

/* any Fractional Quote Message at all: every byte one the checker chooses */
static void any_fractional_quote_message(FractionalQuoteMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quote_id[i] = arbitrary(); }
  record->quote_action = arbitrary();
  record->quote_flags = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fractional_ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_size_unsigned_integer_8[i] = arbitrary(); }
  record->ask_qap = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->ask_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fractional_bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_size_unsigned_integer_8[i] = arbitrary(); }
  record->bid_qap = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->bid_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->quote_reference_id[i] = arbitrary(); }
  record->extended_quote_flags = arbitrary();
}

/* Fractional Quote Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_fractional_quote_message(const FractionalQuoteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quote_id[i]; }
  wire[at++] = record->quote_action;
  wire[at++] = record->quote_flags;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fractional_ask_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_size_unsigned_integer_8[i]; }
  wire[at++] = record->ask_qap;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_time_milli[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fractional_bid_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_size_unsigned_integer_8[i]; }
  wire[at++] = record->bid_qap;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_time_milli[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->quote_reference_id[i]; }
  wire[at++] = record->extended_quote_flags;

  return at;
}

/* Fractional Quote Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_fractional_quote_message(FractionalQuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quote_id[i] = wire[at++]; }
  record->quote_action = wire[at++];
  record->quote_flags = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fractional_ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_size_unsigned_integer_8[i] = wire[at++]; }
  record->ask_qap = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->ask_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fractional_bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_size_unsigned_integer_8[i] = wire[at++]; }
  record->bid_qap = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->bid_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->quote_reference_id[i] = wire[at++]; }
  record->extended_quote_flags = wire[at++];

  return at;
}

/* every field of Fractional Quote Message lies on the wire at its own offset */
static void lies_fractional_quote_message(const FractionalQuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->quote_id[i]); }
  assert(wire[at + 8] == record->quote_action);
  assert(wire[at + 9] == record->quote_flags);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->fractional_ask_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->ask_size_unsigned_integer_8[i]); }
  assert(wire[at + 34] == record->ask_qap);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 35 + i] == record->ask_time_milli[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 43 + i] == record->fractional_bid_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 51 + i] == record->bid_size_unsigned_integer_8[i]); }
  assert(wire[at + 59] == record->bid_qap);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->bid_time_milli[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 68 + i] == record->quote_reference_id[i]); }
  assert(wire[at + 70] == record->extended_quote_flags);
}

/* what was read of Fractional Quote Message is what was written, byte for byte */
static void equal_fractional_quote_message(const FractionalQuoteMessage *read, const FractionalQuoteMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quote_id[i] == written->quote_id[i]); }
  assert(read->quote_action == written->quote_action);
  assert(read->quote_flags == written->quote_flags);
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fractional_ask_price[i] == written->fractional_ask_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_size_unsigned_integer_8[i] == written->ask_size_unsigned_integer_8[i]); }
  assert(read->ask_qap == written->ask_qap);
  for (size_t i = 0; i < 8; i++) { assert(read->ask_time_milli[i] == written->ask_time_milli[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fractional_bid_price[i] == written->fractional_bid_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_size_unsigned_integer_8[i] == written->bid_size_unsigned_integer_8[i]); }
  assert(read->bid_qap == written->bid_qap);
  for (size_t i = 0; i < 8; i++) { assert(read->bid_time_milli[i] == written->bid_time_milli[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->quote_reference_id[i] == written->quote_reference_id[i]); }
  assert(read->extended_quote_flags == written->extended_quote_flags);
}

/* Fractional Quote Message: written and read back, then read and written back */
static void check_fractional_quote_message(void) {
  FractionalQuoteMessage sent;
  FractionalQuoteMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_fractional_quote_message(&sent);
  assert(encode_fractional_quote_message(&sent, wire, 0) == 71);
  lies_fractional_quote_message(&sent, wire, 0);
  assert(decode_fractional_quote_message(&got, wire, 0) == 71);
  equal_fractional_quote_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_fractional_quote_message(&got, wire, 0) == 71);
  assert(encode_fractional_quote_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Fractional Quote Update Message: 37 bytes ------------------------------- */

/* Quote update information for the Quote Book channel and the Quote Book with Global OTC data channel. */
typedef struct {
  uint8_t channel_seq_num[4];          /* bytes 0 to 3 */
  uint8_t quote_id[4];                 /* bytes 4 to 7 */
  uint8_t quote_flags;                 /* byte 8 */
  uint8_t fractional_price[8];         /* bytes 9 to 16 */
  uint8_t size_unsigned_integer_8[8];  /* bytes 17 to 24 */
  uint8_t qap;                         /* byte 25 */
  uint8_t quote_time_milli[8];         /* bytes 26 to 33 */
  uint8_t quote_reference_id[2];       /* bytes 34 to 35 */
  uint8_t extended_quote_flags;        /* byte 36 */
} FractionalQuoteUpdateMessage;

/* any Fractional Quote Update Message at all: every byte one the checker chooses */
static void any_fractional_quote_update_message(FractionalQuoteUpdateMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quote_id[i] = arbitrary(); }
  record->quote_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->fractional_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->size_unsigned_integer_8[i] = arbitrary(); }
  record->qap = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->quote_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->quote_reference_id[i] = arbitrary(); }
  record->extended_quote_flags = arbitrary();
}

/* Fractional Quote Update Message to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_fractional_quote_update_message(const FractionalQuoteUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quote_id[i]; }
  wire[at++] = record->quote_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fractional_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->size_unsigned_integer_8[i]; }
  wire[at++] = record->qap;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quote_time_milli[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->quote_reference_id[i]; }
  wire[at++] = record->extended_quote_flags;

  return at;
}

/* Fractional Quote Update Message off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_fractional_quote_update_message(FractionalQuoteUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quote_id[i] = wire[at++]; }
  record->quote_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->fractional_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->size_unsigned_integer_8[i] = wire[at++]; }
  record->qap = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->quote_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->quote_reference_id[i] = wire[at++]; }
  record->extended_quote_flags = wire[at++];

  return at;
}

/* every field of Fractional Quote Update Message lies on the wire at its own offset */
static void lies_fractional_quote_update_message(const FractionalQuoteUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->quote_id[i]); }
  assert(wire[at + 8] == record->quote_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->fractional_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 17 + i] == record->size_unsigned_integer_8[i]); }
  assert(wire[at + 25] == record->qap);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 26 + i] == record->quote_time_milli[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 34 + i] == record->quote_reference_id[i]); }
  assert(wire[at + 36] == record->extended_quote_flags);
}

/* what was read of Fractional Quote Update Message is what was written, byte for byte */
static void equal_fractional_quote_update_message(const FractionalQuoteUpdateMessage *read, const FractionalQuoteUpdateMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quote_id[i] == written->quote_id[i]); }
  assert(read->quote_flags == written->quote_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->fractional_price[i] == written->fractional_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->size_unsigned_integer_8[i] == written->size_unsigned_integer_8[i]); }
  assert(read->qap == written->qap);
  for (size_t i = 0; i < 8; i++) { assert(read->quote_time_milli[i] == written->quote_time_milli[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->quote_reference_id[i] == written->quote_reference_id[i]); }
  assert(read->extended_quote_flags == written->extended_quote_flags);
}

/* Fractional Quote Update Message: written and read back, then read and written back */
static void check_fractional_quote_update_message(void) {
  FractionalQuoteUpdateMessage sent;
  FractionalQuoteUpdateMessage got;
  uint8_t wire[37];
  uint8_t again[37];

  any_fractional_quote_update_message(&sent);
  assert(encode_fractional_quote_update_message(&sent, wire, 0) == 37);
  lies_fractional_quote_update_message(&sent, wire, 0);
  assert(decode_fractional_quote_update_message(&got, wire, 0) == 37);
  equal_fractional_quote_update_message(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_fractional_quote_update_message(&got, wire, 0) == 37);
  assert(encode_fractional_quote_update_message(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
}

/* ---- Fractional Inside Message: 64 bytes ------------------------------------- */

/* This message is sent on the Quote Inside Channel and the Quote Inside with Global OTC data channel. */
typedef struct {
  uint8_t channel_seq_num[4];              /* bytes 0 to 3 */
  uint8_t inside_id[4];                    /* bytes 4 to 7 */
  uint8_t inside_action;                   /* byte 8 */
  uint8_t quote_flags;                     /* byte 9 */
  uint8_t security_id[4];                  /* bytes 10 to 13 */
  uint8_t fractional_ask_price[8];         /* bytes 14 to 21 */
  uint8_t ask_size_unsigned_integer_8[8];  /* bytes 22 to 29 */
  uint8_t ask_time_milli[8];               /* bytes 30 to 37 */
  uint8_t fractional_bid_price[8];         /* bytes 38 to 45 */
  uint8_t bid_size_unsigned_integer_8[8];  /* bytes 46 to 53 */
  uint8_t bid_time_milli[8];               /* bytes 54 to 61 */
  uint8_t ask_num_priced_mp;               /* byte 62 */
  uint8_t bid_num_priced_mp;               /* byte 63 */
} FractionalInsideMessage;

/* any Fractional Inside Message at all: every byte one the checker chooses */
static void any_fractional_inside_message(FractionalInsideMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->inside_id[i] = arbitrary(); }
  record->inside_action = arbitrary();
  record->quote_flags = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fractional_ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_size_unsigned_integer_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_time_milli[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fractional_bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_size_unsigned_integer_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_time_milli[i] = arbitrary(); }
  record->ask_num_priced_mp = arbitrary();
  record->bid_num_priced_mp = arbitrary();
}

/* Fractional Inside Message to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_fractional_inside_message(const FractionalInsideMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->inside_id[i]; }
  wire[at++] = record->inside_action;
  wire[at++] = record->quote_flags;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fractional_ask_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_size_unsigned_integer_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_time_milli[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fractional_bid_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_size_unsigned_integer_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_time_milli[i]; }
  wire[at++] = record->ask_num_priced_mp;
  wire[at++] = record->bid_num_priced_mp;

  return at;
}

/* Fractional Inside Message off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_fractional_inside_message(FractionalInsideMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->inside_id[i] = wire[at++]; }
  record->inside_action = wire[at++];
  record->quote_flags = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fractional_ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_size_unsigned_integer_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_time_milli[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fractional_bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_size_unsigned_integer_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_time_milli[i] = wire[at++]; }
  record->ask_num_priced_mp = wire[at++];
  record->bid_num_priced_mp = wire[at++];

  return at;
}

/* every field of Fractional Inside Message lies on the wire at its own offset */
static void lies_fractional_inside_message(const FractionalInsideMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->inside_id[i]); }
  assert(wire[at + 8] == record->inside_action);
  assert(wire[at + 9] == record->quote_flags);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->fractional_ask_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->ask_size_unsigned_integer_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->ask_time_milli[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->fractional_bid_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 46 + i] == record->bid_size_unsigned_integer_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 54 + i] == record->bid_time_milli[i]); }
  assert(wire[at + 62] == record->ask_num_priced_mp);
  assert(wire[at + 63] == record->bid_num_priced_mp);
}

/* what was read of Fractional Inside Message is what was written, byte for byte */
static void equal_fractional_inside_message(const FractionalInsideMessage *read, const FractionalInsideMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->inside_id[i] == written->inside_id[i]); }
  assert(read->inside_action == written->inside_action);
  assert(read->quote_flags == written->quote_flags);
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fractional_ask_price[i] == written->fractional_ask_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_size_unsigned_integer_8[i] == written->ask_size_unsigned_integer_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_time_milli[i] == written->ask_time_milli[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fractional_bid_price[i] == written->fractional_bid_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_size_unsigned_integer_8[i] == written->bid_size_unsigned_integer_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_time_milli[i] == written->bid_time_milli[i]); }
  assert(read->ask_num_priced_mp == written->ask_num_priced_mp);
  assert(read->bid_num_priced_mp == written->bid_num_priced_mp);
}

/* Fractional Inside Message: written and read back, then read and written back */
static void check_fractional_inside_message(void) {
  FractionalInsideMessage sent;
  FractionalInsideMessage got;
  uint8_t wire[64];
  uint8_t again[64];

  any_fractional_inside_message(&sent);
  assert(encode_fractional_inside_message(&sent, wire, 0) == 64);
  lies_fractional_inside_message(&sent, wire, 0);
  assert(decode_fractional_inside_message(&got, wire, 0) == 64);
  equal_fractional_inside_message(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_fractional_inside_message(&got, wire, 0) == 64);
  assert(encode_fractional_inside_message(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- Fractional Inside Update Message: 34 bytes ------------------------------ */

/* Quote update information for the Quote Inside channel and the Quote Inside with Global OTC data channel. */
typedef struct {
  uint8_t channel_seq_num[4];          /* bytes 0 to 3 */
  uint8_t inside_id[4];                /* bytes 4 to 7 */
  uint8_t quote_flags;                 /* byte 8 */
  uint8_t fractional_price[8];         /* bytes 9 to 16 */
  uint8_t size_unsigned_integer_8[8];  /* bytes 17 to 24 */
  uint8_t inside_time_milli[8];        /* bytes 25 to 32 */
  uint8_t num_priced_mp;               /* byte 33 */
} FractionalInsideUpdateMessage;

/* any Fractional Inside Update Message at all: every byte one the checker chooses */
static void any_fractional_inside_update_message(FractionalInsideUpdateMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->inside_id[i] = arbitrary(); }
  record->quote_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->fractional_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->size_unsigned_integer_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->inside_time_milli[i] = arbitrary(); }
  record->num_priced_mp = arbitrary();
}

/* Fractional Inside Update Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_fractional_inside_update_message(const FractionalInsideUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->inside_id[i]; }
  wire[at++] = record->quote_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fractional_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->size_unsigned_integer_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->inside_time_milli[i]; }
  wire[at++] = record->num_priced_mp;

  return at;
}

/* Fractional Inside Update Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_fractional_inside_update_message(FractionalInsideUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->inside_id[i] = wire[at++]; }
  record->quote_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->fractional_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->size_unsigned_integer_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->inside_time_milli[i] = wire[at++]; }
  record->num_priced_mp = wire[at++];

  return at;
}

/* every field of Fractional Inside Update Message lies on the wire at its own offset */
static void lies_fractional_inside_update_message(const FractionalInsideUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->inside_id[i]); }
  assert(wire[at + 8] == record->quote_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->fractional_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 17 + i] == record->size_unsigned_integer_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 25 + i] == record->inside_time_milli[i]); }
  assert(wire[at + 33] == record->num_priced_mp);
}

/* what was read of Fractional Inside Update Message is what was written, byte for byte */
static void equal_fractional_inside_update_message(const FractionalInsideUpdateMessage *read, const FractionalInsideUpdateMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->inside_id[i] == written->inside_id[i]); }
  assert(read->quote_flags == written->quote_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->fractional_price[i] == written->fractional_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->size_unsigned_integer_8[i] == written->size_unsigned_integer_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->inside_time_milli[i] == written->inside_time_milli[i]); }
  assert(read->num_priced_mp == written->num_priced_mp);
}

/* Fractional Inside Update Message: written and read back, then read and written back */
static void check_fractional_inside_update_message(void) {
  FractionalInsideUpdateMessage sent;
  FractionalInsideUpdateMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_fractional_inside_update_message(&sent);
  assert(encode_fractional_inside_update_message(&sent, wire, 0) == 34);
  lies_fractional_inside_update_message(&sent, wire, 0);
  assert(decode_fractional_inside_update_message(&got, wire, 0) == 34);
  equal_fractional_inside_update_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_fractional_inside_update_message(&got, wire, 0) == 34);
  assert(encode_fractional_inside_update_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Fractional Security Message: 40 bytes ----------------------------------- */

/* The Security Message is included in all the quote channels and provides basic security attribute information. */
typedef struct {
  uint8_t channel_seq_num[4];     /* bytes 0 to 3 */
  uint8_t symbol[10];             /* bytes 4 to 13 */
  uint8_t last_update_milli[8];   /* bytes 14 to 21 */
  uint8_t security_action;        /* byte 22 */
  uint8_t asset_class;            /* byte 23 */
  uint8_t security_id[4];         /* bytes 24 to 27 */
  uint8_t security_flags;         /* byte 28 */
  uint8_t tier;                   /* byte 29 */
  uint8_t reporting_status;       /* byte 30 */
  uint8_t security_status;        /* byte 31 */
  uint8_t min_notional_value[4];  /* bytes 32 to 35 */
  uint8_t min_quote_size[4];      /* bytes 36 to 39 */
} FractionalSecurityMessage;

/* any Fractional Security Message at all: every byte one the checker chooses */
static void any_fractional_security_message(FractionalSecurityMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_update_milli[i] = arbitrary(); }
  record->security_action = arbitrary();
  record->asset_class = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = arbitrary(); }
  record->security_flags = arbitrary();
  record->tier = arbitrary();
  record->reporting_status = arbitrary();
  record->security_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->min_notional_value[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_quote_size[i] = arbitrary(); }
}

/* Fractional Security Message to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_fractional_security_message(const FractionalSecurityMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_seq_num[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_update_milli[i]; }
  wire[at++] = record->security_action;
  wire[at++] = record->asset_class;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->security_flags;
  wire[at++] = record->tier;
  wire[at++] = record->reporting_status;
  wire[at++] = record->security_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_notional_value[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_quote_size[i]; }

  return at;
}

/* Fractional Security Message off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_fractional_security_message(FractionalSecurityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->channel_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_update_milli[i] = wire[at++]; }
  record->security_action = wire[at++];
  record->asset_class = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->security_id[i] = wire[at++]; }
  record->security_flags = wire[at++];
  record->tier = wire[at++];
  record->reporting_status = wire[at++];
  record->security_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->min_notional_value[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_quote_size[i] = wire[at++]; }

  return at;
}

/* every field of Fractional Security Message lies on the wire at its own offset */
static void lies_fractional_security_message(const FractionalSecurityMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->channel_seq_num[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 4 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->last_update_milli[i]); }
  assert(wire[at + 22] == record->security_action);
  assert(wire[at + 23] == record->asset_class);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->security_id[i]); }
  assert(wire[at + 28] == record->security_flags);
  assert(wire[at + 29] == record->tier);
  assert(wire[at + 30] == record->reporting_status);
  assert(wire[at + 31] == record->security_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->min_notional_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->min_quote_size[i]); }
}

/* what was read of Fractional Security Message is what was written, byte for byte */
static void equal_fractional_security_message(const FractionalSecurityMessage *read, const FractionalSecurityMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->channel_seq_num[i] == written->channel_seq_num[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_update_milli[i] == written->last_update_milli[i]); }
  assert(read->security_action == written->security_action);
  assert(read->asset_class == written->asset_class);
  for (size_t i = 0; i < 4; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->security_flags == written->security_flags);
  assert(read->tier == written->tier);
  assert(read->reporting_status == written->reporting_status);
  assert(read->security_status == written->security_status);
  for (size_t i = 0; i < 4; i++) { assert(read->min_notional_value[i] == written->min_notional_value[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_quote_size[i] == written->min_quote_size[i]); }
}

/* Fractional Security Message: written and read back, then read and written back */
static void check_fractional_security_message(void) {
  FractionalSecurityMessage sent;
  FractionalSecurityMessage got;
  uint8_t wire[40];
  uint8_t again[40];

  any_fractional_security_message(&sent);
  assert(encode_fractional_security_message(&sent, wire, 0) == 40);
  lies_fractional_security_message(&sent, wire, 0);
  assert(decode_fractional_security_message(&got, wire, 0) == 40);
  equal_fractional_security_message(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_fractional_security_message(&got, wire, 0) == 40);
  assert(encode_fractional_security_message(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_start_of_spin_message();
  check_end_of_spin_message();
  check_market_open_message();
  check_market_close_message();
  check_security_message();
  check_quote_message();
  check_quote_update_message();
  check_inside_message();
  check_inside_update_message();
  check_reference_price_message();
  check_reference_price_update_message();
  check_trade_message();
  check_extended_trade_message();
  check_fractional_quote_message();
  check_fractional_quote_update_message();
  check_fractional_inside_message();
  check_fractional_inside_update_message();
  check_fractional_security_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
