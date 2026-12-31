// euronext/optiq/orderentrygateway/Euronext_Optiq_OrderEntryGateway_v1_3.c
/*
 * Euronext Order Entry Gateway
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

/* ---- Frame Header: 2 bytes --------------------------------------------------- */

/* Optiq length prefix, read before the message it frames */
typedef struct {
  uint8_t frame[2];  /* bytes 0 to 1 */
} FrameHeader;

/* any Frame Header at all: every byte one the checker chooses */
static void any_frame_header(FrameHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->frame[i] = arbitrary(); }
}

/* Frame Header to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_frame_header(const FrameHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->frame[i]; }

  return at;
}

/* Frame Header off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_frame_header(FrameHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->frame[i] = wire[at++]; }

  return at;
}

/* every field of Frame Header lies on the wire at its own offset */
static void lies_frame_header(const FrameHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->frame[i]); }
}

/* what was read of Frame Header is what was written, byte for byte */
static void equal_frame_header(const FrameHeader *read, const FrameHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->frame[i] == written->frame[i]); }
}

/* Frame Header: written and read back, then read and written back */
static void check_frame_header(void) {
  FrameHeader sent;
  FrameHeader got;
  uint8_t wire[2];
  uint8_t again[2];

  any_frame_header(&sent);
  assert(encode_frame_header(&sent, wire, 0) == 2);
  lies_frame_header(&sent, wire, 0);
  assert(decode_frame_header(&got, wire, 0) == 2);
  equal_frame_header(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_frame_header(&got, wire, 0) == 2);
  assert(encode_frame_header(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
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

/* ---- Group Size Encoding: 2 bytes -------------------------------------------- */

/* groupSizeEncoding */
typedef struct {
  uint8_t block_length_short;  /* byte 0 */
  uint8_t num_in_group;        /* byte 1 */
} GroupSizeEncoding;

/* any Group Size Encoding at all: every byte one the checker chooses */
static void any_group_size_encoding(GroupSizeEncoding *record) {
  record->block_length_short = arbitrary();
  record->num_in_group = arbitrary();
}

/* Group Size Encoding to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_group_size_encoding(const GroupSizeEncoding *record, uint8_t *wire, size_t at) {
  wire[at++] = record->block_length_short;
  wire[at++] = record->num_in_group;

  return at;
}

/* Group Size Encoding off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_group_size_encoding(GroupSizeEncoding *record, const uint8_t *wire, size_t at) {
  record->block_length_short = wire[at++];
  record->num_in_group = wire[at++];

  return at;
}

/* every field of Group Size Encoding lies on the wire at its own offset */
static void lies_group_size_encoding(const GroupSizeEncoding *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->block_length_short);
  assert(wire[at + 1] == record->num_in_group);
}

/* what was read of Group Size Encoding is what was written, byte for byte */
static void equal_group_size_encoding(const GroupSizeEncoding *read, const GroupSizeEncoding *written) {
  assert(read->block_length_short == written->block_length_short);
  assert(read->num_in_group == written->num_in_group);
}

/* Group Size Encoding: written and read back, then read and written back */
static void check_group_size_encoding(void) {
  GroupSizeEncoding sent;
  GroupSizeEncoding got;
  uint8_t wire[2];
  uint8_t again[2];

  any_group_size_encoding(&sent);
  assert(encode_group_size_encoding(&sent, wire, 0) == 2);
  lies_group_size_encoding(&sent, wire, 0);
  assert(decode_group_size_encoding(&got, wire, 0) == 2);
  equal_group_size_encoding(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_group_size_encoding(&got, wire, 0) == 2);
  assert(encode_group_size_encoding(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ack Message: 125 bytes -------------------------------------------------- */

/* AckMessage */
typedef struct {
  uint8_t msg_seq_num[4];                 /* bytes 0 to 3 */
  uint8_t firm_id[8];                     /* bytes 4 to 11 */
  uint8_t sending_time_optional[8];       /* bytes 12 to 19 */
  uint8_t oeg_in_from_member[8];          /* bytes 20 to 27 */
  uint8_t oeg_out_time_to_me[8];          /* bytes 28 to 35 */
  uint8_t book_in[8];                     /* bytes 36 to 43 */
  uint8_t book_out_time_optional[8];      /* bytes 44 to 51 */
  uint8_t oeg_in_from_me_optional[8];     /* bytes 52 to 59 */
  uint8_t oeg_out_to_member_optional[8];  /* bytes 60 to 67 */
  uint8_t client_order_id_optional[8];    /* bytes 68 to 75 */
  uint8_t orig_client_order_id[8];        /* bytes 76 to 83 */
  uint8_t symbol_index[4];                /* bytes 84 to 87 */
  uint8_t emm;                            /* byte 88 */
  uint8_t side_optional;                  /* byte 89 */
  uint8_t ack_type;                       /* byte 90 */
  uint8_t ack_phase;                      /* byte 91 */
  uint8_t order_id_optional[8];           /* bytes 92 to 99 */
  uint8_t order_priority[8];              /* bytes 100 to 107 */
  uint8_t order_px[8];                    /* bytes 108 to 115 */
  uint8_t order_qty_optional[8];          /* bytes 116 to 123 */
  uint8_t ack_qualifiers;                 /* byte 124 */
} AckMessage;

/* any Ack Message at all: every byte one the checker chooses */
static void any_ack_message(AckMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_member[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_time_to_me[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->book_in[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->book_out_time_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_me_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  record->side_optional = arbitrary();
  record->ack_type = arbitrary();
  record->ack_phase = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_priority[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_qty_optional[i] = arbitrary(); }
  record->ack_qualifiers = arbitrary();
}

/* Ack Message to the wire: 125 bytes from at, returning where the next byte goes */
static size_t encode_ack_message(const AckMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_in_from_member[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_out_time_to_me[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->book_in[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->book_out_time_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_in_from_me_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_out_to_member_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  wire[at++] = record->side_optional;
  wire[at++] = record->ack_type;
  wire[at++] = record->ack_phase;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_priority[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_qty_optional[i]; }
  wire[at++] = record->ack_qualifiers;

  return at;
}

/* Ack Message off the wire: 125 bytes from at, returning where the next byte lies */
static size_t decode_ack_message(AckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_member[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_time_to_me[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->book_in[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->book_out_time_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_me_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  record->side_optional = wire[at++];
  record->ack_type = wire[at++];
  record->ack_phase = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_priority[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_qty_optional[i] = wire[at++]; }
  record->ack_qualifiers = wire[at++];

  return at;
}

/* every field of Ack Message lies on the wire at its own offset */
static void lies_ack_message(const AckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->oeg_in_from_member[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->oeg_out_time_to_me[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->book_in[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->book_out_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->oeg_in_from_me_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 68 + i] == record->client_order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 76 + i] == record->orig_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 84 + i] == record->symbol_index[i]); }
  assert(wire[at + 88] == record->emm);
  assert(wire[at + 89] == record->side_optional);
  assert(wire[at + 90] == record->ack_type);
  assert(wire[at + 91] == record->ack_phase);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 92 + i] == record->order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 100 + i] == record->order_priority[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 108 + i] == record->order_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 116 + i] == record->order_qty_optional[i]); }
  assert(wire[at + 124] == record->ack_qualifiers);
}

/* what was read of Ack Message is what was written, byte for byte */
static void equal_ack_message(const AckMessage *read, const AckMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_optional[i] == written->sending_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_in_from_member[i] == written->oeg_in_from_member[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_out_time_to_me[i] == written->oeg_out_time_to_me[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->book_in[i] == written->book_in[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->book_out_time_optional[i] == written->book_out_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_in_from_me_optional[i] == written->oeg_in_from_me_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_out_to_member_optional[i] == written->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id_optional[i] == written->client_order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_client_order_id[i] == written->orig_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  assert(read->side_optional == written->side_optional);
  assert(read->ack_type == written->ack_type);
  assert(read->ack_phase == written->ack_phase);
  for (size_t i = 0; i < 8; i++) { assert(read->order_id_optional[i] == written->order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_priority[i] == written->order_priority[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_px[i] == written->order_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_qty_optional[i] == written->order_qty_optional[i]); }
  assert(read->ack_qualifiers == written->ack_qualifiers);
}

/* Ack Message: written and read back, then read and written back */
static void check_ack_message(void) {
  AckMessage sent;
  AckMessage got;
  uint8_t wire[125];
  uint8_t again[125];

  any_ack_message(&sent);
  assert(encode_ack_message(&sent, wire, 0) == 125);
  lies_ack_message(&sent, wire, 0);
  assert(decode_ack_message(&got, wire, 0) == 125);
  equal_ack_message(&got, &sent);

  for (size_t i = 0; i < 125; i++) { wire[i] = arbitrary(); }
  assert(decode_ack_message(&got, wire, 0) == 125);
  assert(encode_ack_message(&got, again, 0) == 125);
  for (size_t i = 0; i < 125; i++) { assert(again[i] == wire[i]); }
}

/* ---- Kill Message: 99 bytes -------------------------------------------------- */

/* KillMessage */
typedef struct {
  uint8_t msg_seq_num[4];                 /* bytes 0 to 3 */
  uint8_t firm_id[8];                     /* bytes 4 to 11 */
  uint8_t sending_time_optional[8];       /* bytes 12 to 19 */
  uint8_t oeg_in_from_member[8];          /* bytes 20 to 27 */
  uint8_t oeg_out_time_to_me[8];          /* bytes 28 to 35 */
  uint8_t book_in[8];                     /* bytes 36 to 43 */
  uint8_t book_out_time_optional[8];      /* bytes 44 to 51 */
  uint8_t oeg_in_from_me_optional[8];     /* bytes 52 to 59 */
  uint8_t oeg_out_to_member_optional[8];  /* bytes 60 to 67 */
  uint8_t client_order_id_optional[8];    /* bytes 68 to 75 */
  uint8_t orig_client_order_id[8];        /* bytes 76 to 83 */
  uint8_t order_id[8];                    /* bytes 84 to 91 */
  uint8_t symbol_index[4];                /* bytes 92 to 95 */
  uint8_t emm;                            /* byte 96 */
  uint8_t kill_reason[2];                 /* bytes 97 to 98 */
} KillMessage;

/* any Kill Message at all: every byte one the checker chooses */
static void any_kill_message(KillMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_member[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_time_to_me[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->book_in[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->book_out_time_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_me_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->kill_reason[i] = arbitrary(); }
}

/* Kill Message to the wire: 99 bytes from at, returning where the next byte goes */
static size_t encode_kill_message(const KillMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_in_from_member[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_out_time_to_me[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->book_in[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->book_out_time_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_in_from_me_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_out_to_member_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_client_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->kill_reason[i]; }

  return at;
}

/* Kill Message off the wire: 99 bytes from at, returning where the next byte lies */
static size_t decode_kill_message(KillMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_member[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_time_to_me[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->book_in[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->book_out_time_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_me_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->kill_reason[i] = wire[at++]; }

  return at;
}

/* every field of Kill Message lies on the wire at its own offset */
static void lies_kill_message(const KillMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->oeg_in_from_member[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->oeg_out_time_to_me[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->book_in[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->book_out_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->oeg_in_from_me_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 68 + i] == record->client_order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 76 + i] == record->orig_client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 84 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 92 + i] == record->symbol_index[i]); }
  assert(wire[at + 96] == record->emm);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 97 + i] == record->kill_reason[i]); }
}

/* what was read of Kill Message is what was written, byte for byte */
static void equal_kill_message(const KillMessage *read, const KillMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_optional[i] == written->sending_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_in_from_member[i] == written->oeg_in_from_member[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_out_time_to_me[i] == written->oeg_out_time_to_me[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->book_in[i] == written->book_in[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->book_out_time_optional[i] == written->book_out_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_in_from_me_optional[i] == written->oeg_in_from_me_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_out_to_member_optional[i] == written->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id_optional[i] == written->client_order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_client_order_id[i] == written->orig_client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  for (size_t i = 0; i < 2; i++) { assert(read->kill_reason[i] == written->kill_reason[i]); }
}

/* Kill Message: written and read back, then read and written back */
static void check_kill_message(void) {
  KillMessage sent;
  KillMessage got;
  uint8_t wire[99];
  uint8_t again[99];

  any_kill_message(&sent);
  assert(encode_kill_message(&sent, wire, 0) == 99);
  lies_kill_message(&sent, wire, 0);
  assert(decode_kill_message(&got, wire, 0) == 99);
  equal_kill_message(&got, &sent);

  for (size_t i = 0; i < 99; i++) { wire[i] = arbitrary(); }
  assert(decode_kill_message(&got, wire, 0) == 99);
  assert(encode_kill_message(&got, again, 0) == 99);
  for (size_t i = 0; i < 99; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Request Message: 62 bytes ----------------------------------------- */

/* QuoteRequestMessage */
typedef struct {
  uint8_t cl_msg_seq_num[4];                    /* bytes 0 to 3 */
  uint8_t firm_id[8];                           /* bytes 4 to 11 */
  uint8_t sending_time[8];                      /* bytes 12 to 19 */
  uint8_t execution_within_firm_short_code[4];  /* bytes 20 to 23 */
  uint8_t client_identification_shortcode[4];   /* bytes 24 to 27 */
  uint8_t client_order_id[8];                   /* bytes 28 to 35 */
  uint8_t order_qty[8];                         /* bytes 36 to 43 */
  uint8_t symbol_index[4];                      /* bytes 44 to 47 */
  uint8_t emm;                                  /* byte 48 */
  uint8_t side_optional;                        /* byte 49 */
  uint8_t firm_id_publication;                  /* byte 50 */
  uint8_t end_client[11];                       /* bytes 51 to 61 */
} QuoteRequestMessage;

/* any Quote Request Message at all: every byte one the checker chooses */
static void any_quote_request_message(QuoteRequestMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  record->side_optional = arbitrary();
  record->firm_id_publication = arbitrary();
  for (size_t i = 0; i < 11; i++) { record->end_client[i] = arbitrary(); }
}

/* Quote Request Message to the wire: 62 bytes from at, returning where the next byte goes */
static size_t encode_quote_request_message(const QuoteRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_within_firm_short_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_identification_shortcode[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  wire[at++] = record->side_optional;
  wire[at++] = record->firm_id_publication;
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->end_client[i]; }

  return at;
}

/* Quote Request Message off the wire: 62 bytes from at, returning where the next byte lies */
static size_t decode_quote_request_message(QuoteRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  record->side_optional = wire[at++];
  record->firm_id_publication = wire[at++];
  for (size_t i = 0; i < 11; i++) { record->end_client[i] = wire[at++]; }

  return at;
}

/* every field of Quote Request Message lies on the wire at its own offset */
static void lies_quote_request_message(const QuoteRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->symbol_index[i]); }
  assert(wire[at + 48] == record->emm);
  assert(wire[at + 49] == record->side_optional);
  assert(wire[at + 50] == record->firm_id_publication);
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 51 + i] == record->end_client[i]); }
}

/* what was read of Quote Request Message is what was written, byte for byte */
static void equal_quote_request_message(const QuoteRequestMessage *read, const QuoteRequestMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->cl_msg_seq_num[i] == written->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->execution_within_firm_short_code[i] == written->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->client_identification_shortcode[i] == written->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  assert(read->side_optional == written->side_optional);
  assert(read->firm_id_publication == written->firm_id_publication);
  for (size_t i = 0; i < 11; i++) { assert(read->end_client[i] == written->end_client[i]); }
}

/* Quote Request Message: written and read back, then read and written back */
static void check_quote_request_message(void) {
  QuoteRequestMessage sent;
  QuoteRequestMessage got;
  uint8_t wire[62];
  uint8_t again[62];

  any_quote_request_message(&sent);
  assert(encode_quote_request_message(&sent, wire, 0) == 62);
  lies_quote_request_message(&sent, wire, 0);
  assert(decode_quote_request_message(&got, wire, 0) == 62);
  equal_quote_request_message(&got, &sent);

  for (size_t i = 0; i < 62; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_request_message(&got, wire, 0) == 62);
  assert(encode_quote_request_message(&got, again, 0) == 62);
  for (size_t i = 0; i < 62; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cancel Request Message: 59 bytes ---------------------------------------- */

/* CancelRequestMessage */
typedef struct {
  uint8_t cl_msg_seq_num[4];                    /* bytes 0 to 3 */
  uint8_t firm_id[8];                           /* bytes 4 to 11 */
  uint8_t sending_time[8];                      /* bytes 12 to 19 */
  uint8_t execution_within_firm_short_code[4];  /* bytes 20 to 23 */
  uint8_t client_identification_shortcode[4];   /* bytes 24 to 27 */
  uint8_t client_order_id[8];                   /* bytes 28 to 35 */
  uint8_t order_id_optional[8];                 /* bytes 36 to 43 */
  uint8_t orig_client_order_id[8];              /* bytes 44 to 51 */
  uint8_t symbol_index[4];                      /* bytes 52 to 55 */
  uint8_t emm;                                  /* byte 56 */
  uint8_t side;                                 /* byte 57 */
  uint8_t order_type;                           /* byte 58 */
} CancelRequestMessage;

/* any Cancel Request Message at all: every byte one the checker chooses */
static void any_cancel_request_message(CancelRequestMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  record->side = arbitrary();
  record->order_type = arbitrary();
}

/* Cancel Request Message to the wire: 59 bytes from at, returning where the next byte goes */
static size_t encode_cancel_request_message(const CancelRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_within_firm_short_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_identification_shortcode[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  wire[at++] = record->side;
  wire[at++] = record->order_type;

  return at;
}

/* Cancel Request Message off the wire: 59 bytes from at, returning where the next byte lies */
static size_t decode_cancel_request_message(CancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  record->side = wire[at++];
  record->order_type = wire[at++];

  return at;
}

/* every field of Cancel Request Message lies on the wire at its own offset */
static void lies_cancel_request_message(const CancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->orig_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->symbol_index[i]); }
  assert(wire[at + 56] == record->emm);
  assert(wire[at + 57] == record->side);
  assert(wire[at + 58] == record->order_type);
}

/* what was read of Cancel Request Message is what was written, byte for byte */
static void equal_cancel_request_message(const CancelRequestMessage *read, const CancelRequestMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->cl_msg_seq_num[i] == written->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->execution_within_firm_short_code[i] == written->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->client_identification_shortcode[i] == written->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id_optional[i] == written->order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_client_order_id[i] == written->orig_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  assert(read->side == written->side);
  assert(read->order_type == written->order_type);
}

/* Cancel Request Message: written and read back, then read and written back */
static void check_cancel_request_message(void) {
  CancelRequestMessage sent;
  CancelRequestMessage got;
  uint8_t wire[59];
  uint8_t again[59];

  any_cancel_request_message(&sent);
  assert(encode_cancel_request_message(&sent, wire, 0) == 59);
  lies_cancel_request_message(&sent, wire, 0);
  assert(decode_cancel_request_message(&got, wire, 0) == 59);
  equal_cancel_request_message(&got, &sent);

  for (size_t i = 0; i < 59; i++) { wire[i] = arbitrary(); }
  assert(decode_cancel_request_message(&got, wire, 0) == 59);
  assert(encode_cancel_request_message(&got, again, 0) == 59);
  for (size_t i = 0; i < 59; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mass Cancel Message: 64 bytes ------------------------------------------- */

/* MassCancelMessage */
typedef struct {
  uint8_t cl_msg_seq_num[4];                    /* bytes 0 to 3 */
  uint8_t firm_id[8];                           /* bytes 4 to 11 */
  uint8_t sending_time[8];                      /* bytes 12 to 19 */
  uint8_t execution_within_firm_short_code[4];  /* bytes 20 to 23 */
  uint8_t client_identification_shortcode[4];   /* bytes 24 to 27 */
  uint8_t client_order_id[8];                   /* bytes 28 to 35 */
  uint8_t symbol_index_optional[4];             /* bytes 36 to 39 */
  uint8_t emm_optional;                         /* byte 40 */
  uint8_t instrument_group_code[2];             /* bytes 41 to 42 */
  uint8_t side_optional;                        /* byte 43 */
  uint8_t logical_access_id_optional[4];        /* bytes 44 to 47 */
  uint8_t oe_partition_id_optional[2];          /* bytes 48 to 49 */
  uint8_t contract_id[4];                       /* bytes 50 to 53 */
  uint8_t maturity[8];                          /* bytes 54 to 61 */
  uint8_t account_type_optional;                /* byte 62 */
  uint8_t option_type;                          /* byte 63 */
} MassCancelMessage;

/* any Mass Cancel Message at all: every byte one the checker chooses */
static void any_mass_cancel_message(MassCancelMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index_optional[i] = arbitrary(); }
  record->emm_optional = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->instrument_group_code[i] = arbitrary(); }
  record->side_optional = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->logical_access_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->oe_partition_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->contract_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity[i] = arbitrary(); }
  record->account_type_optional = arbitrary();
  record->option_type = arbitrary();
}

/* Mass Cancel Message to the wire: 64 bytes from at, returning where the next byte goes */
static size_t encode_mass_cancel_message(const MassCancelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_within_firm_short_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_identification_shortcode[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index_optional[i]; }
  wire[at++] = record->emm_optional;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->instrument_group_code[i]; }
  wire[at++] = record->side_optional;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->logical_access_id_optional[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->oe_partition_id_optional[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->contract_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity[i]; }
  wire[at++] = record->account_type_optional;
  wire[at++] = record->option_type;

  return at;
}

/* Mass Cancel Message off the wire: 64 bytes from at, returning where the next byte lies */
static size_t decode_mass_cancel_message(MassCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index_optional[i] = wire[at++]; }
  record->emm_optional = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->instrument_group_code[i] = wire[at++]; }
  record->side_optional = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->logical_access_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->oe_partition_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->contract_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity[i] = wire[at++]; }
  record->account_type_optional = wire[at++];
  record->option_type = wire[at++];

  return at;
}

/* every field of Mass Cancel Message lies on the wire at its own offset */
static void lies_mass_cancel_message(const MassCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->symbol_index_optional[i]); }
  assert(wire[at + 40] == record->emm_optional);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 41 + i] == record->instrument_group_code[i]); }
  assert(wire[at + 43] == record->side_optional);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->logical_access_id_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 48 + i] == record->oe_partition_id_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 50 + i] == record->contract_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 54 + i] == record->maturity[i]); }
  assert(wire[at + 62] == record->account_type_optional);
  assert(wire[at + 63] == record->option_type);
}

