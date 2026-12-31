// ltse/ltseequities/memo/LtseEquities_Memo_v1_12_Client.c
/*
 * Long-Term Stock Exchange Members Orders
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
 *   - a Reassemble rule
 *   - a length prefix framing what follows
 *   - the dispatch that chooses a message by its type
 *   - a block whose stated length holds more than its fields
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

/* ---- Common Header: 3 bytes -------------------------------------------------- */

/* Tcp Common Header */
typedef struct {
  uint8_t message_type;       /* byte 0 */
  uint8_t message_length[2];  /* bytes 1 to 2 */
} CommonHeader;

/* any Common Header at all: every byte one the checker chooses */
static void any_common_header(CommonHeader *record) {
  record->message_type = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
}

/* Common Header to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_common_header(const CommonHeader *record, uint8_t *wire, size_t at) {
  wire[at++] = record->message_type;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }

  return at;
}

/* Common Header off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_common_header(CommonHeader *record, const uint8_t *wire, size_t at) {
  record->message_type = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }

  return at;
}

/* every field of Common Header lies on the wire at its own offset */
static void lies_common_header(const CommonHeader *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->message_type);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 1 + i] == record->message_length[i]); }
}

/* what was read of Common Header is what was written, byte for byte */
static void equal_common_header(const CommonHeader *read, const CommonHeader *written) {
  assert(read->message_type == written->message_type);
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
}

/* Common Header: written and read back, then read and written back */
static void check_common_header(void) {
  CommonHeader sent;
  CommonHeader got;
  uint8_t wire[3];
  uint8_t again[3];

  any_common_header(&sent);
  assert(encode_common_header(&sent, wire, 0) == 3);
  lies_common_header(&sent, wire, 0);
  assert(decode_common_header(&got, wire, 0) == 3);
  equal_common_header(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_common_header(&got, wire, 0) == 3);
  assert(encode_common_header(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Replay Request Message: 20 bytes ---------------------------------------- */

/* Ltse Tcp Replay Request message */
typedef struct {
  uint8_t session_id[8];            /* bytes 0 to 7 */
  uint8_t next_sequence_number[8];  /* bytes 8 to 15 */
  uint8_t count[4];                 /* bytes 16 to 19 */
} ReplayRequestMessage;

/* any Replay Request Message at all: every byte one the checker chooses */
static void any_replay_request_message(ReplayRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->session_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->next_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->count[i] = arbitrary(); }
}

/* Replay Request Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_replay_request_message(const ReplayRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->session_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->next_sequence_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->count[i]; }

  return at;
}

/* Replay Request Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_replay_request_message(ReplayRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->session_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->next_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->count[i] = wire[at++]; }

  return at;
}

/* every field of Replay Request Message lies on the wire at its own offset */
static void lies_replay_request_message(const ReplayRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->next_sequence_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->count[i]); }
}

/* what was read of Replay Request Message is what was written, byte for byte */
static void equal_replay_request_message(const ReplayRequestMessage *read, const ReplayRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->session_id[i] == written->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->next_sequence_number[i] == written->next_sequence_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->count[i] == written->count[i]); }
}

/* Replay Request Message: written and read back, then read and written back */
static void check_replay_request_message(void) {
  ReplayRequestMessage sent;
  ReplayRequestMessage got;
  uint8_t wire[20];
  uint8_t again[20];

  any_replay_request_message(&sent);
  assert(encode_replay_request_message(&sent, wire, 0) == 20);
  lies_replay_request_message(&sent, wire, 0);
  assert(decode_replay_request_message(&got, wire, 0) == 20);
  equal_replay_request_message(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_replay_request_message(&got, wire, 0) == 20);
  assert(encode_replay_request_message(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Replay All Request Message: 8 bytes ------------------------------------- */

/* Ltse Tcp Replay All Request message */
typedef struct {
  uint8_t session_id[8];  /* bytes 0 to 7 */
} ReplayAllRequestMessage;

/* any Replay All Request Message at all: every byte one the checker chooses */
static void any_replay_all_request_message(ReplayAllRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->session_id[i] = arbitrary(); }
}

/* Replay All Request Message to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_replay_all_request_message(const ReplayAllRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->session_id[i]; }

  return at;
}

/* Replay All Request Message off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_replay_all_request_message(ReplayAllRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->session_id[i] = wire[at++]; }

  return at;
}

/* every field of Replay All Request Message lies on the wire at its own offset */
static void lies_replay_all_request_message(const ReplayAllRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->session_id[i]); }
}

