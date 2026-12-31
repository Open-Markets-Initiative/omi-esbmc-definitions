// nseindia/nseix/dropcopy/NseIx_DropCopy_v1_6_Server.c
/*
 * National Stock Exchange of India Ltd Drop Copy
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
 *   - a Integrity rule
 *   - a Composite rule
 *   - the dispatch that chooses a message by its type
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

/* ---- Packet Header: 6 bytes -------------------------------------------------- */

/* Packet Length and Sequence number, the first six bytes of the direct interface's twenty two byte packet header; its last sixteen open each packet body branch */
typedef struct {
  uint8_t packet_length[2];           /* bytes 0 to 1 */
  uint8_t packet_sequence_number[4];  /* bytes 2 to 5 */
} PacketHeader;

/* any Packet Header at all: every byte one the checker chooses */
static void any_packet_header(PacketHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->packet_length[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->packet_sequence_number[i] = arbitrary(); }
}

/* Packet Header to the wire: 6 bytes from at, returning where the next byte goes */
static size_t encode_packet_header(const PacketHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->packet_length[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->packet_sequence_number[i]; }

  return at;
}

/* Packet Header off the wire: 6 bytes from at, returning where the next byte lies */
static size_t decode_packet_header(PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->packet_length[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->packet_sequence_number[i] = wire[at++]; }

  return at;
}

/* every field of Packet Header lies on the wire at its own offset */
static void lies_packet_header(const PacketHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->packet_length[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->packet_sequence_number[i]); }
}

/* what was read of Packet Header is what was written, byte for byte */
static void equal_packet_header(const PacketHeader *read, const PacketHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->packet_length[i] == written->packet_length[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->packet_sequence_number[i] == written->packet_sequence_number[i]); }
}

/* Packet Header: written and read back, then read and written back */
static void check_packet_header(void) {
  PacketHeader sent;
  PacketHeader got;
  uint8_t wire[6];
  uint8_t again[6];

  any_packet_header(&sent);
  assert(encode_packet_header(&sent, wire, 0) == 6);
  lies_packet_header(&sent, wire, 0);
  assert(decode_packet_header(&got, wire, 0) == 6);
  equal_packet_header(&got, &sent);

  for (size_t i = 0; i < 6; i++) { wire[i] = arbitrary(); }
  assert(decode_packet_header(&got, wire, 0) == 6);
  assert(encode_packet_header(&got, again, 0) == 6);
  for (size_t i = 0; i < 6; i++) { assert(again[i] == wire[i]); }
}

/* ---- Message Header: 40 bytes ------------------------------------------------ */

