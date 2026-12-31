// miax/pearlequities/expressorders/PearlEquities_ExpressOrders_v2_7_b.c
/*
 * Miami International Holdings Express Orders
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
 *   - a length prefix framing what follows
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

/* ---- Esesm Packet Header: 3 bytes -------------------------------------------- */

/* ESesM packet header */
typedef struct {
  uint8_t esesm_packet_length[2];  /* bytes 0 to 1 */
  uint8_t esesm_packet_type;       /* byte 2 */
} EsesmPacketHeader;

/* any Esesm Packet Header at all: every byte one the checker chooses */
static void any_esesm_packet_header(EsesmPacketHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->esesm_packet_length[i] = arbitrary(); }
  record->esesm_packet_type = arbitrary();
}

/* Esesm Packet Header to the wire: 3 bytes from at, returning where the next byte goes */
static size_t encode_esesm_packet_header(const EsesmPacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->esesm_packet_length[i]; }
  wire[at++] = record->esesm_packet_type;

  return at;
}

/* Esesm Packet Header off the wire: 3 bytes from at, returning where the next byte lies */
static size_t decode_esesm_packet_header(EsesmPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->esesm_packet_length[i] = wire[at++]; }
  record->esesm_packet_type = wire[at++];

  return at;
}

/* every field of Esesm Packet Header lies on the wire at its own offset */
static void lies_esesm_packet_header(const EsesmPacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->esesm_packet_length[i]); }
  assert(wire[at + 2] == record->esesm_packet_type);
}

/* what was read of Esesm Packet Header is what was written, byte for byte */
static void equal_esesm_packet_header(const EsesmPacketHeader *read, const EsesmPacketHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->esesm_packet_length[i] == written->esesm_packet_length[i]); }
  assert(read->esesm_packet_type == written->esesm_packet_type);
}

/* Esesm Packet Header: written and read back, then read and written back */
static void check_esesm_packet_header(void) {
  EsesmPacketHeader sent;
  EsesmPacketHeader got;
  uint8_t wire[3];
  uint8_t again[3];

  any_esesm_packet_header(&sent);
  assert(encode_esesm_packet_header(&sent, wire, 0) == 3);
  lies_esesm_packet_header(&sent, wire, 0);
  assert(decode_esesm_packet_header(&got, wire, 0) == 3);
  equal_esesm_packet_header(&got, &sent);

  for (size_t i = 0; i < 3; i++) { wire[i] = arbitrary(); }
  assert(decode_esesm_packet_header(&got, wire, 0) == 3);
  assert(encode_esesm_packet_header(&got, again, 0) == 3);
  for (size_t i = 0; i < 3; i++) { assert(again[i] == wire[i]); }
}

/* ---- Symbol Update Message: 59 bytes ----------------------------------------- */

/* used to disseminate all security symbols traded on MIAX Pearl Equities for the current session */
typedef struct {
  uint8_t matching_engine_time[8];  /* bytes 0 to 7 */
  uint8_t symbol_id[4];             /* bytes 8 to 11 */
  uint8_t ticker_symbol[11];        /* bytes 12 to 22 */
  uint8_t reserved_1;               /* byte 23 */
  uint8_t test_security_indicator;  /* byte 24 */
  uint8_t second_reserved_1;        /* byte 25 */
  uint8_t lot_size[4];              /* bytes 26 to 29 */
  uint8_t opening_time[8];          /* bytes 30 to 37 */
  uint8_t closing_time[8];          /* bytes 38 to 45 */
  uint8_t primary_market_code;      /* byte 46 */
  uint8_t reserved_12[12];          /* bytes 47 to 58 */
} SymbolUpdateMessage;

/* any Symbol Update Message at all: every byte one the checker chooses */
static void any_symbol_update_message(SymbolUpdateMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->ticker_symbol[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  record->test_security_indicator = arbitrary();
  record->second_reserved_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->lot_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->opening_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->closing_time[i] = arbitrary(); }
  record->primary_market_code = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = arbitrary(); }
}

/* Symbol Update Message to the wire: 59 bytes from at, returning where the next byte goes */
static size_t encode_symbol_update_message(const SymbolUpdateMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->matching_engine_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->ticker_symbol[i]; }
  wire[at++] = record->reserved_1;
  wire[at++] = record->test_security_indicator;
  wire[at++] = record->second_reserved_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->lot_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->opening_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->closing_time[i]; }
  wire[at++] = record->primary_market_code;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->reserved_12[i]; }

  return at;
}

/* Symbol Update Message off the wire: 59 bytes from at, returning where the next byte lies */
static size_t decode_symbol_update_message(SymbolUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->ticker_symbol[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  record->test_security_indicator = wire[at++];
  record->second_reserved_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->lot_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->opening_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->closing_time[i] = wire[at++]; }
  record->primary_market_code = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = wire[at++]; }

  return at;
}

/* every field of Symbol Update Message lies on the wire at its own offset */
static void lies_symbol_update_message(const SymbolUpdateMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 12 + i] == record->ticker_symbol[i]); }
  assert(wire[at + 23] == record->reserved_1);
  assert(wire[at + 24] == record->test_security_indicator);
  assert(wire[at + 25] == record->second_reserved_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->lot_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->opening_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 38 + i] == record->closing_time[i]); }
  assert(wire[at + 46] == record->primary_market_code);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 47 + i] == record->reserved_12[i]); }
}

/* what was read of Symbol Update Message is what was written, byte for byte */
static void equal_symbol_update_message(const SymbolUpdateMessage *read, const SymbolUpdateMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->matching_engine_time[i] == written->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->ticker_symbol[i] == written->ticker_symbol[i]); }
  assert(read->reserved_1 == written->reserved_1);
  assert(read->test_security_indicator == written->test_security_indicator);
  assert(read->second_reserved_1 == written->second_reserved_1);
  for (size_t i = 0; i < 4; i++) { assert(read->lot_size[i] == written->lot_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->opening_time[i] == written->opening_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->closing_time[i] == written->closing_time[i]); }
  assert(read->primary_market_code == written->primary_market_code);
  for (size_t i = 0; i < 12; i++) { assert(read->reserved_12[i] == written->reserved_12[i]); }
}

/* Symbol Update Message: written and read back, then read and written back */
static void check_symbol_update_message(void) {
  SymbolUpdateMessage sent;
  SymbolUpdateMessage got;
  uint8_t wire[59];
  uint8_t again[59];

  any_symbol_update_message(&sent);
  assert(encode_symbol_update_message(&sent, wire, 0) == 59);
  lies_symbol_update_message(&sent, wire, 0);
  assert(decode_symbol_update_message(&got, wire, 0) == 59);
  equal_symbol_update_message(&got, &sent);

  for (size_t i = 0; i < 59; i++) { wire[i] = arbitrary(); }
  assert(decode_symbol_update_message(&got, wire, 0) == 59);
  assert(encode_symbol_update_message(&got, again, 0) == 59);
  for (size_t i = 0; i < 59; i++) { assert(again[i] == wire[i]); }
}

/* ---- New Order Response Message: 67 bytes ------------------------------------ */

/* provides an acknowledgement for a New Order Request accepted by MIAX Pearl Equities */
typedef struct {
  uint8_t matching_engine_time[8];  /* bytes 0 to 7 */
  uint8_t mpid[4];                  /* bytes 8 to 11 */
  uint8_t client_order_id[20];      /* bytes 12 to 31 */
  uint8_t symbol_id[4];             /* bytes 32 to 35 */
  uint8_t order_id[8];              /* bytes 36 to 43 */
  uint8_t price[8];                 /* bytes 44 to 51 */
  uint8_t size[4];                  /* bytes 52 to 55 */
  uint8_t order_status;             /* byte 56 */
  uint8_t reserved_10[10];          /* bytes 57 to 66 */
} NewOrderResponseMessage;

/* any New Order Response Message at all: every byte one the checker chooses */
static void any_new_order_response_message(NewOrderResponseMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  record->order_status = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* New Order Response Message to the wire: 67 bytes from at, returning where the next byte goes */
static size_t encode_new_order_response_message(const NewOrderResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->matching_engine_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  wire[at++] = record->order_status;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* New Order Response Message off the wire: 67 bytes from at, returning where the next byte lies */
static size_t decode_new_order_response_message(NewOrderResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  record->order_status = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of New Order Response Message lies on the wire at its own offset */
static void lies_new_order_response_message(const NewOrderResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->size[i]); }
  assert(wire[at + 56] == record->order_status);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 57 + i] == record->reserved_10[i]); }
}

/* what was read of New Order Response Message is what was written, byte for byte */
static void equal_new_order_response_message(const NewOrderResponseMessage *read, const NewOrderResponseMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->matching_engine_time[i] == written->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  assert(read->order_status == written->order_status);
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* New Order Response Message: written and read back, then read and written back */
static void check_new_order_response_message(void) {
  NewOrderResponseMessage sent;
  NewOrderResponseMessage got;
  uint8_t wire[67];
  uint8_t again[67];

  any_new_order_response_message(&sent);
  assert(encode_new_order_response_message(&sent, wire, 0) == 67);
  lies_new_order_response_message(&sent, wire, 0);
  assert(decode_new_order_response_message(&got, wire, 0) == 67);
  equal_new_order_response_message(&got, &sent);

  for (size_t i = 0; i < 67; i++) { wire[i] = arbitrary(); }
  assert(decode_new_order_response_message(&got, wire, 0) == 67);
  assert(encode_new_order_response_message(&got, again, 0) == 67);
  for (size_t i = 0; i < 67; i++) { assert(again[i] == wire[i]); }
}

/* ---- Modify Order Response Message: 87 bytes --------------------------------- */

/* This message format provides acknowledgement for a Modify Order Request accepted by MIAX Pearl Equities */
typedef struct {
  uint8_t matching_engine_time[8];       /* bytes 0 to 7 */
  uint8_t mpid[4];                       /* bytes 8 to 11 */
  uint8_t client_order_id[20];           /* bytes 12 to 31 */
  uint8_t original_client_order_id[20];  /* bytes 32 to 51 */
  uint8_t symbol_id[4];                  /* bytes 52 to 55 */
  uint8_t order_id[8];                   /* bytes 56 to 63 */
  uint8_t leaves_qty[4];                 /* bytes 64 to 67 */
  uint8_t price[8];                      /* bytes 68 to 75 */
  uint8_t modify_status;                 /* byte 76 */
  uint8_t reserved_10[10];               /* bytes 77 to 86 */
} ModifyOrderResponseMessage;

/* any Modify Order Response Message at all: every byte one the checker chooses */
static void any_modify_order_response_message(ModifyOrderResponseMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->modify_status = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* Modify Order Response Message to the wire: 87 bytes from at, returning where the next byte goes */
static size_t encode_modify_order_response_message(const ModifyOrderResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->matching_engine_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->original_client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->modify_status;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* Modify Order Response Message off the wire: 87 bytes from at, returning where the next byte lies */
static size_t decode_modify_order_response_message(ModifyOrderResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->modify_status = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of Modify Order Response Message lies on the wire at its own offset */
static void lies_modify_order_response_message(const ModifyOrderResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 32 + i] == record->original_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 64 + i] == record->leaves_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 68 + i] == record->price[i]); }
  assert(wire[at + 76] == record->modify_status);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 77 + i] == record->reserved_10[i]); }
}