/* what was read of Mass Cancel Message is what was written, byte for byte */
static void equal_mass_cancel_message(const MassCancelMessage *read, const MassCancelMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->cl_msg_seq_num[i] == written->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->execution_within_firm_short_code[i] == written->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->client_identification_shortcode[i] == written->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index_optional[i] == written->symbol_index_optional[i]); }
  assert(read->emm_optional == written->emm_optional);
  for (size_t i = 0; i < 2; i++) { assert(read->instrument_group_code[i] == written->instrument_group_code[i]); }
  assert(read->side_optional == written->side_optional);
  for (size_t i = 0; i < 4; i++) { assert(read->logical_access_id_optional[i] == written->logical_access_id_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->oe_partition_id_optional[i] == written->oe_partition_id_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->contract_id[i] == written->contract_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity[i] == written->maturity[i]); }
  assert(read->account_type_optional == written->account_type_optional);
  assert(read->option_type == written->option_type);
}

/* Mass Cancel Message: written and read back, then read and written back */
static void check_mass_cancel_message(void) {
  MassCancelMessage sent;
  MassCancelMessage got;
  uint8_t wire[64];
  uint8_t again[64];

  any_mass_cancel_message(&sent);
  assert(encode_mass_cancel_message(&sent, wire, 0) == 64);
  lies_mass_cancel_message(&sent, wire, 0);
  assert(decode_mass_cancel_message(&got, wire, 0) == 64);
  equal_mass_cancel_message(&got, &sent);

  for (size_t i = 0; i < 64; i++) { wire[i] = arbitrary(); }
  assert(decode_mass_cancel_message(&got, wire, 0) == 64);
  assert(encode_mass_cancel_message(&got, again, 0) == 64);
  for (size_t i = 0; i < 64; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mass Cancel Ack Message: 108 bytes -------------------------------------- */

/* MassCancelAckMessage */
typedef struct {
  uint8_t msg_seq_num[4];                 /* bytes 0 to 3 */
  uint8_t firm_id[8];                     /* bytes 4 to 11 */
  uint8_t sending_time_optional[8];       /* bytes 12 to 19 */
  uint8_t oeg_in_from_member[8];          /* bytes 20 to 27 */
  uint8_t oeg_out_time_to_me[8];          /* bytes 28 to 35 */
  uint8_t book_in[8];                     /* bytes 36 to 43 */
  uint8_t book_out_time[8];               /* bytes 44 to 51 */
  uint8_t oeg_in_from_me[8];              /* bytes 52 to 59 */
  uint8_t oeg_out_to_member[8];           /* bytes 60 to 67 */
  uint8_t client_order_id[8];             /* bytes 68 to 75 */
  uint8_t total_affected_orders[4];       /* bytes 76 to 79 */
  uint8_t symbol_index_optional[4];       /* bytes 80 to 83 */
  uint8_t emm_optional;                   /* byte 84 */
  uint8_t instrument_group_code[2];       /* bytes 85 to 86 */
  uint8_t side_optional;                  /* byte 87 */
  uint8_t logical_access_id_optional[4];  /* bytes 88 to 91 */
  uint8_t oe_partition_id_optional[2];    /* bytes 92 to 93 */
  uint8_t contract_id[4];                 /* bytes 94 to 97 */
  uint8_t maturity[8];                    /* bytes 98 to 105 */
  uint8_t account_type_optional;          /* byte 106 */
  uint8_t option_type;                    /* byte 107 */
} MassCancelAckMessage;

/* any Mass Cancel Ack Message at all: every byte one the checker chooses */
static void any_mass_cancel_ack_message(MassCancelAckMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_member[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_time_to_me[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->book_in[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->book_out_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_me[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_affected_orders[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index_optional[i] = arbitrary(); }
  record->emm_optional = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->instrument_group_code[i] = arbitrary(); }
  record->side_optional = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->logical_access_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->oe_partition_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->contract_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->maturity[i] = arbitrary(); }
  record->account_type_optional = arbitrary();
  record->option_type = arbitrary();
}

/* Mass Cancel Ack Message to the wire: 108 bytes from at, returning where the next byte goes */
static size_t encode_mass_cancel_ack_message(const MassCancelAckMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_in_from_member[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_out_time_to_me[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->book_in[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->book_out_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_in_from_me[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_out_to_member[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_affected_orders[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index_optional[i]; }
  wire[at++] = record->emm_optional;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->instrument_group_code[i]; }
  wire[at++] = record->side_optional;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->logical_access_id_optional[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->oe_partition_id_optional[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->contract_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->maturity[i]; }
  wire[at++] = record->account_type_optional;
  wire[at++] = record->option_type;

  return at;
}

/* Mass Cancel Ack Message off the wire: 108 bytes from at, returning where the next byte lies */
static size_t decode_mass_cancel_ack_message(MassCancelAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_member[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_time_to_me[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->book_in[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->book_out_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_me[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_affected_orders[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index_optional[i] = wire[at++]; }
  record->emm_optional = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->instrument_group_code[i] = wire[at++]; }
  record->side_optional = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->logical_access_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->oe_partition_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->contract_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->maturity[i] = wire[at++]; }
  record->account_type_optional = wire[at++];
  record->option_type = wire[at++];

  return at;
}

/* every field of Mass Cancel Ack Message lies on the wire at its own offset */
static void lies_mass_cancel_ack_message(const MassCancelAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->oeg_in_from_member[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->oeg_out_time_to_me[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->book_in[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->book_out_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->oeg_in_from_me[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->oeg_out_to_member[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 68 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 76 + i] == record->total_affected_orders[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 80 + i] == record->symbol_index_optional[i]); }
  assert(wire[at + 84] == record->emm_optional);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 85 + i] == record->instrument_group_code[i]); }
  assert(wire[at + 87] == record->side_optional);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 88 + i] == record->logical_access_id_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 92 + i] == record->oe_partition_id_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 94 + i] == record->contract_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 98 + i] == record->maturity[i]); }
  assert(wire[at + 106] == record->account_type_optional);
  assert(wire[at + 107] == record->option_type);
}

/* what was read of Mass Cancel Ack Message is what was written, byte for byte */
static void equal_mass_cancel_ack_message(const MassCancelAckMessage *read, const MassCancelAckMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time_optional[i] == written->sending_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_in_from_member[i] == written->oeg_in_from_member[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_out_time_to_me[i] == written->oeg_out_time_to_me[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->book_in[i] == written->book_in[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->book_out_time[i] == written->book_out_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_in_from_me[i] == written->oeg_in_from_me[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_out_to_member[i] == written->oeg_out_to_member[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_affected_orders[i] == written->total_affected_orders[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index_optional[i] == written->symbol_index_optional[i]); }
  assert(read->emm_optional == written->emm_optional);
  for (size_t i = 0; i < 2; i++) { assert(read->instrument_group_code[i] == written->instrument_group_code[i]); }
  assert(read->side_optional == written->side_optional);
  for (size_t i = 0; i < 4; i++) { assert(read->logical_access_id_optional[i] == written->logical_access_id_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->oe_partition_id_optional[i] == written->oe_partition_id_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->contract_id[i] == written->contract_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->maturity[i] == written->maturity[i]); }
  assert(read->account_type_optional == written->account_type_optional);
  assert(read->option_type == written->option_type);
}

/* Mass Cancel Ack Message: written and read back, then read and written back */
static void check_mass_cancel_ack_message(void) {
  MassCancelAckMessage sent;
  MassCancelAckMessage got;
  uint8_t wire[108];
  uint8_t again[108];

  any_mass_cancel_ack_message(&sent);
  assert(encode_mass_cancel_ack_message(&sent, wire, 0) == 108);
  lies_mass_cancel_ack_message(&sent, wire, 0);
  assert(decode_mass_cancel_ack_message(&got, wire, 0) == 108);
  equal_mass_cancel_ack_message(&got, &sent);

  for (size_t i = 0; i < 108; i++) { wire[i] = arbitrary(); }
  assert(decode_mass_cancel_ack_message(&got, wire, 0) == 108);
  assert(encode_mass_cancel_ack_message(&got, again, 0) == 108);
  for (size_t i = 0; i < 108; i++) { assert(again[i] == wire[i]); }
}

/* ---- Open Order Request Message: 57 bytes ------------------------------------ */

/* OpenOrderRequestMessage */
typedef struct {
  uint8_t cl_msg_seq_num[4];                    /* bytes 0 to 3 */
  uint8_t firm_id[8];                           /* bytes 4 to 11 */
  uint8_t sending_time[8];                      /* bytes 12 to 19 */
  uint8_t execution_within_firm_short_code[4];  /* bytes 20 to 23 */
  uint8_t client_identification_shortcode[4];   /* bytes 24 to 27 */
  uint8_t client_order_id[8];                   /* bytes 28 to 35 */
  uint8_t order_id_optional[8];                 /* bytes 36 to 43 */
  uint8_t orig_client_order_id[8];              /* bytes 44 to 51 */
  uint8_t symbol_index[4];                      /* bytes 52 to 55 */
  uint8_t emm;                                  /* byte 56 */
} OpenOrderRequestMessage;

/* any Open Order Request Message at all: every byte one the checker chooses */
static void any_open_order_request_message(OpenOrderRequestMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
}

/* Open Order Request Message to the wire: 57 bytes from at, returning where the next byte goes */
static size_t encode_open_order_request_message(const OpenOrderRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_within_firm_short_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_identification_shortcode[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;

  return at;
}

/* Open Order Request Message off the wire: 57 bytes from at, returning where the next byte lies */
static size_t decode_open_order_request_message(OpenOrderRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];

  return at;
}

/* every field of Open Order Request Message lies on the wire at its own offset */
static void lies_open_order_request_message(const OpenOrderRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->orig_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->symbol_index[i]); }
  assert(wire[at + 56] == record->emm);
}

/* what was read of Open Order Request Message is what was written, byte for byte */
static void equal_open_order_request_message(const OpenOrderRequestMessage *read, const OpenOrderRequestMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->cl_msg_seq_num[i] == written->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->execution_within_firm_short_code[i] == written->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->client_identification_shortcode[i] == written->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id_optional[i] == written->order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_client_order_id[i] == written->orig_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
}

/* Open Order Request Message: written and read back, then read and written back */
static void check_open_order_request_message(void) {
  OpenOrderRequestMessage sent;
  OpenOrderRequestMessage got;
  uint8_t wire[57];
  uint8_t again[57];

  any_open_order_request_message(&sent);
  assert(encode_open_order_request_message(&sent, wire, 0) == 57);
  lies_open_order_request_message(&sent, wire, 0);
  assert(decode_open_order_request_message(&got, wire, 0) == 57);
  equal_open_order_request_message(&got, &sent);

  for (size_t i = 0; i < 57; i++) { wire[i] = arbitrary(); }
  assert(decode_open_order_request_message(&got, wire, 0) == 57);
  assert(encode_open_order_request_message(&got, again, 0) == 57);
  for (size_t i = 0; i < 57; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ownership Request Ack Message: 42 bytes --------------------------------- */

/* OwnershipRequestAckMessage */
typedef struct {
  uint8_t msg_seq_num[4];                 /* bytes 0 to 3 */
  uint8_t firm_id[8];                     /* bytes 4 to 11 */
  uint8_t client_order_id[8];             /* bytes 12 to 19 */
  uint8_t order_id_optional[8];           /* bytes 20 to 27 */
  uint8_t symbol_index[4];                /* bytes 28 to 31 */
  uint8_t logical_access_id_optional[4];  /* bytes 32 to 35 */
  uint8_t oe_partition_id_optional[2];    /* bytes 36 to 37 */
  uint8_t total_affected_orders[4];       /* bytes 38 to 41 */
} OwnershipRequestAckMessage;

/* any Ownership Request Ack Message at all: every byte one the checker chooses */
static void any_ownership_request_ack_message(OwnershipRequestAckMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->logical_access_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->oe_partition_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_affected_orders[i] = arbitrary(); }
}

/* Ownership Request Ack Message to the wire: 42 bytes from at, returning where the next byte goes */
static size_t encode_ownership_request_ack_message(const OwnershipRequestAckMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id_optional[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->logical_access_id_optional[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->oe_partition_id_optional[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_affected_orders[i]; }

  return at;
}

/* Ownership Request Ack Message off the wire: 42 bytes from at, returning where the next byte lies */
static size_t decode_ownership_request_ack_message(OwnershipRequestAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->logical_access_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->oe_partition_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_affected_orders[i] = wire[at++]; }

  return at;
}

/* every field of Ownership Request Ack Message lies on the wire at its own offset */
static void lies_ownership_request_ack_message(const OwnershipRequestAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->order_id_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->symbol_index[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->logical_access_id_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 36 + i] == record->oe_partition_id_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 38 + i] == record->total_affected_orders[i]); }
}

/* what was read of Ownership Request Ack Message is what was written, byte for byte */
static void equal_ownership_request_ack_message(const OwnershipRequestAckMessage *read, const OwnershipRequestAckMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id_optional[i] == written->order_id_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->logical_access_id_optional[i] == written->logical_access_id_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->oe_partition_id_optional[i] == written->oe_partition_id_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_affected_orders[i] == written->total_affected_orders[i]); }
}

/* Ownership Request Ack Message: written and read back, then read and written back */
static void check_ownership_request_ack_message(void) {
  OwnershipRequestAckMessage sent;
  OwnershipRequestAckMessage got;
  uint8_t wire[42];
  uint8_t again[42];

  any_ownership_request_ack_message(&sent);
  assert(encode_ownership_request_ack_message(&sent, wire, 0) == 42);
  lies_ownership_request_ack_message(&sent, wire, 0);
  assert(decode_ownership_request_ack_message(&got, wire, 0) == 42);
  equal_ownership_request_ack_message(&got, &sent);

  for (size_t i = 0; i < 42; i++) { wire[i] = arbitrary(); }
  assert(decode_ownership_request_ack_message(&got, wire, 0) == 42);
  assert(encode_ownership_request_ack_message(&got, again, 0) == 42);
  for (size_t i = 0; i < 42; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ownership Request Message: 63 bytes ------------------------------------- */

/* OwnershipRequestMessage */
typedef struct {
  uint8_t cl_msg_seq_num[4];                    /* bytes 0 to 3 */
  uint8_t firm_id[8];                           /* bytes 4 to 11 */
  uint8_t sending_time[8];                      /* bytes 12 to 19 */
  uint8_t execution_within_firm_short_code[4];  /* bytes 20 to 23 */
  uint8_t client_identification_shortcode[4];   /* bytes 24 to 27 */
  uint8_t client_order_id[8];                   /* bytes 28 to 35 */
  uint8_t order_id_optional[8];                 /* bytes 36 to 43 */
  uint8_t orig_client_order_id[8];              /* bytes 44 to 51 */
  uint8_t symbol_index[4];                      /* bytes 52 to 55 */
  uint8_t emm;                                  /* byte 56 */
  uint8_t logical_access_id_optional[4];        /* bytes 57 to 60 */
  uint8_t oe_partition_id_optional[2];          /* bytes 61 to 62 */
} OwnershipRequestMessage;

/* any Ownership Request Message at all: every byte one the checker chooses */
static void any_ownership_request_message(OwnershipRequestMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->logical_access_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->oe_partition_id_optional[i] = arbitrary(); }
}

/* Ownership Request Message to the wire: 63 bytes from at, returning where the next byte goes */
static size_t encode_ownership_request_message(const OwnershipRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_within_firm_short_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_identification_shortcode[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->logical_access_id_optional[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->oe_partition_id_optional[i]; }

  return at;
}

/* Ownership Request Message off the wire: 63 bytes from at, returning where the next byte lies */
static size_t decode_ownership_request_message(OwnershipRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->logical_access_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->oe_partition_id_optional[i] = wire[at++]; }

  return at;
}

/* every field of Ownership Request Message lies on the wire at its own offset */
static void lies_ownership_request_message(const OwnershipRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->orig_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->symbol_index[i]); }
  assert(wire[at + 56] == record->emm);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 57 + i] == record->logical_access_id_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 61 + i] == record->oe_partition_id_optional[i]); }
}