/* what was read of Replay All Request Message is what was written, byte for byte */
static void equal_replay_all_request_message(const ReplayAllRequestMessage *read, const ReplayAllRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->session_id[i] == written->session_id[i]); }
}

/* Replay All Request Message: written and read back, then read and written back */
static void check_replay_all_request_message(void) {
  ReplayAllRequestMessage sent;
  ReplayAllRequestMessage got;
  uint8_t wire[8];
  uint8_t again[8];

  any_replay_all_request_message(&sent);
  assert(encode_replay_all_request_message(&sent, wire, 0) == 8);
  lies_replay_all_request_message(&sent, wire, 0);
  assert(decode_replay_all_request_message(&got, wire, 0) == 8);
  equal_replay_all_request_message(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_replay_all_request_message(&got, wire, 0) == 8);
  assert(encode_replay_all_request_message(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Stream Request Message: 16 bytes ---------------------------------------- */

/* Ltse Tcp Stream Request message */
typedef struct {
  uint8_t session_id[8];            /* bytes 0 to 7 */
  uint8_t next_sequence_number[8];  /* bytes 8 to 15 */
} StreamRequestMessage;

/* any Stream Request Message at all: every byte one the checker chooses */
static void any_stream_request_message(StreamRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->session_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->next_sequence_number[i] = arbitrary(); }
}

/* Stream Request Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_stream_request_message(const StreamRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->session_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->next_sequence_number[i]; }

  return at;
}

/* Stream Request Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_stream_request_message(StreamRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->session_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->next_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Stream Request Message lies on the wire at its own offset */
static void lies_stream_request_message(const StreamRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->next_sequence_number[i]); }
}

/* what was read of Stream Request Message is what was written, byte for byte */
static void equal_stream_request_message(const StreamRequestMessage *read, const StreamRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->session_id[i] == written->session_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->next_sequence_number[i] == written->next_sequence_number[i]); }
}

/* Stream Request Message: written and read back, then read and written back */
static void check_stream_request_message(void) {
  StreamRequestMessage sent;
  StreamRequestMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_stream_request_message(&sent);
  assert(encode_stream_request_message(&sent, wire, 0) == 16);
  lies_stream_request_message(&sent, wire, 0);
  assert(decode_stream_request_message(&got, wire, 0) == 16);
  equal_stream_request_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_stream_request_message(&got, wire, 0) == 16);
  assert(encode_stream_request_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sbe Header: 6 bytes ----------------------------------------------------- */

/* Sbe Header */
typedef struct {
  uint8_t block_length[2];  /* bytes 0 to 1 */
  uint8_t template_id;      /* byte 2 */
  uint8_t schema_id;        /* byte 3 */
  uint8_t version[2];       /* bytes 4 to 5 */
} SbeHeader;

/* any Sbe Header at all: every byte one the checker chooses */
static void any_sbe_header(SbeHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = arbitrary(); }
  record->template_id = arbitrary();
  record->schema_id = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
}

/* Sbe Header to the wire: 6 bytes from at, returning where the next byte goes */
static size_t encode_sbe_header(const SbeHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->block_length[i]; }
  wire[at++] = record->template_id;
  wire[at++] = record->schema_id;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }

  return at;
}

/* Sbe Header off the wire: 6 bytes from at, returning where the next byte lies */
static size_t decode_sbe_header(SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->block_length[i] = wire[at++]; }
  record->template_id = wire[at++];
  record->schema_id = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }

  return at;
}

/* every field of Sbe Header lies on the wire at its own offset */
static void lies_sbe_header(const SbeHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->block_length[i]); }
  assert(wire[at + 2] == record->template_id);
  assert(wire[at + 3] == record->schema_id);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->version[i]); }
}