/* what was read of Modify Order Response Message is what was written, byte for byte */
static void equal_modify_order_response_message(const ModifyOrderResponseMessage *read, const ModifyOrderResponseMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->matching_engine_time[i] == written->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->original_client_order_id[i] == written->original_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->modify_status == written->modify_status);
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* Modify Order Response Message: written and read back, then read and written back */
static void check_modify_order_response_message(void) {
  ModifyOrderResponseMessage sent;
  ModifyOrderResponseMessage got;
  uint8_t wire[87];
  uint8_t again[87];

  any_modify_order_response_message(&sent);
  assert(encode_modify_order_response_message(&sent, wire, 0) == 87);
  lies_modify_order_response_message(&sent, wire, 0);
  assert(decode_modify_order_response_message(&got, wire, 0) == 87);
  equal_modify_order_response_message(&got, &sent);

  for (size_t i = 0; i < 87; i++) { wire[i] = arbitrary(); }
  assert(decode_modify_order_response_message(&got, wire, 0) == 87);
  assert(encode_modify_order_response_message(&got, again, 0) == 87);
  for (size_t i = 0; i < 87; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cancel Order Response Message: 79 bytes --------------------------------- */

/* This message format provides response to an Order Cancel Request */
typedef struct {
  uint8_t matching_engine_time[8];       /* bytes 0 to 7 */
  uint8_t mpid[4];                       /* bytes 8 to 11 */
  uint8_t client_order_id[20];           /* bytes 12 to 31 */
  uint8_t original_client_order_id[20];  /* bytes 32 to 51 */
  uint8_t symbol_id[4];                  /* bytes 52 to 55 */
  uint8_t order_id[8];                   /* bytes 56 to 63 */
  uint8_t leaves_qty[4];                 /* bytes 64 to 67 */
  uint8_t cancel_status;                 /* byte 68 */
  uint8_t reserved_10[10];               /* bytes 69 to 78 */
} CancelOrderResponseMessage;

/* any Cancel Order Response Message at all: every byte one the checker chooses */
static void any_cancel_order_response_message(CancelOrderResponseMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = arbitrary(); }
  record->cancel_status = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* Cancel Order Response Message to the wire: 79 bytes from at, returning where the next byte goes */
static size_t encode_cancel_order_response_message(const CancelOrderResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->matching_engine_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->original_client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_qty[i]; }
  wire[at++] = record->cancel_status;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* Cancel Order Response Message off the wire: 79 bytes from at, returning where the next byte lies */
static size_t decode_cancel_order_response_message(CancelOrderResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = wire[at++]; }
  record->cancel_status = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of Cancel Order Response Message lies on the wire at its own offset */
static void lies_cancel_order_response_message(const CancelOrderResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 32 + i] == record->original_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 64 + i] == record->leaves_qty[i]); }
  assert(wire[at + 68] == record->cancel_status);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 69 + i] == record->reserved_10[i]); }
}

/* what was read of Cancel Order Response Message is what was written, byte for byte */
static void equal_cancel_order_response_message(const CancelOrderResponseMessage *read, const CancelOrderResponseMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->matching_engine_time[i] == written->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->original_client_order_id[i] == written->original_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
  assert(read->cancel_status == written->cancel_status);
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* Cancel Order Response Message: written and read back, then read and written back */
static void check_cancel_order_response_message(void) {
  CancelOrderResponseMessage sent;
  CancelOrderResponseMessage got;
  uint8_t wire[79];
  uint8_t again[79];

  any_cancel_order_response_message(&sent);
  assert(encode_cancel_order_response_message(&sent, wire, 0) == 79);
  lies_cancel_order_response_message(&sent, wire, 0);
  assert(decode_cancel_order_response_message(&got, wire, 0) == 79);
  equal_cancel_order_response_message(&got, &sent);

  for (size_t i = 0; i < 79; i++) { wire[i] = arbitrary(); }
  assert(decode_cancel_order_response_message(&got, wire, 0) == 79);
  assert(encode_cancel_order_response_message(&got, again, 0) == 79);
  for (size_t i = 0; i < 79; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cancel Order By Exchange Order Id Response Message: 59 bytes ------------ */

/* Cancel Order by Exchange Order ID Response */
typedef struct {
  uint8_t matching_engine_time[8];             /* bytes 0 to 7 */
  uint8_t mpid[4];                             /* bytes 8 to 11 */
  uint8_t client_order_id[20];                 /* bytes 12 to 31 */
  uint8_t symbol_id[4];                        /* bytes 32 to 35 */
  uint8_t order_id[8];                         /* bytes 36 to 43 */
  uint8_t leaves_qty[4];                       /* bytes 44 to 47 */
  uint8_t cancel_by_exchange_order_id_status;  /* byte 48 */
  uint8_t reserved_10[10];                     /* bytes 49 to 58 */
} CancelOrderByExchangeOrderIdResponseMessage;

/* any Cancel Order By Exchange Order Id Response Message at all: every byte one the checker chooses */
static void any_cancel_order_by_exchange_order_id_response_message(CancelOrderByExchangeOrderIdResponseMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = arbitrary(); }
  record->cancel_by_exchange_order_id_status = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* Cancel Order By Exchange Order Id Response Message to the wire: 59 bytes from at, returning where the next byte goes */
static size_t encode_cancel_order_by_exchange_order_id_response_message(const CancelOrderByExchangeOrderIdResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->matching_engine_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_qty[i]; }
  wire[at++] = record->cancel_by_exchange_order_id_status;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* Cancel Order By Exchange Order Id Response Message off the wire: 59 bytes from at, returning where the next byte lies */
static size_t decode_cancel_order_by_exchange_order_id_response_message(CancelOrderByExchangeOrderIdResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = wire[at++]; }
  record->cancel_by_exchange_order_id_status = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of Cancel Order By Exchange Order Id Response Message lies on the wire at its own offset */
static void lies_cancel_order_by_exchange_order_id_response_message(const CancelOrderByExchangeOrderIdResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->leaves_qty[i]); }
  assert(wire[at + 48] == record->cancel_by_exchange_order_id_status);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 49 + i] == record->reserved_10[i]); }
}

/* what was read of Cancel Order By Exchange Order Id Response Message is what was written, byte for byte */
static void equal_cancel_order_by_exchange_order_id_response_message(const CancelOrderByExchangeOrderIdResponseMessage *read, const CancelOrderByExchangeOrderIdResponseMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->matching_engine_time[i] == written->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
  assert(read->cancel_by_exchange_order_id_status == written->cancel_by_exchange_order_id_status);
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* Cancel Order By Exchange Order Id Response Message: written and read back, then read and written back */
static void check_cancel_order_by_exchange_order_id_response_message(void) {
  CancelOrderByExchangeOrderIdResponseMessage sent;
  CancelOrderByExchangeOrderIdResponseMessage got;
  uint8_t wire[59];
  uint8_t again[59];

  any_cancel_order_by_exchange_order_id_response_message(&sent);
  assert(encode_cancel_order_by_exchange_order_id_response_message(&sent, wire, 0) == 59);
  lies_cancel_order_by_exchange_order_id_response_message(&sent, wire, 0);
  assert(decode_cancel_order_by_exchange_order_id_response_message(&got, wire, 0) == 59);
  equal_cancel_order_by_exchange_order_id_response_message(&got, &sent);

  for (size_t i = 0; i < 59; i++) { wire[i] = arbitrary(); }
  assert(decode_cancel_order_by_exchange_order_id_response_message(&got, wire, 0) == 59);
  assert(encode_cancel_order_by_exchange_order_id_response_message(&got, again, 0) == 59);
  for (size_t i = 0; i < 59; i++) { assert(again[i] == wire[i]); }
}

/* ---- System State Notification Message: 26 bytes ----------------------------- */

/* This message is published whenever system state events take place */
typedef struct {
  uint8_t matching_engine_time[8];  /* bytes 0 to 7 */
  uint8_t meo_version[8];           /* bytes 8 to 15 */
  uint8_t session_id;               /* byte 16 */
  uint8_t system_status;            /* byte 17 */
  uint8_t reserved_8[8];            /* bytes 18 to 25 */
} SystemStateNotificationMessage;

/* any System State Notification Message at all: every byte one the checker chooses */
static void any_system_state_notification_message(SystemStateNotificationMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->meo_version[i] = arbitrary(); }
  record->session_id = arbitrary();
  record->system_status = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
}

/* System State Notification Message to the wire: 26 bytes from at, returning where the next byte goes */
static size_t encode_system_state_notification_message(const SystemStateNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->matching_engine_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->meo_version[i]; }
  wire[at++] = record->session_id;
  wire[at++] = record->system_status;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }

  return at;
}

/* System State Notification Message off the wire: 26 bytes from at, returning where the next byte lies */
static size_t decode_system_state_notification_message(SystemStateNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->meo_version[i] = wire[at++]; }
  record->session_id = wire[at++];
  record->system_status = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }

  return at;
}

/* every field of System State Notification Message lies on the wire at its own offset */
static void lies_system_state_notification_message(const SystemStateNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->matching_engine_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->meo_version[i]); }
  assert(wire[at + 16] == record->session_id);
  assert(wire[at + 17] == record->system_status);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 18 + i] == record->reserved_8[i]); }
}

/* what was read of System State Notification Message is what was written, byte for byte */
static void equal_system_state_notification_message(const SystemStateNotificationMessage *read, const SystemStateNotificationMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->matching_engine_time[i] == written->matching_engine_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->meo_version[i] == written->meo_version[i]); }
  assert(read->session_id == written->session_id);
  assert(read->system_status == written->system_status);
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
}

/* System State Notification Message: written and read back, then read and written back */
static void check_system_state_notification_message(void) {
  SystemStateNotificationMessage sent;
  SystemStateNotificationMessage got;
  uint8_t wire[26];
  uint8_t again[26];

  any_system_state_notification_message(&sent);
  assert(encode_system_state_notification_message(&sent, wire, 0) == 26);
  lies_system_state_notification_message(&sent, wire, 0);
  assert(decode_system_state_notification_message(&got, wire, 0) == 26);
  equal_system_state_notification_message(&got, &sent);

  for (size_t i = 0; i < 26; i++) { wire[i] = arbitrary(); }
  assert(decode_system_state_notification_message(&got, wire, 0) == 26);
  assert(encode_system_state_notification_message(&got, again, 0) == 26);
  for (size_t i = 0; i < 26; i++) { assert(again[i] == wire[i]); }
}