/* what was read of Ownership Request Message is what was written, byte for byte */
static void equal_ownership_request_message(const OwnershipRequestMessage *read, const OwnershipRequestMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->cl_msg_seq_num[i] == written->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->execution_within_firm_short_code[i] == written->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->client_identification_shortcode[i] == written->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id_optional[i] == written->order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_client_order_id[i] == written->orig_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  for (size_t i = 0; i < 4; i++) { assert(read->logical_access_id_optional[i] == written->logical_access_id_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->oe_partition_id_optional[i] == written->oe_partition_id_optional[i]); }
}

/* Ownership Request Message: written and read back, then read and written back */
static void check_ownership_request_message(void) {
  OwnershipRequestMessage sent;
  OwnershipRequestMessage got;
  uint8_t wire[63];
  uint8_t again[63];

  any_ownership_request_message(&sent);
  assert(encode_ownership_request_message(&sent, wire, 0) == 63);
  lies_ownership_request_message(&sent, wire, 0);
  assert(decode_ownership_request_message(&got, wire, 0) == 63);
  equal_ownership_request_message(&got, &sent);

  for (size_t i = 0; i < 63; i++) { wire[i] = arbitrary(); }
  assert(decode_ownership_request_message(&got, wire, 0) == 63);
  assert(encode_ownership_request_message(&got, again, 0) == 63);
  for (size_t i = 0; i < 63; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Bust Notification Message: 69 bytes ------------------------------- */

/* TradeBustNotificationMessage */
typedef struct {
  uint8_t msg_seq_num[4];                 /* bytes 0 to 3 */
  uint8_t firm_id[8];                     /* bytes 4 to 11 */
  uint8_t book_in[8];                     /* bytes 12 to 19 */
  uint8_t book_out_time_optional[8];      /* bytes 20 to 27 */
  uint8_t oeg_in_from_me_optional[8];     /* bytes 28 to 35 */
  uint8_t oeg_out_to_member_optional[8];  /* bytes 36 to 43 */
  uint8_t symbol_index[4];                /* bytes 44 to 47 */
  uint8_t emm;                            /* byte 48 */
  uint8_t execution_id[4];                /* bytes 49 to 52 */
  uint8_t last_traded_px[8];              /* bytes 53 to 60 */
  uint8_t last_shares[8];                 /* bytes 61 to 68 */
} TradeBustNotificationMessage;

/* any Trade Bust Notification Message at all: every byte one the checker chooses */
static void any_trade_bust_notification_message(TradeBustNotificationMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->book_in[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->book_out_time_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_me_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->execution_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_traded_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_shares[i] = arbitrary(); }
}

/* Trade Bust Notification Message to the wire: 69 bytes from at, returning where the next byte goes */
static size_t encode_trade_bust_notification_message(const TradeBustNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->book_in[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->book_out_time_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_in_from_me_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_out_to_member_optional[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_traded_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_shares[i]; }

  return at;
}

/* Trade Bust Notification Message off the wire: 69 bytes from at, returning where the next byte lies */
static size_t decode_trade_bust_notification_message(TradeBustNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->book_in[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->book_out_time_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_me_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->execution_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_traded_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_shares[i] = wire[at++]; }

  return at;
}

/* every field of Trade Bust Notification Message lies on the wire at its own offset */
static void lies_trade_bust_notification_message(const TradeBustNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->book_in[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->book_out_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->oeg_in_from_me_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->symbol_index[i]); }
  assert(wire[at + 48] == record->emm);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 49 + i] == record->execution_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 53 + i] == record->last_traded_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 61 + i] == record->last_shares[i]); }
}

/* what was read of Trade Bust Notification Message is what was written, byte for byte */
static void equal_trade_bust_notification_message(const TradeBustNotificationMessage *read, const TradeBustNotificationMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->book_in[i] == written->book_in[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->book_out_time_optional[i] == written->book_out_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_in_from_me_optional[i] == written->oeg_in_from_me_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_out_to_member_optional[i] == written->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  for (size_t i = 0; i < 4; i++) { assert(read->execution_id[i] == written->execution_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_traded_px[i] == written->last_traded_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_shares[i] == written->last_shares[i]); }
}

/* Trade Bust Notification Message: written and read back, then read and written back */
static void check_trade_bust_notification_message(void) {
  TradeBustNotificationMessage sent;
  TradeBustNotificationMessage got;
  uint8_t wire[69];
  uint8_t again[69];

  any_trade_bust_notification_message(&sent);
  assert(encode_trade_bust_notification_message(&sent, wire, 0) == 69);
  lies_trade_bust_notification_message(&sent, wire, 0);
  assert(decode_trade_bust_notification_message(&got, wire, 0) == 69);
  equal_trade_bust_notification_message(&got, &sent);

  for (size_t i = 0; i < 69; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_bust_notification_message(&got, wire, 0) == 69);
  assert(encode_trade_bust_notification_message(&got, again, 0) == 69);
  for (size_t i = 0; i < 69; i++) { assert(again[i] == wire[i]); }
}

/* ---- Collar Breach Confirmation Message: 57 bytes ---------------------------- */

/* CollarBreachConfirmationMessage */
typedef struct {
  uint8_t cl_msg_seq_num[4];                    /* bytes 0 to 3 */
  uint8_t firm_id[8];                           /* bytes 4 to 11 */
  uint8_t sending_time[8];                      /* bytes 12 to 19 */
  uint8_t execution_within_firm_short_code[4];  /* bytes 20 to 23 */
  uint8_t client_identification_shortcode[4];   /* bytes 24 to 27 */
  uint8_t client_order_id[8];                   /* bytes 28 to 35 */
  uint8_t symbol_index[4];                      /* bytes 36 to 39 */
  uint8_t emm;                                  /* byte 40 */
  uint8_t order_id_optional[8];                 /* bytes 41 to 48 */
  uint8_t orig_client_order_id[8];              /* bytes 49 to 56 */
} CollarBreachConfirmationMessage;

/* any Collar Breach Confirmation Message at all: every byte one the checker chooses */
static void any_collar_breach_confirmation_message(CollarBreachConfirmationMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->orig_client_order_id[i] = arbitrary(); }
}

/* Collar Breach Confirmation Message to the wire: 57 bytes from at, returning where the next byte goes */
static size_t encode_collar_breach_confirmation_message(const CollarBreachConfirmationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_within_firm_short_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_identification_shortcode[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->orig_client_order_id[i]; }

  return at;
}

/* Collar Breach Confirmation Message off the wire: 57 bytes from at, returning where the next byte lies */
static size_t decode_collar_breach_confirmation_message(CollarBreachConfirmationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->orig_client_order_id[i] = wire[at++]; }

  return at;
}