/* MESSAGE_HEADER */
typedef struct {
  uint8_t transaction_code[2];  /* bytes 0 to 1 */
  uint8_t log_time[4];          /* bytes 2 to 5 */
  uint8_t alpha_char[2];        /* bytes 6 to 7 */
  uint8_t trader_id[4];         /* bytes 8 to 11 */
  uint8_t error_code[2];        /* bytes 12 to 13 */
  uint8_t header_timestamp[8];  /* bytes 14 to 21 */
  uint8_t time_stamp_1[8];      /* bytes 22 to 29 */
  uint8_t time_stamp_2[8];      /* bytes 30 to 37 */
  uint8_t message_length[2];    /* bytes 38 to 39 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->transaction_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->log_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->alpha_char[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->error_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->header_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time_stamp_1[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time_stamp_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
}

/* Message Header to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->transaction_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->log_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->alpha_char[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trader_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->error_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->header_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time_stamp_1[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time_stamp_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }

  return at;
}

/* Message Header off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->transaction_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->log_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->alpha_char[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->error_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->header_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time_stamp_1[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time_stamp_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->transaction_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 2 + i] == record->log_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->alpha_char[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->trader_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->error_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->header_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->time_stamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->time_stamp_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->message_length[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->transaction_code[i] == written->transaction_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->log_time[i] == written->log_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->alpha_char[i] == written->alpha_char[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->error_code[i] == written->error_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->header_timestamp[i] == written->header_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time_stamp_1[i] == written->time_stamp_1[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time_stamp_2[i] == written->time_stamp_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[40];
  uint8_t again[40];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 40);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 40);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 40);
  assert(encode_message_header(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sign On Out Message: 174 bytes ------------------------------------------ */

/* Confirms the logon. Alpha Char carries the number of streams the drop copy feed is sent from, one download request being needed per stream. On an error the same transaction code carries the Error Response layout instead, distinguished only by a non zero Error Code */
typedef struct {
  uint8_t user_id[4];         /* bytes 0 to 3 */
  uint8_t password[8];        /* bytes 4 to 11 */
  uint8_t reserved_8[8];      /* bytes 12 to 19 */
  uint8_t reserved_30[30];    /* bytes 20 to 49 */
  uint8_t broker_id[5];       /* bytes 50 to 54 */
  uint8_t reserved_119[119];  /* bytes 55 to 173 */
} SignOnOutMessage;

/* any Sign On Out Message at all: every byte one the checker chooses */
static void any_sign_on_out_message(SignOnOutMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->password[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->reserved_30[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 119; i++) { record->reserved_119[i] = arbitrary(); }
}

/* Sign On Out Message to the wire: 174 bytes from at, returning where the next byte goes */
static size_t encode_sign_on_out_message(const SignOnOutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->password[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->reserved_30[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->broker_id[i]; }
  for (size_t i = 0; i < 119; i++) { wire[at++] = record->reserved_119[i]; }

  return at;
}

/* Sign On Out Message off the wire: 174 bytes from at, returning where the next byte lies */
static size_t decode_sign_on_out_message(SignOnOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->password[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->reserved_30[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 119; i++) { record->reserved_119[i] = wire[at++]; }

  return at;
}

/* every field of Sign On Out Message lies on the wire at its own offset */
static void lies_sign_on_out_message(const SignOnOutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->password[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 20 + i] == record->reserved_30[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 50 + i] == record->broker_id[i]); }
  for (size_t i = 0; i < 119; i++) { assert(wire[at + 55 + i] == record->reserved_119[i]); }
}

/* what was read of Sign On Out Message is what was written, byte for byte */
static void equal_sign_on_out_message(const SignOnOutMessage *read, const SignOnOutMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->password[i] == written->password[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->reserved_30[i] == written->reserved_30[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->broker_id[i] == written->broker_id[i]); }
  for (size_t i = 0; i < 119; i++) { assert(read->reserved_119[i] == written->reserved_119[i]); }
}

/* Sign On Out Message: written and read back, then read and written back */
static void check_sign_on_out_message(void) {
  SignOnOutMessage sent;
  SignOnOutMessage got;
  uint8_t wire[174];
  uint8_t again[174];

  any_sign_on_out_message(&sent);
  assert(encode_sign_on_out_message(&sent, wire, 0) == 174);
  lies_sign_on_out_message(&sent, wire, 0);
  assert(decode_sign_on_out_message(&got, wire, 0) == 174);
  equal_sign_on_out_message(&got, &sent);

  for (size_t i = 0; i < 174; i++) { wire[i] = arbitrary(); }
  assert(decode_sign_on_out_message(&got, wire, 0) == 174);
  assert(encode_sign_on_out_message(&got, again, 0) == 174);
  for (size_t i = 0; i < 174; i++) { assert(again[i] == wire[i]); }
}

/* ---- Contract Desc: 28 bytes ------------------------------------------------- */

/* CONTRACT_DESC */
typedef struct {
  uint8_t instrument_name[6];  /* bytes 0 to 5 */
  uint8_t symbol[10];          /* bytes 6 to 15 */
  uint8_t expiry_date[4];      /* bytes 16 to 19 */
  uint8_t strike_price[4];     /* bytes 20 to 23 */
  uint8_t option_type[2];      /* bytes 24 to 25 */
  uint8_t ca_level[2];         /* bytes 26 to 27 */
} ContractDesc;

/* any Contract Desc at all: every byte one the checker chooses */
static void any_contract_desc(ContractDesc *record) {
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->expiry_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->option_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ca_level[i] = arbitrary(); }
}

/* Contract Desc to the wire: 28 bytes from at, returning where the next byte goes */
static size_t encode_contract_desc(const ContractDesc *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->instrument_name[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expiry_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->option_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ca_level[i]; }

  return at;
}

/* Contract Desc off the wire: 28 bytes from at, returning where the next byte lies */
static size_t decode_contract_desc(ContractDesc *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->expiry_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->option_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ca_level[i] = wire[at++]; }

  return at;
}