/* ---- New Order Notification Message: 137 bytes ------------------------------- */

/* This message is published whenever New Order Request is accepted by MIAX Pearl Equities exchange */
typedef struct {
  uint8_t matching_engine_time[8];              /* bytes 0 to 7 */
  uint8_t mpid[4];                              /* bytes 8 to 11 */
  uint8_t order_id[8];                          /* bytes 12 to 19 */
  uint8_t client_order_id[20];                  /* bytes 20 to 39 */
  uint8_t symbol_id[4];                         /* bytes 40 to 43 */
  uint8_t price[8];                             /* bytes 44 to 51 */
  uint8_t size[4];                              /* bytes 52 to 55 */
  uint8_t new_order_instructions[2];            /* bytes 56 to 57 */
  uint8_t time_in_force;                        /* byte 58 */
  uint8_t order_type;                           /* byte 59 */
  uint8_t price_sliding_and_reprice_frequency;  /* byte 60 */
  uint8_t self_trade_protection;                /* byte 61 */
  uint8_t self_trade_protection_group;          /* byte 62 */
  uint8_t routing;                              /* byte 63 */
  uint8_t trading_collar_dollar_value[8];       /* bytes 64 to 71 */
  uint8_t capacity;                             /* byte 72 */
  uint8_t account[16];                          /* bytes 73 to 88 */
  uint8_t clearing_account[4];                  /* bytes 89 to 92 */
  uint8_t min_qty[4];                           /* bytes 93 to 96 */
  uint8_t max_floor_qty[4];                     /* bytes 97 to 100 */
  uint8_t display_range_qty[4];                 /* bytes 101 to 104 */
  uint8_t peg_offset[8];                        /* bytes 105 to 112 */
  uint8_t locate_account[4];                    /* bytes 113 to 116 */
  uint8_t purge_group;                          /* byte 117 */
  uint8_t original_order_capacity;              /* byte 118 */
  uint8_t order_expiry_time[8];                 /* bytes 119 to 126 */
  uint8_t reserved_10[10];                      /* bytes 127 to 136 */
} NewOrderNotificationMessage;

/* any New Order Notification Message at all: every byte one the checker chooses */
static void any_new_order_notification_message(NewOrderNotificationMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->new_order_instructions[i] = arbitrary(); }
  record->time_in_force = arbitrary();
  record->order_type = arbitrary();
  record->price_sliding_and_reprice_frequency = arbitrary();
  record->self_trade_protection = arbitrary();
  record->self_trade_protection_group = arbitrary();
  record->routing = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->trading_collar_dollar_value[i] = arbitrary(); }
  record->capacity = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->account[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_account[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->max_floor_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_range_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->peg_offset[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->locate_account[i] = arbitrary(); }
  record->purge_group = arbitrary();
  record->original_order_capacity = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->order_expiry_time[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* New Order Notification Message to the wire: 137 bytes from at, returning where the next byte goes */
static size_t encode_new_order_notification_message(const NewOrderNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->matching_engine_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->new_order_instructions[i]; }
  wire[at++] = record->time_in_force;
  wire[at++] = record->order_type;
  wire[at++] = record->price_sliding_and_reprice_frequency;
  wire[at++] = record->self_trade_protection;
  wire[at++] = record->self_trade_protection_group;
  wire[at++] = record->routing;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_collar_dollar_value[i]; }
  wire[at++] = record->capacity;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->account[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_account[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->max_floor_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_range_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->peg_offset[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->locate_account[i]; }
  wire[at++] = record->purge_group;
  wire[at++] = record->original_order_capacity;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_expiry_time[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* New Order Notification Message off the wire: 137 bytes from at, returning where the next byte lies */
static size_t decode_new_order_notification_message(NewOrderNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->new_order_instructions[i] = wire[at++]; }
  record->time_in_force = wire[at++];
  record->order_type = wire[at++];
  record->price_sliding_and_reprice_frequency = wire[at++];
  record->self_trade_protection = wire[at++];
  record->self_trade_protection_group = wire[at++];
  record->routing = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->trading_collar_dollar_value[i] = wire[at++]; }
  record->capacity = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->account[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_account[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->max_floor_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_range_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->peg_offset[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->locate_account[i] = wire[at++]; }
  record->purge_group = wire[at++];
  record->original_order_capacity = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->order_expiry_time[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of New Order Notification Message lies on the wire at its own offset */
static void lies_new_order_notification_message(const NewOrderNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 20 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 56 + i] == record->new_order_instructions[i]); }
  assert(wire[at + 58] == record->time_in_force);
  assert(wire[at + 59] == record->order_type);
  assert(wire[at + 60] == record->price_sliding_and_reprice_frequency);
  assert(wire[at + 61] == record->self_trade_protection);
  assert(wire[at + 62] == record->self_trade_protection_group);
  assert(wire[at + 63] == record->routing);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 64 + i] == record->trading_collar_dollar_value[i]); }
  assert(wire[at + 72] == record->capacity);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 73 + i] == record->account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 89 + i] == record->clearing_account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 93 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 97 + i] == record->max_floor_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 101 + i] == record->display_range_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 105 + i] == record->peg_offset[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 113 + i] == record->locate_account[i]); }
  assert(wire[at + 117] == record->purge_group);
  assert(wire[at + 118] == record->original_order_capacity);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 119 + i] == record->order_expiry_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 127 + i] == record->reserved_10[i]); }
}

/* what was read of New Order Notification Message is what was written, byte for byte */
static void equal_new_order_notification_message(const NewOrderNotificationMessage *read, const NewOrderNotificationMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->matching_engine_time[i] == written->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->new_order_instructions[i] == written->new_order_instructions[i]); }
  assert(read->time_in_force == written->time_in_force);
  assert(read->order_type == written->order_type);
  assert(read->price_sliding_and_reprice_frequency == written->price_sliding_and_reprice_frequency);
  assert(read->self_trade_protection == written->self_trade_protection);
  assert(read->self_trade_protection_group == written->self_trade_protection_group);
  assert(read->routing == written->routing);
  for (size_t i = 0; i < 8; i++) { assert(read->trading_collar_dollar_value[i] == written->trading_collar_dollar_value[i]); }
  assert(read->capacity == written->capacity);
  for (size_t i = 0; i < 16; i++) { assert(read->account[i] == written->account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_account[i] == written->clearing_account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->max_floor_qty[i] == written->max_floor_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_range_qty[i] == written->display_range_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->peg_offset[i] == written->peg_offset[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->locate_account[i] == written->locate_account[i]); }
  assert(read->purge_group == written->purge_group);
  assert(read->original_order_capacity == written->original_order_capacity);
  for (size_t i = 0; i < 8; i++) { assert(read->order_expiry_time[i] == written->order_expiry_time[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* New Order Notification Message: written and read back, then read and written back */
static void check_new_order_notification_message(void) {
  NewOrderNotificationMessage sent;
  NewOrderNotificationMessage got;
  uint8_t wire[137];
  uint8_t again[137];

  any_new_order_notification_message(&sent);
  assert(encode_new_order_notification_message(&sent, wire, 0) == 137);
  lies_new_order_notification_message(&sent, wire, 0);
  assert(decode_new_order_notification_message(&got, wire, 0) == 137);
  equal_new_order_notification_message(&got, &sent);

  for (size_t i = 0; i < 137; i++) { wire[i] = arbitrary(); }
  assert(decode_new_order_notification_message(&got, wire, 0) == 137);
  assert(encode_new_order_notification_message(&got, again, 0) == 137);
  for (size_t i = 0; i < 137; i++) { assert(again[i] == wire[i]); }
}

/* ---- Modify Order Notification Message: 121 bytes ---------------------------- */

/* This message is published whenever a Modify Order Request is accepted by MIAX Pearl Equities */
typedef struct {
  uint8_t matching_engine_time[8];       /* bytes 0 to 7 */
  uint8_t mpid[4];                       /* bytes 8 to 11 */
  uint8_t client_order_id[20];           /* bytes 12 to 31 */
  uint8_t original_client_order_id[20];  /* bytes 32 to 51 */
  uint8_t symbol_id[4];                  /* bytes 52 to 55 */
  uint8_t order_id[8];                   /* bytes 56 to 63 */
  uint8_t price[8];                      /* bytes 64 to 71 */
  uint8_t size[4];                       /* bytes 72 to 75 */
  uint8_t leaves_qty[4];                 /* bytes 76 to 79 */
  uint8_t modify_order_instructions;     /* byte 80 */
  uint8_t min_qty[4];                    /* bytes 81 to 84 */
  uint8_t max_floor_qty[4];              /* bytes 85 to 88 */
  uint8_t pending_modify_status;         /* byte 89 */
  uint8_t pending_reject_reason;         /* byte 90 */
  uint8_t locate_account[4];             /* bytes 91 to 94 */
  uint8_t time_in_force;                 /* byte 95 */
  uint8_t order_expiry_time[8];          /* bytes 96 to 103 */
  uint8_t reserved_17[17];               /* bytes 104 to 120 */
} ModifyOrderNotificationMessage;

/* any Modify Order Notification Message at all: every byte one the checker chooses */
static void any_modify_order_notification_message(ModifyOrderNotificationMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = arbitrary(); }
  record->modify_order_instructions = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->max_floor_qty[i] = arbitrary(); }
  record->pending_modify_status = arbitrary();
  record->pending_reject_reason = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->locate_account[i] = arbitrary(); }
  record->time_in_force = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->order_expiry_time[i] = arbitrary(); }
  for (size_t i = 0; i < 17; i++) { record->reserved_17[i] = arbitrary(); }
}

/* Modify Order Notification Message to the wire: 121 bytes from at, returning where the next byte goes */
static size_t encode_modify_order_notification_message(const ModifyOrderNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->matching_engine_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->original_client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_qty[i]; }
  wire[at++] = record->modify_order_instructions;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->max_floor_qty[i]; }
  wire[at++] = record->pending_modify_status;
  wire[at++] = record->pending_reject_reason;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->locate_account[i]; }
  wire[at++] = record->time_in_force;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_expiry_time[i]; }
  for (size_t i = 0; i < 17; i++) { wire[at++] = record->reserved_17[i]; }

  return at;
}