/* every field of Collar Breach Confirmation Message lies on the wire at its own offset */
static void lies_collar_breach_confirmation_message(const CollarBreachConfirmationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->symbol_index[i]); }
  assert(wire[at + 40] == record->emm);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 41 + i] == record->order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 49 + i] == record->orig_client_order_id[i]); }
}

/* what was read of Collar Breach Confirmation Message is what was written, byte for byte */
static void equal_collar_breach_confirmation_message(const CollarBreachConfirmationMessage *read, const CollarBreachConfirmationMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->cl_msg_seq_num[i] == written->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->execution_within_firm_short_code[i] == written->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->client_identification_shortcode[i] == written->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  for (size_t i = 0; i < 8; i++) { assert(read->order_id_optional[i] == written->order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->orig_client_order_id[i] == written->orig_client_order_id[i]); }
}

/* Collar Breach Confirmation Message: written and read back, then read and written back */
static void check_collar_breach_confirmation_message(void) {
  CollarBreachConfirmationMessage sent;
  CollarBreachConfirmationMessage got;
  uint8_t wire[57];
  uint8_t again[57];

  any_collar_breach_confirmation_message(&sent);
  assert(encode_collar_breach_confirmation_message(&sent, wire, 0) == 57);
  lies_collar_breach_confirmation_message(&sent, wire, 0);
  assert(decode_collar_breach_confirmation_message(&got, wire, 0) == 57);
  equal_collar_breach_confirmation_message(&got, &sent);

  for (size_t i = 0; i < 57; i++) { wire[i] = arbitrary(); }
  assert(decode_collar_breach_confirmation_message(&got, wire, 0) == 57);
  assert(encode_collar_breach_confirmation_message(&got, again, 0) == 57);
  for (size_t i = 0; i < 57; i++) { assert(again[i] == wire[i]); }
}

/* ---- Price Input Message: 50 bytes ------------------------------------------- */

/* PriceInputMessage */
typedef struct {
  uint8_t cl_msg_seq_num[4];                    /* bytes 0 to 3 */
  uint8_t firm_id[8];                           /* bytes 4 to 11 */
  uint8_t sending_time[8];                      /* bytes 12 to 19 */
  uint8_t execution_within_firm_short_code[4];  /* bytes 20 to 23 */
  uint8_t client_identification_shortcode[4];   /* bytes 24 to 27 */
  uint8_t client_order_id[8];                   /* bytes 28 to 35 */
  uint8_t symbol_index[4];                      /* bytes 36 to 39 */
  uint8_t emm;                                  /* byte 40 */
  uint8_t input_price_type;                     /* byte 41 */
  uint8_t price_optional[8];                    /* bytes 42 to 49 */
} PriceInputMessage;

/* any Price Input Message at all: every byte one the checker chooses */
static void any_price_input_message(PriceInputMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  record->input_price_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price_optional[i] = arbitrary(); }
}

/* Price Input Message to the wire: 50 bytes from at, returning where the next byte goes */
static size_t encode_price_input_message(const PriceInputMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_within_firm_short_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_identification_shortcode[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  wire[at++] = record->input_price_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_optional[i]; }

  return at;
}

/* Price Input Message off the wire: 50 bytes from at, returning where the next byte lies */
static size_t decode_price_input_message(PriceInputMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  record->input_price_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price_optional[i] = wire[at++]; }

  return at;
}

/* every field of Price Input Message lies on the wire at its own offset */
static void lies_price_input_message(const PriceInputMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->symbol_index[i]); }
  assert(wire[at + 40] == record->emm);
  assert(wire[at + 41] == record->input_price_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 42 + i] == record->price_optional[i]); }
}

/* what was read of Price Input Message is what was written, byte for byte */
static void equal_price_input_message(const PriceInputMessage *read, const PriceInputMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->cl_msg_seq_num[i] == written->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->execution_within_firm_short_code[i] == written->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->client_identification_shortcode[i] == written->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  assert(read->input_price_type == written->input_price_type);
  for (size_t i = 0; i < 8; i++) { assert(read->price_optional[i] == written->price_optional[i]); }
}

/* Price Input Message: written and read back, then read and written back */
static void check_price_input_message(void) {
  PriceInputMessage sent;
  PriceInputMessage got;
  uint8_t wire[50];
  uint8_t again[50];

  any_price_input_message(&sent);
  assert(encode_price_input_message(&sent, wire, 0) == 50);
  lies_price_input_message(&sent, wire, 0);
  assert(decode_price_input_message(&got, wire, 0) == 50);
  equal_price_input_message(&got, &sent);

  for (size_t i = 0; i < 50; i++) { wire[i] = arbitrary(); }
  assert(decode_price_input_message(&got, wire, 0) == 50);
  assert(encode_price_input_message(&got, again, 0) == 50);
  for (size_t i = 0; i < 50; i++) { assert(again[i] == wire[i]); }
}

/* ---- Liquidity Provider Command Message: 42 bytes ---------------------------- */

/* LiquidityProviderCommandMessage */
typedef struct {
  uint8_t cl_msg_seq_num[4];                    /* bytes 0 to 3 */
  uint8_t firm_id[8];                           /* bytes 4 to 11 */
  uint8_t sending_time[8];                      /* bytes 12 to 19 */
  uint8_t execution_within_firm_short_code[4];  /* bytes 20 to 23 */
  uint8_t client_identification_shortcode[4];   /* bytes 24 to 27 */
  uint8_t client_order_id[8];                   /* bytes 28 to 35 */
  uint8_t symbol_index[4];                      /* bytes 36 to 39 */
  uint8_t emm;                                  /* byte 40 */
  uint8_t lp_action_code;                       /* byte 41 */
} LiquidityProviderCommandMessage;

/* any Liquidity Provider Command Message at all: every byte one the checker chooses */
static void any_liquidity_provider_command_message(LiquidityProviderCommandMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  record->lp_action_code = arbitrary();
}

/* Liquidity Provider Command Message to the wire: 42 bytes from at, returning where the next byte goes */
static size_t encode_liquidity_provider_command_message(const LiquidityProviderCommandMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_within_firm_short_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_identification_shortcode[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  wire[at++] = record->lp_action_code;

  return at;
}

/* Liquidity Provider Command Message off the wire: 42 bytes from at, returning where the next byte lies */
static size_t decode_liquidity_provider_command_message(LiquidityProviderCommandMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  record->lp_action_code = wire[at++];

  return at;
}

/* every field of Liquidity Provider Command Message lies on the wire at its own offset */
static void lies_liquidity_provider_command_message(const LiquidityProviderCommandMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->symbol_index[i]); }
  assert(wire[at + 40] == record->emm);
  assert(wire[at + 41] == record->lp_action_code);
}

/* what was read of Liquidity Provider Command Message is what was written, byte for byte */
static void equal_liquidity_provider_command_message(const LiquidityProviderCommandMessage *read, const LiquidityProviderCommandMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->cl_msg_seq_num[i] == written->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->execution_within_firm_short_code[i] == written->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->client_identification_shortcode[i] == written->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  assert(read->lp_action_code == written->lp_action_code);
}

/* Liquidity Provider Command Message: written and read back, then read and written back */
static void check_liquidity_provider_command_message(void) {
  LiquidityProviderCommandMessage sent;
  LiquidityProviderCommandMessage got;
  uint8_t wire[42];
  uint8_t again[42];

  any_liquidity_provider_command_message(&sent);
  assert(encode_liquidity_provider_command_message(&sent, wire, 0) == 42);
  lies_liquidity_provider_command_message(&sent, wire, 0);
  assert(decode_liquidity_provider_command_message(&got, wire, 0) == 42);
  equal_liquidity_provider_command_message(&got, &sent);

  for (size_t i = 0; i < 42; i++) { wire[i] = arbitrary(); }
  assert(decode_liquidity_provider_command_message(&got, wire, 0) == 42);
  assert(encode_liquidity_provider_command_message(&got, again, 0) == 42);
  for (size_t i = 0; i < 42; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ask For Quote Message: 18 bytes ----------------------------------------- */

/* AskForQuoteMessage */
typedef struct {
  uint8_t msg_seq_num[4];   /* bytes 0 to 3 */
  uint8_t firm_id[8];       /* bytes 4 to 11 */
  uint8_t symbol_index[4];  /* bytes 12 to 15 */
  uint8_t emm;              /* byte 16 */
  uint8_t afq_reason;       /* byte 17 */
} AskForQuoteMessage;

/* any Ask For Quote Message at all: every byte one the checker chooses */
static void any_ask_for_quote_message(AskForQuoteMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  record->afq_reason = arbitrary();
}

/* Ask For Quote Message to the wire: 18 bytes from at, returning where the next byte goes */
static size_t encode_ask_for_quote_message(const AskForQuoteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  wire[at++] = record->afq_reason;

  return at;
}

/* Ask For Quote Message off the wire: 18 bytes from at, returning where the next byte lies */
static size_t decode_ask_for_quote_message(AskForQuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  record->afq_reason = wire[at++];

  return at;
}

/* every field of Ask For Quote Message lies on the wire at its own offset */
static void lies_ask_for_quote_message(const AskForQuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->symbol_index[i]); }
  assert(wire[at + 16] == record->emm);
  assert(wire[at + 17] == record->afq_reason);
}

/* what was read of Ask For Quote Message is what was written, byte for byte */
static void equal_ask_for_quote_message(const AskForQuoteMessage *read, const AskForQuoteMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  assert(read->afq_reason == written->afq_reason);
}

/* Ask For Quote Message: written and read back, then read and written back */
static void check_ask_for_quote_message(void) {
  AskForQuoteMessage sent;
  AskForQuoteMessage got;
  uint8_t wire[18];
  uint8_t again[18];

  any_ask_for_quote_message(&sent);
  assert(encode_ask_for_quote_message(&sent, wire, 0) == 18);
  lies_ask_for_quote_message(&sent, wire, 0);
  assert(decode_ask_for_quote_message(&got, wire, 0) == 18);
  equal_ask_for_quote_message(&got, &sent);

  for (size_t i = 0; i < 18; i++) { wire[i] = arbitrary(); }
  assert(decode_ask_for_quote_message(&got, wire, 0) == 18);
  assert(encode_ask_for_quote_message(&got, again, 0) == 18);
  for (size_t i = 0; i < 18; i++) { assert(again[i] == wire[i]); }
}

/* ---- Request For Execution Message: 17 bytes --------------------------------- */

/* RequestForExecutionMessage */
typedef struct {
  uint8_t msg_seq_num[4];   /* bytes 0 to 3 */
  uint8_t firm_id[8];       /* bytes 4 to 11 */
  uint8_t symbol_index[4];  /* bytes 12 to 15 */
  uint8_t emm;              /* byte 16 */
} RequestForExecutionMessage;

/* any Request For Execution Message at all: every byte one the checker chooses */
static void any_request_for_execution_message(RequestForExecutionMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
}

/* Request For Execution Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_request_for_execution_message(const RequestForExecutionMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;

  return at;
}

/* Request For Execution Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_request_for_execution_message(RequestForExecutionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];

  return at;
}

/* every field of Request For Execution Message lies on the wire at its own offset */
static void lies_request_for_execution_message(const RequestForExecutionMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->symbol_index[i]); }
  assert(wire[at + 16] == record->emm);
}

/* what was read of Request For Execution Message is what was written, byte for byte */
static void equal_request_for_execution_message(const RequestForExecutionMessage *read, const RequestForExecutionMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
}

/* Request For Execution Message: written and read back, then read and written back */
static void check_request_for_execution_message(void) {
  RequestForExecutionMessage sent;
  RequestForExecutionMessage got;
  uint8_t wire[17];
  uint8_t again[17];

  any_request_for_execution_message(&sent);
  assert(encode_request_for_execution_message(&sent, wire, 0) == 17);
  lies_request_for_execution_message(&sent, wire, 0);
  assert(decode_request_for_execution_message(&got, wire, 0) == 17);
  equal_request_for_execution_message(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_request_for_execution_message(&got, wire, 0) == 17);
  assert(encode_request_for_execution_message(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- Rfq Notification Message: 86 bytes -------------------------------------- */

/* RFQNotificationMessage */
typedef struct {
  uint8_t msg_seq_num[4];                 /* bytes 0 to 3 */
  uint8_t firm_id[8];                     /* bytes 4 to 11 */
  uint8_t book_in[8];                     /* bytes 12 to 19 */
  uint8_t book_out_time_optional[8];      /* bytes 20 to 27 */
  uint8_t oeg_in_from_me_optional[8];     /* bytes 28 to 35 */
  uint8_t oeg_out_to_member_optional[8];  /* bytes 36 to 43 */
  uint8_t quote_req_id[8];                /* bytes 44 to 51 */
  uint8_t order_qty[8];                   /* bytes 52 to 59 */
  uint8_t counterpart_firm_id[8];         /* bytes 60 to 67 */
  uint8_t symbol_index[4];                /* bytes 68 to 71 */
  uint8_t emm;                            /* byte 72 */
  uint8_t rfq_update_type;                /* byte 73 */
  uint8_t side_optional;                  /* byte 74 */
  uint8_t end_client[11];                 /* bytes 75 to 85 */
} RfqNotificationMessage;

/* any Rfq Notification Message at all: every byte one the checker chooses */
static void any_rfq_notification_message(RfqNotificationMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->book_in[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->book_out_time_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_me_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quote_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->counterpart_firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  record->rfq_update_type = arbitrary();
  record->side_optional = arbitrary();
  for (size_t i = 0; i < 11; i++) { record->end_client[i] = arbitrary(); }
}

/* Rfq Notification Message to the wire: 86 bytes from at, returning where the next byte goes */
static size_t encode_rfq_notification_message(const RfqNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->book_in[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->book_out_time_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_in_from_me_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_out_to_member_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quote_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->counterpart_firm_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  wire[at++] = record->rfq_update_type;
  wire[at++] = record->side_optional;
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->end_client[i]; }

  return at;
}

/* Rfq Notification Message off the wire: 86 bytes from at, returning where the next byte lies */
static size_t decode_rfq_notification_message(RfqNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->book_in[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->book_out_time_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_me_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quote_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->counterpart_firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  record->rfq_update_type = wire[at++];
  record->side_optional = wire[at++];
  for (size_t i = 0; i < 11; i++) { record->end_client[i] = wire[at++]; }

  return at;
}

/* every field of Rfq Notification Message lies on the wire at its own offset */
static void lies_rfq_notification_message(const RfqNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->book_in[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->book_out_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->oeg_in_from_me_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->quote_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->counterpart_firm_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 68 + i] == record->symbol_index[i]); }
  assert(wire[at + 72] == record->emm);
  assert(wire[at + 73] == record->rfq_update_type);
  assert(wire[at + 74] == record->side_optional);
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 75 + i] == record->end_client[i]); }
}