/* every field of Contract Desc lies on the wire at its own offset */
static void lies_contract_desc(const ContractDesc *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->instrument_name[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 6 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->expiry_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->option_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 26 + i] == record->ca_level[i]); }
}

/* what was read of Contract Desc is what was written, byte for byte */
static void equal_contract_desc(const ContractDesc *read, const ContractDesc *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->instrument_name[i] == written->instrument_name[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->expiry_date[i] == written->expiry_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->option_type[i] == written->option_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ca_level[i] == written->ca_level[i]); }
}

/* Contract Desc: written and read back, then read and written back */
static void check_contract_desc(void) {
  ContractDesc sent;
  ContractDesc got;
  uint8_t wire[28];
  uint8_t again[28];

  any_contract_desc(&sent);
  assert(encode_contract_desc(&sent, wire, 0) == 28);
  lies_contract_desc(&sent, wire, 0);
  assert(decode_contract_desc(&got, wire, 0) == 28);
  equal_contract_desc(&got, &sent);

  for (size_t i = 0; i < 28; i++) { wire[i] = arbitrary(); }
  assert(decode_contract_desc(&got, wire, 0) == 28);
  assert(encode_contract_desc(&got, again, 0) == 28);
  for (size_t i = 0; i < 28; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ms Spd Leg Info Leg 2: 80 bytes ----------------------------------------- */

/* MS_SPD_LEG_INFO Leg 2 */
typedef struct {
  uint8_t token_2[4];                    /* bytes 0 to 3 */
  ContractDesc contract_desc;            /* bytes 4 to 31 */
  uint8_t op_broker_id_2[5];             /* bytes 32 to 36 */
  uint8_t fillerx_2;                     /* byte 37 */
  uint8_t order_type_2[2];               /* bytes 38 to 39 */
  uint8_t buy_sell_2[2];                 /* bytes 40 to 41 */
  uint8_t disclosed_vol_2[4];            /* bytes 42 to 45 */
  uint8_t disclosed_vol_remaining_2[4];  /* bytes 46 to 49 */
  uint8_t total_vol_remaining_2[4];      /* bytes 50 to 53 */
  uint8_t volume_2[4];                   /* bytes 54 to 57 */
  uint8_t volume_filled_today_2[4];      /* bytes 58 to 61 */
  uint8_t price_2[4];                    /* bytes 62 to 65 */
  uint8_t trigger_price_2[4];            /* bytes 66 to 69 */
  uint8_t min_fill_aon_2[4];             /* bytes 70 to 73 */
  uint8_t st_order_flags[2];             /* bytes 74 to 75 */
  uint8_t open_close_2;                  /* byte 76 */
  uint8_t additional_order_flags;        /* byte 77 */
  uint8_t giveup_flag_2;                 /* byte 78 */
  uint8_t filler_y;                      /* byte 79 */
} MsSpdLegInfoLeg2;

/* any Ms Spd Leg Info Leg 2 at all: every byte one the checker chooses */
static void any_ms_spd_leg_info_leg2(MsSpdLegInfoLeg2 *record) {
  for (size_t i = 0; i < 4; i++) { record->token_2[i] = arbitrary(); }
  any_contract_desc(&record->contract_desc);
  for (size_t i = 0; i < 5; i++) { record->op_broker_id_2[i] = arbitrary(); }
  record->fillerx_2 = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->order_type_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->buy_sell_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_remaining_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_vol_remaining_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume_filled_today_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trigger_price_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_fill_aon_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->st_order_flags[i] = arbitrary(); }
  record->open_close_2 = arbitrary();
  record->additional_order_flags = arbitrary();
  record->giveup_flag_2 = arbitrary();
  record->filler_y = arbitrary();
}

/* Ms Spd Leg Info Leg 2 to the wire: 80 bytes from at, returning where the next byte goes */
static size_t encode_ms_spd_leg_info_leg2(const MsSpdLegInfoLeg2 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token_2[i]; }
  at = encode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->op_broker_id_2[i]; }
  wire[at++] = record->fillerx_2;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_type_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->buy_sell_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->disclosed_vol_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->disclosed_vol_remaining_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_vol_remaining_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume_filled_today_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trigger_price_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_fill_aon_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->st_order_flags[i]; }
  wire[at++] = record->open_close_2;
  wire[at++] = record->additional_order_flags;
  wire[at++] = record->giveup_flag_2;
  wire[at++] = record->filler_y;

  return at;
}