/* what was read of Sbe Header is what was written, byte for byte */
static void equal_sbe_header(const SbeHeader *read, const SbeHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->block_length[i] == written->block_length[i]); }
  assert(read->template_id == written->template_id);
  assert(read->schema_id == written->schema_id);
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
}

/* Sbe Header: written and read back, then read and written back */
static void check_sbe_header(void) {
  SbeHeader sent;
  SbeHeader got;
  uint8_t wire[6];
  uint8_t again[6];

  any_sbe_header(&sent);
  assert(encode_sbe_header(&sent, wire, 0) == 6);
  lies_sbe_header(&sent, wire, 0);
  assert(decode_sbe_header(&got, wire, 0) == 6);
  equal_sbe_header(&got, &sent);

  for (size_t i = 0; i < 6; i++) { wire[i] = arbitrary(); }
  assert(decode_sbe_header(&got, wire, 0) == 6);
  assert(encode_sbe_header(&got, again, 0) == 6);
  for (size_t i = 0; i < 6; i++) { assert(again[i] == wire[i]); }
}

/* ---- New Order Single Message: 100 bytes ------------------------------------- */

/* NewOrderSingleMessage */
typedef struct {
  uint8_t cl_ord_id[16];              /* bytes 0 to 15 */
  uint8_t mpid_optional[4];           /* bytes 16 to 19 */
  uint8_t symbol[6];                  /* bytes 20 to 25 */
  uint8_t symbol_sfx[6];              /* bytes 26 to 31 */
  uint8_t side;                       /* byte 32 */
  uint8_t order_qty[4];               /* bytes 33 to 36 */
  uint8_t ord_type;                   /* byte 37 */
  uint8_t price[8];                   /* bytes 38 to 45 */
  uint8_t time_in_force;              /* byte 46 */
  uint8_t order_capacity;             /* byte 47 */
  uint8_t cust_order_capacity;        /* byte 48 */
  uint8_t exec_inst[2];               /* bytes 49 to 50 */
  uint8_t peg_offset_value[8];        /* bytes 51 to 58 */
  uint8_t peg_price_type;             /* byte 59 */
  uint8_t expire_time[8];             /* bytes 60 to 67 */
  uint8_t min_qty[4];                 /* bytes 68 to 71 */
  uint8_t display_qty[4];             /* bytes 72 to 75 */
  uint8_t display_method;             /* byte 76 */
  uint8_t reserve_replenish_timing;   /* byte 77 */
  uint8_t display_min_incr[4];        /* bytes 78 to 81 */
  uint8_t locate_reqd;                /* byte 82 */
  uint8_t reprice_frequency;          /* byte 83 */
  uint8_t reprice_behavior;           /* byte 84 */
  uint8_t cancel_group_id[2];         /* bytes 85 to 86 */
  uint8_t stp_group_id[2];            /* bytes 87 to 88 */
  uint8_t self_trade_prevention;      /* byte 89 */
  uint8_t risk_group_id[2];           /* bytes 90 to 91 */
  uint8_t link_id_optional[4];        /* bytes 92 to 95 */
  uint8_t locate_broker_optional[4];  /* bytes 96 to 99 */
} NewOrderSingleMessage;

/* any New Order Single Message at all: every byte one the checker chooses */
static void any_new_order_single_message(NewOrderSingleMessage *record) {
  for (size_t i = 0; i < 16; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->symbol_sfx[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  record->ord_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->time_in_force = arbitrary();
  record->order_capacity = arbitrary();
  record->cust_order_capacity = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->exec_inst[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->peg_offset_value[i] = arbitrary(); }
  record->peg_price_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  record->display_method = arbitrary();
  record->reserve_replenish_timing = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->display_min_incr[i] = arbitrary(); }
  record->locate_reqd = arbitrary();
  record->reprice_frequency = arbitrary();
  record->reprice_behavior = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->cancel_group_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->stp_group_id[i] = arbitrary(); }
  record->self_trade_prevention = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->risk_group_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->link_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->locate_broker_optional[i] = arbitrary(); }
}