/* Modify Order Notification Message off the wire: 121 bytes from at, returning where the next byte lies */
static size_t decode_modify_order_notification_message(ModifyOrderNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = wire[at++]; }
  record->modify_order_instructions = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->max_floor_qty[i] = wire[at++]; }
  record->pending_modify_status = wire[at++];
  record->pending_reject_reason = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->locate_account[i] = wire[at++]; }
  record->time_in_force = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->order_expiry_time[i] = wire[at++]; }
  for (size_t i = 0; i < 17; i++) { record->reserved_17[i] = wire[at++]; }

  return at;
}

/* every field of Modify Order Notification Message lies on the wire at its own offset */
static void lies_modify_order_notification_message(const ModifyOrderNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 32 + i] == record->original_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 64 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 72 + i] == record->size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 76 + i] == record->leaves_qty[i]); }
  assert(wire[at + 80] == record->modify_order_instructions);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 81 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 85 + i] == record->max_floor_qty[i]); }
  assert(wire[at + 89] == record->pending_modify_status);
  assert(wire[at + 90] == record->pending_reject_reason);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 91 + i] == record->locate_account[i]); }
  assert(wire[at + 95] == record->time_in_force);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 96 + i] == record->order_expiry_time[i]); }
  for (size_t i = 0; i < 17; i++) { assert(wire[at + 104 + i] == record->reserved_17[i]); }
}

/* what was read of Modify Order Notification Message is what was written, byte for byte */
static void equal_modify_order_notification_message(const ModifyOrderNotificationMessage *read, const ModifyOrderNotificationMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->matching_engine_time[i] == written->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->original_client_order_id[i] == written->original_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
  assert(read->modify_order_instructions == written->modify_order_instructions);
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->max_floor_qty[i] == written->max_floor_qty[i]); }
  assert(read->pending_modify_status == written->pending_modify_status);
  assert(read->pending_reject_reason == written->pending_reject_reason);
  for (size_t i = 0; i < 4; i++) { assert(read->locate_account[i] == written->locate_account[i]); }
  assert(read->time_in_force == written->time_in_force);
  for (size_t i = 0; i < 8; i++) { assert(read->order_expiry_time[i] == written->order_expiry_time[i]); }
  for (size_t i = 0; i < 17; i++) { assert(read->reserved_17[i] == written->reserved_17[i]); }
}

/* Modify Order Notification Message: written and read back, then read and written back */
static void check_modify_order_notification_message(void) {
  ModifyOrderNotificationMessage sent;
  ModifyOrderNotificationMessage got;
  uint8_t wire[121];
  uint8_t again[121];

  any_modify_order_notification_message(&sent);
  assert(encode_modify_order_notification_message(&sent, wire, 0) == 121);
  lies_modify_order_notification_message(&sent, wire, 0);
  assert(decode_modify_order_notification_message(&got, wire, 0) == 121);
  equal_modify_order_notification_message(&got, &sent);

  for (size_t i = 0; i < 121; i++) { wire[i] = arbitrary(); }
  assert(decode_modify_order_notification_message(&got, wire, 0) == 121);
  assert(encode_modify_order_notification_message(&got, again, 0) == 121);
  for (size_t i = 0; i < 121; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cancel Reduce Size Order Notification Message: 71 bytes ----------------- */

/* This is the message format that will be used when Cancel Order Request is accepted by MIAX Pearl Equities or when unsolicited order cancels or order size reductions are to be notified to firms */
typedef struct {
  uint8_t matching_engine_time[8];  /* bytes 0 to 7 */
  uint8_t mpid[4];                  /* bytes 8 to 11 */
  uint8_t client_order_id[20];      /* bytes 12 to 31 */
  uint8_t symbol_id[4];             /* bytes 32 to 35 */
  uint8_t order_id[8];              /* bytes 36 to 43 */
  uint8_t leaves_qty[4];            /* bytes 44 to 47 */
  uint8_t cancel_reason;            /* byte 48 */
  uint8_t last_price[8];            /* bytes 49 to 56 */
  uint8_t last_size[4];             /* bytes 57 to 60 */
  uint8_t pending_cancel_status;    /* byte 61 */
  uint8_t pending_reject_reason;    /* byte 62 */
  uint8_t reserved_8[8];            /* bytes 63 to 70 */
} CancelReduceSizeOrderNotificationMessage;

/* any Cancel Reduce Size Order Notification Message at all: every byte one the checker chooses */
static void any_cancel_reduce_size_order_notification_message(CancelReduceSizeOrderNotificationMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = arbitrary(); }
  record->cancel_reason = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->last_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_size[i] = arbitrary(); }
  record->pending_cancel_status = arbitrary();
  record->pending_reject_reason = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
}

/* Cancel Reduce Size Order Notification Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_cancel_reduce_size_order_notification_message(const CancelReduceSizeOrderNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->matching_engine_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_qty[i]; }
  wire[at++] = record->cancel_reason;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_size[i]; }
  wire[at++] = record->pending_cancel_status;
  wire[at++] = record->pending_reject_reason;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }

  return at;
}

/* Cancel Reduce Size Order Notification Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_cancel_reduce_size_order_notification_message(CancelReduceSizeOrderNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = wire[at++]; }
  record->cancel_reason = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->last_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_size[i] = wire[at++]; }
  record->pending_cancel_status = wire[at++];
  record->pending_reject_reason = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }

  return at;
}

/* every field of Cancel Reduce Size Order Notification Message lies on the wire at its own offset */
static void lies_cancel_reduce_size_order_notification_message(const CancelReduceSizeOrderNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->leaves_qty[i]); }
  assert(wire[at + 48] == record->cancel_reason);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 49 + i] == record->last_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 57 + i] == record->last_size[i]); }
  assert(wire[at + 61] == record->pending_cancel_status);
  assert(wire[at + 62] == record->pending_reject_reason);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 63 + i] == record->reserved_8[i]); }
}

/* what was read of Cancel Reduce Size Order Notification Message is what was written, byte for byte */
static void equal_cancel_reduce_size_order_notification_message(const CancelReduceSizeOrderNotificationMessage *read, const CancelReduceSizeOrderNotificationMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->matching_engine_time[i] == written->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
  assert(read->cancel_reason == written->cancel_reason);
  for (size_t i = 0; i < 8; i++) { assert(read->last_price[i] == written->last_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_size[i] == written->last_size[i]); }
  assert(read->pending_cancel_status == written->pending_cancel_status);
  assert(read->pending_reject_reason == written->pending_reject_reason);
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
}

/* Cancel Reduce Size Order Notification Message: written and read back, then read and written back */
static void check_cancel_reduce_size_order_notification_message(void) {
  CancelReduceSizeOrderNotificationMessage sent;
  CancelReduceSizeOrderNotificationMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_cancel_reduce_size_order_notification_message(&sent);
  assert(encode_cancel_reduce_size_order_notification_message(&sent, wire, 0) == 71);
  lies_cancel_reduce_size_order_notification_message(&sent, wire, 0);
  assert(decode_cancel_reduce_size_order_notification_message(&got, wire, 0) == 71);
  equal_cancel_reduce_size_order_notification_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_cancel_reduce_size_order_notification_message(&got, wire, 0) == 71);
  assert(encode_cancel_reduce_size_order_notification_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Price Update Notification Message: 58 bytes ----------------------- */

/* This is the message format that will be used to notify firms about order reprices */
typedef struct {
  uint8_t matching_engine_time[8];  /* bytes 0 to 7 */
  uint8_t symbol_id[4];             /* bytes 8 to 11 */
  uint8_t order_id[8];              /* bytes 12 to 19 */
  uint8_t client_order_id[20];      /* bytes 20 to 39 */
  uint8_t working_price[8];         /* bytes 40 to 47 */
  uint8_t nbbo_indicator;           /* byte 48 */
  uint8_t reserved_9[9];            /* bytes 49 to 57 */
} OrderPriceUpdateNotificationMessage;

/* any Order Price Update Notification Message at all: every byte one the checker chooses */
static void any_order_price_update_notification_message(OrderPriceUpdateNotificationMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->working_price[i] = arbitrary(); }
  record->nbbo_indicator = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->reserved_9[i] = arbitrary(); }
}

/* Order Price Update Notification Message to the wire: 58 bytes from at, returning where the next byte goes */
static size_t encode_order_price_update_notification_message(const OrderPriceUpdateNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->matching_engine_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->working_price[i]; }
  wire[at++] = record->nbbo_indicator;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->reserved_9[i]; }

  return at;
}

/* Order Price Update Notification Message off the wire: 58 bytes from at, returning where the next byte lies */
static size_t decode_order_price_update_notification_message(OrderPriceUpdateNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->working_price[i] = wire[at++]; }
  record->nbbo_indicator = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->reserved_9[i] = wire[at++]; }

  return at;
}

/* every field of Order Price Update Notification Message lies on the wire at its own offset */
static void lies_order_price_update_notification_message(const OrderPriceUpdateNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 20 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->working_price[i]); }
  assert(wire[at + 48] == record->nbbo_indicator);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 49 + i] == record->reserved_9[i]); }
}

/* what was read of Order Price Update Notification Message is what was written, byte for byte */
static void equal_order_price_update_notification_message(const OrderPriceUpdateNotificationMessage *read, const OrderPriceUpdateNotificationMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->matching_engine_time[i] == written->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->working_price[i] == written->working_price[i]); }
  assert(read->nbbo_indicator == written->nbbo_indicator);
  for (size_t i = 0; i < 9; i++) { assert(read->reserved_9[i] == written->reserved_9[i]); }
}

/* Order Price Update Notification Message: written and read back, then read and written back */
static void check_order_price_update_notification_message(void) {
  OrderPriceUpdateNotificationMessage sent;
  OrderPriceUpdateNotificationMessage got;
  uint8_t wire[58];
  uint8_t again[58];

  any_order_price_update_notification_message(&sent);
  assert(encode_order_price_update_notification_message(&sent, wire, 0) == 58);
  lies_order_price_update_notification_message(&sent, wire, 0);
  assert(decode_order_price_update_notification_message(&got, wire, 0) == 58);
  equal_order_price_update_notification_message(&got, &sent);

  for (size_t i = 0; i < 58; i++) { wire[i] = arbitrary(); }
  assert(decode_order_price_update_notification_message(&got, wire, 0) == 58);
  assert(encode_order_price_update_notification_message(&got, again, 0) == 58);
  for (size_t i = 0; i < 58; i++) { assert(again[i] == wire[i]); }
}

/* ---- Reserve Order Replenishment Notification Message: 42 bytes -------------- */

/* This is the message format that will be used to notify firms of their Reserve order replenishment events */
typedef struct {
  uint8_t matching_engine_time[8];  /* bytes 0 to 7 */
  uint8_t symbol_id[4];             /* bytes 8 to 11 */
  uint8_t order_id[8];              /* bytes 12 to 19 */
  uint8_t secondary_order_id[8];    /* bytes 20 to 27 */
  uint8_t display_qty[4];           /* bytes 28 to 31 */
  uint8_t reserved_10[10];          /* bytes 32 to 41 */
} ReserveOrderReplenishmentNotificationMessage;