/* Ms Spd Leg Info Leg 2 off the wire: 80 bytes from at, returning where the next byte lies */
static size_t decode_ms_spd_leg_info_leg2(MsSpdLegInfoLeg2 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->token_2[i] = wire[at++]; }
  at = decode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 5; i++) { record->op_broker_id_2[i] = wire[at++]; }
  record->fillerx_2 = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->order_type_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->buy_sell_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_remaining_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_vol_remaining_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume_filled_today_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trigger_price_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_fill_aon_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->st_order_flags[i] = wire[at++]; }
  record->open_close_2 = wire[at++];
  record->additional_order_flags = wire[at++];
  record->giveup_flag_2 = wire[at++];
  record->filler_y = wire[at++];

  return at;
}

/* every field of Ms Spd Leg Info Leg 2 lies on the wire at its own offset */
static void lies_ms_spd_leg_info_leg2(const MsSpdLegInfoLeg2 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->token_2[i]); }
  lies_contract_desc(&record->contract_desc, wire, at + 4);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 32 + i] == record->op_broker_id_2[i]); }
  assert(wire[at + 37] == record->fillerx_2);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->order_type_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 40 + i] == record->buy_sell_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 42 + i] == record->disclosed_vol_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 46 + i] == record->disclosed_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 50 + i] == record->total_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 54 + i] == record->volume_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 58 + i] == record->volume_filled_today_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 62 + i] == record->price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 66 + i] == record->trigger_price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 70 + i] == record->min_fill_aon_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 74 + i] == record->st_order_flags[i]); }
  assert(wire[at + 76] == record->open_close_2);
  assert(wire[at + 77] == record->additional_order_flags);
  assert(wire[at + 78] == record->giveup_flag_2);
  assert(wire[at + 79] == record->filler_y);
}

/* what was read of Ms Spd Leg Info Leg 2 is what was written, byte for byte */
static void equal_ms_spd_leg_info_leg2(const MsSpdLegInfoLeg2 *read, const MsSpdLegInfoLeg2 *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->token_2[i] == written->token_2[i]); }
  equal_contract_desc(&read->contract_desc, &written->contract_desc);
  for (size_t i = 0; i < 5; i++) { assert(read->op_broker_id_2[i] == written->op_broker_id_2[i]); }
  assert(read->fillerx_2 == written->fillerx_2);
  for (size_t i = 0; i < 2; i++) { assert(read->order_type_2[i] == written->order_type_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->buy_sell_2[i] == written->buy_sell_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->disclosed_vol_2[i] == written->disclosed_vol_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->disclosed_vol_remaining_2[i] == written->disclosed_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_vol_remaining_2[i] == written->total_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume_2[i] == written->volume_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume_filled_today_2[i] == written->volume_filled_today_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_2[i] == written->price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trigger_price_2[i] == written->trigger_price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_fill_aon_2[i] == written->min_fill_aon_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->st_order_flags[i] == written->st_order_flags[i]); }
  assert(read->open_close_2 == written->open_close_2);
  assert(read->additional_order_flags == written->additional_order_flags);
  assert(read->giveup_flag_2 == written->giveup_flag_2);
  assert(read->filler_y == written->filler_y);
}