/* what was read of Rfq Notification Message is what was written, byte for byte */
static void equal_rfq_notification_message(const RfqNotificationMessage *read, const RfqNotificationMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->book_in[i] == written->book_in[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->book_out_time_optional[i] == written->book_out_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_in_from_me_optional[i] == written->oeg_in_from_me_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_out_to_member_optional[i] == written->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quote_req_id[i] == written->quote_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->counterpart_firm_id[i] == written->counterpart_firm_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  assert(read->rfq_update_type == written->rfq_update_type);
  assert(read->side_optional == written->side_optional);
  for (size_t i = 0; i < 11; i++) { assert(read->end_client[i] == written->end_client[i]); }
}

/* Rfq Notification Message: written and read back, then read and written back */
static void check_rfq_notification_message(void) {
  RfqNotificationMessage sent;
  RfqNotificationMessage got;
  uint8_t wire[86];
  uint8_t again[86];

  any_rfq_notification_message(&sent);
  assert(encode_rfq_notification_message(&sent, wire, 0) == 86);
  lies_rfq_notification_message(&sent, wire, 0);
  assert(decode_rfq_notification_message(&got, wire, 0) == 86);
  equal_rfq_notification_message(&got, &sent);

  for (size_t i = 0; i < 86; i++) { wire[i] = arbitrary(); }
  assert(decode_rfq_notification_message(&got, wire, 0) == 86);
  assert(encode_rfq_notification_message(&got, again, 0) == 86);
  for (size_t i = 0; i < 86; i++) { assert(again[i] == wire[i]); }
}

/* ---- Rfq Matching Status Message: 76 bytes ----------------------------------- */

/* RFQMatchingStatusMessage */
typedef struct {
  uint8_t msg_seq_num[4];                 /* bytes 0 to 3 */
  uint8_t firm_id[8];                     /* bytes 4 to 11 */
  uint8_t book_in[8];                     /* bytes 12 to 19 */
  uint8_t book_out_time_optional[8];      /* bytes 20 to 27 */
  uint8_t oeg_in_from_me_optional[8];     /* bytes 28 to 35 */
  uint8_t oeg_out_to_member_optional[8];  /* bytes 36 to 43 */
  uint8_t quote_req_id[8];                /* bytes 44 to 51 */
  uint8_t potential_matching_px[8];       /* bytes 52 to 59 */
  uint8_t potential_matching_qty[8];      /* bytes 60 to 67 */
  uint8_t symbol_index[4];                /* bytes 68 to 71 */
  uint8_t emm;                            /* byte 72 */
  uint8_t side;                           /* byte 73 */
  uint8_t number_of_lps;                  /* byte 74 */
  uint8_t recipient_type;                 /* byte 75 */
} RfqMatchingStatusMessage;

/* any Rfq Matching Status Message at all: every byte one the checker chooses */
static void any_rfq_matching_status_message(RfqMatchingStatusMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->book_in[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->book_out_time_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_me_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->quote_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->potential_matching_px[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->potential_matching_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  record->side = arbitrary();
  record->number_of_lps = arbitrary();
  record->recipient_type = arbitrary();
}

/* Rfq Matching Status Message to the wire: 76 bytes from at, returning where the next byte goes */
static size_t encode_rfq_matching_status_message(const RfqMatchingStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->book_in[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->book_out_time_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_in_from_me_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_out_to_member_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quote_req_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->potential_matching_px[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->potential_matching_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  wire[at++] = record->side;
  wire[at++] = record->number_of_lps;
  wire[at++] = record->recipient_type;

  return at;
}

/* Rfq Matching Status Message off the wire: 76 bytes from at, returning where the next byte lies */
static size_t decode_rfq_matching_status_message(RfqMatchingStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->book_in[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->book_out_time_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_in_from_me_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->quote_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->potential_matching_px[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->potential_matching_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  record->side = wire[at++];
  record->number_of_lps = wire[at++];
  record->recipient_type = wire[at++];

  return at;
}

/* every field of Rfq Matching Status Message lies on the wire at its own offset */
static void lies_rfq_matching_status_message(const RfqMatchingStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->book_in[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->book_out_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->oeg_in_from_me_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->quote_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->potential_matching_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->potential_matching_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 68 + i] == record->symbol_index[i]); }
  assert(wire[at + 72] == record->emm);
  assert(wire[at + 73] == record->side);
  assert(wire[at + 74] == record->number_of_lps);
  assert(wire[at + 75] == record->recipient_type);
}

/* what was read of Rfq Matching Status Message is what was written, byte for byte */
static void equal_rfq_matching_status_message(const RfqMatchingStatusMessage *read, const RfqMatchingStatusMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->book_in[i] == written->book_in[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->book_out_time_optional[i] == written->book_out_time_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_in_from_me_optional[i] == written->oeg_in_from_me_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_out_to_member_optional[i] == written->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->quote_req_id[i] == written->quote_req_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->potential_matching_px[i] == written->potential_matching_px[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->potential_matching_qty[i] == written->potential_matching_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  assert(read->side == written->side);
  assert(read->number_of_lps == written->number_of_lps);
  assert(read->recipient_type == written->recipient_type);
}

/* Rfq Matching Status Message: written and read back, then read and written back */
static void check_rfq_matching_status_message(void) {
  RfqMatchingStatusMessage sent;
  RfqMatchingStatusMessage got;
  uint8_t wire[76];
  uint8_t again[76];

  any_rfq_matching_status_message(&sent);
  assert(encode_rfq_matching_status_message(&sent, wire, 0) == 76);
  lies_rfq_matching_status_message(&sent, wire, 0);
  assert(decode_rfq_matching_status_message(&got, wire, 0) == 76);
  equal_rfq_matching_status_message(&got, &sent);

  for (size_t i = 0; i < 76; i++) { wire[i] = arbitrary(); }
  assert(decode_rfq_matching_status_message(&got, wire, 0) == 76);
  assert(encode_rfq_matching_status_message(&got, again, 0) == 76);
  for (size_t i = 0; i < 76; i++) { assert(again[i] == wire[i]); }
}

/* ---- User Notification Message: 33 bytes ------------------------------------- */

/* UserNotificationMessage */
typedef struct {
  uint8_t msg_seq_num[4];                                /* bytes 0 to 3 */
  uint8_t firm_id[8];                                    /* bytes 4 to 11 */
  uint8_t execution_within_firm_short_code_optional[4];  /* bytes 12 to 15 */
  uint8_t client_identification_shortcode[4];            /* bytes 16 to 19 */
  uint8_t family_id[8];                                  /* bytes 20 to 27 */
  uint8_t symbol_index_optional[4];                      /* bytes 28 to 31 */
  uint8_t user_status;                                   /* byte 32 */
} UserNotificationMessage;

/* any User Notification Message at all: every byte one the checker chooses */
static void any_user_notification_message(UserNotificationMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->family_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index_optional[i] = arbitrary(); }
  record->user_status = arbitrary();
}

/* User Notification Message to the wire: 33 bytes from at, returning where the next byte goes */
static size_t encode_user_notification_message(const UserNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_within_firm_short_code_optional[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_identification_shortcode[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->family_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index_optional[i]; }
  wire[at++] = record->user_status;

  return at;
}

/* User Notification Message off the wire: 33 bytes from at, returning where the next byte lies */
static size_t decode_user_notification_message(UserNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->family_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index_optional[i] = wire[at++]; }
  record->user_status = wire[at++];

  return at;
}

/* every field of User Notification Message lies on the wire at its own offset */
static void lies_user_notification_message(const UserNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->execution_within_firm_short_code_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->family_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->symbol_index_optional[i]); }
  assert(wire[at + 32] == record->user_status);
}

/* what was read of User Notification Message is what was written, byte for byte */
static void equal_user_notification_message(const UserNotificationMessage *read, const UserNotificationMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->execution_within_firm_short_code_optional[i] == written->execution_within_firm_short_code_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->client_identification_shortcode[i] == written->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->family_id[i] == written->family_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index_optional[i] == written->symbol_index_optional[i]); }
  assert(read->user_status == written->user_status);
}

/* User Notification Message: written and read back, then read and written back */
static void check_user_notification_message(void) {
  UserNotificationMessage sent;
  UserNotificationMessage got;
  uint8_t wire[33];
  uint8_t again[33];

  any_user_notification_message(&sent);
  assert(encode_user_notification_message(&sent, wire, 0) == 33);
  lies_user_notification_message(&sent, wire, 0);
  assert(decode_user_notification_message(&got, wire, 0) == 33);
  equal_user_notification_message(&got, &sent);

  for (size_t i = 0; i < 33; i++) { wire[i] = arbitrary(); }
  assert(decode_user_notification_message(&got, wire, 0) == 33);
  assert(encode_user_notification_message(&got, again, 0) == 33);
  for (size_t i = 0; i < 33; i++) { assert(again[i] == wire[i]); }
}

/* ---- Declaration Entry Message: 198 bytes ------------------------------------ */

/* DeclarationEntryMessage */
typedef struct {
  uint8_t cl_msg_seq_num[4];                          /* bytes 0 to 3 */
  uint8_t firm_id[8];                                 /* bytes 4 to 11 */
  uint8_t sending_time[8];                            /* bytes 12 to 19 */
  uint8_t client_order_id[8];                         /* bytes 20 to 27 */
  uint8_t operation_type;                             /* byte 28 */
  uint8_t symbol_index[4];                            /* bytes 29 to 32 */
  uint8_t emm;                                        /* byte 33 */
  uint8_t entering_counterparty[8];                   /* bytes 34 to 41 */
  uint8_t side;                                       /* byte 42 */
  uint8_t quantity[8];                                /* bytes 43 to 50 */
  uint8_t price_optional[8];                          /* bytes 51 to 58 */
  uint8_t execution_within_firm_short_code[4];        /* bytes 59 to 62 */
  uint8_t client_identification_shortcode[4];         /* bytes 63 to 66 */
  uint8_t mi_cof_secondary_listing[4];                /* bytes 67 to 70 */
  uint8_t centralisation_date[10];                    /* bytes 71 to 80 */
  uint8_t clearing_firm_id[8];                        /* bytes 81 to 88 */
  uint8_t account_type;                               /* byte 89 */
  uint8_t account_type_cross;                         /* byte 90 */
  uint8_t trading_capacity;                           /* byte 91 */
  uint8_t trading_capacity_cross;                     /* byte 92 */
  uint8_t settlement_period;                          /* byte 93 */
  uint8_t settlement_flag;                            /* byte 94 */
  uint8_t guarantee_flag;                             /* byte 95 */
  uint8_t mifid_indicators;                           /* byte 96 */
  uint8_t transaction_price_type;                     /* byte 97 */
  uint8_t principal_code[8];                          /* bytes 98 to 105 */
  uint8_t principal_code_cross[8];                    /* bytes 106 to 113 */
  uint8_t start_time_vwap[4];                         /* bytes 114 to 117 */
  uint8_t end_time_vwap[4];                           /* bytes 118 to 121 */
  uint8_t gross_trade_amount[8];                      /* bytes 122 to 129 */
  uint8_t account_number[12];                         /* bytes 130 to 141 */
  uint8_t account_number_cross[12];                   /* bytes 142 to 153 */
  uint8_t free_text[18];                              /* bytes 154 to 171 */
  uint8_t free_text_cross[18];                        /* bytes 172 to 189 */
  uint8_t investment_decision_w_firm_short_code[4];   /* bytes 190 to 193 */
  uint8_t client_identification_short_code_cross[4];  /* bytes 194 to 197 */
} DeclarationEntryMessage;

/* any Declaration Entry Message at all: every byte one the checker chooses */
static void any_declaration_entry_message(DeclarationEntryMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  record->operation_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->entering_counterparty[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mi_cof_secondary_listing[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->centralisation_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->clearing_firm_id[i] = arbitrary(); }
  record->account_type = arbitrary();
  record->account_type_cross = arbitrary();
  record->trading_capacity = arbitrary();
  record->trading_capacity_cross = arbitrary();
  record->settlement_period = arbitrary();
  record->settlement_flag = arbitrary();
  record->guarantee_flag = arbitrary();
  record->mifid_indicators = arbitrary();
  record->transaction_price_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->principal_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->principal_code_cross[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->start_time_vwap[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->end_time_vwap[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->gross_trade_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->account_number[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->account_number_cross[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->free_text[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->free_text_cross[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->investment_decision_w_firm_short_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->client_identification_short_code_cross[i] = arbitrary(); }
}

/* Declaration Entry Message to the wire: 198 bytes from at, returning where the next byte goes */
static size_t encode_declaration_entry_message(const DeclarationEntryMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  wire[at++] = record->operation_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->entering_counterparty[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_optional[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->execution_within_firm_short_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_identification_shortcode[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mi_cof_secondary_listing[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->centralisation_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->clearing_firm_id[i]; }
  wire[at++] = record->account_type;
  wire[at++] = record->account_type_cross;
  wire[at++] = record->trading_capacity;
  wire[at++] = record->trading_capacity_cross;
  wire[at++] = record->settlement_period;
  wire[at++] = record->settlement_flag;
  wire[at++] = record->guarantee_flag;
  wire[at++] = record->mifid_indicators;
  wire[at++] = record->transaction_price_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->principal_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->principal_code_cross[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->start_time_vwap[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->end_time_vwap[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->gross_trade_amount[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->account_number[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->account_number_cross[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->free_text[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->free_text_cross[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->investment_decision_w_firm_short_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_identification_short_code_cross[i]; }

  return at;
}

/* Declaration Entry Message off the wire: 198 bytes from at, returning where the next byte lies */
static size_t decode_declaration_entry_message(DeclarationEntryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  record->operation_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->entering_counterparty[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->execution_within_firm_short_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->client_identification_shortcode[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mi_cof_secondary_listing[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->centralisation_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->clearing_firm_id[i] = wire[at++]; }
  record->account_type = wire[at++];
  record->account_type_cross = wire[at++];
  record->trading_capacity = wire[at++];
  record->trading_capacity_cross = wire[at++];
  record->settlement_period = wire[at++];
  record->settlement_flag = wire[at++];
  record->guarantee_flag = wire[at++];
  record->mifid_indicators = wire[at++];
  record->transaction_price_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->principal_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->principal_code_cross[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->start_time_vwap[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->end_time_vwap[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->gross_trade_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->account_number[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->account_number_cross[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->free_text[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->free_text_cross[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->investment_decision_w_firm_short_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->client_identification_short_code_cross[i] = wire[at++]; }

  return at;
}

/* every field of Declaration Entry Message lies on the wire at its own offset */
static void lies_declaration_entry_message(const DeclarationEntryMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->client_order_id[i]); }
  assert(wire[at + 28] == record->operation_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->symbol_index[i]); }
  assert(wire[at + 33] == record->emm);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 34 + i] == record->entering_counterparty[i]); }
  assert(wire[at + 42] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 43 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 51 + i] == record->price_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 59 + i] == record->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 63 + i] == record->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 67 + i] == record->mi_cof_secondary_listing[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 71 + i] == record->centralisation_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 81 + i] == record->clearing_firm_id[i]); }
  assert(wire[at + 89] == record->account_type);
  assert(wire[at + 90] == record->account_type_cross);
  assert(wire[at + 91] == record->trading_capacity);
  assert(wire[at + 92] == record->trading_capacity_cross);
  assert(wire[at + 93] == record->settlement_period);
  assert(wire[at + 94] == record->settlement_flag);
  assert(wire[at + 95] == record->guarantee_flag);
  assert(wire[at + 96] == record->mifid_indicators);
  assert(wire[at + 97] == record->transaction_price_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 98 + i] == record->principal_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 106 + i] == record->principal_code_cross[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 114 + i] == record->start_time_vwap[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 118 + i] == record->end_time_vwap[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 122 + i] == record->gross_trade_amount[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 130 + i] == record->account_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 142 + i] == record->account_number_cross[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 154 + i] == record->free_text[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 172 + i] == record->free_text_cross[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 190 + i] == record->investment_decision_w_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 194 + i] == record->client_identification_short_code_cross[i]); }
}

/* what was read of Declaration Entry Message is what was written, byte for byte */
static void equal_declaration_entry_message(const DeclarationEntryMessage *read, const DeclarationEntryMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->cl_msg_seq_num[i] == written->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  assert(read->operation_type == written->operation_type);
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  for (size_t i = 0; i < 8; i++) { assert(read->entering_counterparty[i] == written->entering_counterparty[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_optional[i] == written->price_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->execution_within_firm_short_code[i] == written->execution_within_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->client_identification_shortcode[i] == written->client_identification_shortcode[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mi_cof_secondary_listing[i] == written->mi_cof_secondary_listing[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->centralisation_date[i] == written->centralisation_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->clearing_firm_id[i] == written->clearing_firm_id[i]); }
  assert(read->account_type == written->account_type);
  assert(read->account_type_cross == written->account_type_cross);
  assert(read->trading_capacity == written->trading_capacity);
  assert(read->trading_capacity_cross == written->trading_capacity_cross);
  assert(read->settlement_period == written->settlement_period);
  assert(read->settlement_flag == written->settlement_flag);
  assert(read->guarantee_flag == written->guarantee_flag);
  assert(read->mifid_indicators == written->mifid_indicators);
  assert(read->transaction_price_type == written->transaction_price_type);
  for (size_t i = 0; i < 8; i++) { assert(read->principal_code[i] == written->principal_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->principal_code_cross[i] == written->principal_code_cross[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->start_time_vwap[i] == written->start_time_vwap[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->end_time_vwap[i] == written->end_time_vwap[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->gross_trade_amount[i] == written->gross_trade_amount[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->account_number[i] == written->account_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->account_number_cross[i] == written->account_number_cross[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->free_text[i] == written->free_text[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->free_text_cross[i] == written->free_text_cross[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->investment_decision_w_firm_short_code[i] == written->investment_decision_w_firm_short_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->client_identification_short_code_cross[i] == written->client_identification_short_code_cross[i]); }
}

/* Declaration Entry Message: written and read back, then read and written back */
static void check_declaration_entry_message(void) {
  DeclarationEntryMessage sent;
  DeclarationEntryMessage got;
  uint8_t wire[198];
  uint8_t again[198];

  any_declaration_entry_message(&sent);
  assert(encode_declaration_entry_message(&sent, wire, 0) == 198);
  lies_declaration_entry_message(&sent, wire, 0);
  assert(decode_declaration_entry_message(&got, wire, 0) == 198);
  equal_declaration_entry_message(&got, &sent);

  for (size_t i = 0; i < 198; i++) { wire[i] = arbitrary(); }
  assert(decode_declaration_entry_message(&got, wire, 0) == 198);
  assert(encode_declaration_entry_message(&got, again, 0) == 198);
  for (size_t i = 0; i < 198; i++) { assert(again[i] == wire[i]); }
}

/* ---- Declaration Entry Ack Message: 40 bytes --------------------------------- */

/* DeclarationEntryAckMessage */
typedef struct {
  uint8_t msg_seq_num[4];               /* bytes 0 to 3 */
  uint8_t firm_id[8];                   /* bytes 4 to 11 */
  uint8_t declaration_id_optional[8];   /* bytes 12 to 19 */
  uint8_t client_order_id[8];           /* bytes 20 to 27 */
  uint8_t symbol_index[4];              /* bytes 28 to 31 */
  uint8_t emm;                          /* byte 32 */
  uint8_t mi_cof_secondary_listing[4];  /* bytes 33 to 36 */
  uint8_t operation_type;               /* byte 37 */
  uint8_t pre_matching_type;            /* byte 38 */
  uint8_t waiver_indicator;             /* byte 39 */
} DeclarationEntryAckMessage;

/* any Declaration Entry Ack Message at all: every byte one the checker chooses */
static void any_declaration_entry_ack_message(DeclarationEntryAckMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->declaration_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->mi_cof_secondary_listing[i] = arbitrary(); }
  record->operation_type = arbitrary();
  record->pre_matching_type = arbitrary();
  record->waiver_indicator = arbitrary();
}

/* Declaration Entry Ack Message to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_declaration_entry_ack_message(const DeclarationEntryAckMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->declaration_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mi_cof_secondary_listing[i]; }
  wire[at++] = record->operation_type;
  wire[at++] = record->pre_matching_type;
  wire[at++] = record->waiver_indicator;

  return at;
}

/* Declaration Entry Ack Message off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_declaration_entry_ack_message(DeclarationEntryAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->declaration_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->mi_cof_secondary_listing[i] = wire[at++]; }
  record->operation_type = wire[at++];
  record->pre_matching_type = wire[at++];
  record->waiver_indicator = wire[at++];

  return at;
}

/* every field of Declaration Entry Ack Message lies on the wire at its own offset */
static void lies_declaration_entry_ack_message(const DeclarationEntryAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->declaration_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->symbol_index[i]); }
  assert(wire[at + 32] == record->emm);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->mi_cof_secondary_listing[i]); }
  assert(wire[at + 37] == record->operation_type);
  assert(wire[at + 38] == record->pre_matching_type);
  assert(wire[at + 39] == record->waiver_indicator);
}

/* what was read of Declaration Entry Ack Message is what was written, byte for byte */
static void equal_declaration_entry_ack_message(const DeclarationEntryAckMessage *read, const DeclarationEntryAckMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->declaration_id_optional[i] == written->declaration_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  for (size_t i = 0; i < 4; i++) { assert(read->mi_cof_secondary_listing[i] == written->mi_cof_secondary_listing[i]); }
  assert(read->operation_type == written->operation_type);
  assert(read->pre_matching_type == written->pre_matching_type);
  assert(read->waiver_indicator == written->waiver_indicator);
}

/* Declaration Entry Ack Message: written and read back, then read and written back */
static void check_declaration_entry_ack_message(void) {
  DeclarationEntryAckMessage sent;
  DeclarationEntryAckMessage got;
  uint8_t wire[40];
  uint8_t again[40];

  any_declaration_entry_ack_message(&sent);
  assert(encode_declaration_entry_ack_message(&sent, wire, 0) == 40);
  lies_declaration_entry_ack_message(&sent, wire, 0);
  assert(decode_declaration_entry_ack_message(&got, wire, 0) == 40);
  equal_declaration_entry_ack_message(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_declaration_entry_ack_message(&got, wire, 0) == 40);
  assert(encode_declaration_entry_ack_message(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Declaration Notice Message: 201 bytes ----------------------------------- */

/* DeclarationNoticeMessage */
typedef struct {
  uint8_t msg_seq_num[4];               /* bytes 0 to 3 */
  uint8_t firm_id[8];                   /* bytes 4 to 11 */
  uint8_t client_order_id_optional[8];  /* bytes 12 to 19 */
  uint8_t declaration_id[8];            /* bytes 20 to 27 */
  uint8_t declaration_status;           /* byte 28 */
  uint8_t operation_type;               /* byte 29 */
  uint8_t symbol_index[4];              /* bytes 30 to 33 */
  uint8_t emm;                          /* byte 34 */
  uint8_t entering_counterparty[8];     /* bytes 35 to 42 */
  uint8_t side_optional;                /* byte 43 */
  uint8_t quantity[8];                  /* bytes 44 to 51 */
  uint8_t price_optional[8];            /* bytes 52 to 59 */
  uint8_t pre_matching_type;            /* byte 60 */
  uint8_t trade_time_optional[8];       /* bytes 61 to 68 */
  uint8_t mi_cof_secondary_listing[4];  /* bytes 69 to 72 */
  uint8_t centralisation_date[10];      /* bytes 73 to 82 */
  uint8_t clearing_firm_id[8];          /* bytes 83 to 90 */
  uint8_t account_type_optional;        /* byte 91 */
  uint8_t account_type_cross;           /* byte 92 */
  uint8_t trading_capacity_optional;    /* byte 93 */
  uint8_t trading_capacity_cross;       /* byte 94 */
  uint8_t settlement_flag_optional;     /* byte 95 */
  uint8_t settlement_period_optional;   /* byte 96 */
  uint8_t guarantee_flag_optional;      /* byte 97 */
  uint8_t transaction_price_type;       /* byte 98 */
  uint8_t principal_code[8];            /* bytes 99 to 106 */
  uint8_t principal_code_cross[8];      /* bytes 107 to 114 */
  uint8_t start_time_vwap[4];           /* bytes 115 to 118 */
  uint8_t end_time_vwap[4];             /* bytes 119 to 122 */
  uint8_t gross_trade_amount[8];        /* bytes 123 to 130 */
  uint8_t account_number[12];           /* bytes 131 to 142 */
  uint8_t account_number_cross[12];     /* bytes 143 to 154 */
  uint8_t free_text[18];                /* bytes 155 to 172 */
  uint8_t free_text_cross[18];          /* bytes 173 to 190 */
  uint8_t waiver_indicator;             /* byte 191 */
  uint8_t previous_day_indicator;       /* byte 192 */
  uint8_t miscellaneous_fee_amount[8];  /* bytes 193 to 200 */
} DeclarationNoticeMessage;

/* any Declaration Notice Message at all: every byte one the checker chooses */
static void any_declaration_notice_message(DeclarationNoticeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->declaration_id[i] = arbitrary(); }
  record->declaration_status = arbitrary();
  record->operation_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->entering_counterparty[i] = arbitrary(); }
  record->side_optional = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price_optional[i] = arbitrary(); }
  record->pre_matching_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->trade_time_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mi_cof_secondary_listing[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->centralisation_date[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->clearing_firm_id[i] = arbitrary(); }
  record->account_type_optional = arbitrary();
  record->account_type_cross = arbitrary();
  record->trading_capacity_optional = arbitrary();
  record->trading_capacity_cross = arbitrary();
  record->settlement_flag_optional = arbitrary();
  record->settlement_period_optional = arbitrary();
  record->guarantee_flag_optional = arbitrary();
  record->transaction_price_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->principal_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->principal_code_cross[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->start_time_vwap[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->end_time_vwap[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->gross_trade_amount[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->account_number[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->account_number_cross[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->free_text[i] = arbitrary(); }
  for (size_t i = 0; i < 18; i++) { record->free_text_cross[i] = arbitrary(); }
  record->waiver_indicator = arbitrary();
  record->previous_day_indicator = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->miscellaneous_fee_amount[i] = arbitrary(); }
}

/* Declaration Notice Message to the wire: 201 bytes from at, returning where the next byte goes */
static size_t encode_declaration_notice_message(const DeclarationNoticeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->declaration_id[i]; }
  wire[at++] = record->declaration_status;
  wire[at++] = record->operation_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->entering_counterparty[i]; }
  wire[at++] = record->side_optional;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price_optional[i]; }
  wire[at++] = record->pre_matching_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_time_optional[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mi_cof_secondary_listing[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->centralisation_date[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->clearing_firm_id[i]; }
  wire[at++] = record->account_type_optional;
  wire[at++] = record->account_type_cross;
  wire[at++] = record->trading_capacity_optional;
  wire[at++] = record->trading_capacity_cross;
  wire[at++] = record->settlement_flag_optional;
  wire[at++] = record->settlement_period_optional;
  wire[at++] = record->guarantee_flag_optional;
  wire[at++] = record->transaction_price_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->principal_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->principal_code_cross[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->start_time_vwap[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->end_time_vwap[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->gross_trade_amount[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->account_number[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->account_number_cross[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->free_text[i]; }
  for (size_t i = 0; i < 18; i++) { wire[at++] = record->free_text_cross[i]; }
  wire[at++] = record->waiver_indicator;
  wire[at++] = record->previous_day_indicator;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->miscellaneous_fee_amount[i]; }

  return at;
}

/* Declaration Notice Message off the wire: 201 bytes from at, returning where the next byte lies */
static size_t decode_declaration_notice_message(DeclarationNoticeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->declaration_id[i] = wire[at++]; }
  record->declaration_status = wire[at++];
  record->operation_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->entering_counterparty[i] = wire[at++]; }
  record->side_optional = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price_optional[i] = wire[at++]; }
  record->pre_matching_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->trade_time_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mi_cof_secondary_listing[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->centralisation_date[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->clearing_firm_id[i] = wire[at++]; }
  record->account_type_optional = wire[at++];
  record->account_type_cross = wire[at++];
  record->trading_capacity_optional = wire[at++];
  record->trading_capacity_cross = wire[at++];
  record->settlement_flag_optional = wire[at++];
  record->settlement_period_optional = wire[at++];
  record->guarantee_flag_optional = wire[at++];
  record->transaction_price_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->principal_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->principal_code_cross[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->start_time_vwap[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->end_time_vwap[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->gross_trade_amount[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->account_number[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->account_number_cross[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->free_text[i] = wire[at++]; }
  for (size_t i = 0; i < 18; i++) { record->free_text_cross[i] = wire[at++]; }
  record->waiver_indicator = wire[at++];
  record->previous_day_indicator = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->miscellaneous_fee_amount[i] = wire[at++]; }

  return at;
}

/* every field of Declaration Notice Message lies on the wire at its own offset */
static void lies_declaration_notice_message(const DeclarationNoticeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->client_order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->declaration_id[i]); }
  assert(wire[at + 28] == record->declaration_status);
  assert(wire[at + 29] == record->operation_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->symbol_index[i]); }
  assert(wire[at + 34] == record->emm);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 35 + i] == record->entering_counterparty[i]); }
  assert(wire[at + 43] == record->side_optional);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->price_optional[i]); }
  assert(wire[at + 60] == record->pre_matching_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 61 + i] == record->trade_time_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 69 + i] == record->mi_cof_secondary_listing[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 73 + i] == record->centralisation_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 83 + i] == record->clearing_firm_id[i]); }
  assert(wire[at + 91] == record->account_type_optional);
  assert(wire[at + 92] == record->account_type_cross);
  assert(wire[at + 93] == record->trading_capacity_optional);
  assert(wire[at + 94] == record->trading_capacity_cross);
  assert(wire[at + 95] == record->settlement_flag_optional);
  assert(wire[at + 96] == record->settlement_period_optional);
  assert(wire[at + 97] == record->guarantee_flag_optional);
  assert(wire[at + 98] == record->transaction_price_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 99 + i] == record->principal_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 107 + i] == record->principal_code_cross[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 115 + i] == record->start_time_vwap[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 119 + i] == record->end_time_vwap[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 123 + i] == record->gross_trade_amount[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 131 + i] == record->account_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 143 + i] == record->account_number_cross[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 155 + i] == record->free_text[i]); }
  for (size_t i = 0; i < 18; i++) { assert(wire[at + 173 + i] == record->free_text_cross[i]); }
  assert(wire[at + 191] == record->waiver_indicator);
  assert(wire[at + 192] == record->previous_day_indicator);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 193 + i] == record->miscellaneous_fee_amount[i]); }
}

/* what was read of Declaration Notice Message is what was written, byte for byte */
static void equal_declaration_notice_message(const DeclarationNoticeMessage *read, const DeclarationNoticeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id_optional[i] == written->client_order_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->declaration_id[i] == written->declaration_id[i]); }
  assert(read->declaration_status == written->declaration_status);
  assert(read->operation_type == written->operation_type);
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  for (size_t i = 0; i < 8; i++) { assert(read->entering_counterparty[i] == written->entering_counterparty[i]); }
  assert(read->side_optional == written->side_optional);
  for (size_t i = 0; i < 8; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price_optional[i] == written->price_optional[i]); }
  assert(read->pre_matching_type == written->pre_matching_type);
  for (size_t i = 0; i < 8; i++) { assert(read->trade_time_optional[i] == written->trade_time_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mi_cof_secondary_listing[i] == written->mi_cof_secondary_listing[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->centralisation_date[i] == written->centralisation_date[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->clearing_firm_id[i] == written->clearing_firm_id[i]); }
  assert(read->account_type_optional == written->account_type_optional);
  assert(read->account_type_cross == written->account_type_cross);
  assert(read->trading_capacity_optional == written->trading_capacity_optional);
  assert(read->trading_capacity_cross == written->trading_capacity_cross);
  assert(read->settlement_flag_optional == written->settlement_flag_optional);
  assert(read->settlement_period_optional == written->settlement_period_optional);
  assert(read->guarantee_flag_optional == written->guarantee_flag_optional);
  assert(read->transaction_price_type == written->transaction_price_type);
  for (size_t i = 0; i < 8; i++) { assert(read->principal_code[i] == written->principal_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->principal_code_cross[i] == written->principal_code_cross[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->start_time_vwap[i] == written->start_time_vwap[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->end_time_vwap[i] == written->end_time_vwap[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->gross_trade_amount[i] == written->gross_trade_amount[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->account_number[i] == written->account_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->account_number_cross[i] == written->account_number_cross[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->free_text[i] == written->free_text[i]); }
  for (size_t i = 0; i < 18; i++) { assert(read->free_text_cross[i] == written->free_text_cross[i]); }
  assert(read->waiver_indicator == written->waiver_indicator);
  assert(read->previous_day_indicator == written->previous_day_indicator);
  for (size_t i = 0; i < 8; i++) { assert(read->miscellaneous_fee_amount[i] == written->miscellaneous_fee_amount[i]); }
}

/* Declaration Notice Message: written and read back, then read and written back */
static void check_declaration_notice_message(void) {
  DeclarationNoticeMessage sent;
  DeclarationNoticeMessage got;
  uint8_t wire[201];
  uint8_t again[201];

  any_declaration_notice_message(&sent);
  assert(encode_declaration_notice_message(&sent, wire, 0) == 201);
  lies_declaration_notice_message(&sent, wire, 0);
  assert(decode_declaration_notice_message(&got, wire, 0) == 201);
  equal_declaration_notice_message(&got, &sent);

  for (size_t i = 0; i < 201; i++) { wire[i] = arbitrary(); }
  assert(decode_declaration_notice_message(&got, wire, 0) == 201);
  assert(encode_declaration_notice_message(&got, again, 0) == 201);
  for (size_t i = 0; i < 201; i++) { assert(again[i] == wire[i]); }
}

/* ---- Declaration Cancel And Refusal Message: 42 bytes ------------------------ */

/* DeclarationCancelAndRefusalMessage */
typedef struct {
  uint8_t cl_msg_seq_num[4];   /* bytes 0 to 3 */
  uint8_t firm_id[8];          /* bytes 4 to 11 */
  uint8_t sending_time[8];     /* bytes 12 to 19 */
  uint8_t client_order_id[8];  /* bytes 20 to 27 */
  uint8_t symbol_index[4];     /* bytes 28 to 31 */
  uint8_t emm;                 /* byte 32 */
  uint8_t declaration_id[8];   /* bytes 33 to 40 */
  uint8_t action_type;         /* byte 41 */
} DeclarationCancelAndRefusalMessage;

/* any Declaration Cancel And Refusal Message at all: every byte one the checker chooses */
static void any_declaration_cancel_and_refusal_message(DeclarationCancelAndRefusalMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->declaration_id[i] = arbitrary(); }
  record->action_type = arbitrary();
}

/* Declaration Cancel And Refusal Message to the wire: 42 bytes from at, returning where the next byte goes */
static size_t encode_declaration_cancel_and_refusal_message(const DeclarationCancelAndRefusalMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->declaration_id[i]; }
  wire[at++] = record->action_type;

  return at;
}

/* Declaration Cancel And Refusal Message off the wire: 42 bytes from at, returning where the next byte lies */
static size_t decode_declaration_cancel_and_refusal_message(DeclarationCancelAndRefusalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->declaration_id[i] = wire[at++]; }
  record->action_type = wire[at++];

  return at;
}

/* every field of Declaration Cancel And Refusal Message lies on the wire at its own offset */
static void lies_declaration_cancel_and_refusal_message(const DeclarationCancelAndRefusalMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->symbol_index[i]); }
  assert(wire[at + 32] == record->emm);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 33 + i] == record->declaration_id[i]); }
  assert(wire[at + 41] == record->action_type);
}

/* what was read of Declaration Cancel And Refusal Message is what was written, byte for byte */
static void equal_declaration_cancel_and_refusal_message(const DeclarationCancelAndRefusalMessage *read, const DeclarationCancelAndRefusalMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->cl_msg_seq_num[i] == written->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  for (size_t i = 0; i < 8; i++) { assert(read->declaration_id[i] == written->declaration_id[i]); }
  assert(read->action_type == written->action_type);
}

/* Declaration Cancel And Refusal Message: written and read back, then read and written back */
static void check_declaration_cancel_and_refusal_message(void) {
  DeclarationCancelAndRefusalMessage sent;
  DeclarationCancelAndRefusalMessage got;
  uint8_t wire[42];
  uint8_t again[42];

  any_declaration_cancel_and_refusal_message(&sent);
  assert(encode_declaration_cancel_and_refusal_message(&sent, wire, 0) == 42);
  lies_declaration_cancel_and_refusal_message(&sent, wire, 0);
  assert(decode_declaration_cancel_and_refusal_message(&got, wire, 0) == 42);
  equal_declaration_cancel_and_refusal_message(&got, &sent);

  for (size_t i = 0; i < 42; i++) { wire[i] = arbitrary(); }
  assert(decode_declaration_cancel_and_refusal_message(&got, wire, 0) == 42);
  assert(encode_declaration_cancel_and_refusal_message(&got, again, 0) == 42);
  for (size_t i = 0; i < 42; i++) { assert(again[i] == wire[i]); }
}

/* ---- Fund Price Input Message: 42 bytes -------------------------------------- */

/* FundPriceInputMessage */
typedef struct {
  uint8_t cl_msg_seq_num[4];   /* bytes 0 to 3 */
  uint8_t firm_id[8];          /* bytes 4 to 11 */
  uint8_t sending_time[8];     /* bytes 12 to 19 */
  uint8_t client_order_id[8];  /* bytes 20 to 27 */
  uint8_t symbol_index[4];     /* bytes 28 to 31 */
  uint8_t emm;                 /* byte 32 */
  uint8_t price[8];            /* bytes 33 to 40 */
  uint8_t bypass_indicator;    /* byte 41 */
} FundPriceInputMessage;

/* any Fund Price Input Message at all: every byte one the checker chooses */
static void any_fund_price_input_message(FundPriceInputMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->bypass_indicator = arbitrary();
}

/* Fund Price Input Message to the wire: 42 bytes from at, returning where the next byte goes */
static size_t encode_fund_price_input_message(const FundPriceInputMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cl_msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->sending_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->bypass_indicator;

  return at;
}

/* Fund Price Input Message off the wire: 42 bytes from at, returning where the next byte lies */
static size_t decode_fund_price_input_message(FundPriceInputMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->cl_msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->sending_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->bypass_indicator = wire[at++];

  return at;
}

/* every field of Fund Price Input Message lies on the wire at its own offset */
static void lies_fund_price_input_message(const FundPriceInputMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->symbol_index[i]); }
  assert(wire[at + 32] == record->emm);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 33 + i] == record->price[i]); }
  assert(wire[at + 41] == record->bypass_indicator);
}