/* New Order Single Message to the wire: 100 bytes from at, returning where the next byte goes */
static size_t encode_new_order_single_message(const NewOrderSingleMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid_optional[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->symbol_sfx[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  wire[at++] = record->ord_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->time_in_force;
  wire[at++] = record->order_capacity;
  wire[at++] = record->cust_order_capacity;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->exec_inst[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->peg_offset_value[i]; }
  wire[at++] = record->peg_price_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expire_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  wire[at++] = record->display_method;
  wire[at++] = record->reserve_replenish_timing;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_min_incr[i]; }
  wire[at++] = record->locate_reqd;
  wire[at++] = record->reprice_frequency;
  wire[at++] = record->reprice_behavior;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->cancel_group_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->stp_group_id[i]; }
  wire[at++] = record->self_trade_prevention;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->risk_group_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->link_id_optional[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->locate_broker_optional[i]; }

  return at;
}

/* New Order Single Message off the wire: 100 bytes from at, returning where the next byte lies */
static size_t decode_new_order_single_message(NewOrderSingleMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->symbol_sfx[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  record->ord_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->time_in_force = wire[at++];
  record->order_capacity = wire[at++];
  record->cust_order_capacity = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->exec_inst[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->peg_offset_value[i] = wire[at++]; }
  record->peg_price_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  record->display_method = wire[at++];
  record->reserve_replenish_timing = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->display_min_incr[i] = wire[at++]; }
  record->locate_reqd = wire[at++];
  record->reprice_frequency = wire[at++];
  record->reprice_behavior = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->cancel_group_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->stp_group_id[i] = wire[at++]; }
  record->self_trade_prevention = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->risk_group_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->link_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->locate_broker_optional[i] = wire[at++]; }

  return at;
}

/* every field of New Order Single Message lies on the wire at its own offset */
static void lies_new_order_single_message(const NewOrderSingleMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 0 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->mpid_optional[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 20 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 26 + i] == record->symbol_sfx[i]); }
  assert(wire[at + 32] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->order_qty[i]); }
  assert(wire[at + 37] == record->ord_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->price[i]); }
  assert(wire[at + 46] == record->time_in_force);
  assert(wire[at + 47] == record->order_capacity);
  assert(wire[at + 48] == record->cust_order_capacity);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 49 + i] == record->exec_inst[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 51 + i] == record->peg_offset_value[i]); }
  assert(wire[at + 59] == record->peg_price_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->expire_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 68 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 72 + i] == record->display_qty[i]); }
  assert(wire[at + 76] == record->display_method);
  assert(wire[at + 77] == record->reserve_replenish_timing);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 78 + i] == record->display_min_incr[i]); }
  assert(wire[at + 82] == record->locate_reqd);
  assert(wire[at + 83] == record->reprice_frequency);
  assert(wire[at + 84] == record->reprice_behavior);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 85 + i] == record->cancel_group_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 87 + i] == record->stp_group_id[i]); }
  assert(wire[at + 89] == record->self_trade_prevention);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 90 + i] == record->risk_group_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 92 + i] == record->link_id_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 96 + i] == record->locate_broker_optional[i]); }
}