/* Ms Spd Leg Info Leg 2: written and read back, then read and written back */
static void check_ms_spd_leg_info_leg2(void) {
  MsSpdLegInfoLeg2 sent;
  MsSpdLegInfoLeg2 got;
  uint8_t wire[80];
  uint8_t again[80];

  any_ms_spd_leg_info_leg2(&sent);
  assert(encode_ms_spd_leg_info_leg2(&sent, wire, 0) == 80);
  lies_ms_spd_leg_info_leg2(&sent, wire, 0);
  assert(decode_ms_spd_leg_info_leg2(&got, wire, 0) == 80);
  equal_ms_spd_leg_info_leg2(&got, &sent);

  for (size_t i = 0; i < 80; i++) { wire[i] = arbitrary(); }
  assert(decode_ms_spd_leg_info_leg2(&got, wire, 0) == 80);
  assert(encode_ms_spd_leg_info_leg2(&got, again, 0) == 80);
  for (size_t i = 0; i < 80; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ms Spd Leg Info Leg 3: 80 bytes ----------------------------------------- */

/* MS_SPD_LEG_INFO Leg 3 */
typedef struct {
  uint8_t token_2[4];                    /* bytes 0 to 3 */
  ContractDesc contract_desc;            /* bytes 4 to 31 */
  uint8_t op_broker_id_2[5];             /* bytes 32 to 36 */
  uint8_t fillerx_2;                     /* byte 37 */
  uint8_t order_type_2[2];               /* bytes 38 to 39 */
  uint8_t buy_sell_2[2];                 /* bytes 40 to 41 */
  uint8_t disclosed_vol_2[4];            /* bytes 42 to 45 */
  uint8_t disclosed_vol_remaining_2[4];  /* bytes 46 to 49 */
  uint8_t total_vol_remaining_2[4];      /* bytes 50 to 53 */
  uint8_t volume_2[4];                   /* bytes 54 to 57 */
  uint8_t volume_filled_today_2[4];      /* bytes 58 to 61 */
  uint8_t price_2[4];                    /* bytes 62 to 65 */
  uint8_t trigger_price_2[4];            /* bytes 66 to 69 */
  uint8_t min_fill_aon_2[4];             /* bytes 70 to 73 */
  uint8_t st_order_flags[2];             /* bytes 74 to 75 */
  uint8_t open_close_2;                  /* byte 76 */
  uint8_t additional_order_flags;        /* byte 77 */
  uint8_t giveup_flag_2;                 /* byte 78 */
  uint8_t filler_y;                      /* byte 79 */
} MsSpdLegInfoLeg3;

/* any Ms Spd Leg Info Leg 3 at all: every byte one the checker chooses */
static void any_ms_spd_leg_info_leg3(MsSpdLegInfoLeg3 *record) {
  for (size_t i = 0; i < 4; i++) { record->token_2[i] = arbitrary(); }
  any_contract_desc(&record->contract_desc);
  for (size_t i = 0; i < 5; i++) { record->op_broker_id_2[i] = arbitrary(); }
  record->fillerx_2 = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->order_type_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->buy_sell_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_remaining_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_vol_remaining_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volume_filled_today_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->price_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trigger_price_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_fill_aon_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->st_order_flags[i] = arbitrary(); }
  record->open_close_2 = arbitrary();
  record->additional_order_flags = arbitrary();
  record->giveup_flag_2 = arbitrary();
  record->filler_y = arbitrary();
}

/* Ms Spd Leg Info Leg 3 to the wire: 80 bytes from at, returning where the next byte goes */
static size_t encode_ms_spd_leg_info_leg3(const MsSpdLegInfoLeg3 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token_2[i]; }
  at = encode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->op_broker_id_2[i]; }
  wire[at++] = record->fillerx_2;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_type_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->buy_sell_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->disclosed_vol_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->disclosed_vol_remaining_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_vol_remaining_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volume_filled_today_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->price_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trigger_price_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_fill_aon_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->st_order_flags[i]; }
  wire[at++] = record->open_close_2;
  wire[at++] = record->additional_order_flags;
  wire[at++] = record->giveup_flag_2;
  wire[at++] = record->filler_y;

  return at;
}

