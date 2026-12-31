// iex/iexequities/iextpgapfill/IexEquities_IexTpGapFill_v1_26_Request.c
/*
 * Investors Exchange IexTp Gap Fill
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

/* ---- Gap Fill Request Message: 16 bytes -------------------------------------- */

/* "The Gap Fill Request is sent to request the retransmission of a particular message, a group of messages, or a portion of the bytestream" */
typedef struct {
  uint8_t version;                 /* byte 0 */
  uint8_t request_type;            /* byte 1 */
  uint8_t message_protocol_id[2];  /* bytes 2 to 3 */
  uint8_t channel_id[4];           /* bytes 4 to 7 */
  uint8_t session_id[4];           /* bytes 8 to 11 */
  uint8_t request_range_count[4];  /* bytes 12 to 15 */
} GapFillRequestMessage;

/* any Gap Fill Request Message at all: every byte one the checker chooses */
static void any_gap_fill_request_message(GapFillRequestMessage *record) {
  record->version = arbitrary();
  record->request_type = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->message_protocol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->channel_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->session_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->request_range_count[i] = arbitrary(); }
}

/* Gap Fill Request Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_gap_fill_request_message(const GapFillRequestMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->version;
  wire[at++] = record->request_type;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_protocol_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->channel_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->session_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->request_range_count[i]; }

  return at;
}

/* Gap Fill Request Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_gap_fill_request_message(GapFillRequestMessage *record, const uint8_t *wire, size_t at) {
  record->version = wire[at++];
  record->request_type = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->message_protocol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->channel_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->session_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->request_range_count[i] = wire[at++]; }

  return at;
}

/* every field of Gap Fill Request Message lies on the wire at its own offset */
static void lies_gap_fill_request_message(const GapFillRequestMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->version);
  assert(wire[at + 1] == record->request_type);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->message_protocol_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->channel_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->session_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->request_range_count[i]); }
}

/* what was read of Gap Fill Request Message is what was written, byte for byte */
static void equal_gap_fill_request_message(const GapFillRequestMessage *read, const GapFillRequestMessage *written) {
  assert(read->version == written->version);
  assert(read->request_type == written->request_type);
  for (size_t i = 0; i < 2; i++) { assert(read->message_protocol_id[i] == written->message_protocol_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->channel_id[i] == written->channel_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->session_id[i] == written->session_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->request_range_count[i] == written->request_range_count[i]); }
}

/* Gap Fill Request Message: written and read back, then read and written back */
static void check_gap_fill_request_message(void) {
  GapFillRequestMessage sent;
  GapFillRequestMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_gap_fill_request_message(&sent);
  assert(encode_gap_fill_request_message(&sent, wire, 0) == 16);
  lies_gap_fill_request_message(&sent, wire, 0);
  assert(decode_gap_fill_request_message(&got, wire, 0) == 16);
  equal_gap_fill_request_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_gap_fill_request_message(&got, wire, 0) == 16);
  assert(encode_gap_fill_request_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Request Range Block: 16 bytes ------------------------------------------- */

/* Request Range Block (Sequenced Messages): the run requested, inclusive of both numbers */
typedef struct {
  uint8_t first_message_sequence_number[8];  /* bytes 0 to 7 */
  uint8_t last_message_sequence_number[8];   /* bytes 8 to 15 */
} RequestRangeBlock;

/* any Request Range Block at all: every byte one the checker chooses */
static void any_request_range_block(RequestRangeBlock *record) {
  for (size_t i = 0; i < 8; i++) { record->first_message_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->last_message_sequence_number[i] = arbitrary(); }
}

/* Request Range Block to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_request_range_block(const RequestRangeBlock *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->first_message_sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_message_sequence_number[i]; }

  return at;
}

/* Request Range Block off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_request_range_block(RequestRangeBlock *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->first_message_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->last_message_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Request Range Block lies on the wire at its own offset */
static void lies_request_range_block(const RequestRangeBlock *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->first_message_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->last_message_sequence_number[i]); }
}

/* what was read of Request Range Block is what was written, byte for byte */
static void equal_request_range_block(const RequestRangeBlock *read, const RequestRangeBlock *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->first_message_sequence_number[i] == written->first_message_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->last_message_sequence_number[i] == written->last_message_sequence_number[i]); }
}

/* Request Range Block: written and read back, then read and written back */
static void check_request_range_block(void) {
  RequestRangeBlock sent;
  RequestRangeBlock got;
  uint8_t wire[16];
  uint8_t again[16];

  any_request_range_block(&sent);
  assert(encode_request_range_block(&sent, wire, 0) == 16);
  lies_request_range_block(&sent, wire, 0);
  assert(decode_request_range_block(&got, wire, 0) == 16);
  equal_request_range_block(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_request_range_block(&got, wire, 0) == 16);
  assert(encode_request_range_block(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_gap_fill_request_message();
  check_request_range_block();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