/* what was read of Fund Price Input Message is what was written, byte for byte */
static void equal_fund_price_input_message(const FundPriceInputMessage *read, const FundPriceInputMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->cl_msg_seq_num[i] == written->cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->sending_time[i] == written->sending_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->bypass_indicator == written->bypass_indicator);
}

/* Fund Price Input Message: written and read back, then read and written back */
static void check_fund_price_input_message(void) {
  FundPriceInputMessage sent;
  FundPriceInputMessage got;
  uint8_t wire[42];
  uint8_t again[42];

  any_fund_price_input_message(&sent);
  assert(encode_fund_price_input_message(&sent, wire, 0) == 42);
  lies_fund_price_input_message(&sent, wire, 0);
  assert(decode_fund_price_input_message(&got, wire, 0) == 42);
  equal_fund_price_input_message(&got, &sent);

  for (size_t i = 0; i < 42; i++) { wire[i] = arbitrary(); }
  assert(decode_fund_price_input_message(&got, wire, 0) == 42);
  assert(encode_fund_price_input_message(&got, again, 0) == 42);
  for (size_t i = 0; i < 42; i++) { assert(again[i] == wire[i]); }
}

/* ---- Fund Price Input Ack Message: 34 bytes ---------------------------------- */

/* FundPriceInputAckMessage */
typedef struct {
  uint8_t msg_seq_num[4];      /* bytes 0 to 3 */
  uint8_t firm_id[8];          /* bytes 4 to 11 */
  uint8_t client_order_id[8];  /* bytes 12 to 19 */
  uint8_t symbol_index[4];     /* bytes 20 to 23 */
  uint8_t emm;                 /* byte 24 */
  uint8_t price[8];            /* bytes 25 to 32 */
  uint8_t bypass_indicator;    /* byte 33 */
} FundPriceInputAckMessage;