/* Ms Spd Leg Info Leg 3 off the wire: 80 bytes from at, returning where the next byte lies */
static size_t decode_ms_spd_leg_info_leg3(MsSpdLegInfoLeg3 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->token_2[i] = wire[at++]; }
  at = decode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 5; i++) { record->op_broker_id_2[i] = wire[at++]; }
  record->fillerx_2 = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->order_type_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->buy_sell_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->disclosed_vol_remaining_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_vol_remaining_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volume_filled_today_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->price_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trigger_price_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_fill_aon_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->st_order_flags[i] = wire[at++]; }
  record->open_close_2 = wire[at++];
  record->additional_order_flags = wire[at++];
  record->giveup_flag_2 = wire[at++];
  record->filler_y = wire[at++];

  return at;
}

/* every field of Ms Spd Leg Info Leg 3 lies on the wire at its own offset */
static void lies_ms_spd_leg_info_leg3(const MsSpdLegInfoLeg3 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->token_2[i]); }
  lies_contract_desc(&record->contract_desc, wire, at + 4);
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 32 + i] == record->op_broker_id_2[i]); }
  assert(wire[at + 37] == record->fillerx_2);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->order_type_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 40 + i] == record->buy_sell_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 42 + i] == record->disclosed_vol_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 46 + i] == record->disclosed_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 50 + i] == record->total_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 54 + i] == record->volume_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 58 + i] == record->volume_filled_today_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 62 + i] == record->price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 66 + i] == record->trigger_price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 70 + i] == record->min_fill_aon_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 74 + i] == record->st_order_flags[i]); }
  assert(wire[at + 76] == record->open_close_2);
  assert(wire[at + 77] == record->additional_order_flags);
  assert(wire[at + 78] == record->giveup_flag_2);
  assert(wire[at + 79] == record->filler_y);
}

/* what was read of Ms Spd Leg Info Leg 3 is what was written, byte for byte */
static void equal_ms_spd_leg_info_leg3(const MsSpdLegInfoLeg3 *read, const MsSpdLegInfoLeg3 *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->token_2[i] == written->token_2[i]); }
  equal_contract_desc(&read->contract_desc, &written->contract_desc);
  for (size_t i = 0; i < 5; i++) { assert(read->op_broker_id_2[i] == written->op_broker_id_2[i]); }
  assert(read->fillerx_2 == written->fillerx_2);
  for (size_t i = 0; i < 2; i++) { assert(read->order_type_2[i] == written->order_type_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->buy_sell_2[i] == written->buy_sell_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->disclosed_vol_2[i] == written->disclosed_vol_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->disclosed_vol_remaining_2[i] == written->disclosed_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_vol_remaining_2[i] == written->total_vol_remaining_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume_2[i] == written->volume_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volume_filled_today_2[i] == written->volume_filled_today_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->price_2[i] == written->price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trigger_price_2[i] == written->trigger_price_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_fill_aon_2[i] == written->min_fill_aon_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->st_order_flags[i] == written->st_order_flags[i]); }
  assert(read->open_close_2 == written->open_close_2);
  assert(read->additional_order_flags == written->additional_order_flags);
  assert(read->giveup_flag_2 == written->giveup_flag_2);
  assert(read->filler_y == written->filler_y);
}

/* Ms Spd Leg Info Leg 3: written and read back, then read and written back */
static void check_ms_spd_leg_info_leg3(void) {
  MsSpdLegInfoLeg3 sent;
  MsSpdLegInfoLeg3 got;
  uint8_t wire[80];
  uint8_t again[80];

  any_ms_spd_leg_info_leg3(&sent);
  assert(encode_ms_spd_leg_info_leg3(&sent, wire, 0) == 80);
  lies_ms_spd_leg_info_leg3(&sent, wire, 0);
  assert(decode_ms_spd_leg_info_leg3(&got, wire, 0) == 80);
  equal_ms_spd_leg_info_leg3(&got, &sent);

  for (size_t i = 0; i < 80; i++) { wire[i] = arbitrary(); }
  assert(decode_ms_spd_leg_info_leg3(&got, wire, 0) == 80);
  assert(encode_ms_spd_leg_info_leg3(&got, again, 0) == 80);
  for (size_t i = 0; i < 80; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_packet_header();
  check_message_header();
  check_sign_on_out_message();
  check_contract_desc();
  check_ms_spd_leg_info_leg2();
  check_ms_spd_leg_info_leg3();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