/* what was read of New Order Single Message is what was written, byte for byte */
static void equal_new_order_single_message(const NewOrderSingleMessage *read, const NewOrderSingleMessage *written) {
  for (size_t i = 0; i < 16; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid_optional[i] == written->mpid_optional[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->symbol_sfx[i] == written->symbol_sfx[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  assert(read->ord_type == written->ord_type);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->time_in_force == written->time_in_force);
  assert(read->order_capacity == written->order_capacity);
  assert(read->cust_order_capacity == written->cust_order_capacity);
  for (size_t i = 0; i < 2; i++) { assert(read->exec_inst[i] == written->exec_inst[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->peg_offset_value[i] == written->peg_offset_value[i]); }
  assert(read->peg_price_type == written->peg_price_type);
  for (size_t i = 0; i < 8; i++) { assert(read->expire_time[i] == written->expire_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  assert(read->display_method == written->display_method);
  assert(read->reserve_replenish_timing == written->reserve_replenish_timing);
  for (size_t i = 0; i < 4; i++) { assert(read->display_min_incr[i] == written->display_min_incr[i]); }
  assert(read->locate_reqd == written->locate_reqd);
  assert(read->reprice_frequency == written->reprice_frequency);
  assert(read->reprice_behavior == written->reprice_behavior);
  for (size_t i = 0; i < 2; i++) { assert(read->cancel_group_id[i] == written->cancel_group_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->stp_group_id[i] == written->stp_group_id[i]); }
  assert(read->self_trade_prevention == written->self_trade_prevention);
  for (size_t i = 0; i < 2; i++) { assert(read->risk_group_id[i] == written->risk_group_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->link_id_optional[i] == written->link_id_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->locate_broker_optional[i] == written->locate_broker_optional[i]); }
}

/* New Order Single Message: written and read back, then read and written back */
static void check_new_order_single_message(void) {
  NewOrderSingleMessage sent;
  NewOrderSingleMessage got;
  uint8_t wire[100];
  uint8_t again[100];

  any_new_order_single_message(&sent);
  assert(encode_new_order_single_message(&sent, wire, 0) == 100);
  lies_new_order_single_message(&sent, wire, 0);
  assert(decode_new_order_single_message(&got, wire, 0) == 100);
  equal_new_order_single_message(&got, &sent);

  for (size_t i = 0; i < 100; i++) { wire[i] = arbitrary(); }
  assert(decode_new_order_single_message(&got, wire, 0) == 100);
  assert(encode_new_order_single_message(&got, again, 0) == 100);
  for (size_t i = 0; i < 100; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Replace Request Message: 71 bytes -------------------------- */

/* OrderCancelReplaceRequestMessage */
typedef struct {
  uint8_t orig_cl_ord_id[16];         /* bytes 0 to 15 */
  uint8_t cl_ord_id[16];              /* bytes 16 to 31 */
  uint8_t symbol[6];                  /* bytes 32 to 37 */
  uint8_t symbol_sfx[6];              /* bytes 38 to 43 */
  uint8_t side;                       /* byte 44 */
  uint8_t order_qty[4];               /* bytes 45 to 48 */
  uint8_t ord_type;                   /* byte 49 */
  uint8_t price[8];                   /* bytes 50 to 57 */
  uint8_t display_qty[4];             /* bytes 58 to 61 */
  uint8_t locate_reqd;                /* byte 62 */
  uint8_t link_id_optional[4];        /* bytes 63 to 66 */
  uint8_t locate_broker_optional[4];  /* bytes 67 to 70 */
} OrderCancelReplaceRequestMessage;

/* any Order Cancel Replace Request Message at all: every byte one the checker chooses */
static void any_order_cancel_replace_request_message(OrderCancelReplaceRequestMessage *record) {
  for (size_t i = 0; i < 16; i++) { record->orig_cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->symbol_sfx[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  record->ord_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  record->locate_reqd = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->link_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->locate_broker_optional[i] = arbitrary(); }
}

/* Order Cancel Replace Request Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_replace_request_message(const OrderCancelReplaceRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->orig_cl_ord_id[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->symbol_sfx[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  wire[at++] = record->ord_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  wire[at++] = record->locate_reqd;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->link_id_optional[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->locate_broker_optional[i]; }

  return at;
}

/* Order Cancel Replace Request Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_replace_request_message(OrderCancelReplaceRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { record->orig_cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->symbol_sfx[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  record->ord_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  record->locate_reqd = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->link_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->locate_broker_optional[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Replace Request Message lies on the wire at its own offset */
static void lies_order_cancel_replace_request_message(const OrderCancelReplaceRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 0 + i] == record->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 16 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 32 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 38 + i] == record->symbol_sfx[i]); }
  assert(wire[at + 44] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 45 + i] == record->order_qty[i]); }
  assert(wire[at + 49] == record->ord_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 50 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 58 + i] == record->display_qty[i]); }
  assert(wire[at + 62] == record->locate_reqd);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 63 + i] == record->link_id_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 67 + i] == record->locate_broker_optional[i]); }
}