/* any Reserve Order Replenishment Notification Message at all: every byte one the checker chooses */
static void any_reserve_order_replenishment_notification_message(ReserveOrderReplenishmentNotificationMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* Reserve Order Replenishment Notification Message to the wire: 42 bytes from at, returning where the next byte goes */
static size_t encode_reserve_order_replenishment_notification_message(const ReserveOrderReplenishmentNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->matching_engine_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->secondary_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* Reserve Order Replenishment Notification Message off the wire: 42 bytes from at, returning where the next byte lies */
static size_t decode_reserve_order_replenishment_notification_message(ReserveOrderReplenishmentNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of Reserve Order Replenishment Notification Message lies on the wire at its own offset */
static void lies_reserve_order_replenishment_notification_message(const ReserveOrderReplenishmentNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->secondary_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 32 + i] == record->reserved_10[i]); }
}

/* what was read of Reserve Order Replenishment Notification Message is what was written, byte for byte */
static void equal_reserve_order_replenishment_notification_message(const ReserveOrderReplenishmentNotificationMessage *read, const ReserveOrderReplenishmentNotificationMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->matching_engine_time[i] == written->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->secondary_order_id[i] == written->secondary_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* Reserve Order Replenishment Notification Message: written and read back, then read and written back */
static void check_reserve_order_replenishment_notification_message(void) {
  ReserveOrderReplenishmentNotificationMessage sent;
  ReserveOrderReplenishmentNotificationMessage got;
  uint8_t wire[42];
  uint8_t again[42];

  any_reserve_order_replenishment_notification_message(&sent);
  assert(encode_reserve_order_replenishment_notification_message(&sent, wire, 0) == 42);
  lies_reserve_order_replenishment_notification_message(&sent, wire, 0);
  assert(decode_reserve_order_replenishment_notification_message(&got, wire, 0) == 42);
  equal_reserve_order_replenishment_notification_message(&got, &sent);

  for (size_t i = 0; i < 42; i++) { wire[i] = arbitrary(); }
  assert(decode_reserve_order_replenishment_notification_message(&got, wire, 0) == 42);
  assert(encode_reserve_order_replenishment_notification_message(&got, again, 0) == 42);
  for (size_t i = 0; i < 42; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Notification Message: 103 bytes ------------------------------- */

/* This message format will be used to notify the firms of their order executions, trade corrections and cancellations */
typedef struct {
  uint8_t matching_engine_time[8];           /* bytes 0 to 7 */
  uint8_t mpid[4];                           /* bytes 8 to 11 */
  uint8_t symbol_id[4];                      /* bytes 12 to 15 */
  uint8_t client_order_id[20];               /* bytes 16 to 35 */
  uint8_t trade_id[8];                       /* bytes 36 to 43 */
  uint8_t execution_id[8];                   /* bytes 44 to 51 */
  uint8_t correction_number;                 /* byte 52 */
  uint8_t trade_status;                      /* byte 53 */
  uint8_t last_price[8];                     /* bytes 54 to 61 */
  uint8_t last_size[4];                      /* bytes 62 to 65 */
  uint8_t execution_order_instructions[2];   /* bytes 66 to 67 */
  uint8_t reserved_1;                        /* byte 68 */
  uint8_t executing_trading_center;          /* byte 69 */
  uint8_t secondary_order_id[8];             /* bytes 70 to 77 */
  uint8_t liquidity_indicator[3];            /* bytes 78 to 80 */
  uint8_t locate_account[4];                 /* bytes 81 to 84 */
  uint8_t original_order_capacity;           /* byte 85 */
  uint8_t additional_liquidity_indicator;    /* byte 86 */
  uint8_t executing_trading_center_mpid[4];  /* bytes 87 to 90 */
  uint8_t reserved_12[12];                   /* bytes 91 to 102 */
} ExecutionNotificationMessage;

/* any Execution Notification Message at all: every byte one the checker chooses */
static void any_execution_notification_message(ExecutionNotificationMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = arbitrary(); }
  record->correction_number = arbitrary();
  record->trade_status = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->last_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_size[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->execution_order_instructions[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  record->executing_trading_center = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->liquidity_indicator[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->locate_account[i] = arbitrary(); }
  record->original_order_capacity = arbitrary();
  record->additional_liquidity_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->executing_trading_center_mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = arbitrary(); }
}

/* Execution Notification Message to the wire: 103 bytes from at, returning where the next byte goes */
static size_t encode_execution_notification_message(const ExecutionNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->matching_engine_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->execution_id[i]; }
  wire[at++] = record->correction_number;
  wire[at++] = record->trade_status;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->last_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_size[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->execution_order_instructions[i]; }
  wire[at++] = record->reserved_1;
  wire[at++] = record->executing_trading_center;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->secondary_order_id[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->liquidity_indicator[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->locate_account[i]; }
  wire[at++] = record->original_order_capacity;
  wire[at++] = record->additional_liquidity_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executing_trading_center_mpid[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->reserved_12[i]; }

  return at;
}

/* Execution Notification Message off the wire: 103 bytes from at, returning where the next byte lies */
static size_t decode_execution_notification_message(ExecutionNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->execution_id[i] = wire[at++]; }
  record->correction_number = wire[at++];
  record->trade_status = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->last_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_size[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->execution_order_instructions[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  record->executing_trading_center = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->secondary_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->liquidity_indicator[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->locate_account[i] = wire[at++]; }
  record->original_order_capacity = wire[at++];
  record->additional_liquidity_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->executing_trading_center_mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->reserved_12[i] = wire[at++]; }

  return at;
}

/* every field of Execution Notification Message lies on the wire at its own offset */
static void lies_execution_notification_message(const ExecutionNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 16 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->trade_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 44 + i] == record->execution_id[i]); }
  assert(wire[at + 52] == record->correction_number);
  assert(wire[at + 53] == record->trade_status);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 54 + i] == record->last_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 62 + i] == record->last_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 66 + i] == record->execution_order_instructions[i]); }
  assert(wire[at + 68] == record->reserved_1);
  assert(wire[at + 69] == record->executing_trading_center);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 70 + i] == record->secondary_order_id[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 78 + i] == record->liquidity_indicator[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 81 + i] == record->locate_account[i]); }
  assert(wire[at + 85] == record->original_order_capacity);
  assert(wire[at + 86] == record->additional_liquidity_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 87 + i] == record->executing_trading_center_mpid[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 91 + i] == record->reserved_12[i]); }
}

/* what was read of Execution Notification Message is what was written, byte for byte */
static void equal_execution_notification_message(const ExecutionNotificationMessage *read, const ExecutionNotificationMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->matching_engine_time[i] == written->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_id[i] == written->trade_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->execution_id[i] == written->execution_id[i]); }
  assert(read->correction_number == written->correction_number);
  assert(read->trade_status == written->trade_status);
  for (size_t i = 0; i < 8; i++) { assert(read->last_price[i] == written->last_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_size[i] == written->last_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->execution_order_instructions[i] == written->execution_order_instructions[i]); }
  assert(read->reserved_1 == written->reserved_1);
  assert(read->executing_trading_center == written->executing_trading_center);
  for (size_t i = 0; i < 8; i++) { assert(read->secondary_order_id[i] == written->secondary_order_id[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->liquidity_indicator[i] == written->liquidity_indicator[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->locate_account[i] == written->locate_account[i]); }
  assert(read->original_order_capacity == written->original_order_capacity);
  assert(read->additional_liquidity_indicator == written->additional_liquidity_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->executing_trading_center_mpid[i] == written->executing_trading_center_mpid[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->reserved_12[i] == written->reserved_12[i]); }
}

/* Execution Notification Message: written and read back, then read and written back */
static void check_execution_notification_message(void) {
  ExecutionNotificationMessage sent;
  ExecutionNotificationMessage got;
  uint8_t wire[103];
  uint8_t again[103];

  any_execution_notification_message(&sent);
  assert(encode_execution_notification_message(&sent, wire, 0) == 103);
  lies_execution_notification_message(&sent, wire, 0);
  assert(decode_execution_notification_message(&got, wire, 0) == 103);
  equal_execution_notification_message(&got, &sent);

  for (size_t i = 0; i < 103; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_notification_message(&got, wire, 0) == 103);
  assert(encode_execution_notification_message(&got, again, 0) == 103);
  for (size_t i = 0; i < 103; i++) { assert(again[i] == wire[i]); }
}

/* ---- New Order Request Message: 129 bytes ------------------------------------ */

/* Firms can use this format to send a single New Order Request */
typedef struct {
  uint8_t reserved_8[8];                        /* bytes 0 to 7 */
  uint8_t mpid[4];                              /* bytes 8 to 11 */
  uint8_t client_order_id[20];                  /* bytes 12 to 31 */
  uint8_t symbol_id[4];                         /* bytes 32 to 35 */
  uint8_t price[8];                             /* bytes 36 to 43 */
  uint8_t size[4];                              /* bytes 44 to 47 */
  uint8_t new_order_instructions[2];            /* bytes 48 to 49 */
  uint8_t time_in_force;                        /* byte 50 */
  uint8_t order_type;                           /* byte 51 */
  uint8_t price_sliding_and_reprice_frequency;  /* byte 52 */
  uint8_t self_trade_protection;                /* byte 53 */
  uint8_t self_trade_protection_group;          /* byte 54 */
  uint8_t routing;                              /* byte 55 */
  uint8_t trading_collar_dollar_value[8];       /* bytes 56 to 63 */
  uint8_t capacity;                             /* byte 64 */
  uint8_t account[16];                          /* bytes 65 to 80 */
  uint8_t clearing_account[4];                  /* bytes 81 to 84 */
  uint8_t min_qty[4];                           /* bytes 85 to 88 */
  uint8_t max_floor_qty[4];                     /* bytes 89 to 92 */
  uint8_t display_range_qty[4];                 /* bytes 93 to 96 */
  uint8_t peg_offset[8];                        /* bytes 97 to 104 */
  uint8_t locate_account[4];                    /* bytes 105 to 108 */
  uint8_t purge_group;                          /* byte 109 */
  uint8_t order_expiry_time[8];                 /* bytes 110 to 117 */
  uint8_t reserved_11[11];                      /* bytes 118 to 128 */
} NewOrderRequestMessage;

/* any New Order Request Message at all: every byte one the checker chooses */
static void any_new_order_request_message(NewOrderRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->new_order_instructions[i] = arbitrary(); }
  record->time_in_force = arbitrary();
  record->order_type = arbitrary();
  record->price_sliding_and_reprice_frequency = arbitrary();
  record->self_trade_protection = arbitrary();
  record->self_trade_protection_group = arbitrary();
  record->routing = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->trading_collar_dollar_value[i] = arbitrary(); }
  record->capacity = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->account[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->clearing_account[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->max_floor_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_range_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->peg_offset[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->locate_account[i] = arbitrary(); }
  record->purge_group = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->order_expiry_time[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->reserved_11[i] = arbitrary(); }
}

/* New Order Request Message to the wire: 129 bytes from at, returning where the next byte goes */
static size_t encode_new_order_request_message(const NewOrderRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->new_order_instructions[i]; }
  wire[at++] = record->time_in_force;
  wire[at++] = record->order_type;
  wire[at++] = record->price_sliding_and_reprice_frequency;
  wire[at++] = record->self_trade_protection;
  wire[at++] = record->self_trade_protection_group;
  wire[at++] = record->routing;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trading_collar_dollar_value[i]; }
  wire[at++] = record->capacity;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->account[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->clearing_account[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->max_floor_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_range_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->peg_offset[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->locate_account[i]; }
  wire[at++] = record->purge_group;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_expiry_time[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->reserved_11[i]; }

  return at;
}

/* New Order Request Message off the wire: 129 bytes from at, returning where the next byte lies */
static size_t decode_new_order_request_message(NewOrderRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->new_order_instructions[i] = wire[at++]; }
  record->time_in_force = wire[at++];
  record->order_type = wire[at++];
  record->price_sliding_and_reprice_frequency = wire[at++];
  record->self_trade_protection = wire[at++];
  record->self_trade_protection_group = wire[at++];
  record->routing = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->trading_collar_dollar_value[i] = wire[at++]; }
  record->capacity = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->account[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->clearing_account[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->max_floor_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_range_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->peg_offset[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->locate_account[i] = wire[at++]; }
  record->purge_group = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->order_expiry_time[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->reserved_11[i] = wire[at++]; }

  return at;
}

/* every field of New Order Request Message lies on the wire at its own offset */
static void lies_new_order_request_message(const NewOrderRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 48 + i] == record->new_order_instructions[i]); }
  assert(wire[at + 50] == record->time_in_force);
  assert(wire[at + 51] == record->order_type);
  assert(wire[at + 52] == record->price_sliding_and_reprice_frequency);
  assert(wire[at + 53] == record->self_trade_protection);
  assert(wire[at + 54] == record->self_trade_protection_group);
  assert(wire[at + 55] == record->routing);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->trading_collar_dollar_value[i]); }
  assert(wire[at + 64] == record->capacity);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 65 + i] == record->account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 81 + i] == record->clearing_account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 85 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 89 + i] == record->max_floor_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 93 + i] == record->display_range_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 97 + i] == record->peg_offset[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 105 + i] == record->locate_account[i]); }
  assert(wire[at + 109] == record->purge_group);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 110 + i] == record->order_expiry_time[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 118 + i] == record->reserved_11[i]); }
}

