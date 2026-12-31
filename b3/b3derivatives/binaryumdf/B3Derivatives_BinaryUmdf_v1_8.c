// b3/b3derivatives/binaryumdf/B3Derivatives_BinaryUmdf_v1_8.c
/*
 * Brasil, Bolsa, Balcão Binary Unified Market Data Feed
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

/* ---- Packet Header: 16 bytes ------------------------------------------------- */

/* B3 Mdp Packet Header */
typedef struct {
  uint8_t channel_id;           /* byte 0 */
  uint8_t packet_reserved;      /* byte 1 */
  uint8_t sequence_version[2];  /* bytes 2 to 3 */
  uint8_t sequence_number[4];   /* bytes 4 to 7 */
  uint8_t sending_time[8];      /* bytes 8 to 15 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  record->channel_id = arbitrary();
  record->packet_reserved = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->sequence_version[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
}

/* Packet Header to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  wire[at++] = record->channel_id;
  wire[at++] = record->packet_reserved;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->sequence_version[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }

  return at;
}

/* Packet Header off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  record->channel_id = wire[at++];
  record->packet_reserved = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->sequence_version[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->channel_id);
  assert(wire[at + 1] == record->packet_reserved);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->sequence_version[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->sending_time[i]); }
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  assert(read->channel_id == written->channel_id);
  assert(read->packet_reserved == written->packet_reserved);
  for (size_t i = 0; i < 2; i++) { assert(read->sequence_version[i] == written->sequence_version[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[16];
  uint8_t again[16];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 16);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 16);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 16);
  assert(encode_packet_header(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Framing Header: 4 bytes ------------------------------------------------- */

/* B3 Sbe framing header */
typedef struct {
  uint8_t message_length[2];  /* bytes 0 to 1 */
  uint8_t encoding_type[2];   /* bytes 2 to 3 */
} FramingHeader;

/* any Framing Header at all: every byte one the checker chooses */
static void any_framing_header(FramingHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->encoding_type[i] = arbitrary(); }
}

/* Framing Header to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_framing_header(const FramingHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->encoding_type[i]; }

  return at;
}

/* Framing Header off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_framing_header(FramingHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->encoding_type[i] = wire[at++]; }

  return at;
}

/* every field of Framing Header lies on the wire at its own offset */
static void lies_framing_header(const FramingHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->encoding_type[i]); }
}

/* what was read of Framing Header is what was written, byte for byte */
static void equal_framing_header(const FramingHeader *read, const FramingHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->encoding_type[i] == written->encoding_type[i]); }
}

/* Framing Header: written and read back, then read and written back */
static void check_framing_header(void) {
  FramingHeader sent;
  FramingHeader got;
  uint8_t wire[4];
  uint8_t again[4];

  any_framing_header(&sent);
  assert(encode_framing_header(&sent, wire, 0) == 4);
  lies_framing_header(&sent, wire, 0);
  assert(decode_framing_header(&got, wire, 0) == 4);
  equal_framing_header(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_framing_header(&got, wire, 0) == 4);
  assert(encode_framing_header(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 8 bytes ------------------------------------------------- */

/* B3 Sbe message header — message identifiers and length of message root */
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

/* ---- Sequence Message: 4 bytes ----------------------------------------------- */

/* Sequence_2Message */
typedef struct {
  uint8_t next_seq_no[4];  /* bytes 0 to 3 */
} SequenceMessage;

/* any Sequence Message at all: every byte one the checker chooses */
static void any_sequence_message(SequenceMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->next_seq_no[i] = arbitrary(); }
}

/* Sequence Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_sequence_message(const SequenceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->next_seq_no[i]; }

  return at;
}

/* Sequence Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_sequence_message(SequenceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->next_seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Sequence Message lies on the wire at its own offset */
static void lies_sequence_message(const SequenceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->next_seq_no[i]); }
}

/* what was read of Sequence Message is what was written, byte for byte */
static void equal_sequence_message(const SequenceMessage *read, const SequenceMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->next_seq_no[i] == written->next_seq_no[i]); }
}

/* Sequence Message: written and read back, then read and written back */
static void check_sequence_message(void) {
  SequenceMessage sent;
  SequenceMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_sequence_message(&sent);
  assert(encode_sequence_message(&sent, wire, 0) == 4);
  lies_sequence_message(&sent, wire, 0);
  assert(decode_sequence_message(&got, wire, 0) == 4);
  equal_sequence_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_sequence_message(&got, wire, 0) == 4);
  assert(encode_sequence_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Empty Book Message: 20 bytes -------------------------------------------- */

/* EmptyBook_9Message */
typedef struct {
  uint8_t security_id[8];         /* bytes 0 to 7 */
  uint8_t match_event_indicator;  /* byte 8 */
  uint8_t offset_9_padding_3[3];  /* bytes 9 to 11 */
  uint8_t md_entry_timestamp[8];  /* bytes 12 to 19 */
} EmptyBookMessage;

/* any Empty Book Message at all: every byte one the checker chooses */
static void any_empty_book_message(EmptyBookMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->offset_9_padding_3[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
}

/* Empty Book Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_empty_book_message(const EmptyBookMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->offset_9_padding_3[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }

  return at;
}

/* Empty Book Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_empty_book_message(EmptyBookMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->offset_9_padding_3[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Empty Book Message lies on the wire at its own offset */
static void lies_empty_book_message(const EmptyBookMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 9 + i] == record->offset_9_padding_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_entry_timestamp[i]); }
}