/* what was read of Order Cancel Replace Request Message is what was written, byte for byte */
static void equal_order_cancel_replace_request_message(const OrderCancelReplaceRequestMessage *read, const OrderCancelReplaceRequestMessage *written) {
  for (size_t i = 0; i < 16; i++) { assert(read->orig_cl_ord_id[i] == written->orig_cl_ord_id[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->symbol_sfx[i] == written->symbol_sfx[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  assert(read->ord_type == written->ord_type);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  assert(read->locate_reqd == written->locate_reqd);
  for (size_t i = 0; i < 4; i++) { assert(read->link_id_optional[i] == written->link_id_optional[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->locate_broker_optional[i] == written->locate_broker_optional[i]); }
}

/* Order Cancel Replace Request Message: written and read back, then read and written back */
static void check_order_cancel_replace_request_message(void) {
  OrderCancelReplaceRequestMessage sent;
  OrderCancelReplaceRequestMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_order_cancel_replace_request_message(&sent);
  assert(encode_order_cancel_replace_request_message(&sent, wire, 0) == 71);
  lies_order_cancel_replace_request_message(&sent, wire, 0);
  assert(decode_order_cancel_replace_request_message(&got, wire, 0) == 71);
  equal_order_cancel_replace_request_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_replace_request_message(&got, wire, 0) == 71);
  assert(encode_order_cancel_replace_request_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Request Message: 52 bytes ---------------------------------- */

/* OrderCancelRequestMessage */
typedef struct {
  uint8_t orig_cl_ord_id_optional[16];  /* bytes 0 to 15 */
  uint8_t order_id_optional[8];         /* bytes 16 to 23 */
  uint8_t cl_ord_id[16];                /* bytes 24 to 39 */
  uint8_t symbol[6];                    /* bytes 40 to 45 */
  uint8_t symbol_sfx[6];                /* bytes 46 to 51 */
} OrderCancelRequestMessage;

/* any Order Cancel Request Message at all: every byte one the checker chooses */
static void any_order_cancel_request_message(OrderCancelRequestMessage *record) {
  for (size_t i = 0; i < 16; i++) { record->orig_cl_ord_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->symbol_sfx[i] = arbitrary(); }
}

/* Order Cancel Request Message to the wire: 52 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_request_message(const OrderCancelRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->orig_cl_ord_id_optional[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id_optional[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->symbol_sfx[i]; }

  return at;
}

/* Order Cancel Request Message off the wire: 52 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_request_message(OrderCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { record->orig_cl_ord_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id_optional[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->symbol_sfx[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Request Message lies on the wire at its own offset */
static void lies_order_cancel_request_message(const OrderCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 0 + i] == record->orig_cl_ord_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->order_id_optional[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 24 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 40 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 46 + i] == record->symbol_sfx[i]); }
}

/* what was read of Order Cancel Request Message is what was written, byte for byte */
static void equal_order_cancel_request_message(const OrderCancelRequestMessage *read, const OrderCancelRequestMessage *written) {
  for (size_t i = 0; i < 16; i++) { assert(read->orig_cl_ord_id_optional[i] == written->orig_cl_ord_id_optional[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id_optional[i] == written->order_id_optional[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->symbol_sfx[i] == written->symbol_sfx[i]); }
}

/* Order Cancel Request Message: written and read back, then read and written back */
static void check_order_cancel_request_message(void) {
  OrderCancelRequestMessage sent;
  OrderCancelRequestMessage got;
  uint8_t wire[52];
  uint8_t again[52];

  any_order_cancel_request_message(&sent);
  assert(encode_order_cancel_request_message(&sent, wire, 0) == 52);
  lies_order_cancel_request_message(&sent, wire, 0);
  assert(decode_order_cancel_request_message(&got, wire, 0) == 52);
  equal_order_cancel_request_message(&got, &sent);

  for (size_t i = 0; i < 52; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_request_message(&got, wire, 0) == 52);
  assert(encode_order_cancel_request_message(&got, again, 0) == 52);
  for (size_t i = 0; i < 52; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mass Cancel Request Message: 47 bytes ----------------------------------- */

/* MassCancelRequestMessage */
typedef struct {
  uint8_t cl_ord_id[16];         /* bytes 0 to 15 */
  uint8_t symbol[6];             /* bytes 16 to 21 */
  uint8_t symbol_sfx[6];         /* bytes 22 to 27 */
  uint8_t side_optional;         /* byte 28 */
  uint8_t lower_than_price[8];   /* bytes 29 to 36 */
  uint8_t higher_than_price[8];  /* bytes 37 to 44 */
  uint8_t cancel_group_id[2];    /* bytes 45 to 46 */
} MassCancelRequestMessage;

/* any Mass Cancel Request Message at all: every byte one the checker chooses */
static void any_mass_cancel_request_message(MassCancelRequestMessage *record) {
  for (size_t i = 0; i < 16; i++) { record->cl_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->symbol_sfx[i] = arbitrary(); }
  record->side_optional = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->lower_than_price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->higher_than_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->cancel_group_id[i] = arbitrary(); }
}

/* Mass Cancel Request Message to the wire: 47 bytes from at, returning where the next byte goes */
static size_t encode_mass_cancel_request_message(const MassCancelRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->cl_ord_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->symbol_sfx[i]; }
  wire[at++] = record->side_optional;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->lower_than_price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->higher_than_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->cancel_group_id[i]; }

  return at;
}

/* Mass Cancel Request Message off the wire: 47 bytes from at, returning where the next byte lies */
static size_t decode_mass_cancel_request_message(MassCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { record->cl_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->symbol_sfx[i] = wire[at++]; }
  record->side_optional = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->lower_than_price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->higher_than_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->cancel_group_id[i] = wire[at++]; }

  return at;
}

/* every field of Mass Cancel Request Message lies on the wire at its own offset */
static void lies_mass_cancel_request_message(const MassCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 0 + i] == record->cl_ord_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 16 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 22 + i] == record->symbol_sfx[i]); }
  assert(wire[at + 28] == record->side_optional);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->lower_than_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 37 + i] == record->higher_than_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 45 + i] == record->cancel_group_id[i]); }
}