/* what was read of New Order Request Message is what was written, byte for byte */
static void equal_new_order_request_message(const NewOrderRequestMessage *read, const NewOrderRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->new_order_instructions[i] == written->new_order_instructions[i]); }
  assert(read->time_in_force == written->time_in_force);
  assert(read->order_type == written->order_type);
  assert(read->price_sliding_and_reprice_frequency == written->price_sliding_and_reprice_frequency);
  assert(read->self_trade_protection == written->self_trade_protection);
  assert(read->self_trade_protection_group == written->self_trade_protection_group);
  assert(read->routing == written->routing);
  for (size_t i = 0; i < 8; i++) { assert(read->trading_collar_dollar_value[i] == written->trading_collar_dollar_value[i]); }
  assert(read->capacity == written->capacity);
  for (size_t i = 0; i < 16; i++) { assert(read->account[i] == written->account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->clearing_account[i] == written->clearing_account[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->max_floor_qty[i] == written->max_floor_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_range_qty[i] == written->display_range_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->peg_offset[i] == written->peg_offset[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->locate_account[i] == written->locate_account[i]); }
  assert(read->purge_group == written->purge_group);
  for (size_t i = 0; i < 8; i++) { assert(read->order_expiry_time[i] == written->order_expiry_time[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->reserved_11[i] == written->reserved_11[i]); }
}

/* New Order Request Message: written and read back, then read and written back */
static void check_new_order_request_message(void) {
  NewOrderRequestMessage sent;
  NewOrderRequestMessage got;
  uint8_t wire[129];
  uint8_t again[129];

  any_new_order_request_message(&sent);
  assert(encode_new_order_request_message(&sent, wire, 0) == 129);
  lies_new_order_request_message(&sent, wire, 0);
  assert(decode_new_order_request_message(&got, wire, 0) == 129);
  equal_new_order_request_message(&got, &sent);

  for (size_t i = 0; i < 129; i++) { wire[i] = arbitrary(); }
  assert(decode_new_order_request_message(&got, wire, 0) == 129);
  assert(encode_new_order_request_message(&got, again, 0) == 129);
  for (size_t i = 0; i < 129; i++) { assert(again[i] == wire[i]); }
}

/* ---- Modify Order Request Message: 109 bytes --------------------------------- */

/* Firms can use this format to send a request to modify a resting order */
typedef struct {
  uint8_t reserved_8[8];                 /* bytes 0 to 7 */
  uint8_t mpid[4];                       /* bytes 8 to 11 */
  uint8_t client_order_id[20];           /* bytes 12 to 31 */
  uint8_t original_client_order_id[20];  /* bytes 32 to 51 */
  uint8_t symbol_id[4];                  /* bytes 52 to 55 */
  uint8_t price[8];                      /* bytes 56 to 63 */
  uint8_t size[4];                       /* bytes 64 to 67 */
  uint8_t modify_order_instructions;     /* byte 68 */
  uint8_t min_qty[4];                    /* bytes 69 to 72 */
  uint8_t max_floor_qty[4];              /* bytes 73 to 76 */
  uint8_t locate_account[4];             /* bytes 77 to 80 */
  uint8_t time_in_force;                 /* byte 81 */
  uint8_t order_expiry_time[8];          /* bytes 82 to 89 */
  uint8_t reserved_19[19];               /* bytes 90 to 108 */
} ModifyOrderRequestMessage;

/* any Modify Order Request Message at all: every byte one the checker chooses */
static void any_modify_order_request_message(ModifyOrderRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->size[i] = arbitrary(); }
  record->modify_order_instructions = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->max_floor_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->locate_account[i] = arbitrary(); }
  record->time_in_force = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->order_expiry_time[i] = arbitrary(); }
  for (size_t i = 0; i < 19; i++) { record->reserved_19[i] = arbitrary(); }
}

/* Modify Order Request Message to the wire: 109 bytes from at, returning where the next byte goes */
static size_t encode_modify_order_request_message(const ModifyOrderRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->original_client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->size[i]; }
  wire[at++] = record->modify_order_instructions;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->max_floor_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->locate_account[i]; }
  wire[at++] = record->time_in_force;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_expiry_time[i]; }
  for (size_t i = 0; i < 19; i++) { wire[at++] = record->reserved_19[i]; }

  return at;
}

/* Modify Order Request Message off the wire: 109 bytes from at, returning where the next byte lies */
static size_t decode_modify_order_request_message(ModifyOrderRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->size[i] = wire[at++]; }
  record->modify_order_instructions = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->max_floor_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->locate_account[i] = wire[at++]; }
  record->time_in_force = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->order_expiry_time[i] = wire[at++]; }
  for (size_t i = 0; i < 19; i++) { record->reserved_19[i] = wire[at++]; }

  return at;
}

/* every field of Modify Order Request Message lies on the wire at its own offset */
static void lies_modify_order_request_message(const ModifyOrderRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 32 + i] == record->original_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 56 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 64 + i] == record->size[i]); }
  assert(wire[at + 68] == record->modify_order_instructions);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 69 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 73 + i] == record->max_floor_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 77 + i] == record->locate_account[i]); }
  assert(wire[at + 81] == record->time_in_force);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 82 + i] == record->order_expiry_time[i]); }
  for (size_t i = 0; i < 19; i++) { assert(wire[at + 90 + i] == record->reserved_19[i]); }
}

/* what was read of Modify Order Request Message is what was written, byte for byte */
static void equal_modify_order_request_message(const ModifyOrderRequestMessage *read, const ModifyOrderRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->original_client_order_id[i] == written->original_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->size[i] == written->size[i]); }
  assert(read->modify_order_instructions == written->modify_order_instructions);
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->max_floor_qty[i] == written->max_floor_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->locate_account[i] == written->locate_account[i]); }
  assert(read->time_in_force == written->time_in_force);
  for (size_t i = 0; i < 8; i++) { assert(read->order_expiry_time[i] == written->order_expiry_time[i]); }
  for (size_t i = 0; i < 19; i++) { assert(read->reserved_19[i] == written->reserved_19[i]); }
}