/* any Fund Price Input Ack Message at all: every byte one the checker chooses */
static void any_fund_price_input_ack_message(FundPriceInputAckMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->bypass_indicator = arbitrary();
}

/* Fund Price Input Ack Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_fund_price_input_ack_message(const FundPriceInputAckMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->bypass_indicator;

  return at;
}

/* Fund Price Input Ack Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_fund_price_input_ack_message(FundPriceInputAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->bypass_indicator = wire[at++];

  return at;
}

/* every field of Fund Price Input Ack Message lies on the wire at its own offset */
static void lies_fund_price_input_ack_message(const FundPriceInputAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->symbol_index[i]); }
  assert(wire[at + 24] == record->emm);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 25 + i] == record->price[i]); }
  assert(wire[at + 33] == record->bypass_indicator);
}

/* what was read of Fund Price Input Ack Message is what was written, byte for byte */
static void equal_fund_price_input_ack_message(const FundPriceInputAckMessage *read, const FundPriceInputAckMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm == written->emm);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->bypass_indicator == written->bypass_indicator);
}

/* Fund Price Input Ack Message: written and read back, then read and written back */
static void check_fund_price_input_ack_message(void) {
  FundPriceInputAckMessage sent;
  FundPriceInputAckMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_fund_price_input_ack_message(&sent);
  assert(encode_fund_price_input_ack_message(&sent, wire, 0) == 34);
  lies_fund_price_input_ack_message(&sent, wire, 0);
  assert(decode_fund_price_input_ack_message(&got, wire, 0) == 34);
  equal_fund_price_input_ack_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_fund_price_input_ack_message(&got, wire, 0) == 34);
  assert(encode_fund_price_input_ack_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Declaration Entry Reject Message: 35 bytes ------------------------------ */

/* DeclarationEntryRejectMessage */
typedef struct {
  uint8_t msg_seq_num[4];               /* bytes 0 to 3 */
  uint8_t firm_id[8];                   /* bytes 4 to 11 */
  uint8_t client_order_id[8];           /* bytes 12 to 19 */
  uint8_t symbol_index[4];              /* bytes 20 to 23 */
  uint8_t emm_optional;                 /* byte 24 */
  uint8_t mi_cof_secondary_listing[4];  /* bytes 25 to 28 */
  uint8_t operation_type;               /* byte 29 */
  uint8_t error_code[2];                /* bytes 30 to 31 */
  uint8_t rejected_message;             /* byte 32 */
  uint8_t rejected_message_id[2];       /* bytes 33 to 34 */
} DeclarationEntryRejectMessage;

/* any Declaration Entry Reject Message at all: every byte one the checker chooses */
static void any_declaration_entry_reject_message(DeclarationEntryRejectMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = arbitrary(); }
  record->emm_optional = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->mi_cof_secondary_listing[i] = arbitrary(); }
  record->operation_type = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->error_code[i] = arbitrary(); }
  record->rejected_message = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->rejected_message_id[i] = arbitrary(); }
}

/* Declaration Entry Reject Message to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_declaration_entry_reject_message(const DeclarationEntryRejectMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->firm_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_index[i]; }
  wire[at++] = record->emm_optional;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mi_cof_secondary_listing[i]; }
  wire[at++] = record->operation_type;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->error_code[i]; }
  wire[at++] = record->rejected_message;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->rejected_message_id[i]; }

  return at;
}

/* Declaration Entry Reject Message off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_declaration_entry_reject_message(DeclarationEntryRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->firm_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_index[i] = wire[at++]; }
  record->emm_optional = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->mi_cof_secondary_listing[i] = wire[at++]; }
  record->operation_type = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->error_code[i] = wire[at++]; }
  record->rejected_message = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->rejected_message_id[i] = wire[at++]; }

  return at;
}

/* every field of Declaration Entry Reject Message lies on the wire at its own offset */
static void lies_declaration_entry_reject_message(const DeclarationEntryRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->symbol_index[i]); }
  assert(wire[at + 24] == record->emm_optional);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->mi_cof_secondary_listing[i]); }
  assert(wire[at + 29] == record->operation_type);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->error_code[i]); }
  assert(wire[at + 32] == record->rejected_message);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 33 + i] == record->rejected_message_id[i]); }
}

/* what was read of Declaration Entry Reject Message is what was written, byte for byte */
static void equal_declaration_entry_reject_message(const DeclarationEntryRejectMessage *read, const DeclarationEntryRejectMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->firm_id[i] == written->firm_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_index[i] == written->symbol_index[i]); }
  assert(read->emm_optional == written->emm_optional);
  for (size_t i = 0; i < 4; i++) { assert(read->mi_cof_secondary_listing[i] == written->mi_cof_secondary_listing[i]); }
  assert(read->operation_type == written->operation_type);
  for (size_t i = 0; i < 2; i++) { assert(read->error_code[i] == written->error_code[i]); }
  assert(read->rejected_message == written->rejected_message);
  for (size_t i = 0; i < 2; i++) { assert(read->rejected_message_id[i] == written->rejected_message_id[i]); }
}