/* what was read of Mass Cancel Request Message is what was written, byte for byte */
static void equal_mass_cancel_request_message(const MassCancelRequestMessage *read, const MassCancelRequestMessage *written) {
  for (size_t i = 0; i < 16; i++) { assert(read->cl_ord_id[i] == written->cl_ord_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->symbol_sfx[i] == written->symbol_sfx[i]); }
  assert(read->side_optional == written->side_optional);
  for (size_t i = 0; i < 8; i++) { assert(read->lower_than_price[i] == written->lower_than_price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->higher_than_price[i] == written->higher_than_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->cancel_group_id[i] == written->cancel_group_id[i]); }
}

/* Mass Cancel Request Message: written and read back, then read and written back */
static void check_mass_cancel_request_message(void) {
  MassCancelRequestMessage sent;
  MassCancelRequestMessage got;
  uint8_t wire[47];
  uint8_t again[47];

  any_mass_cancel_request_message(&sent);
  assert(encode_mass_cancel_request_message(&sent, wire, 0) == 47);
  lies_mass_cancel_request_message(&sent, wire, 0);
  assert(decode_mass_cancel_request_message(&got, wire, 0) == 47);
  equal_mass_cancel_request_message(&got, &sent);

  for (size_t i = 0; i < 47; i++) { wire[i] = arbitrary(); }
  assert(decode_mass_cancel_request_message(&got, wire, 0) == 47);
  assert(encode_mass_cancel_request_message(&got, again, 0) == 47);
  for (size_t i = 0; i < 47; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_common_header();
  check_replay_request_message();
  check_replay_all_request_message();
  check_stream_request_message();
  check_sbe_header();
  check_new_order_single_message();
  check_order_cancel_replace_request_message();
  check_order_cancel_request_message();
  check_mass_cancel_request_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