/* Modify Order Request Message: written and read back, then read and written back */
static void check_modify_order_request_message(void) {
  ModifyOrderRequestMessage sent;
  ModifyOrderRequestMessage got;
  uint8_t wire[109];
  uint8_t again[109];

  any_modify_order_request_message(&sent);
  assert(encode_modify_order_request_message(&sent, wire, 0) == 109);
  lies_modify_order_request_message(&sent, wire, 0);
  assert(decode_modify_order_request_message(&got, wire, 0) == 109);
  equal_modify_order_request_message(&got, &sent);

  for (size_t i = 0; i < 109; i++) { wire[i] = arbitrary(); }
  assert(decode_modify_order_request_message(&got, wire, 0) == 109);
  assert(encode_modify_order_request_message(&got, again, 0) == 109);
  for (size_t i = 0; i < 109; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cancel Order Request Message: 66 bytes ---------------------------------- */

/* Firms can use this format to send a cancel request for a resting order */
typedef struct {
  uint8_t reserved_8[8];                 /* bytes 0 to 7 */
  uint8_t mpid[4];                       /* bytes 8 to 11 */
  uint8_t client_order_id[20];           /* bytes 12 to 31 */
  uint8_t original_client_order_id[20];  /* bytes 32 to 51 */
  uint8_t symbol_id[4];                  /* bytes 52 to 55 */
  uint8_t reserved_10[10];               /* bytes 56 to 65 */
} CancelOrderRequestMessage;

/* any Cancel Order Request Message at all: every byte one the checker chooses */
static void any_cancel_order_request_message(CancelOrderRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* Cancel Order Request Message to the wire: 66 bytes from at, returning where the next byte goes */
static size_t encode_cancel_order_request_message(const CancelOrderRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->original_client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* Cancel Order Request Message off the wire: 66 bytes from at, returning where the next byte lies */
static size_t decode_cancel_order_request_message(CancelOrderRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of Cancel Order Request Message lies on the wire at its own offset */
static void lies_cancel_order_request_message(const CancelOrderRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 32 + i] == record->original_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 56 + i] == record->reserved_10[i]); }
}

/* what was read of Cancel Order Request Message is what was written, byte for byte */
static void equal_cancel_order_request_message(const CancelOrderRequestMessage *read, const CancelOrderRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->original_client_order_id[i] == written->original_client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* Cancel Order Request Message: written and read back, then read and written back */
static void check_cancel_order_request_message(void) {
  CancelOrderRequestMessage sent;
  CancelOrderRequestMessage got;
  uint8_t wire[66];
  uint8_t again[66];

  any_cancel_order_request_message(&sent);
  assert(encode_cancel_order_request_message(&sent, wire, 0) == 66);
  lies_cancel_order_request_message(&sent, wire, 0);
  assert(decode_cancel_order_request_message(&got, wire, 0) == 66);
  equal_cancel_order_request_message(&got, &sent);

  for (size_t i = 0; i < 66; i++) { wire[i] = arbitrary(); }
  assert(decode_cancel_order_request_message(&got, wire, 0) == 66);
  assert(encode_cancel_order_request_message(&got, again, 0) == 66);
  for (size_t i = 0; i < 66; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cancel Order By Exchange Order Id Request Message: 54 bytes ------------- */

/* Firms can use this format to send a cancel request for a resting order using Exchange assigned Order ID */
typedef struct {
  uint8_t reserved_8[8];        /* bytes 0 to 7 */
  uint8_t mpid[4];              /* bytes 8 to 11 */
  uint8_t client_order_id[20];  /* bytes 12 to 31 */
  uint8_t order_id[8];          /* bytes 32 to 39 */
  uint8_t symbol_id[4];         /* bytes 40 to 43 */
  uint8_t reserved_10[10];      /* bytes 44 to 53 */
} CancelOrderByExchangeOrderIdRequestMessage;

/* any Cancel Order By Exchange Order Id Request Message at all: every byte one the checker chooses */
static void any_cancel_order_by_exchange_order_id_request_message(CancelOrderByExchangeOrderIdRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* Cancel Order By Exchange Order Id Request Message to the wire: 54 bytes from at, returning where the next byte goes */
static size_t encode_cancel_order_by_exchange_order_id_request_message(const CancelOrderByExchangeOrderIdRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* Cancel Order By Exchange Order Id Request Message off the wire: 54 bytes from at, returning where the next byte lies */
static size_t decode_cancel_order_by_exchange_order_id_request_message(CancelOrderByExchangeOrderIdRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of Cancel Order By Exchange Order Id Request Message lies on the wire at its own offset */
static void lies_cancel_order_by_exchange_order_id_request_message(const CancelOrderByExchangeOrderIdRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 32 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->symbol_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 44 + i] == record->reserved_10[i]); }
}

/* what was read of Cancel Order By Exchange Order Id Request Message is what was written, byte for byte */
static void equal_cancel_order_by_exchange_order_id_request_message(const CancelOrderByExchangeOrderIdRequestMessage *read, const CancelOrderByExchangeOrderIdRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* Cancel Order By Exchange Order Id Request Message: written and read back, then read and written back */
static void check_cancel_order_by_exchange_order_id_request_message(void) {
  CancelOrderByExchangeOrderIdRequestMessage sent;
  CancelOrderByExchangeOrderIdRequestMessage got;
  uint8_t wire[54];
  uint8_t again[54];

  any_cancel_order_by_exchange_order_id_request_message(&sent);
  assert(encode_cancel_order_by_exchange_order_id_request_message(&sent, wire, 0) == 54);
  lies_cancel_order_by_exchange_order_id_request_message(&sent, wire, 0);
  assert(decode_cancel_order_by_exchange_order_id_request_message(&got, wire, 0) == 54);
  equal_cancel_order_by_exchange_order_id_request_message(&got, &sent);

  for (size_t i = 0; i < 54; i++) { wire[i] = arbitrary(); }
  assert(decode_cancel_order_by_exchange_order_id_request_message(&got, wire, 0) == 54);
  assert(encode_cancel_order_by_exchange_order_id_request_message(&got, again, 0) == 54);
  for (size_t i = 0; i < 54; i++) { assert(again[i] == wire[i]); }
}

/* ---- Mass Cancel Request Message: 44 bytes ----------------------------------- */

/* Firms can use this message format to request the cancellation of all orders for an MPID */
typedef struct {
  uint8_t reserved_8[8];        /* bytes 0 to 7 */
  uint8_t mpid[4];              /* bytes 8 to 11 */
  uint8_t client_order_id[20];  /* bytes 12 to 31 */
  uint8_t scope;                /* byte 32 */
  uint8_t action;               /* byte 33 */
  uint8_t purge_group;          /* byte 34 */
  uint8_t reserved_9[9];        /* bytes 35 to 43 */
} MassCancelRequestMessage;

/* any Mass Cancel Request Message at all: every byte one the checker chooses */
static void any_mass_cancel_request_message(MassCancelRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  record->scope = arbitrary();
  record->action = arbitrary();
  record->purge_group = arbitrary();
  for (size_t i = 0; i < 9; i++) { record->reserved_9[i] = arbitrary(); }
}

/* Mass Cancel Request Message to the wire: 44 bytes from at, returning where the next byte goes */
static size_t encode_mass_cancel_request_message(const MassCancelRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  wire[at++] = record->scope;
  wire[at++] = record->action;
  wire[at++] = record->purge_group;
  for (size_t i = 0; i < 9; i++) { wire[at++] = record->reserved_9[i]; }

  return at;
}

/* Mass Cancel Request Message off the wire: 44 bytes from at, returning where the next byte lies */
static size_t decode_mass_cancel_request_message(MassCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  record->scope = wire[at++];
  record->action = wire[at++];
  record->purge_group = wire[at++];
  for (size_t i = 0; i < 9; i++) { record->reserved_9[i] = wire[at++]; }

  return at;
}

/* every field of Mass Cancel Request Message lies on the wire at its own offset */
static void lies_mass_cancel_request_message(const MassCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  assert(wire[at + 32] == record->scope);
  assert(wire[at + 33] == record->action);
  assert(wire[at + 34] == record->purge_group);
  for (size_t i = 0; i < 9; i++) { assert(wire[at + 35 + i] == record->reserved_9[i]); }
}

/* what was read of Mass Cancel Request Message is what was written, byte for byte */
static void equal_mass_cancel_request_message(const MassCancelRequestMessage *read, const MassCancelRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  assert(read->scope == written->scope);
  assert(read->action == written->action);
  assert(read->purge_group == written->purge_group);
  for (size_t i = 0; i < 9; i++) { assert(read->reserved_9[i] == written->reserved_9[i]); }
}

/* Mass Cancel Request Message: written and read back, then read and written back */
static void check_mass_cancel_request_message(void) {
  MassCancelRequestMessage sent;
  MassCancelRequestMessage got;
  uint8_t wire[44];
  uint8_t again[44];

  any_mass_cancel_request_message(&sent);
  assert(encode_mass_cancel_request_message(&sent, wire, 0) == 44);
  lies_mass_cancel_request_message(&sent, wire, 0);
  assert(decode_mass_cancel_request_message(&got, wire, 0) == 44);
  equal_mass_cancel_request_message(&got, &sent);

  for (size_t i = 0; i < 44; i++) { wire[i] = arbitrary(); }
  assert(decode_mass_cancel_request_message(&got, wire, 0) == 44);
  assert(encode_mass_cancel_request_message(&got, again, 0) == 44);
  for (size_t i = 0; i < 44; i++) { assert(again[i] == wire[i]); }
}

/* ---- Aggressive Side Purge Request Message: 55 bytes ------------------------- */

/* Firms can use this message format to request the atomic cancellation of orders for an MPID, symbol, side and price range */
typedef struct {
  uint8_t reserved_8[8];        /* bytes 0 to 7 */
  uint8_t mpid[4];              /* bytes 8 to 11 */
  uint8_t client_order_id[20];  /* bytes 12 to 31 */
  uint8_t symbol_id[4];         /* bytes 32 to 35 */
  uint8_t asp_side;             /* byte 36 */
  uint8_t price[8];             /* bytes 37 to 44 */
  uint8_t reserved_10[10];      /* bytes 45 to 54 */
} AggressiveSidePurgeRequestMessage;

/* any Aggressive Side Purge Request Message at all: every byte one the checker chooses */
static void any_aggressive_side_purge_request_message(AggressiveSidePurgeRequestMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = arbitrary(); }
  record->asp_side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* Aggressive Side Purge Request Message to the wire: 55 bytes from at, returning where the next byte goes */
static size_t encode_aggressive_side_purge_request_message(const AggressiveSidePurgeRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbol_id[i]; }
  wire[at++] = record->asp_side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* Aggressive Side Purge Request Message off the wire: 55 bytes from at, returning where the next byte lies */
static size_t decode_aggressive_side_purge_request_message(AggressiveSidePurgeRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbol_id[i] = wire[at++]; }
  record->asp_side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of Aggressive Side Purge Request Message lies on the wire at its own offset */
static void lies_aggressive_side_purge_request_message(const AggressiveSidePurgeRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->symbol_id[i]); }
  assert(wire[at + 36] == record->asp_side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 37 + i] == record->price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 45 + i] == record->reserved_10[i]); }
}

/* what was read of Aggressive Side Purge Request Message is what was written, byte for byte */
static void equal_aggressive_side_purge_request_message(const AggressiveSidePurgeRequestMessage *read, const AggressiveSidePurgeRequestMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbol_id[i] == written->symbol_id[i]); }
  assert(read->asp_side == written->asp_side);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* Aggressive Side Purge Request Message: written and read back, then read and written back */
static void check_aggressive_side_purge_request_message(void) {
  AggressiveSidePurgeRequestMessage sent;
  AggressiveSidePurgeRequestMessage got;
  uint8_t wire[55];
  uint8_t again[55];

  any_aggressive_side_purge_request_message(&sent);
  assert(encode_aggressive_side_purge_request_message(&sent, wire, 0) == 55);
  lies_aggressive_side_purge_request_message(&sent, wire, 0);
  assert(decode_aggressive_side_purge_request_message(&got, wire, 0) == 55);
  equal_aggressive_side_purge_request_message(&got, &sent);

  for (size_t i = 0; i < 55; i++) { wire[i] = arbitrary(); }
  assert(decode_aggressive_side_purge_request_message(&got, wire, 0) == 55);
  assert(encode_aggressive_side_purge_request_message(&got, again, 0) == 55);
  for (size_t i = 0; i < 55; i++) { assert(again[i] == wire[i]); }
}