/* what was read of Empty Book Message is what was written, byte for byte */
static void equal_empty_book_message(const EmptyBookMessage *read, const EmptyBookMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  for (size_t i = 0; i < 3; i++) { assert(read->offset_9_padding_3[i] == written->offset_9_padding_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
}

/* Empty Book Message: written and read back, then read and written back */
static void check_empty_book_message(void) {
  EmptyBookMessage sent;
  EmptyBookMessage got;
  uint8_t wire[20];
  uint8_t again[20];

  any_empty_book_message(&sent);
  assert(encode_empty_book_message(&sent, wire, 0) == 20);
  lies_empty_book_message(&sent, wire, 0);
  assert(decode_empty_book_message(&got, wire, 0) == 20);
  equal_empty_book_message(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_empty_book_message(&got, wire, 0) == 20);
  assert(encode_empty_book_message(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Channel Reset Message: 12 bytes ----------------------------------------- */

/* ChannelReset_11Message */
typedef struct {
  uint8_t match_event_indicator;  /* byte 0 */
  uint8_t offset_1_padding_3[3];  /* bytes 1 to 3 */
  uint8_t md_entry_timestamp[8];  /* bytes 4 to 11 */
} ChannelResetMessage;

/* any Channel Reset Message at all: every byte one the checker chooses */
static void any_channel_reset_message(ChannelResetMessage *record) {
  record->match_event_indicator = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->offset_1_padding_3[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
}

/* Channel Reset Message to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_channel_reset_message(const ChannelResetMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->match_event_indicator;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->offset_1_padding_3[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }

  return at;
}

/* Channel Reset Message off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_channel_reset_message(ChannelResetMessage *record, const uint8_t *wire, size_t at) {
  record->match_event_indicator = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->offset_1_padding_3[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Channel Reset Message lies on the wire at its own offset */
static void lies_channel_reset_message(const ChannelResetMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->match_event_indicator);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 1 + i] == record->offset_1_padding_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->md_entry_timestamp[i]); }
}

/* what was read of Channel Reset Message is what was written, byte for byte */
static void equal_channel_reset_message(const ChannelResetMessage *read, const ChannelResetMessage *written) {
  assert(read->match_event_indicator == written->match_event_indicator);
  for (size_t i = 0; i < 3; i++) { assert(read->offset_1_padding_3[i] == written->offset_1_padding_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
}

/* Channel Reset Message: written and read back, then read and written back */
static void check_channel_reset_message(void) {
  ChannelResetMessage sent;
  ChannelResetMessage got;
  uint8_t wire[12];
  uint8_t again[12];

  any_channel_reset_message(&sent);
  assert(encode_channel_reset_message(&sent, wire, 0) == 12);
  lies_channel_reset_message(&sent, wire, 0);
  assert(decode_channel_reset_message(&got, wire, 0) == 12);
  equal_channel_reset_message(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_channel_reset_message(&got, wire, 0) == 12);
  assert(encode_channel_reset_message(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Status Message: 36 bytes --------------------------------------- */

/* SecurityStatus_3Message */
typedef struct {
  uint8_t security_id[8];           /* bytes 0 to 7 */
  uint8_t match_event_indicator;    /* byte 8 */
  uint8_t trading_session_id;       /* byte 9 */
  uint8_t security_trading_status;  /* byte 10 */
  uint8_t security_trading_event;   /* byte 11 */
  uint8_t trade_date[2];            /* bytes 12 to 13 */
  uint8_t offset_14_padding_2[2];   /* bytes 14 to 15 */
  uint8_t trad_ses_open_time[8];    /* bytes 16 to 23 */
  uint8_t transact_time[8];         /* bytes 24 to 31 */
  uint8_t rpt_seq[4];               /* bytes 32 to 35 */
} SecurityStatusMessage;

/* any Security Status Message at all: every byte one the checker chooses */
static void any_security_status_message(SecurityStatusMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->trading_session_id = arbitrary();
  record->security_trading_status = arbitrary();
  record->security_trading_event = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->offset_14_padding_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trad_ses_open_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Security Status Message to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_security_status_message(const SecurityStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->trading_session_id;
  wire[at++] = record->security_trading_status;
  wire[at++] = record->security_trading_event;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->offset_14_padding_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trad_ses_open_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Security Status Message off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_security_status_message(SecurityStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->trading_session_id = wire[at++];
  record->security_trading_status = wire[at++];
  record->security_trading_event = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->offset_14_padding_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trad_ses_open_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Security Status Message lies on the wire at its own offset */
static void lies_security_status_message(const SecurityStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->trading_session_id);
  assert(wire[at + 10] == record->security_trading_status);
  assert(wire[at + 11] == record->security_trading_event);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->offset_14_padding_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->trad_ses_open_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->transact_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->rpt_seq[i]); }
}

/* what was read of Security Status Message is what was written, byte for byte */
static void equal_security_status_message(const SecurityStatusMessage *read, const SecurityStatusMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->trading_session_id == written->trading_session_id);
  assert(read->security_trading_status == written->security_trading_status);
  assert(read->security_trading_event == written->security_trading_event);
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->offset_14_padding_2[i] == written->offset_14_padding_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trad_ses_open_time[i] == written->trad_ses_open_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Security Status Message: written and read back, then read and written back */
static void check_security_status_message(void) {
  SecurityStatusMessage sent;
  SecurityStatusMessage got;
  uint8_t wire[36];
  uint8_t again[36];

  any_security_status_message(&sent);
  assert(encode_security_status_message(&sent, wire, 0) == 36);
  lies_security_status_message(&sent, wire, 0);
  assert(decode_security_status_message(&got, wire, 0) == 36);
  equal_security_status_message(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_security_status_message(&got, wire, 0) == 36);
  assert(encode_security_status_message(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Group Phase Message: 32 bytes ---------------------------------- */

/* SecurityGroupPhase_10Message */
typedef struct {
  uint8_t security_group[3];       /* bytes 0 to 2 */
  uint8_t offset_3_padding_5[5];   /* bytes 3 to 7 */
  uint8_t match_event_indicator;   /* byte 8 */
  uint8_t trading_session_id;      /* byte 9 */
  uint8_t trading_session_sub_id;  /* byte 10 */
  uint8_t security_trading_event;  /* byte 11 */
  uint8_t trade_date[2];           /* bytes 12 to 13 */
  uint8_t offset_14_padding_2[2];  /* bytes 14 to 15 */
  uint8_t trad_ses_open_time[8];   /* bytes 16 to 23 */
  uint8_t transact_time[8];        /* bytes 24 to 31 */
} SecurityGroupPhaseMessage;

/* any Security Group Phase Message at all: every byte one the checker chooses */
static void any_security_group_phase_message(SecurityGroupPhaseMessage *record) {
  for (size_t i = 0; i < 3; i++) { record->security_group[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->offset_3_padding_5[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->trading_session_id = arbitrary();
  record->trading_session_sub_id = arbitrary();
  record->security_trading_event = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->offset_14_padding_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trad_ses_open_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = arbitrary(); }
}

/* Security Group Phase Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_security_group_phase_message(const SecurityGroupPhaseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->security_group[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->offset_3_padding_5[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->trading_session_id;
  wire[at++] = record->trading_session_sub_id;
  wire[at++] = record->security_trading_event;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->offset_14_padding_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trad_ses_open_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->transact_time[i]; }

  return at;
}

/* Security Group Phase Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_security_group_phase_message(SecurityGroupPhaseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 3; i++) { record->security_group[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->offset_3_padding_5[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->trading_session_id = wire[at++];
  record->trading_session_sub_id = wire[at++];
  record->security_trading_event = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->offset_14_padding_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trad_ses_open_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->transact_time[i] = wire[at++]; }

  return at;
}

/* every field of Security Group Phase Message lies on the wire at its own offset */
static void lies_security_group_phase_message(const SecurityGroupPhaseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 0 + i] == record->security_group[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 3 + i] == record->offset_3_padding_5[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->trading_session_id);
  assert(wire[at + 10] == record->trading_session_sub_id);
  assert(wire[at + 11] == record->security_trading_event);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->offset_14_padding_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->trad_ses_open_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->transact_time[i]); }
}

/* what was read of Security Group Phase Message is what was written, byte for byte */
static void equal_security_group_phase_message(const SecurityGroupPhaseMessage *read, const SecurityGroupPhaseMessage *written) {
  for (size_t i = 0; i < 3; i++) { assert(read->security_group[i] == written->security_group[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->offset_3_padding_5[i] == written->offset_3_padding_5[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->trading_session_id == written->trading_session_id);
  assert(read->trading_session_sub_id == written->trading_session_sub_id);
  assert(read->security_trading_event == written->security_trading_event);
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->offset_14_padding_2[i] == written->offset_14_padding_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trad_ses_open_time[i] == written->trad_ses_open_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->transact_time[i] == written->transact_time[i]); }
}

/* Security Group Phase Message: written and read back, then read and written back */
static void check_security_group_phase_message(void) {
  SecurityGroupPhaseMessage sent;
  SecurityGroupPhaseMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_security_group_phase_message(&sent);
  assert(encode_security_group_phase_message(&sent, wire, 0) == 32);
  lies_security_group_phase_message(&sent, wire, 0);
  assert(decode_security_group_phase_message(&got, wire, 0) == 32);
  equal_security_group_phase_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_security_group_phase_message(&got, wire, 0) == 32);
  assert(encode_security_group_phase_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Maturity Month Year: 5 bytes -------------------------------------------- */

/* SecurityDefinition_4Message */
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

/* ---- Contract Settl Month: 5 bytes ------------------------------------------- */

/* SecurityDefinition_4Message */
typedef struct {
  uint8_t year[2];  /* bytes 0 to 1 */
  uint8_t month;    /* byte 2 */
  uint8_t day;      /* byte 3 */
  uint8_t week;     /* byte 4 */
} ContractSettlMonth;

/* any Contract Settl Month at all: every byte one the checker chooses */
static void any_contract_settl_month(ContractSettlMonth *record) {
  for (size_t i = 0; i < 2; i++) { record->year[i] = arbitrary(); }
  record->month = arbitrary();
  record->day = arbitrary();
  record->week = arbitrary();
}

/* Contract Settl Month to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_contract_settl_month(const ContractSettlMonth *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->year[i]; }
  wire[at++] = record->month;
  wire[at++] = record->day;
  wire[at++] = record->week;

  return at;
}

/* Contract Settl Month off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_contract_settl_month(ContractSettlMonth *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->year[i] = wire[at++]; }
  record->month = wire[at++];
  record->day = wire[at++];
  record->week = wire[at++];

  return at;
}

/* every field of Contract Settl Month lies on the wire at its own offset */
static void lies_contract_settl_month(const ContractSettlMonth *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->year[i]); }
  assert(wire[at + 2] == record->month);
  assert(wire[at + 3] == record->day);
  assert(wire[at + 4] == record->week);
}

/* what was read of Contract Settl Month is what was written, byte for byte */
static void equal_contract_settl_month(const ContractSettlMonth *read, const ContractSettlMonth *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->year[i] == written->year[i]); }
  assert(read->month == written->month);
  assert(read->day == written->day);
  assert(read->week == written->week);
}

/* Contract Settl Month: written and read back, then read and written back */
static void check_contract_settl_month(void) {
  ContractSettlMonth sent;
  ContractSettlMonth got;
  uint8_t wire[5];
  uint8_t again[5];

  any_contract_settl_month(&sent);
  assert(encode_contract_settl_month(&sent, wire, 0) == 5);
  lies_contract_settl_month(&sent, wire, 0);
  assert(decode_contract_settl_month(&got, wire, 0) == 5);
  equal_contract_settl_month(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_contract_settl_month(&got, wire, 0) == 5);
  assert(encode_contract_settl_month(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Group Size Encoding: 3 bytes -------------------------------------------- */

/* GroupSizeEncoding */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t num_in_group;     /* byte 2 */
} GroupSizeEncoding;

/* any Group Size Encoding at all: every byte one the checker chooses */
static void any_group_size_encoding(GroupSizeEncoding *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  record->num_in_group = arbitrary();
}

/* Group Size Encoding to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_group_size_encoding(const GroupSizeEncoding *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  wire[at++] = record->num_in_group;

  return at;
}

/* Group Size Encoding off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_group_size_encoding(GroupSizeEncoding *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  record->num_in_group = wire[at++];

  return at;
}

/* every field of Group Size Encoding lies on the wire at its own offset */
static void lies_group_size_encoding(const GroupSizeEncoding *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  assert(wire[at + 2] == record->num_in_group);
}

/* what was read of Group Size Encoding is what was written, byte for byte */
static void equal_group_size_encoding(const GroupSizeEncoding *read, const GroupSizeEncoding *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  assert(read->num_in_group == written->num_in_group);
}

/* Group Size Encoding: written and read back, then read and written back */
static void check_group_size_encoding(void) {
  GroupSizeEncoding sent;
  GroupSizeEncoding got;
  uint8_t wire[3];
  uint8_t again[3];

  any_group_size_encoding(&sent);
  assert(encode_group_size_encoding(&sent, wire, 0) == 3);
  lies_group_size_encoding(&sent, wire, 0);
  assert(decode_group_size_encoding(&got, wire, 0) == 3);
  equal_group_size_encoding(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_group_size_encoding(&got, wire, 0) == 3);
  assert(encode_group_size_encoding(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Opening Price Message: 44 bytes ----------------------------------------- */

/* OpeningPrice_15Message */
typedef struct {
  uint8_t security_id[8];         /* bytes 0 to 7 */
  uint8_t match_event_indicator;  /* byte 8 */
  uint8_t md_update_action;       /* byte 9 */
  uint8_t open_close_settl_flag;  /* byte 10 */
  uint8_t offset_11_padding_1;    /* byte 11 */
  uint8_t md_future_price[8];     /* bytes 12 to 19 */
  uint8_t net_chg_prev_day[8];    /* bytes 20 to 27 */
  uint8_t trade_date[2];          /* bytes 28 to 29 */
  uint8_t md_entry_timestamp[8];  /* bytes 30 to 37 */
  uint8_t rpt_seq[4];             /* bytes 38 to 41 */
  uint8_t padding_2[2];           /* bytes 42 to 43 */
} OpeningPriceMessage;

/* any Opening Price Message at all: every byte one the checker chooses */
static void any_opening_price_message(OpeningPriceMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->md_update_action = arbitrary();
  record->open_close_settl_flag = arbitrary();
  record->offset_11_padding_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->net_chg_prev_day[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->padding_2[i] = arbitrary(); }
}

/* Opening Price Message to the wire: 44 bytes from at, returning where the next byte goes */
static size_t encode_opening_price_message(const OpeningPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->md_update_action;
  wire[at++] = record->open_close_settl_flag;
  wire[at++] = record->offset_11_padding_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_future_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->net_chg_prev_day[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->padding_2[i]; }

  return at;
}

/* Opening Price Message off the wire: 44 bytes from at, returning where the next byte lies */
static size_t decode_opening_price_message(OpeningPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->md_update_action = wire[at++];
  record->open_close_settl_flag = wire[at++];
  record->offset_11_padding_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->net_chg_prev_day[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->padding_2[i] = wire[at++]; }

  return at;
}

/* every field of Opening Price Message lies on the wire at its own offset */
static void lies_opening_price_message(const OpeningPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->md_update_action);
  assert(wire[at + 10] == record->open_close_settl_flag);
  assert(wire[at + 11] == record->offset_11_padding_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->net_chg_prev_day[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 28 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 38 + i] == record->rpt_seq[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 42 + i] == record->padding_2[i]); }
}

/* what was read of Opening Price Message is what was written, byte for byte */
static void equal_opening_price_message(const OpeningPriceMessage *read, const OpeningPriceMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->md_update_action == written->md_update_action);
  assert(read->open_close_settl_flag == written->open_close_settl_flag);
  assert(read->offset_11_padding_1 == written->offset_11_padding_1);
  for (size_t i = 0; i < 8; i++) { assert(read->md_future_price[i] == written->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->net_chg_prev_day[i] == written->net_chg_prev_day[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->padding_2[i] == written->padding_2[i]); }
}

/* Opening Price Message: written and read back, then read and written back */
static void check_opening_price_message(void) {
  OpeningPriceMessage sent;
  OpeningPriceMessage got;
  uint8_t wire[44];
  uint8_t again[44];

  any_opening_price_message(&sent);
  assert(encode_opening_price_message(&sent, wire, 0) == 44);
  lies_opening_price_message(&sent, wire, 0);
  assert(decode_opening_price_message(&got, wire, 0) == 44);
  equal_opening_price_message(&got, &sent);

  for (size_t i = 0; i < 44; i++) { wire[i] = arbitrary(); }
  assert(decode_opening_price_message(&got, wire, 0) == 44);
  assert(encode_opening_price_message(&got, again, 0) == 44);
  for (size_t i = 0; i < 44; i++) { assert(again[i] == wire[i]); }
}

/* ---- Theoretical Opening Price Message: 40 bytes ----------------------------- */

/* TheoreticalOpeningPrice_16Message */
typedef struct {
  uint8_t security_id[8];                         /* bytes 0 to 7 */
  uint8_t match_event_indicator;                  /* byte 8 */
  uint8_t md_update_action;                       /* byte 9 */
  uint8_t trade_date[2];                          /* bytes 10 to 11 */
  uint8_t md_corporate_offset_price_optional[8];  /* bytes 12 to 19 */
  uint8_t md_entry_size_optional[8];              /* bytes 20 to 27 */
  uint8_t md_entry_timestamp[8];                  /* bytes 28 to 35 */
  uint8_t rpt_seq[4];                             /* bytes 36 to 39 */
} TheoreticalOpeningPriceMessage;

/* any Theoretical Opening Price Message at all: every byte one the checker chooses */
static void any_theoretical_opening_price_message(TheoreticalOpeningPriceMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->md_update_action = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_corporate_offset_price_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Theoretical Opening Price Message to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_theoretical_opening_price_message(const TheoreticalOpeningPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->md_update_action;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_corporate_offset_price_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_size_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Theoretical Opening Price Message off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_theoretical_opening_price_message(TheoreticalOpeningPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->md_update_action = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_corporate_offset_price_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Theoretical Opening Price Message lies on the wire at its own offset */
static void lies_theoretical_opening_price_message(const TheoreticalOpeningPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->md_update_action);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_corporate_offset_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->md_entry_size_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->rpt_seq[i]); }
}

/* what was read of Theoretical Opening Price Message is what was written, byte for byte */
static void equal_theoretical_opening_price_message(const TheoreticalOpeningPriceMessage *read, const TheoreticalOpeningPriceMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->md_update_action == written->md_update_action);
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_corporate_offset_price_optional[i] == written->md_corporate_offset_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_size_optional[i] == written->md_entry_size_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Theoretical Opening Price Message: written and read back, then read and written back */
static void check_theoretical_opening_price_message(void) {
  TheoreticalOpeningPriceMessage sent;
  TheoreticalOpeningPriceMessage got;
  uint8_t wire[40];
  uint8_t again[40];

  any_theoretical_opening_price_message(&sent);
  assert(encode_theoretical_opening_price_message(&sent, wire, 0) == 40);
  lies_theoretical_opening_price_message(&sent, wire, 0);
  assert(decode_theoretical_opening_price_message(&got, wire, 0) == 40);
  equal_theoretical_opening_price_message(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_theoretical_opening_price_message(&got, wire, 0) == 40);
  assert(encode_theoretical_opening_price_message(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Closing Price Message: 36 bytes ----------------------------------------- */

/* ClosingPrice_17Message */
typedef struct {
  uint8_t security_id[8];          /* bytes 0 to 7 */
  uint8_t match_event_indicator;   /* byte 8 */
  uint8_t open_close_settl_flag;   /* byte 9 */
  uint8_t offset_10_padding_2[2];  /* bytes 10 to 11 */
  uint8_t md_corporate_price[8];   /* bytes 12 to 19 */
  uint8_t last_trade_date[2];      /* bytes 20 to 21 */
  uint8_t trade_date[2];           /* bytes 22 to 23 */
  uint8_t md_entry_timestamp[8];   /* bytes 24 to 31 */
  uint8_t rpt_seq[4];              /* bytes 32 to 35 */
} ClosingPriceMessage;

/* any Closing Price Message at all: every byte one the checker chooses */
static void any_closing_price_message(ClosingPriceMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->open_close_settl_flag = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->offset_10_padding_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_corporate_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->last_trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Closing Price Message to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_closing_price_message(const ClosingPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->open_close_settl_flag;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->offset_10_padding_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_corporate_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->last_trade_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Closing Price Message off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_closing_price_message(ClosingPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->open_close_settl_flag = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->offset_10_padding_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_corporate_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->last_trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Closing Price Message lies on the wire at its own offset */
static void lies_closing_price_message(const ClosingPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->open_close_settl_flag);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->offset_10_padding_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_corporate_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->last_trade_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 22 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->rpt_seq[i]); }
}

/* what was read of Closing Price Message is what was written, byte for byte */
static void equal_closing_price_message(const ClosingPriceMessage *read, const ClosingPriceMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->open_close_settl_flag == written->open_close_settl_flag);
  for (size_t i = 0; i < 2; i++) { assert(read->offset_10_padding_2[i] == written->offset_10_padding_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_corporate_price[i] == written->md_corporate_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->last_trade_date[i] == written->last_trade_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Closing Price Message: written and read back, then read and written back */
static void check_closing_price_message(void) {
  ClosingPriceMessage sent;
  ClosingPriceMessage got;
  uint8_t wire[36];
  uint8_t again[36];

  any_closing_price_message(&sent);
  assert(encode_closing_price_message(&sent, wire, 0) == 36);
  lies_closing_price_message(&sent, wire, 0);
  assert(decode_closing_price_message(&got, wire, 0) == 36);
  equal_closing_price_message(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_closing_price_message(&got, wire, 0) == 36);
  assert(encode_closing_price_message(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Auction Imbalance Message: 32 bytes ------------------------------------- */

/* AuctionImbalance_19Message */
typedef struct {
  uint8_t security_id[8];             /* bytes 0 to 7 */
  uint8_t match_event_indicator;      /* byte 8 */
  uint8_t md_update_action;           /* byte 9 */
  uint8_t imbalance_condition[2];     /* bytes 10 to 11 */
  uint8_t md_entry_size_optional[8];  /* bytes 12 to 19 */
  uint8_t md_entry_timestamp[8];      /* bytes 20 to 27 */
  uint8_t rpt_seq[4];                 /* bytes 28 to 31 */
} AuctionImbalanceMessage;

/* any Auction Imbalance Message at all: every byte one the checker chooses */
static void any_auction_imbalance_message(AuctionImbalanceMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->md_update_action = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->imbalance_condition[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Auction Imbalance Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_auction_imbalance_message(const AuctionImbalanceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->md_update_action;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->imbalance_condition[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_size_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Auction Imbalance Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_auction_imbalance_message(AuctionImbalanceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->md_update_action = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->imbalance_condition[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Auction Imbalance Message lies on the wire at its own offset */
static void lies_auction_imbalance_message(const AuctionImbalanceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->md_update_action);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->imbalance_condition[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_entry_size_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->rpt_seq[i]); }
}

/* what was read of Auction Imbalance Message is what was written, byte for byte */
static void equal_auction_imbalance_message(const AuctionImbalanceMessage *read, const AuctionImbalanceMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->md_update_action == written->md_update_action);
  for (size_t i = 0; i < 2; i++) { assert(read->imbalance_condition[i] == written->imbalance_condition[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_size_optional[i] == written->md_entry_size_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Auction Imbalance Message: written and read back, then read and written back */
static void check_auction_imbalance_message(void) {
  AuctionImbalanceMessage sent;
  AuctionImbalanceMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_auction_imbalance_message(&sent);
  assert(encode_auction_imbalance_message(&sent, wire, 0) == 32);
  lies_auction_imbalance_message(&sent, wire, 0);
  assert(decode_auction_imbalance_message(&got, wire, 0) == 32);
  equal_auction_imbalance_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_auction_imbalance_message(&got, wire, 0) == 32);
  assert(encode_auction_imbalance_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Deprecated Price Band Message: 48 bytes --------------------------------- */

/* PriceBand_20Message */
typedef struct {
  uint8_t security_id[8];                     /* bytes 0 to 7 */
  uint8_t match_event_indicator;              /* byte 8 */
  uint8_t price_band_type;                    /* byte 9 */
  uint8_t price_limit_type;                   /* byte 10 */
  uint8_t price_band_midpoint_price_type;     /* byte 11 */
  uint8_t low_limit_price[8];                 /* bytes 12 to 19 */
  uint8_t high_limit_price[8];                /* bytes 20 to 27 */
  uint8_t trading_reference_price_legacy[8];  /* bytes 28 to 35 */
  uint8_t md_entry_timestamp[8];              /* bytes 36 to 43 */
  uint8_t rpt_seq[4];                         /* bytes 44 to 47 */
} DeprecatedPriceBandMessage;

/* any Deprecated Price Band Message at all: every byte one the checker chooses */
static void any_deprecated_price_band_message(DeprecatedPriceBandMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->price_band_type = arbitrary();
  record->price_limit_type = arbitrary();
  record->price_band_midpoint_price_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->low_limit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->high_limit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trading_reference_price_legacy[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Deprecated Price Band Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_deprecated_price_band_message(const DeprecatedPriceBandMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->price_band_type;
  wire[at++] = record->price_limit_type;
  wire[at++] = record->price_band_midpoint_price_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low_limit_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high_limit_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_reference_price_legacy[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Deprecated Price Band Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_deprecated_price_band_message(DeprecatedPriceBandMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->price_band_type = wire[at++];
  record->price_limit_type = wire[at++];
  record->price_band_midpoint_price_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->low_limit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->high_limit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trading_reference_price_legacy[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Deprecated Price Band Message lies on the wire at its own offset */
static void lies_deprecated_price_band_message(const DeprecatedPriceBandMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->price_band_type);
  assert(wire[at + 10] == record->price_limit_type);
  assert(wire[at + 11] == record->price_band_midpoint_price_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->low_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->high_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->trading_reference_price_legacy[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->rpt_seq[i]); }
}

/* what was read of Deprecated Price Band Message is what was written, byte for byte */
static void equal_deprecated_price_band_message(const DeprecatedPriceBandMessage *read, const DeprecatedPriceBandMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->price_band_type == written->price_band_type);
  assert(read->price_limit_type == written->price_limit_type);
  assert(read->price_band_midpoint_price_type == written->price_band_midpoint_price_type);
  for (size_t i = 0; i < 8; i++) { assert(read->low_limit_price[i] == written->low_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->high_limit_price[i] == written->high_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trading_reference_price_legacy[i] == written->trading_reference_price_legacy[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Deprecated Price Band Message: written and read back, then read and written back */
static void check_deprecated_price_band_message(void) {
  DeprecatedPriceBandMessage sent;
  DeprecatedPriceBandMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_deprecated_price_band_message(&sent);
  assert(encode_deprecated_price_band_message(&sent, wire, 0) == 48);
  lies_deprecated_price_band_message(&sent, wire, 0);
  assert(decode_deprecated_price_band_message(&got, wire, 0) == 48);
  equal_deprecated_price_band_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_deprecated_price_band_message(&got, wire, 0) == 48);
  assert(encode_deprecated_price_band_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quantity Band Message: 40 bytes ----------------------------------------- */

/* QuantityBand_21Message */
typedef struct {
  uint8_t security_id[8];           /* bytes 0 to 7 */
  uint8_t match_event_indicator;    /* byte 8 */
  uint8_t offset_9_padding_3[3];    /* bytes 9 to 11 */
  uint8_t avg_daily_traded_qty[8];  /* bytes 12 to 19 */
  uint8_t max_trade_vol[8];         /* bytes 20 to 27 */
  uint8_t md_entry_timestamp[8];    /* bytes 28 to 35 */
  uint8_t rpt_seq[4];               /* bytes 36 to 39 */
} QuantityBandMessage;

/* any Quantity Band Message at all: every byte one the checker chooses */
static void any_quantity_band_message(QuantityBandMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->offset_9_padding_3[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->avg_daily_traded_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->max_trade_vol[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Quantity Band Message to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_quantity_band_message(const QuantityBandMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->offset_9_padding_3[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->avg_daily_traded_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->max_trade_vol[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Quantity Band Message off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_quantity_band_message(QuantityBandMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->offset_9_padding_3[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->avg_daily_traded_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->max_trade_vol[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Quantity Band Message lies on the wire at its own offset */
static void lies_quantity_band_message(const QuantityBandMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 9 + i] == record->offset_9_padding_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->avg_daily_traded_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->max_trade_vol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->rpt_seq[i]); }
}

/* what was read of Quantity Band Message is what was written, byte for byte */
static void equal_quantity_band_message(const QuantityBandMessage *read, const QuantityBandMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  for (size_t i = 0; i < 3; i++) { assert(read->offset_9_padding_3[i] == written->offset_9_padding_3[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->avg_daily_traded_qty[i] == written->avg_daily_traded_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->max_trade_vol[i] == written->max_trade_vol[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Quantity Band Message: written and read back, then read and written back */
static void check_quantity_band_message(void) {
  QuantityBandMessage sent;
  QuantityBandMessage got;
  uint8_t wire[40];
  uint8_t again[40];

  any_quantity_band_message(&sent);
  assert(encode_quantity_band_message(&sent, wire, 0) == 40);
  lies_quantity_band_message(&sent, wire, 0);
  assert(decode_quantity_band_message(&got, wire, 0) == 40);
  equal_quantity_band_message(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_quantity_band_message(&got, wire, 0) == 40);
  assert(encode_quantity_band_message(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Price Band Message: 48 bytes -------------------------------------------- */

/* PriceBand_22Message */
typedef struct {
  uint8_t security_id[8];                       /* bytes 0 to 7 */
  uint8_t match_event_indicator;                /* byte 8 */
  uint8_t price_band_type;                      /* byte 9 */
  uint8_t price_limit_type;                     /* byte 10 */
  uint8_t price_band_midpoint_price_type;       /* byte 11 */
  uint8_t low_limit_price[8];                   /* bytes 12 to 19 */
  uint8_t high_limit_price[8];                  /* bytes 20 to 27 */
  uint8_t trading_reference_price_optional[8];  /* bytes 28 to 35 */
  uint8_t md_entry_timestamp[8];                /* bytes 36 to 43 */
  uint8_t rpt_seq[4];                           /* bytes 44 to 47 */
} PriceBandMessage;

/* any Price Band Message at all: every byte one the checker chooses */
static void any_price_band_message(PriceBandMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->price_band_type = arbitrary();
  record->price_limit_type = arbitrary();
  record->price_band_midpoint_price_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->low_limit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->high_limit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trading_reference_price_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Price Band Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_price_band_message(const PriceBandMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->price_band_type;
  wire[at++] = record->price_limit_type;
  wire[at++] = record->price_band_midpoint_price_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->low_limit_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->high_limit_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_reference_price_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Price Band Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_price_band_message(PriceBandMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->price_band_type = wire[at++];
  record->price_limit_type = wire[at++];
  record->price_band_midpoint_price_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->low_limit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->high_limit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trading_reference_price_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Price Band Message lies on the wire at its own offset */
static void lies_price_band_message(const PriceBandMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->price_band_type);
  assert(wire[at + 10] == record->price_limit_type);
  assert(wire[at + 11] == record->price_band_midpoint_price_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->low_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->high_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->trading_reference_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->rpt_seq[i]); }
}

/* what was read of Price Band Message is what was written, byte for byte */
static void equal_price_band_message(const PriceBandMessage *read, const PriceBandMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->price_band_type == written->price_band_type);
  assert(read->price_limit_type == written->price_limit_type);
  assert(read->price_band_midpoint_price_type == written->price_band_midpoint_price_type);
  for (size_t i = 0; i < 8; i++) { assert(read->low_limit_price[i] == written->low_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->high_limit_price[i] == written->high_limit_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trading_reference_price_optional[i] == written->trading_reference_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Price Band Message: written and read back, then read and written back */
static void check_price_band_message(void) {
  PriceBandMessage sent;
  PriceBandMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_price_band_message(&sent);
  assert(encode_price_band_message(&sent, wire, 0) == 48);
  lies_price_band_message(&sent, wire, 0);
  assert(decode_price_band_message(&got, wire, 0) == 48);
  equal_price_band_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_price_band_message(&got, wire, 0) == 48);
  assert(encode_price_band_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- High Price Message: 32 bytes -------------------------------------------- */

/* HighPrice_24Message */
typedef struct {
  uint8_t security_id[8];         /* bytes 0 to 7 */
  uint8_t match_event_indicator;  /* byte 8 */
  uint8_t md_update_action;       /* byte 9 */
  uint8_t trade_date[2];          /* bytes 10 to 11 */
  uint8_t md_future_price[8];     /* bytes 12 to 19 */
  uint8_t md_entry_timestamp[8];  /* bytes 20 to 27 */
  uint8_t rpt_seq[4];             /* bytes 28 to 31 */
} HighPriceMessage;

/* any High Price Message at all: every byte one the checker chooses */
static void any_high_price_message(HighPriceMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->md_update_action = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* High Price Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_high_price_message(const HighPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->md_update_action;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_future_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* High Price Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_high_price_message(HighPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->md_update_action = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of High Price Message lies on the wire at its own offset */
static void lies_high_price_message(const HighPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->md_update_action);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->rpt_seq[i]); }
}

/* what was read of High Price Message is what was written, byte for byte */
static void equal_high_price_message(const HighPriceMessage *read, const HighPriceMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->md_update_action == written->md_update_action);
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_future_price[i] == written->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* High Price Message: written and read back, then read and written back */
static void check_high_price_message(void) {
  HighPriceMessage sent;
  HighPriceMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_high_price_message(&sent);
  assert(encode_high_price_message(&sent, wire, 0) == 32);
  lies_high_price_message(&sent, wire, 0);
  assert(decode_high_price_message(&got, wire, 0) == 32);
  equal_high_price_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_high_price_message(&got, wire, 0) == 32);
  assert(encode_high_price_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Low Price Message: 32 bytes --------------------------------------------- */

/* LowPrice_25Message */
typedef struct {
  uint8_t security_id[8];         /* bytes 0 to 7 */
  uint8_t match_event_indicator;  /* byte 8 */
  uint8_t md_update_action;       /* byte 9 */
  uint8_t trade_date[2];          /* bytes 10 to 11 */
  uint8_t md_future_price[8];     /* bytes 12 to 19 */
  uint8_t md_entry_timestamp[8];  /* bytes 20 to 27 */
  uint8_t rpt_seq[4];             /* bytes 28 to 31 */
} LowPriceMessage;

/* any Low Price Message at all: every byte one the checker chooses */
static void any_low_price_message(LowPriceMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->md_update_action = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Low Price Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_low_price_message(const LowPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->md_update_action;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_future_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Low Price Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_low_price_message(LowPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->md_update_action = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Low Price Message lies on the wire at its own offset */
static void lies_low_price_message(const LowPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->md_update_action);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->rpt_seq[i]); }
}

/* what was read of Low Price Message is what was written, byte for byte */
static void equal_low_price_message(const LowPriceMessage *read, const LowPriceMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->md_update_action == written->md_update_action);
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_future_price[i] == written->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Low Price Message: written and read back, then read and written back */
static void check_low_price_message(void) {
  LowPriceMessage sent;
  LowPriceMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_low_price_message(&sent);
  assert(encode_low_price_message(&sent, wire, 0) == 32);
  lies_low_price_message(&sent, wire, 0);
  assert(decode_low_price_message(&got, wire, 0) == 32);
  equal_low_price_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_low_price_message(&got, wire, 0) == 32);
  assert(encode_low_price_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Last Trade Price Message: 68 bytes -------------------------------------- */

/* LastTradePrice_27Message */
typedef struct {
  uint8_t security_id[8];             /* bytes 0 to 7 */
  uint8_t match_event_indicator;      /* byte 8 */
  uint8_t trading_session_id;         /* byte 9 */
  uint8_t trade_condition[2];         /* bytes 10 to 11 */
  uint8_t md_future_price[8];         /* bytes 12 to 19 */
  uint8_t md_entry_size[8];           /* bytes 20 to 27 */
  uint8_t trade_id[4];                /* bytes 28 to 31 */
  uint8_t md_entry_buyer[4];          /* bytes 32 to 35 */
  uint8_t md_entry_seller[4];         /* bytes 36 to 39 */
  uint8_t trade_date[2];              /* bytes 40 to 41 */
  uint8_t md_entry_timestamp[8];      /* bytes 42 to 49 */
  uint8_t rpt_seq[4];                 /* bytes 50 to 53 */
  uint8_t seller_days[2];             /* bytes 54 to 55 */
  uint8_t md_entry_interest_rate[8];  /* bytes 56 to 63 */
  uint8_t trd_sub_type;               /* byte 64 */
  uint8_t padding_3[3];               /* bytes 65 to 67 */
} LastTradePriceMessage;

/* any Last Trade Price Message at all: every byte one the checker chooses */
static void any_last_trade_price_message(LastTradePriceMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->trading_session_id = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->trade_condition[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->md_entry_buyer[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->md_entry_seller[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->seller_days[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_interest_rate[i] = arbitrary(); }
  record->trd_sub_type = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->padding_3[i] = arbitrary(); }
}

/* Last Trade Price Message to the wire: 68 bytes from at, returning where the next byte goes */
static size_t encode_last_trade_price_message(const LastTradePriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->trading_session_id;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_condition[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_future_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->md_entry_buyer[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->md_entry_seller[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->seller_days[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_interest_rate[i]; }
  wire[at++] = record->trd_sub_type;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->padding_3[i]; }

  return at;
}

/* Last Trade Price Message off the wire: 68 bytes from at, returning where the next byte lies */
static size_t decode_last_trade_price_message(LastTradePriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->trading_session_id = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->trade_condition[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->md_entry_buyer[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->md_entry_seller[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->seller_days[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_interest_rate[i] = wire[at++]; }
  record->trd_sub_type = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->padding_3[i] = wire[at++]; }

  return at;
}

/* every field of Last Trade Price Message lies on the wire at its own offset */
static void lies_last_trade_price_message(const LastTradePriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->trading_session_id);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->trade_condition[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->md_entry_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->md_entry_buyer[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->md_entry_seller[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 40 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 50 + i] == record->rpt_seq[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 54 + i] == record->seller_days[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->md_entry_interest_rate[i]); }
  assert(wire[at + 64] == record->trd_sub_type);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 65 + i] == record->padding_3[i]); }
}

/* what was read of Last Trade Price Message is what was written, byte for byte */
static void equal_last_trade_price_message(const LastTradePriceMessage *read, const LastTradePriceMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->trading_session_id == written->trading_session_id);
  for (size_t i = 0; i < 2; i++) { assert(read->trade_condition[i] == written->trade_condition[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_future_price[i] == written->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_size[i] == written->md_entry_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->md_entry_buyer[i] == written->md_entry_buyer[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->md_entry_seller[i] == written->md_entry_seller[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->seller_days[i] == written->seller_days[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_interest_rate[i] == written->md_entry_interest_rate[i]); }
  assert(read->trd_sub_type == written->trd_sub_type);
  for (size_t i = 0; i < 3; i++) { assert(read->padding_3[i] == written->padding_3[i]); }
}

/* Last Trade Price Message: written and read back, then read and written back */
static void check_last_trade_price_message(void) {
  LastTradePriceMessage sent;
  LastTradePriceMessage got;
  uint8_t wire[68];
  uint8_t again[68];

  any_last_trade_price_message(&sent);
  assert(encode_last_trade_price_message(&sent, wire, 0) == 68);
  lies_last_trade_price_message(&sent, wire, 0);
  assert(decode_last_trade_price_message(&got, wire, 0) == 68);
  equal_last_trade_price_message(&got, &sent);

  for (size_t i = 0; i < 68; i++) { wire[i] = arbitrary(); }
  assert(decode_last_trade_price_message(&got, wire, 0) == 68);
  assert(encode_last_trade_price_message(&got, again, 0) == 68);
  for (size_t i = 0; i < 68; i++) { assert(again[i] == wire[i]); }
}

/* ---- Settlement Price Message: 36 bytes -------------------------------------- */

/* SettlementPrice_28Message */
typedef struct {
  uint8_t security_id[8];         /* bytes 0 to 7 */
  uint8_t match_event_indicator;  /* byte 8 */
  uint8_t offset_9_padding_1;     /* byte 9 */
  uint8_t trade_date[2];          /* bytes 10 to 11 */
  uint8_t md_future_price[8];     /* bytes 12 to 19 */
  uint8_t md_entry_timestamp[8];  /* bytes 20 to 27 */
  uint8_t open_close_settl_flag;  /* byte 28 */
  uint8_t price_type;             /* byte 29 */
  uint8_t settl_price_type;       /* byte 30 */
  uint8_t rpt_seq[4];             /* bytes 31 to 34 */
  uint8_t padding_1;              /* byte 35 */
} SettlementPriceMessage;

/* any Settlement Price Message at all: every byte one the checker chooses */
static void any_settlement_price_message(SettlementPriceMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->offset_9_padding_1 = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  record->open_close_settl_flag = arbitrary();
  record->price_type = arbitrary();
  record->settl_price_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
  record->padding_1 = arbitrary();
}

/* Settlement Price Message to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_settlement_price_message(const SettlementPriceMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->offset_9_padding_1;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_future_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  wire[at++] = record->open_close_settl_flag;
  wire[at++] = record->price_type;
  wire[at++] = record->settl_price_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }
  wire[at++] = record->padding_1;

  return at;
}

/* Settlement Price Message off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_settlement_price_message(SettlementPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->offset_9_padding_1 = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  record->open_close_settl_flag = wire[at++];
  record->price_type = wire[at++];
  record->settl_price_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }
  record->padding_1 = wire[at++];

  return at;
}

/* every field of Settlement Price Message lies on the wire at its own offset */
static void lies_settlement_price_message(const SettlementPriceMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->offset_9_padding_1);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->md_entry_timestamp[i]); }
  assert(wire[at + 28] == record->open_close_settl_flag);
  assert(wire[at + 29] == record->price_type);
  assert(wire[at + 30] == record->settl_price_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->rpt_seq[i]); }
  assert(wire[at + 35] == record->padding_1);
}

/* what was read of Settlement Price Message is what was written, byte for byte */
static void equal_settlement_price_message(const SettlementPriceMessage *read, const SettlementPriceMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->offset_9_padding_1 == written->offset_9_padding_1);
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_future_price[i] == written->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  assert(read->open_close_settl_flag == written->open_close_settl_flag);
  assert(read->price_type == written->price_type);
  assert(read->settl_price_type == written->settl_price_type);
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
  assert(read->padding_1 == written->padding_1);
}

/* Settlement Price Message: written and read back, then read and written back */
static void check_settlement_price_message(void) {
  SettlementPriceMessage sent;
  SettlementPriceMessage got;
  uint8_t wire[36];
  uint8_t again[36];

  any_settlement_price_message(&sent);
  assert(encode_settlement_price_message(&sent, wire, 0) == 36);
  lies_settlement_price_message(&sent, wire, 0);
  assert(decode_settlement_price_message(&got, wire, 0) == 36);
  equal_settlement_price_message(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_settlement_price_message(&got, wire, 0) == 36);
  assert(encode_settlement_price_message(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Open Interest Message: 32 bytes ----------------------------------------- */

/* OpenInterest_29Message */
typedef struct {
  uint8_t security_id[8];         /* bytes 0 to 7 */
  uint8_t match_event_indicator;  /* byte 8 */
  uint8_t offset_9_padding_1;     /* byte 9 */
  uint8_t trade_date[2];          /* bytes 10 to 11 */
  uint8_t md_entry_size[8];       /* bytes 12 to 19 */
  uint8_t md_entry_timestamp[8];  /* bytes 20 to 27 */
  uint8_t rpt_seq[4];             /* bytes 28 to 31 */
} OpenInterestMessage;

/* any Open Interest Message at all: every byte one the checker chooses */
static void any_open_interest_message(OpenInterestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->offset_9_padding_1 = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Open Interest Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_open_interest_message(const OpenInterestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->offset_9_padding_1;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Open Interest Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_open_interest_message(OpenInterestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->offset_9_padding_1 = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Open Interest Message lies on the wire at its own offset */
static void lies_open_interest_message(const OpenInterestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->offset_9_padding_1);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_entry_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->rpt_seq[i]); }
}

/* what was read of Open Interest Message is what was written, byte for byte */
static void equal_open_interest_message(const OpenInterestMessage *read, const OpenInterestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->offset_9_padding_1 == written->offset_9_padding_1);
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_size[i] == written->md_entry_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Open Interest Message: written and read back, then read and written back */
static void check_open_interest_message(void) {
  OpenInterestMessage sent;
  OpenInterestMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_open_interest_message(&sent);
  assert(encode_open_interest_message(&sent, wire, 0) == 32);
  lies_open_interest_message(&sent, wire, 0);
  assert(decode_open_interest_message(&got, wire, 0) == 32);
  equal_open_interest_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_open_interest_message(&got, wire, 0) == 32);
  assert(encode_open_interest_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Snapshot Full Refresh Header Message: 32 bytes -------------------------- */

/* SnapshotFullRefresh_Header_30Message */
typedef struct {
  uint8_t security_id[8];                 /* bytes 0 to 7 */
  uint8_t last_msg_seq_num_processed[4];  /* bytes 8 to 11 */
  uint8_t tot_num_reports[4];             /* bytes 12 to 15 */
  uint8_t tot_num_bids[4];                /* bytes 16 to 19 */
  uint8_t tot_num_offers[4];              /* bytes 20 to 23 */
  uint8_t tot_num_stats[2];               /* bytes 24 to 25 */
  uint8_t offset_26_padding_2[2];         /* bytes 26 to 27 */
  uint8_t last_rpt_seq[4];                /* bytes 28 to 31 */
} SnapshotFullRefreshHeaderMessage;

/* any Snapshot Full Refresh Header Message at all: every byte one the checker chooses */
static void any_snapshot_full_refresh_header_message(SnapshotFullRefreshHeaderMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_msg_seq_num_processed[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->tot_num_reports[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->tot_num_bids[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->tot_num_offers[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->tot_num_stats[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->offset_26_padding_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_rpt_seq[i] = arbitrary(); }
}

/* Snapshot Full Refresh Header Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_snapshot_full_refresh_header_message(const SnapshotFullRefreshHeaderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_msg_seq_num_processed[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->tot_num_reports[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->tot_num_bids[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->tot_num_offers[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->tot_num_stats[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->offset_26_padding_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_rpt_seq[i]; }

  return at;
}

/* Snapshot Full Refresh Header Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_snapshot_full_refresh_header_message(SnapshotFullRefreshHeaderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_msg_seq_num_processed[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->tot_num_reports[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->tot_num_bids[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->tot_num_offers[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->tot_num_stats[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->offset_26_padding_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Snapshot Full Refresh Header Message lies on the wire at its own offset */
static void lies_snapshot_full_refresh_header_message(const SnapshotFullRefreshHeaderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->last_msg_seq_num_processed[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->tot_num_reports[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->tot_num_bids[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->tot_num_offers[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->tot_num_stats[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 26 + i] == record->offset_26_padding_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->last_rpt_seq[i]); }
}

/* what was read of Snapshot Full Refresh Header Message is what was written, byte for byte */
static void equal_snapshot_full_refresh_header_message(const SnapshotFullRefreshHeaderMessage *read, const SnapshotFullRefreshHeaderMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_msg_seq_num_processed[i] == written->last_msg_seq_num_processed[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->tot_num_reports[i] == written->tot_num_reports[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->tot_num_bids[i] == written->tot_num_bids[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->tot_num_offers[i] == written->tot_num_offers[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->tot_num_stats[i] == written->tot_num_stats[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->offset_26_padding_2[i] == written->offset_26_padding_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_rpt_seq[i] == written->last_rpt_seq[i]); }
}

/* Snapshot Full Refresh Header Message: written and read back, then read and written back */
static void check_snapshot_full_refresh_header_message(void) {
  SnapshotFullRefreshHeaderMessage sent;
  SnapshotFullRefreshHeaderMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_snapshot_full_refresh_header_message(&sent);
  assert(encode_snapshot_full_refresh_header_message(&sent, wire, 0) == 32);
  lies_snapshot_full_refresh_header_message(&sent, wire, 0);
  assert(decode_snapshot_full_refresh_header_message(&got, wire, 0) == 32);
  equal_snapshot_full_refresh_header_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_snapshot_full_refresh_header_message(&got, wire, 0) == 32);
  assert(encode_snapshot_full_refresh_header_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Mbo Message: 64 bytes --------------------------------------------- */

/* Order_MBO_50Message */
typedef struct {
  uint8_t security_id[8];                         /* bytes 0 to 7 */
  uint8_t match_event_indicator;                  /* byte 8 */
  uint8_t md_update_action;                       /* byte 9 */
  uint8_t md_entry_type;                          /* byte 10 */
  uint8_t offset_11_padding_1;                    /* byte 11 */
  uint8_t md_corporate_offset_price_optional[8];  /* bytes 12 to 19 */
  uint8_t md_entry_size[8];                       /* bytes 20 to 27 */
  uint8_t md_entry_position_no[4];                /* bytes 28 to 31 */
  uint8_t entering_firm[4];                       /* bytes 32 to 35 */
  uint8_t md_insert_timestamp[8];                 /* bytes 36 to 43 */
  uint8_t secondary_order_id[8];                  /* bytes 44 to 51 */
  uint8_t rpt_seq[4];                             /* bytes 52 to 55 */
  uint8_t md_entry_timestamp[8];                  /* bytes 56 to 63 */
} OrderMboMessage;

/* any Order Mbo Message at all: every byte one the checker chooses */
static void any_order_mbo_message(OrderMboMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->md_update_action = arbitrary();
  record->md_entry_type = arbitrary();
  record->offset_11_padding_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->md_corporate_offset_price_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->md_entry_position_no[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->entering_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_insert_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
}

/* Order Mbo Message to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_order_mbo_message(const OrderMboMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->md_update_action;
  wire[at++] = record->md_entry_type;
  wire[at++] = record->offset_11_padding_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_corporate_offset_price_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->md_entry_position_no[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->entering_firm[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_insert_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->secondary_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }

  return at;
}

/* Order Mbo Message off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_order_mbo_message(OrderMboMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->md_update_action = wire[at++];
  record->md_entry_type = wire[at++];
  record->offset_11_padding_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->md_corporate_offset_price_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->md_entry_position_no[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->entering_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_insert_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Order Mbo Message lies on the wire at its own offset */
static void lies_order_mbo_message(const OrderMboMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->md_update_action);
  assert(wire[at + 10] == record->md_entry_type);
  assert(wire[at + 11] == record->offset_11_padding_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_corporate_offset_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->md_entry_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->md_entry_position_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->entering_firm[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->md_insert_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->secondary_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->rpt_seq[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->md_entry_timestamp[i]); }
}

/* what was read of Order Mbo Message is what was written, byte for byte */
static void equal_order_mbo_message(const OrderMboMessage *read, const OrderMboMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->md_update_action == written->md_update_action);
  assert(read->md_entry_type == written->md_entry_type);
  assert(read->offset_11_padding_1 == written->offset_11_padding_1);
  for (size_t i = 0; i < 8; i++) { assert(read->md_corporate_offset_price_optional[i] == written->md_corporate_offset_price_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_size[i] == written->md_entry_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->md_entry_position_no[i] == written->md_entry_position_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->entering_firm[i] == written->entering_firm[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_insert_timestamp[i] == written->md_insert_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->secondary_order_id[i] == written->secondary_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
}

/* Order Mbo Message: written and read back, then read and written back */
static void check_order_mbo_message(void) {
  OrderMboMessage sent;
  OrderMboMessage got;
  uint8_t wire[64];
  uint8_t again[64];

  any_order_mbo_message(&sent);
  assert(encode_order_mbo_message(&sent, wire, 0) == 64);
  lies_order_mbo_message(&sent, wire, 0);
  assert(decode_order_mbo_message(&got, wire, 0) == 64);
  equal_order_mbo_message(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_order_mbo_message(&got, wire, 0) == 64);
  assert(encode_order_mbo_message(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- Delete Order Mbo Message: 44 bytes -------------------------------------- */

/* DeleteOrder_MBO_51Message */
typedef struct {
  uint8_t security_id[8];             /* bytes 0 to 7 */
  uint8_t match_event_indicator;      /* byte 8 */
  uint8_t offset_9_padding_1;         /* byte 9 */
  uint8_t md_entry_type;              /* byte 10 */
  uint8_t offset_11_padding_1;        /* byte 11 */
  uint8_t md_entry_position_no[4];    /* bytes 12 to 15 */
  uint8_t md_entry_size_optional[8];  /* bytes 16 to 23 */
  uint8_t secondary_order_id[8];      /* bytes 24 to 31 */
  uint8_t md_entry_timestamp[8];      /* bytes 32 to 39 */
  uint8_t rpt_seq[4];                 /* bytes 40 to 43 */
} DeleteOrderMboMessage;

/* any Delete Order Mbo Message at all: every byte one the checker chooses */
static void any_delete_order_mbo_message(DeleteOrderMboMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->offset_9_padding_1 = arbitrary();
  record->md_entry_type = arbitrary();
  record->offset_11_padding_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->md_entry_position_no[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Delete Order Mbo Message to the wire: 44 bytes from at, returning where the next byte goes */
static size_t encode_delete_order_mbo_message(const DeleteOrderMboMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->offset_9_padding_1;
  wire[at++] = record->md_entry_type;
  wire[at++] = record->offset_11_padding_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->md_entry_position_no[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_size_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->secondary_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Delete Order Mbo Message off the wire: 44 bytes from at, returning where the next byte lies */
static size_t decode_delete_order_mbo_message(DeleteOrderMboMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->offset_9_padding_1 = wire[at++];
  record->md_entry_type = wire[at++];
  record->offset_11_padding_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->md_entry_position_no[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Delete Order Mbo Message lies on the wire at its own offset */
static void lies_delete_order_mbo_message(const DeleteOrderMboMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->offset_9_padding_1);
  assert(wire[at + 10] == record->md_entry_type);
  assert(wire[at + 11] == record->offset_11_padding_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->md_entry_position_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->md_entry_size_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 24 + i] == record->secondary_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->rpt_seq[i]); }
}

/* what was read of Delete Order Mbo Message is what was written, byte for byte */
static void equal_delete_order_mbo_message(const DeleteOrderMboMessage *read, const DeleteOrderMboMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->offset_9_padding_1 == written->offset_9_padding_1);
  assert(read->md_entry_type == written->md_entry_type);
  assert(read->offset_11_padding_1 == written->offset_11_padding_1);
  for (size_t i = 0; i < 4; i++) { assert(read->md_entry_position_no[i] == written->md_entry_position_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_size_optional[i] == written->md_entry_size_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->secondary_order_id[i] == written->secondary_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Delete Order Mbo Message: written and read back, then read and written back */
static void check_delete_order_mbo_message(void) {
  DeleteOrderMboMessage sent;
  DeleteOrderMboMessage got;
  uint8_t wire[44];
  uint8_t again[44];

  any_delete_order_mbo_message(&sent);
  assert(encode_delete_order_mbo_message(&sent, wire, 0) == 44);
  lies_delete_order_mbo_message(&sent, wire, 0);
  assert(decode_delete_order_mbo_message(&got, wire, 0) == 44);
  equal_delete_order_mbo_message(&got, &sent);

  for (size_t i = 0; i < 44; i++) { wire[i] = arbitrary(); }
  assert(decode_delete_order_mbo_message(&got, wire, 0) == 44);
  assert(encode_delete_order_mbo_message(&got, again, 0) == 44);
  for (size_t i = 0; i < 44; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mass Delete Orders Mbo Message: 28 bytes -------------------------------- */

/* MassDeleteOrders_MBO_52Message */
typedef struct {
  uint8_t security_id[8];           /* bytes 0 to 7 */
  uint8_t match_event_indicator;    /* byte 8 */
  uint8_t md_update_action;         /* byte 9 */
  uint8_t md_entry_type;            /* byte 10 */
  uint8_t offset_11_padding_1;      /* byte 11 */
  uint8_t md_entry_position_no[4];  /* bytes 12 to 15 */
  uint8_t md_entry_timestamp[8];    /* bytes 16 to 23 */
  uint8_t rpt_seq[4];               /* bytes 24 to 27 */
} MassDeleteOrdersMboMessage;

/* any Mass Delete Orders Mbo Message at all: every byte one the checker chooses */
static void any_mass_delete_orders_mbo_message(MassDeleteOrdersMboMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->md_update_action = arbitrary();
  record->md_entry_type = arbitrary();
  record->offset_11_padding_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->md_entry_position_no[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Mass Delete Orders Mbo Message to the wire: 28 bytes from at, returning where the next byte goes */
static size_t encode_mass_delete_orders_mbo_message(const MassDeleteOrdersMboMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->md_update_action;
  wire[at++] = record->md_entry_type;
  wire[at++] = record->offset_11_padding_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->md_entry_position_no[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Mass Delete Orders Mbo Message off the wire: 28 bytes from at, returning where the next byte lies */
static size_t decode_mass_delete_orders_mbo_message(MassDeleteOrdersMboMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->md_update_action = wire[at++];
  record->md_entry_type = wire[at++];
  record->offset_11_padding_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->md_entry_position_no[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Mass Delete Orders Mbo Message lies on the wire at its own offset */
static void lies_mass_delete_orders_mbo_message(const MassDeleteOrdersMboMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->md_update_action);
  assert(wire[at + 10] == record->md_entry_type);
  assert(wire[at + 11] == record->offset_11_padding_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->md_entry_position_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->rpt_seq[i]); }
}

/* what was read of Mass Delete Orders Mbo Message is what was written, byte for byte */
static void equal_mass_delete_orders_mbo_message(const MassDeleteOrdersMboMessage *read, const MassDeleteOrdersMboMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->md_update_action == written->md_update_action);
  assert(read->md_entry_type == written->md_entry_type);
  assert(read->offset_11_padding_1 == written->offset_11_padding_1);
  for (size_t i = 0; i < 4; i++) { assert(read->md_entry_position_no[i] == written->md_entry_position_no[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Mass Delete Orders Mbo Message: written and read back, then read and written back */
static void check_mass_delete_orders_mbo_message(void) {
  MassDeleteOrdersMboMessage sent;
  MassDeleteOrdersMboMessage got;
  uint8_t wire[28];
  uint8_t again[28];

  any_mass_delete_orders_mbo_message(&sent);
  assert(encode_mass_delete_orders_mbo_message(&sent, wire, 0) == 28);
  lies_mass_delete_orders_mbo_message(&sent, wire, 0);
  assert(decode_mass_delete_orders_mbo_message(&got, wire, 0) == 28);
  equal_mass_delete_orders_mbo_message(&got, &sent);

  for (size_t i = 0; i < 28; i++) { wire[i] = arbitrary(); }
  assert(decode_mass_delete_orders_mbo_message(&got, wire, 0) == 28);
  assert(encode_mass_delete_orders_mbo_message(&got, again, 0) == 28);
  for (size_t i = 0; i < 28; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 56 bytes ------------------------------------------------- */

/* Trade_53Message */
typedef struct {
  uint8_t security_id[8];         /* bytes 0 to 7 */
  uint8_t match_event_indicator;  /* byte 8 */
  uint8_t trading_session_id;     /* byte 9 */
  uint8_t trade_condition[2];     /* bytes 10 to 11 */
  uint8_t md_future_price[8];     /* bytes 12 to 19 */
  uint8_t md_entry_size[8];       /* bytes 20 to 27 */
  uint8_t trade_id[4];            /* bytes 28 to 31 */
  uint8_t md_entry_buyer[4];      /* bytes 32 to 35 */
  uint8_t md_entry_seller[4];     /* bytes 36 to 39 */
  uint8_t trade_date[2];          /* bytes 40 to 41 */
  uint8_t trd_sub_type;           /* byte 42 */
  uint8_t offset_43_padding_1;    /* byte 43 */
  uint8_t md_entry_timestamp[8];  /* bytes 44 to 51 */
  uint8_t rpt_seq[4];             /* bytes 52 to 55 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->trading_session_id = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->trade_condition[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->md_entry_buyer[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->md_entry_seller[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  record->trd_sub_type = arbitrary();
  record->offset_43_padding_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Trade Message to the wire: 56 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->trading_session_id;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_condition[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_future_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->md_entry_buyer[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->md_entry_seller[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  wire[at++] = record->trd_sub_type;
  wire[at++] = record->offset_43_padding_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Trade Message off the wire: 56 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->trading_session_id = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->trade_condition[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->md_entry_buyer[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->md_entry_seller[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  record->trd_sub_type = wire[at++];
  record->offset_43_padding_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->trading_session_id);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->trade_condition[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->md_entry_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->md_entry_buyer[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->md_entry_seller[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 40 + i] == record->trade_date[i]); }
  assert(wire[at + 42] == record->trd_sub_type);
  assert(wire[at + 43] == record->offset_43_padding_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->rpt_seq[i]); }
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->trading_session_id == written->trading_session_id);
  for (size_t i = 0; i < 2; i++) { assert(read->trade_condition[i] == written->trade_condition[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_future_price[i] == written->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_size[i] == written->md_entry_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->md_entry_buyer[i] == written->md_entry_buyer[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->md_entry_seller[i] == written->md_entry_seller[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  assert(read->trd_sub_type == written->trd_sub_type);
  assert(read->offset_43_padding_1 == written->offset_43_padding_1);
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[56];
  uint8_t again[56];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 56);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 56);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 56; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 56);
  assert(encode_trade_message(&got, again, 0) == 56);
  for (size_t i = 0; i < 56; i++) { assert(again[i] == wire[i]); }
}

/* ---- Forward Trade Message: 68 bytes ----------------------------------------- */

/* ForwardTrade_54Message */
typedef struct {
  uint8_t security_id[8];             /* bytes 0 to 7 */
  uint8_t match_event_indicator;      /* byte 8 */
  uint8_t trading_session_id;         /* byte 9 */
  uint8_t trade_condition[2];         /* bytes 10 to 11 */
  uint8_t md_future_price[8];         /* bytes 12 to 19 */
  uint8_t md_entry_size[8];           /* bytes 20 to 27 */
  uint8_t trade_id[4];                /* bytes 28 to 31 */
  uint8_t md_entry_buyer[4];          /* bytes 32 to 35 */
  uint8_t md_entry_seller[4];         /* bytes 36 to 39 */
  uint8_t trade_date[2];              /* bytes 40 to 41 */
  uint8_t md_entry_timestamp[8];      /* bytes 42 to 49 */
  uint8_t rpt_seq[4];                 /* bytes 50 to 53 */
  uint8_t seller_days[2];             /* bytes 54 to 55 */
  uint8_t md_entry_interest_rate[8];  /* bytes 56 to 63 */
  uint8_t trd_sub_type;               /* byte 64 */
  uint8_t padding_3[3];               /* bytes 65 to 67 */
} ForwardTradeMessage;

/* any Forward Trade Message at all: every byte one the checker chooses */
static void any_forward_trade_message(ForwardTradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->trading_session_id = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->trade_condition[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->md_entry_buyer[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->md_entry_seller[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->seller_days[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_interest_rate[i] = arbitrary(); }
  record->trd_sub_type = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->padding_3[i] = arbitrary(); }
}

/* Forward Trade Message to the wire: 68 bytes from at, returning where the next byte goes */
static size_t encode_forward_trade_message(const ForwardTradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->trading_session_id;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_condition[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_future_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->md_entry_buyer[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->md_entry_seller[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->seller_days[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_interest_rate[i]; }
  wire[at++] = record->trd_sub_type;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->padding_3[i]; }

  return at;
}

/* Forward Trade Message off the wire: 68 bytes from at, returning where the next byte lies */
static size_t decode_forward_trade_message(ForwardTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->trading_session_id = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->trade_condition[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->md_entry_buyer[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->md_entry_seller[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->seller_days[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_interest_rate[i] = wire[at++]; }
  record->trd_sub_type = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->padding_3[i] = wire[at++]; }

  return at;
}

/* every field of Forward Trade Message lies on the wire at its own offset */
static void lies_forward_trade_message(const ForwardTradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->trading_session_id);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->trade_condition[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->md_entry_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->md_entry_buyer[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->md_entry_seller[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 40 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 50 + i] == record->rpt_seq[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 54 + i] == record->seller_days[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->md_entry_interest_rate[i]); }
  assert(wire[at + 64] == record->trd_sub_type);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 65 + i] == record->padding_3[i]); }
}

/* what was read of Forward Trade Message is what was written, byte for byte */
static void equal_forward_trade_message(const ForwardTradeMessage *read, const ForwardTradeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->trading_session_id == written->trading_session_id);
  for (size_t i = 0; i < 2; i++) { assert(read->trade_condition[i] == written->trade_condition[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_future_price[i] == written->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_size[i] == written->md_entry_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->md_entry_buyer[i] == written->md_entry_buyer[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->md_entry_seller[i] == written->md_entry_seller[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->seller_days[i] == written->seller_days[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_interest_rate[i] == written->md_entry_interest_rate[i]); }
  assert(read->trd_sub_type == written->trd_sub_type);
  for (size_t i = 0; i < 3; i++) { assert(read->padding_3[i] == written->padding_3[i]); }
}

/* Forward Trade Message: written and read back, then read and written back */
static void check_forward_trade_message(void) {
  ForwardTradeMessage sent;
  ForwardTradeMessage got;
  uint8_t wire[68];
  uint8_t again[68];

  any_forward_trade_message(&sent);
  assert(encode_forward_trade_message(&sent, wire, 0) == 68);
  lies_forward_trade_message(&sent, wire, 0);
  assert(decode_forward_trade_message(&got, wire, 0) == 68);
  equal_forward_trade_message(&got, &sent);

  for (size_t i = 0; i < 68; i++) { wire[i] = arbitrary(); }
  assert(decode_forward_trade_message(&got, wire, 0) == 68);
  assert(encode_forward_trade_message(&got, again, 0) == 68);
  for (size_t i = 0; i < 68; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Summary Message: 64 bytes ------------------------------------- */

/* ExecutionSummary_55Message */
typedef struct {
  uint8_t security_id[8];         /* bytes 0 to 7 */
  uint8_t offset_8_padding_2[2];  /* bytes 8 to 9 */
  uint8_t aggressor_side;         /* byte 10 */
  uint8_t offset_11_padding_1;    /* byte 11 */
  uint8_t last_px[8];             /* bytes 12 to 19 */
  uint8_t fill_qty[8];            /* bytes 20 to 27 */
  uint8_t traded_hidden_qty[8];   /* bytes 28 to 35 */
  uint8_t cxl_qty[8];             /* bytes 36 to 43 */
  uint8_t aggressor_time[8];      /* bytes 44 to 51 */
  uint8_t rpt_seq[4];             /* bytes 52 to 55 */
  uint8_t md_entry_timestamp[8];  /* bytes 56 to 63 */
} ExecutionSummaryMessage;

/* any Execution Summary Message at all: every byte one the checker chooses */
static void any_execution_summary_message(ExecutionSummaryMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->offset_8_padding_2[i] = arbitrary(); }
  record->aggressor_side = arbitrary();
  record->offset_11_padding_1 = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fill_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->traded_hidden_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->cxl_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->aggressor_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
}

/* Execution Summary Message to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_execution_summary_message(const ExecutionSummaryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->offset_8_padding_2[i]; }
  wire[at++] = record->aggressor_side;
  wire[at++] = record->offset_11_padding_1;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fill_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->traded_hidden_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->cxl_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->aggressor_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }

  return at;
}

/* Execution Summary Message off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_execution_summary_message(ExecutionSummaryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->offset_8_padding_2[i] = wire[at++]; }
  record->aggressor_side = wire[at++];
  record->offset_11_padding_1 = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->last_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fill_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->traded_hidden_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->cxl_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->aggressor_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Execution Summary Message lies on the wire at its own offset */
static void lies_execution_summary_message(const ExecutionSummaryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->offset_8_padding_2[i]); }
  assert(wire[at + 10] == record->aggressor_side);
  assert(wire[at + 11] == record->offset_11_padding_1);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->last_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->fill_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->traded_hidden_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->cxl_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->aggressor_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->rpt_seq[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->md_entry_timestamp[i]); }
}

/* what was read of Execution Summary Message is what was written, byte for byte */
static void equal_execution_summary_message(const ExecutionSummaryMessage *read, const ExecutionSummaryMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->offset_8_padding_2[i] == written->offset_8_padding_2[i]); }
  assert(read->aggressor_side == written->aggressor_side);
  assert(read->offset_11_padding_1 == written->offset_11_padding_1);
  for (size_t i = 0; i < 8; i++) { assert(read->last_px[i] == written->last_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fill_qty[i] == written->fill_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->traded_hidden_qty[i] == written->traded_hidden_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->cxl_qty[i] == written->cxl_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->aggressor_time[i] == written->aggressor_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
}

/* Execution Summary Message: written and read back, then read and written back */
static void check_execution_summary_message(void) {
  ExecutionSummaryMessage sent;
  ExecutionSummaryMessage got;
  uint8_t wire[64];
  uint8_t again[64];

  any_execution_summary_message(&sent);
  assert(encode_execution_summary_message(&sent, wire, 0) == 64);
  lies_execution_summary_message(&sent, wire, 0);
  assert(decode_execution_summary_message(&got, wire, 0) == 64);
  equal_execution_summary_message(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_summary_message(&got, wire, 0) == 64);
  assert(encode_execution_summary_message(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Statistics Message: 52 bytes ---------------------------------- */

/* ExecutionStatistics_56Message */
typedef struct {
  uint8_t security_id[8];         /* bytes 0 to 7 */
  uint8_t match_event_indicator;  /* byte 8 */
  uint8_t trading_session_id;     /* byte 9 */
  uint8_t trade_date[2];          /* bytes 10 to 11 */
  uint8_t trade_volume[8];        /* bytes 12 to 19 */
  uint8_t vwap_px[8];             /* bytes 20 to 27 */
  uint8_t net_chg_prev_day[8];    /* bytes 28 to 35 */
  uint8_t number_of_trades[4];    /* bytes 36 to 39 */
  uint8_t md_entry_timestamp[8];  /* bytes 40 to 47 */
  uint8_t rpt_seq[4];             /* bytes 48 to 51 */
} ExecutionStatisticsMessage;

/* any Execution Statistics Message at all: every byte one the checker chooses */
static void any_execution_statistics_message(ExecutionStatisticsMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->trading_session_id = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->vwap_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->net_chg_prev_day[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->number_of_trades[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Execution Statistics Message to the wire: 52 bytes from at, returning where the next byte goes */
static size_t encode_execution_statistics_message(const ExecutionStatisticsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->trading_session_id;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_volume[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->vwap_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->net_chg_prev_day[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->number_of_trades[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Execution Statistics Message off the wire: 52 bytes from at, returning where the next byte lies */
static size_t decode_execution_statistics_message(ExecutionStatisticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->trading_session_id = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->vwap_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->net_chg_prev_day[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->number_of_trades[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Execution Statistics Message lies on the wire at its own offset */
static void lies_execution_statistics_message(const ExecutionStatisticsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->trading_session_id);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->trade_volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->vwap_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->net_chg_prev_day[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->number_of_trades[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 48 + i] == record->rpt_seq[i]); }
}

/* what was read of Execution Statistics Message is what was written, byte for byte */
static void equal_execution_statistics_message(const ExecutionStatisticsMessage *read, const ExecutionStatisticsMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->trading_session_id == written->trading_session_id);
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_volume[i] == written->trade_volume[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->vwap_px[i] == written->vwap_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->net_chg_prev_day[i] == written->net_chg_prev_day[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->number_of_trades[i] == written->number_of_trades[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Execution Statistics Message: written and read back, then read and written back */
static void check_execution_statistics_message(void) {
  ExecutionStatisticsMessage sent;
  ExecutionStatisticsMessage got;
  uint8_t wire[52];
  uint8_t again[52];

  any_execution_statistics_message(&sent);
  assert(encode_execution_statistics_message(&sent, wire, 0) == 52);
  lies_execution_statistics_message(&sent, wire, 0);
  assert(decode_execution_statistics_message(&got, wire, 0) == 52);
  equal_execution_statistics_message(&got, &sent);

  for (size_t i = 0; i < 52; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_statistics_message(&got, wire, 0) == 52);
  assert(encode_execution_statistics_message(&got, again, 0) == 52);
  for (size_t i = 0; i < 52; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Bust Message: 48 bytes -------------------------------------------- */

/* TradeBust_57Message */
typedef struct {
  uint8_t security_id[8];          /* bytes 0 to 7 */
  uint8_t match_event_indicator;   /* byte 8 */
  uint8_t trading_session_id;      /* byte 9 */
  uint8_t offset_10_padding_2[2];  /* bytes 10 to 11 */
  uint8_t md_future_price[8];      /* bytes 12 to 19 */
  uint8_t md_entry_size[8];        /* bytes 20 to 27 */
  uint8_t trade_id[4];             /* bytes 28 to 31 */
  uint8_t trade_date[2];           /* bytes 32 to 33 */
  uint8_t offset_34_padding_2[2];  /* bytes 34 to 35 */
  uint8_t md_entry_timestamp[8];   /* bytes 36 to 43 */
  uint8_t rpt_seq[4];              /* bytes 44 to 47 */
} TradeBustMessage;

/* any Trade Bust Message at all: every byte one the checker chooses */
static void any_trade_bust_message(TradeBustMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = arbitrary(); }
  record->match_event_indicator = arbitrary();
  record->trading_session_id = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->offset_10_padding_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->offset_34_padding_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = arbitrary(); }
}

/* Trade Bust Message to the wire: 48 bytes from at, returning where the next byte goes */
static size_t encode_trade_bust_message(const TradeBustMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->security_id[i]; }
  wire[at++] = record->match_event_indicator;
  wire[at++] = record->trading_session_id;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->offset_10_padding_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_future_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->trade_date[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->offset_34_padding_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->md_entry_timestamp[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rpt_seq[i]; }

  return at;
}

/* Trade Bust Message off the wire: 48 bytes from at, returning where the next byte lies */
static size_t decode_trade_bust_message(TradeBustMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->security_id[i] = wire[at++]; }
  record->match_event_indicator = wire[at++];
  record->trading_session_id = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->offset_10_padding_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_future_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->trade_date[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->offset_34_padding_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->md_entry_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rpt_seq[i] = wire[at++]; }

  return at;
}

/* every field of Trade Bust Message lies on the wire at its own offset */
static void lies_trade_bust_message(const TradeBustMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->security_id[i]); }
  assert(wire[at + 8] == record->match_event_indicator);
  assert(wire[at + 9] == record->trading_session_id);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->offset_10_padding_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->md_entry_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->trade_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 34 + i] == record->offset_34_padding_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->rpt_seq[i]); }
}

/* what was read of Trade Bust Message is what was written, byte for byte */
static void equal_trade_bust_message(const TradeBustMessage *read, const TradeBustMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->security_id[i] == written->security_id[i]); }
  assert(read->match_event_indicator == written->match_event_indicator);
  assert(read->trading_session_id == written->trading_session_id);
  for (size_t i = 0; i < 2; i++) { assert(read->offset_10_padding_2[i] == written->offset_10_padding_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_future_price[i] == written->md_future_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_size[i] == written->md_entry_size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->trade_date[i] == written->trade_date[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->offset_34_padding_2[i] == written->offset_34_padding_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->md_entry_timestamp[i] == written->md_entry_timestamp[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rpt_seq[i] == written->rpt_seq[i]); }
}

/* Trade Bust Message: written and read back, then read and written back */
static void check_trade_bust_message(void) {
  TradeBustMessage sent;
  TradeBustMessage got;
  uint8_t wire[48];
  uint8_t again[48];

  any_trade_bust_message(&sent);
  assert(encode_trade_bust_message(&sent, wire, 0) == 48);
  lies_trade_bust_message(&sent, wire, 0);
  assert(decode_trade_bust_message(&got, wire, 0) == 48);
  equal_trade_bust_message(&got, &sent);

  for (size_t i = 0; i < 48; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_bust_message(&got, wire, 0) == 48);
  assert(encode_trade_bust_message(&got, again, 0) == 48);
  for (size_t i = 0; i < 48; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_framing_header();
  check_message_header();
  check_sequence_message();
  check_empty_book_message();
  check_channel_reset_message();
  check_security_status_message();
  check_security_group_phase_message();
  check_maturity_month_year();
  check_contract_settl_month();
  check_group_size_encoding();
  check_opening_price_message();
  check_theoretical_opening_price_message();
  check_closing_price_message();
  check_auction_imbalance_message();
  check_deprecated_price_band_message();
  check_quantity_band_message();
  check_price_band_message();
  check_high_price_message();
  check_low_price_message();
  check_last_trade_price_message();
  check_settlement_price_message();
  check_open_interest_message();
  check_snapshot_full_refresh_header_message();
  check_order_mbo_message();
  check_delete_order_mbo_message();
  check_mass_delete_orders_mbo_message();
  check_trade_message();
  check_forward_trade_message();
  check_execution_summary_message();
  check_execution_statistics_message();
  check_trade_bust_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