/* Declaration Entry Reject Message: written and read back, then read and written back */
static void check_declaration_entry_reject_message(void) {
  DeclarationEntryRejectMessage sent;
  DeclarationEntryRejectMessage got;
  uint8_t wire[35];
  uint8_t again[35];

  any_declaration_entry_reject_message(&sent);
  assert(encode_declaration_entry_reject_message(&sent, wire, 0) == 35);
  lies_declaration_entry_reject_message(&sent, wire, 0);
  assert(decode_declaration_entry_reject_message(&got, wire, 0) == 35);
  equal_declaration_entry_reject_message(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_declaration_entry_reject_message(&got, wire, 0) == 35);
  assert(encode_declaration_entry_reject_message(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- Synchronization Time Message: 22 bytes ---------------------------------- */

/* SynchronizationTimeMessage */
typedef struct {
  uint8_t msg_seq_num[4];                 /* bytes 0 to 3 */
  uint8_t oeg_out_to_member_optional[8];  /* bytes 4 to 11 */
  uint8_t resynchronization_id[2];        /* bytes 12 to 13 */
  uint8_t last_book_in_time[8];           /* bytes 14 to 21 */
} SynchronizationTimeMessage;

/* any Synchronization Time Message at all: every byte one the checker chooses */
static void any_synchronization_time_message(SynchronizationTimeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->resynchronization_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_book_in_time[i] = arbitrary(); }
}

/* Synchronization Time Message to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_synchronization_time_message(const SynchronizationTimeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_num[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_out_to_member_optional[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->resynchronization_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_book_in_time[i]; }

  return at;
}

/* Synchronization Time Message off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_synchronization_time_message(SynchronizationTimeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->resynchronization_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_book_in_time[i] = wire[at++]; }

  return at;
}

/* every field of Synchronization Time Message lies on the wire at its own offset */
static void lies_synchronization_time_message(const SynchronizationTimeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->resynchronization_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->last_book_in_time[i]); }
}

/* what was read of Synchronization Time Message is what was written, byte for byte */
static void equal_synchronization_time_message(const SynchronizationTimeMessage *read, const SynchronizationTimeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_num[i] == written->msg_seq_num[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_out_to_member_optional[i] == written->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->resynchronization_id[i] == written->resynchronization_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_book_in_time[i] == written->last_book_in_time[i]); }
}

/* Synchronization Time Message: written and read back, then read and written back */
static void check_synchronization_time_message(void) {
  SynchronizationTimeMessage sent;
  SynchronizationTimeMessage got;
  uint8_t wire[22];
  uint8_t again[22];

  any_synchronization_time_message(&sent);
  assert(encode_synchronization_time_message(&sent, wire, 0) == 22);
  lies_synchronization_time_message(&sent, wire, 0);
  assert(decode_synchronization_time_message(&got, wire, 0) == 22);
  equal_synchronization_time_message(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_synchronization_time_message(&got, wire, 0) == 22);
  assert(encode_synchronization_time_message(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logon Message: 19 bytes ------------------------------------------------- */

/* LogonMessage */
typedef struct {
  uint8_t logical_access_id[4];          /* bytes 0 to 3 */
  uint8_t oe_partition_id[2];            /* bytes 4 to 5 */
  uint8_t last_msg_seq_num_optional[4];  /* bytes 6 to 9 */
  uint8_t software_provider[8];          /* bytes 10 to 17 */
  uint8_t queueing_indicator;            /* byte 18 */
} LogonMessage;

/* any Logon Message at all: every byte one the checker chooses */
static void any_logon_message(LogonMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->logical_access_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->oe_partition_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_msg_seq_num_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->software_provider[i] = arbitrary(); }
  record->queueing_indicator = arbitrary();
}

/* Logon Message to the wire: 19 bytes from at, returning where the next byte goes */
static size_t encode_logon_message(const LogonMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->logical_access_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->oe_partition_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_msg_seq_num_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->software_provider[i]; }
  wire[at++] = record->queueing_indicator;

  return at;
}

/* Logon Message off the wire: 19 bytes from at, returning where the next byte lies */
static size_t decode_logon_message(LogonMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->logical_access_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->oe_partition_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_msg_seq_num_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->software_provider[i] = wire[at++]; }
  record->queueing_indicator = wire[at++];

  return at;
}

/* every field of Logon Message lies on the wire at its own offset */
static void lies_logon_message(const LogonMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->logical_access_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->oe_partition_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 6 + i] == record->last_msg_seq_num_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 10 + i] == record->software_provider[i]); }
  assert(wire[at + 18] == record->queueing_indicator);
}

/* what was read of Logon Message is what was written, byte for byte */
static void equal_logon_message(const LogonMessage *read, const LogonMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->logical_access_id[i] == written->logical_access_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->oe_partition_id[i] == written->oe_partition_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_msg_seq_num_optional[i] == written->last_msg_seq_num_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->software_provider[i] == written->software_provider[i]); }
  assert(read->queueing_indicator == written->queueing_indicator);
}

/* Logon Message: written and read back, then read and written back */
static void check_logon_message(void) {
  LogonMessage sent;
  LogonMessage got;
  uint8_t wire[19];
  uint8_t again[19];

  any_logon_message(&sent);
  assert(encode_logon_message(&sent, wire, 0) == 19);
  lies_logon_message(&sent, wire, 0);
  assert(decode_logon_message(&got, wire, 0) == 19);
  equal_logon_message(&got, &sent);

  for (size_t i = 0; i < 19; i++) { wire[i] = arbitrary(); }
  assert(decode_logon_message(&got, wire, 0) == 19);
  assert(encode_logon_message(&got, again, 0) == 19);
  for (size_t i = 0; i < 19; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logon Ack Message: 12 bytes --------------------------------------------- */

/* LogonAckMessage */
typedef struct {
  uint8_t exchange_id[8];          /* bytes 0 to 7 */
  uint8_t last_cl_msg_seq_num[4];  /* bytes 8 to 11 */
} LogonAckMessage;

/* any Logon Ack Message at all: every byte one the checker chooses */
static void any_logon_ack_message(LogonAckMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->exchange_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_cl_msg_seq_num[i] = arbitrary(); }
}

/* Logon Ack Message to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_logon_ack_message(const LogonAckMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->exchange_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_cl_msg_seq_num[i]; }

  return at;
}

/* Logon Ack Message off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_logon_ack_message(LogonAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->exchange_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_cl_msg_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of Logon Ack Message lies on the wire at its own offset */
static void lies_logon_ack_message(const LogonAckMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->exchange_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->last_cl_msg_seq_num[i]); }
}

/* what was read of Logon Ack Message is what was written, byte for byte */
static void equal_logon_ack_message(const LogonAckMessage *read, const LogonAckMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->exchange_id[i] == written->exchange_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_cl_msg_seq_num[i] == written->last_cl_msg_seq_num[i]); }
}

/* Logon Ack Message: written and read back, then read and written back */
static void check_logon_ack_message(void) {
  LogonAckMessage sent;
  LogonAckMessage got;
  uint8_t wire[12];
  uint8_t again[12];

  any_logon_ack_message(&sent);
  assert(encode_logon_ack_message(&sent, wire, 0) == 12);
  lies_logon_ack_message(&sent, wire, 0);
  assert(decode_logon_ack_message(&got, wire, 0) == 12);
  equal_logon_ack_message(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_logon_ack_message(&got, wire, 0) == 12);
  assert(encode_logon_ack_message(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logon Reject Message: 17 bytes ------------------------------------------ */

/* LogonRejectMessage */
typedef struct {
  uint8_t exchange_id[8];          /* bytes 0 to 7 */
  uint8_t logon_reject_code;       /* byte 8 */
  uint8_t last_cl_msg_seq_num[4];  /* bytes 9 to 12 */
  uint8_t last_msg_seq_num[4];     /* bytes 13 to 16 */
} LogonRejectMessage;

/* any Logon Reject Message at all: every byte one the checker chooses */
static void any_logon_reject_message(LogonRejectMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->exchange_id[i] = arbitrary(); }
  record->logon_reject_code = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->last_cl_msg_seq_num[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_msg_seq_num[i] = arbitrary(); }
}

/* Logon Reject Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_logon_reject_message(const LogonRejectMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->exchange_id[i]; }
  wire[at++] = record->logon_reject_code;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_cl_msg_seq_num[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_msg_seq_num[i]; }

  return at;
}

/* Logon Reject Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_logon_reject_message(LogonRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->exchange_id[i] = wire[at++]; }
  record->logon_reject_code = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->last_cl_msg_seq_num[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_msg_seq_num[i] = wire[at++]; }

  return at;
}

/* every field of Logon Reject Message lies on the wire at its own offset */
static void lies_logon_reject_message(const LogonRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->exchange_id[i]); }
  assert(wire[at + 8] == record->logon_reject_code);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 9 + i] == record->last_cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 13 + i] == record->last_msg_seq_num[i]); }
}

/* what was read of Logon Reject Message is what was written, byte for byte */
static void equal_logon_reject_message(const LogonRejectMessage *read, const LogonRejectMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->exchange_id[i] == written->exchange_id[i]); }
  assert(read->logon_reject_code == written->logon_reject_code);
  for (size_t i = 0; i < 4; i++) { assert(read->last_cl_msg_seq_num[i] == written->last_cl_msg_seq_num[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_msg_seq_num[i] == written->last_msg_seq_num[i]); }
}

/* Logon Reject Message: written and read back, then read and written back */
static void check_logon_reject_message(void) {
  LogonRejectMessage sent;
  LogonRejectMessage got;
  uint8_t wire[17];
  uint8_t again[17];

  any_logon_reject_message(&sent);
  assert(encode_logon_reject_message(&sent, wire, 0) == 17);
  lies_logon_reject_message(&sent, wire, 0);
  assert(decode_logon_reject_message(&got, wire, 0) == 17);
  equal_logon_reject_message(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_logon_reject_message(&got, wire, 0) == 17);
  assert(encode_logon_reject_message(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logout Message: 1 byte -------------------------------------------------- */

/* LogoutMessage */
typedef struct {
  uint8_t log_out_reason_code;  /* byte 0 */
} LogoutMessage;

/* any Logout Message at all: every byte one the checker chooses */
static void any_logout_message(LogoutMessage *record) {
  record->log_out_reason_code = arbitrary();
}

/* Logout Message to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_logout_message(const LogoutMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->log_out_reason_code;

  return at;
}

/* Logout Message off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_logout_message(LogoutMessage *record, const uint8_t *wire, size_t at) {
  record->log_out_reason_code = wire[at++];

  return at;
}

/* every field of Logout Message lies on the wire at its own offset */
static void lies_logout_message(const LogoutMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->log_out_reason_code);
}

/* what was read of Logout Message is what was written, byte for byte */
static void equal_logout_message(const LogoutMessage *read, const LogoutMessage *written) {
  assert(read->log_out_reason_code == written->log_out_reason_code);
}

/* Logout Message: written and read back, then read and written back */
static void check_logout_message(void) {
  LogoutMessage sent;
  LogoutMessage got;
  uint8_t wire[1];
  uint8_t again[1];

  any_logout_message(&sent);
  assert(encode_logout_message(&sent, wire, 0) == 1);
  lies_logout_message(&sent, wire, 0);
  assert(decode_logout_message(&got, wire, 0) == 1);
  equal_logout_message(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_logout_message(&got, wire, 0) == 1);
  assert(encode_logout_message(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- Technical Reject Message: 17 bytes -------------------------------------- */

/* TechnicalRejectMessage */
typedef struct {
  uint8_t oeg_out_to_member_optional[8];               /* bytes 0 to 7 */
  uint8_t rejected_client_message_sequence_number[4];  /* bytes 8 to 11 */
  uint8_t rejected_message;                            /* byte 12 */
  uint8_t error_code[2];                               /* bytes 13 to 14 */
  uint8_t rejected_message_id[2];                      /* bytes 15 to 16 */
} TechnicalRejectMessage;

/* any Technical Reject Message at all: every byte one the checker chooses */
static void any_technical_reject_message(TechnicalRejectMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->rejected_client_message_sequence_number[i] = arbitrary(); }
  record->rejected_message = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->error_code[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->rejected_message_id[i] = arbitrary(); }
}

/* Technical Reject Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_technical_reject_message(const TechnicalRejectMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->oeg_out_to_member_optional[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->rejected_client_message_sequence_number[i]; }
  wire[at++] = record->rejected_message;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->error_code[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->rejected_message_id[i]; }

  return at;
}

/* Technical Reject Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_technical_reject_message(TechnicalRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->oeg_out_to_member_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->rejected_client_message_sequence_number[i] = wire[at++]; }
  record->rejected_message = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->error_code[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->rejected_message_id[i] = wire[at++]; }

  return at;
}

/* every field of Technical Reject Message lies on the wire at its own offset */
static void lies_technical_reject_message(const TechnicalRejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->rejected_client_message_sequence_number[i]); }
  assert(wire[at + 12] == record->rejected_message);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 13 + i] == record->error_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 15 + i] == record->rejected_message_id[i]); }
}

/* what was read of Technical Reject Message is what was written, byte for byte */
static void equal_technical_reject_message(const TechnicalRejectMessage *read, const TechnicalRejectMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->oeg_out_to_member_optional[i] == written->oeg_out_to_member_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->rejected_client_message_sequence_number[i] == written->rejected_client_message_sequence_number[i]); }
  assert(read->rejected_message == written->rejected_message);
  for (size_t i = 0; i < 2; i++) { assert(read->error_code[i] == written->error_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->rejected_message_id[i] == written->rejected_message_id[i]); }
}

/* Technical Reject Message: written and read back, then read and written back */
static void check_technical_reject_message(void) {
  TechnicalRejectMessage sent;
  TechnicalRejectMessage got;
  uint8_t wire[17];
  uint8_t again[17];

  any_technical_reject_message(&sent);
  assert(encode_technical_reject_message(&sent, wire, 0) == 17);
  lies_technical_reject_message(&sent, wire, 0);
  assert(decode_technical_reject_message(&got, wire, 0) == 17);
  equal_technical_reject_message(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_technical_reject_message(&got, wire, 0) == 17);
  assert(encode_technical_reject_message(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_frame_header();
  check_message_header();
  check_group_size_encoding();
  check_ack_message();
  check_kill_message();
  check_quote_request_message();
  check_cancel_request_message();
  check_mass_cancel_message();
  check_mass_cancel_ack_message();
  check_open_order_request_message();
  check_ownership_request_ack_message();
  check_ownership_request_message();
  check_trade_bust_notification_message();
  check_collar_breach_confirmation_message();
  check_price_input_message();
  check_liquidity_provider_command_message();
  check_ask_for_quote_message();
  check_request_for_execution_message();
  check_rfq_notification_message();
  check_rfq_matching_status_message();
  check_user_notification_message();
  check_declaration_entry_message();
  check_declaration_entry_ack_message();
  check_declaration_notice_message();
  check_declaration_cancel_and_refusal_message();
  check_fund_price_input_message();
  check_fund_price_input_ack_message();
  check_declaration_entry_reject_message();
  check_synchronization_time_message();
  check_logon_message();
  check_logon_ack_message();
  check_logon_reject_message();
  check_logout_message();
  check_technical_reject_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