/* ---- Aggressive Side Purge Response Message: 49 bytes ------------------------ */

/* This message format will be used to inform the Firm about the status of their previous ASP Mass Cancel Request */
typedef struct {
  uint8_t matching_engine_time[8];        /* bytes 0 to 7 */
  uint8_t mpid[4];                        /* bytes 8 to 11 */
  uint8_t client_order_id[20];            /* bytes 12 to 31 */
  uint8_t symbold_id[4];                  /* bytes 32 to 35 */
  uint8_t asp_status;                     /* byte 36 */
  uint8_t number_of_orders_cancelled;     /* byte 37 */
  uint8_t asp_eligible_orders_cancelled;  /* byte 38 */
  uint8_t reserved_10[10];                /* bytes 39 to 48 */
} AggressiveSidePurgeResponseMessage;

/* any Aggressive Side Purge Response Message at all: every byte one the checker chooses */
static void any_aggressive_side_purge_response_message(AggressiveSidePurgeResponseMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->symbold_id[i] = arbitrary(); }
  record->asp_status = arbitrary();
  record->number_of_orders_cancelled = arbitrary();
  record->asp_eligible_orders_cancelled = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* Aggressive Side Purge Response Message to the wire: 49 bytes from at, returning where the next byte goes */
static size_t encode_aggressive_side_purge_response_message(const AggressiveSidePurgeResponseMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->matching_engine_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mpid[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->symbold_id[i]; }
  wire[at++] = record->asp_status;
  wire[at++] = record->number_of_orders_cancelled;
  wire[at++] = record->asp_eligible_orders_cancelled;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* Aggressive Side Purge Response Message off the wire: 49 bytes from at, returning where the next byte lies */
static size_t decode_aggressive_side_purge_response_message(AggressiveSidePurgeResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->matching_engine_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->mpid[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->symbold_id[i] = wire[at++]; }
  record->asp_status = wire[at++];
  record->number_of_orders_cancelled = wire[at++];
  record->asp_eligible_orders_cancelled = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of Aggressive Side Purge Response Message lies on the wire at its own offset */
static void lies_aggressive_side_purge_response_message(const AggressiveSidePurgeResponseMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 12 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->symbold_id[i]); }
  assert(wire[at + 36] == record->asp_status);
  assert(wire[at + 37] == record->number_of_orders_cancelled);
  assert(wire[at + 38] == record->asp_eligible_orders_cancelled);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 39 + i] == record->reserved_10[i]); }
}

/* what was read of Aggressive Side Purge Response Message is what was written, byte for byte */
static void equal_aggressive_side_purge_response_message(const AggressiveSidePurgeResponseMessage *read, const AggressiveSidePurgeResponseMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->matching_engine_time[i] == written->matching_engine_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->mpid[i] == written->mpid[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->symbold_id[i] == written->symbold_id[i]); }
  assert(read->asp_status == written->asp_status);
  assert(read->number_of_orders_cancelled == written->number_of_orders_cancelled);
  assert(read->asp_eligible_orders_cancelled == written->asp_eligible_orders_cancelled);
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* Aggressive Side Purge Response Message: written and read back, then read and written back */
static void check_aggressive_side_purge_response_message(void) {
  AggressiveSidePurgeResponseMessage sent;
  AggressiveSidePurgeResponseMessage got;
  uint8_t wire[49];
  uint8_t again[49];

  any_aggressive_side_purge_response_message(&sent);
  assert(encode_aggressive_side_purge_response_message(&sent, wire, 0) == 49);
  lies_aggressive_side_purge_response_message(&sent, wire, 0);
  assert(decode_aggressive_side_purge_response_message(&got, wire, 0) == 49);
  equal_aggressive_side_purge_response_message(&got, &sent);

  for (size_t i = 0; i < 49; i++) { wire[i] = arbitrary(); }
  assert(decode_aggressive_side_purge_response_message(&got, wire, 0) == 49);
  assert(encode_aggressive_side_purge_response_message(&got, again, 0) == 49);
  for (size_t i = 0; i < 49; i++) { assert(again[i] == wire[i]); }
}

/* ---- Synchronization Complete: 1 byte ---------------------------------------- */

/* The ESesM server sends a Synchronization complete packet when it is done replaying all the old packets and is ready to start sending new packets from the Matching Engine */
typedef struct {
  uint8_t matching_engine_id;  /* byte 0 */
} SynchronizationComplete;

/* any Synchronization Complete at all: every byte one the checker chooses */
static void any_synchronization_complete(SynchronizationComplete *record) {
  record->matching_engine_id = arbitrary();
}

/* Synchronization Complete to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_synchronization_complete(const SynchronizationComplete *record, uint8_t *wire, size_t at) {
  wire[at++] = record->matching_engine_id;

  return at;
}

/* Synchronization Complete off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_synchronization_complete(SynchronizationComplete *record, const uint8_t *wire, size_t at) {
  record->matching_engine_id = wire[at++];

  return at;
}

/* every field of Synchronization Complete lies on the wire at its own offset */
static void lies_synchronization_complete(const SynchronizationComplete *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->matching_engine_id);
}

/* what was read of Synchronization Complete is what was written, byte for byte */
static void equal_synchronization_complete(const SynchronizationComplete *read, const SynchronizationComplete *written) {
  assert(read->matching_engine_id == written->matching_engine_id);
}

/* Synchronization Complete: written and read back, then read and written back */
static void check_synchronization_complete(void) {
  SynchronizationComplete sent;
  SynchronizationComplete got;
  uint8_t wire[1];
  uint8_t again[1];

  any_synchronization_complete(&sent);
  assert(encode_synchronization_complete(&sent, wire, 0) == 1);
  lies_synchronization_complete(&sent, wire, 0);
  assert(decode_synchronization_complete(&got, wire, 0) == 1);
  equal_synchronization_complete(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_synchronization_complete(&got, wire, 0) == 1);
  assert(encode_synchronization_complete(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- Retransmission Request: 16 bytes ---------------------------------------- */

/* The ESesM client uses this packet to request a retransmission server to retransmit a range of packets */
typedef struct {
  uint8_t start_sequence_number[8];  /* bytes 0 to 7 */
  uint8_t end_sequence_number[8];    /* bytes 8 to 15 */
} RetransmissionRequest;

/* any Retransmission Request at all: every byte one the checker chooses */
static void any_retransmission_request(RetransmissionRequest *record) {
  for (size_t i = 0; i < 8; i++) { record->start_sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->end_sequence_number[i] = arbitrary(); }
}

/* Retransmission Request to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_retransmission_request(const RetransmissionRequest *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->start_sequence_number[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->end_sequence_number[i]; }

  return at;
}

/* Retransmission Request off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_retransmission_request(RetransmissionRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->start_sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->end_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Retransmission Request lies on the wire at its own offset */
static void lies_retransmission_request(const RetransmissionRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->start_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->end_sequence_number[i]); }
}

/* what was read of Retransmission Request is what was written, byte for byte */
static void equal_retransmission_request(const RetransmissionRequest *read, const RetransmissionRequest *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->start_sequence_number[i] == written->start_sequence_number[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->end_sequence_number[i] == written->end_sequence_number[i]); }
}

/* Retransmission Request: written and read back, then read and written back */
static void check_retransmission_request(void) {
  RetransmissionRequest sent;
  RetransmissionRequest got;
  uint8_t wire[16];
  uint8_t again[16];

  any_retransmission_request(&sent);
  assert(encode_retransmission_request(&sent, wire, 0) == 16);
  lies_retransmission_request(&sent, wire, 0);
  assert(decode_retransmission_request(&got, wire, 0) == 16);
  equal_retransmission_request(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_retransmission_request(&got, wire, 0) == 16);
  assert(encode_retransmission_request(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trading Session Update: 2 bytes ----------------------------------------- */

/* The ESesM server sends a Trading Session Update packet to inform the client that a new trading session is starting on the specified Matching Engine */
typedef struct {
  uint8_t matching_engine_id;  /* byte 0 */
  uint8_t trading_session_id;  /* byte 1 */
} TradingSessionUpdate;

/* any Trading Session Update at all: every byte one the checker chooses */
static void any_trading_session_update(TradingSessionUpdate *record) {
  record->matching_engine_id = arbitrary();
  record->trading_session_id = arbitrary();
}

/* Trading Session Update to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_trading_session_update(const TradingSessionUpdate *record, uint8_t *wire, size_t at) {
  wire[at++] = record->matching_engine_id;
  wire[at++] = record->trading_session_id;

  return at;
}

/* Trading Session Update off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_trading_session_update(TradingSessionUpdate *record, const uint8_t *wire, size_t at) {
  record->matching_engine_id = wire[at++];
  record->trading_session_id = wire[at++];

  return at;
}

/* every field of Trading Session Update lies on the wire at its own offset */
static void lies_trading_session_update(const TradingSessionUpdate *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->matching_engine_id);
  assert(wire[at + 1] == record->trading_session_id);
}

/* what was read of Trading Session Update is what was written, byte for byte */
static void equal_trading_session_update(const TradingSessionUpdate *read, const TradingSessionUpdate *written) {
  assert(read->matching_engine_id == written->matching_engine_id);
  assert(read->trading_session_id == written->trading_session_id);
}

/* Trading Session Update: written and read back, then read and written back */
static void check_trading_session_update(void) {
  TradingSessionUpdate sent;
  TradingSessionUpdate got;
  uint8_t wire[2];
  uint8_t again[2];

  any_trading_session_update(&sent);
  assert(encode_trading_session_update(&sent, wire, 0) == 2);
  lies_trading_session_update(&sent, wire, 0);
  assert(decode_trading_session_update(&got, wire, 0) == 2);
  equal_trading_session_update(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_trading_session_update(&got, wire, 0) == 2);
  assert(encode_trading_session_update(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_esesm_packet_header();
  check_symbol_update_message();
  check_new_order_response_message();
  check_modify_order_response_message();
  check_cancel_order_response_message();
  check_cancel_order_by_exchange_order_id_response_message();
  check_system_state_notification_message();
  check_new_order_notification_message();
  check_modify_order_notification_message();
  check_cancel_reduce_size_order_notification_message();
  check_order_price_update_notification_message();
  check_reserve_order_replenishment_notification_message();
  check_execution_notification_message();
  check_new_order_request_message();
  check_modify_order_request_message();
  check_cancel_order_request_message();
  check_cancel_order_by_exchange_order_id_request_message();
  check_mass_cancel_request_message();
  check_aggressive_side_purge_request_message();
  check_aggressive_side_purge_response_message();
  check_synchronization_complete();
  check_retransmission_request();
  check_trading_session_update();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
