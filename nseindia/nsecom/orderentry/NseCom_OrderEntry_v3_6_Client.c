// nseindia/nsecom/orderentry/NseCom_OrderEntry_v3_6_Client.c
/*
 * National Stock Exchange of India Ltd Order Entry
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
 *   - a Composite rule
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

/* ---- System Information In Message: 4 bytes ---------------------------------- */

/* 1600 MS_SYSTEM_INFO_REQ 44 I, carried in the MS_SYSTEM_INFO_REQ structure */
typedef struct {
  uint8_t last_update_portfolio_time[4];  /* bytes 0 to 3 */
} SystemInformationInMessage;

/* any System Information In Message at all: every byte one the checker chooses */
static void any_system_information_in_message(SystemInformationInMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->last_update_portfolio_time[i] = arbitrary(); }
}

/* System Information In Message to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_system_information_in_message(const SystemInformationInMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_update_portfolio_time[i]; }

  return at;
}

/* System Information In Message off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_system_information_in_message(SystemInformationInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->last_update_portfolio_time[i] = wire[at++]; }

  return at;
}

/* every field of System Information In Message lies on the wire at its own offset */
static void lies_system_information_in_message(const SystemInformationInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->last_update_portfolio_time[i]); }
}

/* what was read of System Information In Message is what was written, byte for byte */
static void equal_system_information_in_message(const SystemInformationInMessage *read, const SystemInformationInMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->last_update_portfolio_time[i] == written->last_update_portfolio_time[i]); }
}

/* System Information In Message: written and read back, then read and written back */
static void check_system_information_in_message(void) {
  SystemInformationInMessage sent;
  SystemInformationInMessage got;
  uint8_t wire[4];
  uint8_t again[4];

  any_system_information_in_message(&sent);
  assert(encode_system_information_in_message(&sent, wire, 0) == 4);
  lies_system_information_in_message(&sent, wire, 0);
  assert(decode_system_information_in_message(&got, wire, 0) == 4);
  equal_system_information_in_message(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_system_information_in_message(&got, wire, 0) == 4);
  assert(encode_system_information_in_message(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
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

/* ---- Trade Cancel In Message: 194 bytes -------------------------------------- */

/* 5440 MS_TRADE_INQ_DATA 234 I, carried in the MS_TRADE_INQ_DATA structure */
typedef struct {
  uint8_t token_no[4];              /* bytes 0 to 3 */
  ContractDesc contract_desc;       /* bytes 4 to 31 */
  uint8_t fill_number[4];           /* bytes 32 to 35 */
  uint8_t fill_quantity[4];         /* bytes 36 to 39 */
  uint8_t fill_price[4];            /* bytes 40 to 43 */
  uint8_t mkt_type;                 /* byte 44 */
  uint8_t buy_open_close;           /* byte 45 */
  uint8_t new_volume[4];            /* bytes 46 to 49 */
  uint8_t buy_broker_id[5];         /* bytes 50 to 54 */
  uint8_t sell_broker_id[5];        /* bytes 55 to 59 */
  uint8_t trader_id[4];             /* bytes 60 to 63 */
  uint8_t requested_by;             /* byte 64 */
  uint8_t sell_open_close;          /* byte 65 */
  uint8_t buy_account_number[10];   /* bytes 66 to 75 */
  uint8_t sell_account_number[10];  /* bytes 76 to 85 */
  uint8_t buy_participant[12];      /* bytes 86 to 97 */
  uint8_t sell_participant[12];     /* bytes 98 to 109 */
  uint8_t reserved_2[2];            /* bytes 110 to 111 */
  uint8_t buy_giveup_flag;          /* byte 112 */
  uint8_t sell_giveup_flag;         /* byte 113 */
  uint8_t buy_pan[10];              /* bytes 114 to 123 */
  uint8_t sell_pan[10];             /* bytes 124 to 133 */
  uint8_t reserved_60[60];          /* bytes 134 to 193 */
} TradeCancelInMessage;

/* any Trade Cancel In Message at all: every byte one the checker chooses */
static void any_trade_cancel_in_message(TradeCancelInMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->token_no[i] = arbitrary(); }
  any_contract_desc(&record->contract_desc);
  for (size_t i = 0; i < 4; i++) { record->fill_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->fill_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->fill_price[i] = arbitrary(); }
  record->mkt_type = arbitrary();
  record->buy_open_close = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->new_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->buy_broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->sell_broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = arbitrary(); }
  record->requested_by = arbitrary();
  record->sell_open_close = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->buy_account_number[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->sell_account_number[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->buy_participant[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->sell_participant[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  record->buy_giveup_flag = arbitrary();
  record->sell_giveup_flag = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->buy_pan[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->sell_pan[i] = arbitrary(); }
  for (size_t i = 0; i < 60; i++) { record->reserved_60[i] = arbitrary(); }
}

/* Trade Cancel In Message to the wire: 194 bytes from at, returning where the next byte goes */
static size_t encode_trade_cancel_in_message(const TradeCancelInMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token_no[i]; }
  at = encode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_price[i]; }
  wire[at++] = record->mkt_type;
  wire[at++] = record->buy_open_close;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->new_volume[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->buy_broker_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->sell_broker_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trader_id[i]; }
  wire[at++] = record->requested_by;
  wire[at++] = record->sell_open_close;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->buy_account_number[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->sell_account_number[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->buy_participant[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->sell_participant[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  wire[at++] = record->buy_giveup_flag;
  wire[at++] = record->sell_giveup_flag;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->buy_pan[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->sell_pan[i]; }
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->reserved_60[i]; }

  return at;
}

/* Trade Cancel In Message off the wire: 194 bytes from at, returning where the next byte lies */
static size_t decode_trade_cancel_in_message(TradeCancelInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->token_no[i] = wire[at++]; }
  at = decode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 4; i++) { record->fill_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->fill_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->fill_price[i] = wire[at++]; }
  record->mkt_type = wire[at++];
  record->buy_open_close = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->new_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->buy_broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->sell_broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = wire[at++]; }
  record->requested_by = wire[at++];
  record->sell_open_close = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->buy_account_number[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->sell_account_number[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->buy_participant[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->sell_participant[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  record->buy_giveup_flag = wire[at++];
  record->sell_giveup_flag = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->buy_pan[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->sell_pan[i] = wire[at++]; }
  for (size_t i = 0; i < 60; i++) { record->reserved_60[i] = wire[at++]; }

  return at;
}

/* every field of Trade Cancel In Message lies on the wire at its own offset */
static void lies_trade_cancel_in_message(const TradeCancelInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->token_no[i]); }
  lies_contract_desc(&record->contract_desc, wire, at + 4);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->fill_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->fill_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->fill_price[i]); }
  assert(wire[at + 44] == record->mkt_type);
  assert(wire[at + 45] == record->buy_open_close);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 46 + i] == record->new_volume[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 50 + i] == record->buy_broker_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 55 + i] == record->sell_broker_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 60 + i] == record->trader_id[i]); }
  assert(wire[at + 64] == record->requested_by);
  assert(wire[at + 65] == record->sell_open_close);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 66 + i] == record->buy_account_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 76 + i] == record->sell_account_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 86 + i] == record->buy_participant[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 98 + i] == record->sell_participant[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 110 + i] == record->reserved_2[i]); }
  assert(wire[at + 112] == record->buy_giveup_flag);
  assert(wire[at + 113] == record->sell_giveup_flag);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 114 + i] == record->buy_pan[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 124 + i] == record->sell_pan[i]); }
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 134 + i] == record->reserved_60[i]); }
}

/* what was read of Trade Cancel In Message is what was written, byte for byte */
static void equal_trade_cancel_in_message(const TradeCancelInMessage *read, const TradeCancelInMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->token_no[i] == written->token_no[i]); }
  equal_contract_desc(&read->contract_desc, &written->contract_desc);
  for (size_t i = 0; i < 4; i++) { assert(read->fill_number[i] == written->fill_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->fill_quantity[i] == written->fill_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->fill_price[i] == written->fill_price[i]); }
  assert(read->mkt_type == written->mkt_type);
  assert(read->buy_open_close == written->buy_open_close);
  for (size_t i = 0; i < 4; i++) { assert(read->new_volume[i] == written->new_volume[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->buy_broker_id[i] == written->buy_broker_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->sell_broker_id[i] == written->sell_broker_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  assert(read->requested_by == written->requested_by);
  assert(read->sell_open_close == written->sell_open_close);
  for (size_t i = 0; i < 10; i++) { assert(read->buy_account_number[i] == written->buy_account_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->sell_account_number[i] == written->sell_account_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->buy_participant[i] == written->buy_participant[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->sell_participant[i] == written->sell_participant[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  assert(read->buy_giveup_flag == written->buy_giveup_flag);
  assert(read->sell_giveup_flag == written->sell_giveup_flag);
  for (size_t i = 0; i < 10; i++) { assert(read->buy_pan[i] == written->buy_pan[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->sell_pan[i] == written->sell_pan[i]); }
  for (size_t i = 0; i < 60; i++) { assert(read->reserved_60[i] == written->reserved_60[i]); }
}

/* Trade Cancel In Message: written and read back, then read and written back */
static void check_trade_cancel_in_message(void) {
  TradeCancelInMessage sent;
  TradeCancelInMessage got;
  uint8_t wire[194];
  uint8_t again[194];

  any_trade_cancel_in_message(&sent);
  assert(encode_trade_cancel_in_message(&sent, wire, 0) == 194);
  lies_trade_cancel_in_message(&sent, wire, 0);
  assert(decode_trade_cancel_in_message(&got, wire, 0) == 194);
  equal_trade_cancel_in_message(&got, &sent);

  for (size_t i = 0; i < 194; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_cancel_in_message(&got, wire, 0) == 194);
  assert(encode_trade_cancel_in_message(&got, again, 0) == 194);
  for (size_t i = 0; i < 194; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Mod In Message: 194 bytes ----------------------------------------- */

/* 5445 MS_TRADE_INQ_DATA 234 I, carried in the MS_TRADE_INQ_DATA structure */
typedef struct {
  uint8_t token_no[4];              /* bytes 0 to 3 */
  ContractDesc contract_desc;       /* bytes 4 to 31 */
  uint8_t fill_number[4];           /* bytes 32 to 35 */
  uint8_t fill_quantity[4];         /* bytes 36 to 39 */
  uint8_t fill_price[4];            /* bytes 40 to 43 */
  uint8_t mkt_type;                 /* byte 44 */
  uint8_t buy_open_close;           /* byte 45 */
  uint8_t new_volume[4];            /* bytes 46 to 49 */
  uint8_t buy_broker_id[5];         /* bytes 50 to 54 */
  uint8_t sell_broker_id[5];        /* bytes 55 to 59 */
  uint8_t trader_id[4];             /* bytes 60 to 63 */
  uint8_t requested_by;             /* byte 64 */
  uint8_t sell_open_close;          /* byte 65 */
  uint8_t buy_account_number[10];   /* bytes 66 to 75 */
  uint8_t sell_account_number[10];  /* bytes 76 to 85 */
  uint8_t buy_participant[12];      /* bytes 86 to 97 */
  uint8_t sell_participant[12];     /* bytes 98 to 109 */
  uint8_t reserved_2[2];            /* bytes 110 to 111 */
  uint8_t buy_giveup_flag;          /* byte 112 */
  uint8_t sell_giveup_flag;         /* byte 113 */
  uint8_t buy_pan[10];              /* bytes 114 to 123 */
  uint8_t sell_pan[10];             /* bytes 124 to 133 */
  uint8_t reserved_60[60];          /* bytes 134 to 193 */
} TradeModInMessage;

/* any Trade Mod In Message at all: every byte one the checker chooses */
static void any_trade_mod_in_message(TradeModInMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->token_no[i] = arbitrary(); }
  any_contract_desc(&record->contract_desc);
  for (size_t i = 0; i < 4; i++) { record->fill_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->fill_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->fill_price[i] = arbitrary(); }
  record->mkt_type = arbitrary();
  record->buy_open_close = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->new_volume[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->buy_broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->sell_broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = arbitrary(); }
  record->requested_by = arbitrary();
  record->sell_open_close = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->buy_account_number[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->sell_account_number[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->buy_participant[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->sell_participant[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  record->buy_giveup_flag = arbitrary();
  record->sell_giveup_flag = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->buy_pan[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->sell_pan[i] = arbitrary(); }
  for (size_t i = 0; i < 60; i++) { record->reserved_60[i] = arbitrary(); }
}

/* Trade Mod In Message to the wire: 194 bytes from at, returning where the next byte goes */
static size_t encode_trade_mod_in_message(const TradeModInMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token_no[i]; }
  at = encode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->fill_price[i]; }
  wire[at++] = record->mkt_type;
  wire[at++] = record->buy_open_close;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->new_volume[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->buy_broker_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->sell_broker_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trader_id[i]; }
  wire[at++] = record->requested_by;
  wire[at++] = record->sell_open_close;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->buy_account_number[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->sell_account_number[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->buy_participant[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->sell_participant[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  wire[at++] = record->buy_giveup_flag;
  wire[at++] = record->sell_giveup_flag;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->buy_pan[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->sell_pan[i]; }
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->reserved_60[i]; }

  return at;
}

/* Trade Mod In Message off the wire: 194 bytes from at, returning where the next byte lies */
static size_t decode_trade_mod_in_message(TradeModInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->token_no[i] = wire[at++]; }
  at = decode_contract_desc(&record->contract_desc, wire, at);
  for (size_t i = 0; i < 4; i++) { record->fill_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->fill_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->fill_price[i] = wire[at++]; }
  record->mkt_type = wire[at++];
  record->buy_open_close = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->new_volume[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->buy_broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->sell_broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trader_id[i] = wire[at++]; }
  record->requested_by = wire[at++];
  record->sell_open_close = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->buy_account_number[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->sell_account_number[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->buy_participant[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->sell_participant[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  record->buy_giveup_flag = wire[at++];
  record->sell_giveup_flag = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->buy_pan[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->sell_pan[i] = wire[at++]; }
  for (size_t i = 0; i < 60; i++) { record->reserved_60[i] = wire[at++]; }

  return at;
}

/* every field of Trade Mod In Message lies on the wire at its own offset */
static void lies_trade_mod_in_message(const TradeModInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->token_no[i]); }
  lies_contract_desc(&record->contract_desc, wire, at + 4);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->fill_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->fill_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->fill_price[i]); }
  assert(wire[at + 44] == record->mkt_type);
  assert(wire[at + 45] == record->buy_open_close);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 46 + i] == record->new_volume[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 50 + i] == record->buy_broker_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 55 + i] == record->sell_broker_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 60 + i] == record->trader_id[i]); }
  assert(wire[at + 64] == record->requested_by);
  assert(wire[at + 65] == record->sell_open_close);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 66 + i] == record->buy_account_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 76 + i] == record->sell_account_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 86 + i] == record->buy_participant[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 98 + i] == record->sell_participant[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 110 + i] == record->reserved_2[i]); }
  assert(wire[at + 112] == record->buy_giveup_flag);
  assert(wire[at + 113] == record->sell_giveup_flag);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 114 + i] == record->buy_pan[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 124 + i] == record->sell_pan[i]); }
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 134 + i] == record->reserved_60[i]); }
}

/* what was read of Trade Mod In Message is what was written, byte for byte */
static void equal_trade_mod_in_message(const TradeModInMessage *read, const TradeModInMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->token_no[i] == written->token_no[i]); }
  equal_contract_desc(&read->contract_desc, &written->contract_desc);
  for (size_t i = 0; i < 4; i++) { assert(read->fill_number[i] == written->fill_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->fill_quantity[i] == written->fill_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->fill_price[i] == written->fill_price[i]); }
  assert(read->mkt_type == written->mkt_type);
  assert(read->buy_open_close == written->buy_open_close);
  for (size_t i = 0; i < 4; i++) { assert(read->new_volume[i] == written->new_volume[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->buy_broker_id[i] == written->buy_broker_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->sell_broker_id[i] == written->sell_broker_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  assert(read->requested_by == written->requested_by);
  assert(read->sell_open_close == written->sell_open_close);
  for (size_t i = 0; i < 10; i++) { assert(read->buy_account_number[i] == written->buy_account_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->sell_account_number[i] == written->sell_account_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->buy_participant[i] == written->buy_participant[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->sell_participant[i] == written->sell_participant[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  assert(read->buy_giveup_flag == written->buy_giveup_flag);
  assert(read->sell_giveup_flag == written->sell_giveup_flag);
  for (size_t i = 0; i < 10; i++) { assert(read->buy_pan[i] == written->buy_pan[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->sell_pan[i] == written->sell_pan[i]); }
  for (size_t i = 0; i < 60; i++) { assert(read->reserved_60[i] == written->reserved_60[i]); }
}

/* Trade Mod In Message: written and read back, then read and written back */
static void check_trade_mod_in_message(void) {
  TradeModInMessage sent;
  TradeModInMessage got;
  uint8_t wire[194];
  uint8_t again[194];

  any_trade_mod_in_message(&sent);
  assert(encode_trade_mod_in_message(&sent, wire, 0) == 194);
  lies_trade_mod_in_message(&sent, wire, 0);
  assert(decode_trade_mod_in_message(&got, wire, 0) == 194);
  equal_trade_mod_in_message(&got, &sent);

  for (size_t i = 0; i < 194; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_mod_in_message(&got, wire, 0) == 194);
  assert(encode_trade_mod_in_message(&got, again, 0) == 194);
  for (size_t i = 0; i < 194; i++) { assert(again[i] == wire[i]); }
}

/* ---- Gr Request Message: 8 bytes --------------------------------------------- */

/* 2400 MS_GR_REQUEST 48 I, carried in the MS_GR_REQUEST structure */
typedef struct {
  uint8_t box_id[2];     /* bytes 0 to 1 */
  uint8_t broker_id[5];  /* bytes 2 to 6 */
  uint8_t filler;        /* byte 7 */
} GrRequestMessage;

/* any Gr Request Message at all: every byte one the checker chooses */
static void any_gr_request_message(GrRequestMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = arbitrary(); }
  record->filler = arbitrary();
}

/* Gr Request Message to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_gr_request_message(const GrRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->box_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->broker_id[i]; }
  wire[at++] = record->filler;

  return at;
}

/* Gr Request Message off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_gr_request_message(GrRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = wire[at++]; }
  record->filler = wire[at++];

  return at;
}

/* every field of Gr Request Message lies on the wire at its own offset */
static void lies_gr_request_message(const GrRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->box_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 2 + i] == record->broker_id[i]); }
  assert(wire[at + 7] == record->filler);
}

/* what was read of Gr Request Message is what was written, byte for byte */
static void equal_gr_request_message(const GrRequestMessage *read, const GrRequestMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->box_id[i] == written->box_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->broker_id[i] == written->broker_id[i]); }
  assert(read->filler == written->filler);
}

/* Gr Request Message: written and read back, then read and written back */
static void check_gr_request_message(void) {
  GrRequestMessage sent;
  GrRequestMessage got;
  uint8_t wire[8];
  uint8_t again[8];

  any_gr_request_message(&sent);
  assert(encode_gr_request_message(&sent, wire, 0) == 8);
  lies_gr_request_message(&sent, wire, 0);
  assert(decode_gr_request_message(&got, wire, 0) == 8);
  equal_gr_request_message(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_gr_request_message(&got, wire, 0) == 8);
  assert(encode_gr_request_message(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- User Addr Unlock In Message: 74 bytes ----------------------------------- */

/* 5427 USER_ADDR_UNLOCK_REQ_F 114 I O, carried in the USER_ADDR_UNLOCK_REQ_FO structure */
typedef struct {
  uint8_t user_id[4];       /* bytes 0 to 3 */
  uint8_t reserved_70[70];  /* bytes 4 to 73 */
} UserAddrUnlockInMessage;

/* any User Addr Unlock In Message at all: every byte one the checker chooses */
static void any_user_addr_unlock_in_message(UserAddrUnlockInMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  for (size_t i = 0; i < 70; i++) { record->reserved_70[i] = arbitrary(); }
}

/* User Addr Unlock In Message to the wire: 74 bytes from at, returning where the next byte goes */
static size_t encode_user_addr_unlock_in_message(const UserAddrUnlockInMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  for (size_t i = 0; i < 70; i++) { wire[at++] = record->reserved_70[i]; }

  return at;
}

/* User Addr Unlock In Message off the wire: 74 bytes from at, returning where the next byte lies */
static size_t decode_user_addr_unlock_in_message(UserAddrUnlockInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  for (size_t i = 0; i < 70; i++) { record->reserved_70[i] = wire[at++]; }

  return at;
}

/* every field of User Addr Unlock In Message lies on the wire at its own offset */
static void lies_user_addr_unlock_in_message(const UserAddrUnlockInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  for (size_t i = 0; i < 70; i++) { assert(wire[at + 4 + i] == record->reserved_70[i]); }
}

/* what was read of User Addr Unlock In Message is what was written, byte for byte */
static void equal_user_addr_unlock_in_message(const UserAddrUnlockInMessage *read, const UserAddrUnlockInMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  for (size_t i = 0; i < 70; i++) { assert(read->reserved_70[i] == written->reserved_70[i]); }
}

/* User Addr Unlock In Message: written and read back, then read and written back */
static void check_user_addr_unlock_in_message(void) {
  UserAddrUnlockInMessage sent;
  UserAddrUnlockInMessage got;
  uint8_t wire[74];
  uint8_t again[74];

  any_user_addr_unlock_in_message(&sent);
  assert(encode_user_addr_unlock_in_message(&sent, wire, 0) == 74);
  lies_user_addr_unlock_in_message(&sent, wire, 0);
  assert(decode_user_addr_unlock_in_message(&got, wire, 0) == 74);
  equal_user_addr_unlock_in_message(&got, &sent);

  for (size_t i = 0; i < 74; i++) { wire[i] = arbitrary(); }
  assert(decode_user_addr_unlock_in_message(&got, wire, 0) == 74);
  assert(encode_user_addr_unlock_in_message(&got, again, 0) == 74);
  for (size_t i = 0; i < 74; i++) { assert(again[i] == wire[i]); }
}

/* ---- Reset User Password In Message: 18 bytes -------------------------------- */

/* 5740 RESET_USER_PASSWORD_IN_ 58 I FO, carried in the RESET_USER_PASSWORD_IN_FO structure */
typedef struct {
  uint8_t user_id[4];       /* bytes 0 to 3 */
  uint8_t reserved_14[14];  /* bytes 4 to 17 */
} ResetUserPasswordInMessage;

/* any Reset User Password In Message at all: every byte one the checker chooses */
static void any_reset_user_password_in_message(ResetUserPasswordInMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = arbitrary(); }
}

/* Reset User Password In Message to the wire: 18 bytes from at, returning where the next byte goes */
static size_t encode_reset_user_password_in_message(const ResetUserPasswordInMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->reserved_14[i]; }

  return at;
}

/* Reset User Password In Message off the wire: 18 bytes from at, returning where the next byte lies */
static size_t decode_reset_user_password_in_message(ResetUserPasswordInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = wire[at++]; }

  return at;
}

/* every field of Reset User Password In Message lies on the wire at its own offset */
static void lies_reset_user_password_in_message(const ResetUserPasswordInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 4 + i] == record->reserved_14[i]); }
}

/* what was read of Reset User Password In Message is what was written, byte for byte */
static void equal_reset_user_password_in_message(const ResetUserPasswordInMessage *read, const ResetUserPasswordInMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  for (size_t i = 0; i < 14; i++) { assert(read->reserved_14[i] == written->reserved_14[i]); }
}

/* Reset User Password In Message: written and read back, then read and written back */
static void check_reset_user_password_in_message(void) {
  ResetUserPasswordInMessage sent;
  ResetUserPasswordInMessage got;
  uint8_t wire[18];
  uint8_t again[18];

  any_reset_user_password_in_message(&sent);
  assert(encode_reset_user_password_in_message(&sent, wire, 0) == 18);
  lies_reset_user_password_in_message(&sent, wire, 0);
  assert(decode_reset_user_password_in_message(&got, wire, 0) == 18);
  equal_reset_user_password_in_message(&got, &sent);

  for (size_t i = 0; i < 18; i++) { wire[i] = arbitrary(); }
  assert(decode_reset_user_password_in_message(&got, wire, 0) == 18);
  assert(encode_reset_user_password_in_message(&got, again, 0) == 18);
  for (size_t i = 0; i < 18; i++) { assert(again[i] == wire[i]); }
}

/* ---- Col User Status Change In Message: 12 bytes ----------------------------- */

/* 5744 COL_USER_STATUS_CHANGE_ 52 I REQ, carried in the COL_USER_STATUS_CHANGE_REQ structure */
typedef struct {
  uint8_t user_id[4];     /* bytes 0 to 3 */
  uint8_t col_user_bit;   /* byte 4 */
  uint8_t reserved_7[7];  /* bytes 5 to 11 */
} ColUserStatusChangeInMessage;

/* any Col User Status Change In Message at all: every byte one the checker chooses */
static void any_col_user_status_change_in_message(ColUserStatusChangeInMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  record->col_user_bit = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = arbitrary(); }
}

/* Col User Status Change In Message to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_col_user_status_change_in_message(const ColUserStatusChangeInMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  wire[at++] = record->col_user_bit;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->reserved_7[i]; }

  return at;
}

/* Col User Status Change In Message off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_col_user_status_change_in_message(ColUserStatusChangeInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  record->col_user_bit = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = wire[at++]; }

  return at;
}

/* every field of Col User Status Change In Message lies on the wire at its own offset */
static void lies_col_user_status_change_in_message(const ColUserStatusChangeInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  assert(wire[at + 4] == record->col_user_bit);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 5 + i] == record->reserved_7[i]); }
}

/* what was read of Col User Status Change In Message is what was written, byte for byte */
static void equal_col_user_status_change_in_message(const ColUserStatusChangeInMessage *read, const ColUserStatusChangeInMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  assert(read->col_user_bit == written->col_user_bit);
  for (size_t i = 0; i < 7; i++) { assert(read->reserved_7[i] == written->reserved_7[i]); }
}

/* Col User Status Change In Message: written and read back, then read and written back */
static void check_col_user_status_change_in_message(void) {
  ColUserStatusChangeInMessage sent;
  ColUserStatusChangeInMessage got;
  uint8_t wire[12];
  uint8_t again[12];

  any_col_user_status_change_in_message(&sent);
  assert(encode_col_user_status_change_in_message(&sent, wire, 0) == 12);
  lies_col_user_status_change_in_message(&sent, wire, 0);
  assert(decode_col_user_status_change_in_message(&got, wire, 0) == 12);
  equal_col_user_status_change_in_message(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_col_user_status_change_in_message(&got, wire, 0) == 12);
  assert(encode_col_user_status_change_in_message(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- User Trd Mod Cxl Status Chg In Message: 12 bytes ------------------------ */

/* Sets the trade modification or cancellation status of a user */
typedef struct {
  uint8_t user_id[4];       /* bytes 0 to 3 */
  uint8_t trd_mod_cxl_bit;  /* byte 4 */
  uint8_t reserved_7[7];    /* bytes 5 to 11 */
} UserTrdModCxlStatusChgInMessage;

/* any User Trd Mod Cxl Status Chg In Message at all: every byte one the checker chooses */
static void any_user_trd_mod_cxl_status_chg_in_message(UserTrdModCxlStatusChgInMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = arbitrary(); }
  record->trd_mod_cxl_bit = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = arbitrary(); }
}

/* User Trd Mod Cxl Status Chg In Message to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_user_trd_mod_cxl_status_chg_in_message(const UserTrdModCxlStatusChgInMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->user_id[i]; }
  wire[at++] = record->trd_mod_cxl_bit;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->reserved_7[i]; }

  return at;
}

/* User Trd Mod Cxl Status Chg In Message off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_user_trd_mod_cxl_status_chg_in_message(UserTrdModCxlStatusChgInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->user_id[i] = wire[at++]; }
  record->trd_mod_cxl_bit = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = wire[at++]; }

  return at;
}

/* every field of User Trd Mod Cxl Status Chg In Message lies on the wire at its own offset */
static void lies_user_trd_mod_cxl_status_chg_in_message(const UserTrdModCxlStatusChgInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->user_id[i]); }
  assert(wire[at + 4] == record->trd_mod_cxl_bit);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 5 + i] == record->reserved_7[i]); }
}

/* what was read of User Trd Mod Cxl Status Chg In Message is what was written, byte for byte */
static void equal_user_trd_mod_cxl_status_chg_in_message(const UserTrdModCxlStatusChgInMessage *read, const UserTrdModCxlStatusChgInMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->user_id[i] == written->user_id[i]); }
  assert(read->trd_mod_cxl_bit == written->trd_mod_cxl_bit);
  for (size_t i = 0; i < 7; i++) { assert(read->reserved_7[i] == written->reserved_7[i]); }
}

/* User Trd Mod Cxl Status Chg In Message: written and read back, then read and written back */
static void check_user_trd_mod_cxl_status_chg_in_message(void) {
  UserTrdModCxlStatusChgInMessage sent;
  UserTrdModCxlStatusChgInMessage got;
  uint8_t wire[12];
  uint8_t again[12];

  any_user_trd_mod_cxl_status_chg_in_message(&sent);
  assert(encode_user_trd_mod_cxl_status_chg_in_message(&sent, wire, 0) == 12);
  lies_user_trd_mod_cxl_status_chg_in_message(&sent, wire, 0);
  assert(decode_user_trd_mod_cxl_status_chg_in_message(&got, wire, 0) == 12);
  equal_user_trd_mod_cxl_status_chg_in_message(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_user_trd_mod_cxl_status_chg_in_message(&got, wire, 0) == 12);
  assert(encode_user_trd_mod_cxl_status_chg_in_message(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- St Market Status: 8 bytes ----------------------------------------------- */

/* ST_MARKET_STATUS */
typedef struct {
  uint8_t normal[2];   /* bytes 0 to 1 */
  uint8_t oddlot[2];   /* bytes 2 to 3 */
  uint8_t spot[2];     /* bytes 4 to 5 */
  uint8_t auction[2];  /* bytes 6 to 7 */
} StMarketStatus;

/* any St Market Status at all: every byte one the checker chooses */
static void any_st_market_status(StMarketStatus *record) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = arbitrary(); }
}

/* St Market Status to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_st_market_status(const StMarketStatus *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->normal[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->oddlot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->spot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->auction[i]; }

  return at;
}

/* St Market Status off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_st_market_status(StMarketStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = wire[at++]; }

  return at;
}

/* every field of St Market Status lies on the wire at its own offset */
static void lies_st_market_status(const StMarketStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->auction[i]); }
}

/* what was read of St Market Status is what was written, byte for byte */
static void equal_st_market_status(const StMarketStatus *read, const StMarketStatus *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->normal[i] == written->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->oddlot[i] == written->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->spot[i] == written->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->auction[i] == written->auction[i]); }
}

/* St Market Status: written and read back, then read and written back */
static void check_st_market_status(void) {
  StMarketStatus sent;
  StMarketStatus got;
  uint8_t wire[8];
  uint8_t again[8];

  any_st_market_status(&sent);
  assert(encode_st_market_status(&sent, wire, 0) == 8);
  lies_st_market_status(&sent, wire, 0);
  assert(decode_st_market_status(&got, wire, 0) == 8);
  equal_st_market_status(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_st_market_status(&got, wire, 0) == 8);
  assert(encode_st_market_status(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- St Ex Market Status: 8 bytes -------------------------------------------- */

/* ST_EX_MARKET_STATUS */
typedef struct {
  uint8_t normal[2];   /* bytes 0 to 1 */
  uint8_t oddlot[2];   /* bytes 2 to 3 */
  uint8_t spot[2];     /* bytes 4 to 5 */
  uint8_t auction[2];  /* bytes 6 to 7 */
} StExMarketStatus;

/* any St Ex Market Status at all: every byte one the checker chooses */
static void any_st_ex_market_status(StExMarketStatus *record) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = arbitrary(); }
}

/* St Ex Market Status to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_st_ex_market_status(const StExMarketStatus *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->normal[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->oddlot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->spot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->auction[i]; }

  return at;
}

/* St Ex Market Status off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_st_ex_market_status(StExMarketStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = wire[at++]; }

  return at;
}

/* every field of St Ex Market Status lies on the wire at its own offset */
static void lies_st_ex_market_status(const StExMarketStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->auction[i]); }
}

/* what was read of St Ex Market Status is what was written, byte for byte */
static void equal_st_ex_market_status(const StExMarketStatus *read, const StExMarketStatus *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->normal[i] == written->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->oddlot[i] == written->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->spot[i] == written->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->auction[i] == written->auction[i]); }
}

/* St Ex Market Status: written and read back, then read and written back */
static void check_st_ex_market_status(void) {
  StExMarketStatus sent;
  StExMarketStatus got;
  uint8_t wire[8];
  uint8_t again[8];

  any_st_ex_market_status(&sent);
  assert(encode_st_ex_market_status(&sent, wire, 0) == 8);
  lies_st_ex_market_status(&sent, wire, 0);
  assert(decode_st_ex_market_status(&got, wire, 0) == 8);
  equal_st_ex_market_status(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_st_ex_market_status(&got, wire, 0) == 8);
  assert(encode_st_ex_market_status(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- St Pl Market Status: 8 bytes -------------------------------------------- */

/* ST_PL_MARKET_STATUS */
typedef struct {
  uint8_t normal[2];   /* bytes 0 to 1 */
  uint8_t oddlot[2];   /* bytes 2 to 3 */
  uint8_t spot[2];     /* bytes 4 to 5 */
  uint8_t auction[2];  /* bytes 6 to 7 */
} StPlMarketStatus;

/* any St Pl Market Status at all: every byte one the checker chooses */
static void any_st_pl_market_status(StPlMarketStatus *record) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = arbitrary(); }
}

/* St Pl Market Status to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_st_pl_market_status(const StPlMarketStatus *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->normal[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->oddlot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->spot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->auction[i]; }

  return at;
}

/* St Pl Market Status off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_st_pl_market_status(StPlMarketStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = wire[at++]; }

  return at;
}

/* every field of St Pl Market Status lies on the wire at its own offset */
static void lies_st_pl_market_status(const StPlMarketStatus *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->auction[i]); }
}

/* what was read of St Pl Market Status is what was written, byte for byte */
static void equal_st_pl_market_status(const StPlMarketStatus *read, const StPlMarketStatus *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->normal[i] == written->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->oddlot[i] == written->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->spot[i] == written->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->auction[i] == written->auction[i]); }
}

/* St Pl Market Status: written and read back, then read and written back */
static void check_st_pl_market_status(void) {
  StPlMarketStatus sent;
  StPlMarketStatus got;
  uint8_t wire[8];
  uint8_t again[8];

  any_st_pl_market_status(&sent);
  assert(encode_st_pl_market_status(&sent, wire, 0) == 8);
  lies_st_pl_market_status(&sent, wire, 0);
  assert(decode_st_pl_market_status(&got, wire, 0) == 8);
  equal_st_pl_market_status(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_st_pl_market_status(&got, wire, 0) == 8);
  assert(encode_st_pl_market_status(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Update Localdb In Message: 42 bytes ------------------------------------- */

/* 7300 MS_UPDATE_LOCAL_DATABA 82 I SE, carried in the MS_UPDATE_LOCAL_DATABASE structure */
typedef struct {
  uint8_t last_update_security_time[4];     /* bytes 0 to 3 */
  uint8_t last_update_participant_time[4];  /* bytes 4 to 7 */
  uint8_t last_update_instrument_time[4];   /* bytes 8 to 11 */
  uint8_t last_update_index_time[4];        /* bytes 12 to 15 */
  uint8_t request_for_open_orders;          /* byte 16 */
  uint8_t c_filler;                         /* byte 17 */
  StMarketStatus st_market_status;          /* bytes 18 to 25 */
  StExMarketStatus st_ex_market_status;     /* bytes 26 to 33 */
  StPlMarketStatus st_pl_market_status;     /* bytes 34 to 41 */
} UpdateLocaldbInMessage;

/* any Update Localdb In Message at all: every byte one the checker chooses */
static void any_update_localdb_in_message(UpdateLocaldbInMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->last_update_security_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_update_participant_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_update_instrument_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->last_update_index_time[i] = arbitrary(); }
  record->request_for_open_orders = arbitrary();
  record->c_filler = arbitrary();
  any_st_market_status(&record->st_market_status);
  any_st_ex_market_status(&record->st_ex_market_status);
  any_st_pl_market_status(&record->st_pl_market_status);
}

/* Update Localdb In Message to the wire: 42 bytes from at, returning where the next byte goes */
static size_t encode_update_localdb_in_message(const UpdateLocaldbInMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_update_security_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_update_participant_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_update_instrument_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->last_update_index_time[i]; }
  wire[at++] = record->request_for_open_orders;
  wire[at++] = record->c_filler;
  at = encode_st_market_status(&record->st_market_status, wire, at);
  at = encode_st_ex_market_status(&record->st_ex_market_status, wire, at);
  at = encode_st_pl_market_status(&record->st_pl_market_status, wire, at);

  return at;
}

/* Update Localdb In Message off the wire: 42 bytes from at, returning where the next byte lies */
static size_t decode_update_localdb_in_message(UpdateLocaldbInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->last_update_security_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_update_participant_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_update_instrument_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->last_update_index_time[i] = wire[at++]; }
  record->request_for_open_orders = wire[at++];
  record->c_filler = wire[at++];
  at = decode_st_market_status(&record->st_market_status, wire, at);
  at = decode_st_ex_market_status(&record->st_ex_market_status, wire, at);
  at = decode_st_pl_market_status(&record->st_pl_market_status, wire, at);

  return at;
}

/* every field of Update Localdb In Message lies on the wire at its own offset */
static void lies_update_localdb_in_message(const UpdateLocaldbInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->last_update_security_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->last_update_participant_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->last_update_instrument_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->last_update_index_time[i]); }
  assert(wire[at + 16] == record->request_for_open_orders);
  assert(wire[at + 17] == record->c_filler);
  lies_st_market_status(&record->st_market_status, wire, at + 18);
  lies_st_ex_market_status(&record->st_ex_market_status, wire, at + 26);
  lies_st_pl_market_status(&record->st_pl_market_status, wire, at + 34);
}

/* what was read of Update Localdb In Message is what was written, byte for byte */
static void equal_update_localdb_in_message(const UpdateLocaldbInMessage *read, const UpdateLocaldbInMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->last_update_security_time[i] == written->last_update_security_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_update_participant_time[i] == written->last_update_participant_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_update_instrument_time[i] == written->last_update_instrument_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->last_update_index_time[i] == written->last_update_index_time[i]); }
  assert(read->request_for_open_orders == written->request_for_open_orders);
  assert(read->c_filler == written->c_filler);
  equal_st_market_status(&read->st_market_status, &written->st_market_status);
  equal_st_ex_market_status(&read->st_ex_market_status, &written->st_ex_market_status);
  equal_st_pl_market_status(&read->st_pl_market_status, &written->st_pl_market_status);
}

/* Update Localdb In Message: written and read back, then read and written back */
static void check_update_localdb_in_message(void) {
  UpdateLocaldbInMessage sent;
  UpdateLocaldbInMessage got;
  uint8_t wire[42];
  uint8_t again[42];

  any_update_localdb_in_message(&sent);
  assert(encode_update_localdb_in_message(&sent, wire, 0) == 42);
  lies_update_localdb_in_message(&sent, wire, 0);
  assert(decode_update_localdb_in_message(&got, wire, 0) == 42);
  equal_update_localdb_in_message(&got, &sent);

  for (size_t i = 0; i < 42; i++) { wire[i] = arbitrary(); }
  assert(decode_update_localdb_in_message(&got, wire, 0) == 42);
  assert(encode_update_localdb_in_message(&got, again, 0) == 42);
  for (size_t i = 0; i < 42; i++) { assert(again[i] == wire[i]); }
}

/* ---- Box Sign On Request In Message: 20 bytes -------------------------------- */

/* 23000 MS_BOX_SIGN_ON_REQUEST 60 I _IN Confidential Commodity Derivatives Trading System - Protocol for Non-Neat Front End, carried in the MS_BOX_SIGN_ON_REQUEST_IN structure */
typedef struct {
  uint8_t box_id[2];       /* bytes 0 to 1 */
  uint8_t broker_id[5];    /* bytes 2 to 6 */
  uint8_t reserved_5[5];   /* bytes 7 to 11 */
  uint8_t session_key[8];  /* bytes 12 to 19 */
} BoxSignOnRequestInMessage;

/* any Box Sign On Request In Message at all: every byte one the checker chooses */
static void any_box_sign_on_request_in_message(BoxSignOnRequestInMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->reserved_5[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->session_key[i] = arbitrary(); }
}

/* Box Sign On Request In Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_box_sign_on_request_in_message(const BoxSignOnRequestInMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->box_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->broker_id[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->reserved_5[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->session_key[i]; }

  return at;
}

/* Box Sign On Request In Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_box_sign_on_request_in_message(BoxSignOnRequestInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->broker_id[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->reserved_5[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->session_key[i] = wire[at++]; }

  return at;
}

/* every field of Box Sign On Request In Message lies on the wire at its own offset */
static void lies_box_sign_on_request_in_message(const BoxSignOnRequestInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->box_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 2 + i] == record->broker_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 7 + i] == record->reserved_5[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->session_key[i]); }
}

/* what was read of Box Sign On Request In Message is what was written, byte for byte */
static void equal_box_sign_on_request_in_message(const BoxSignOnRequestInMessage *read, const BoxSignOnRequestInMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->box_id[i] == written->box_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->broker_id[i] == written->broker_id[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->reserved_5[i] == written->reserved_5[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->session_key[i] == written->session_key[i]); }
}

/* Box Sign On Request In Message: written and read back, then read and written back */
static void check_box_sign_on_request_in_message(void) {
  BoxSignOnRequestInMessage sent;
  BoxSignOnRequestInMessage got;
  uint8_t wire[20];
  uint8_t again[20];

  any_box_sign_on_request_in_message(&sent);
  assert(encode_box_sign_on_request_in_message(&sent, wire, 0) == 20);
  lies_box_sign_on_request_in_message(&sent, wire, 0);
  assert(decode_box_sign_on_request_in_message(&got, wire, 0) == 20);
  equal_box_sign_on_request_in_message(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_box_sign_on_request_in_message(&got, wire, 0) == 20);
  assert(encode_box_sign_on_request_in_message(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Secure Box Registration Request In Message: 2 bytes --------------------- */

/* Secure Box Registration Request In, carried in the MS_SECURE_BOX_REGISTRATION_REQUEST_IN structure */
typedef struct {
  uint8_t box_id[2];  /* bytes 0 to 1 */
} SecureBoxRegistrationRequestInMessage;

/* any Secure Box Registration Request In Message at all: every byte one the checker chooses */
static void any_secure_box_registration_request_in_message(SecureBoxRegistrationRequestInMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = arbitrary(); }
}

/* Secure Box Registration Request In Message to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_secure_box_registration_request_in_message(const SecureBoxRegistrationRequestInMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->box_id[i]; }

  return at;
}

/* Secure Box Registration Request In Message off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_secure_box_registration_request_in_message(SecureBoxRegistrationRequestInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->box_id[i] = wire[at++]; }

  return at;
}

/* every field of Secure Box Registration Request In Message lies on the wire at its own offset */
static void lies_secure_box_registration_request_in_message(const SecureBoxRegistrationRequestInMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->box_id[i]); }
}

/* what was read of Secure Box Registration Request In Message is what was written, byte for byte */
static void equal_secure_box_registration_request_in_message(const SecureBoxRegistrationRequestInMessage *read, const SecureBoxRegistrationRequestInMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->box_id[i] == written->box_id[i]); }
}

/* Secure Box Registration Request In Message: written and read back, then read and written back */
static void check_secure_box_registration_request_in_message(void) {
  SecureBoxRegistrationRequestInMessage sent;
  SecureBoxRegistrationRequestInMessage got;
  uint8_t wire[2];
  uint8_t again[2];

  any_secure_box_registration_request_in_message(&sent);
  assert(encode_secure_box_registration_request_in_message(&sent, wire, 0) == 2);
  lies_secure_box_registration_request_in_message(&sent, wire, 0);
  assert(decode_secure_box_registration_request_in_message(&got, wire, 0) == 2);
  equal_secure_box_registration_request_in_message(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_secure_box_registration_request_in_message(&got, wire, 0) == 2);
  assert(encode_secure_box_registration_request_in_message(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_message_header();
  check_system_information_in_message();
  check_contract_desc();
  check_ms_spd_leg_info_leg2();
  check_ms_spd_leg_info_leg3();
  check_trade_cancel_in_message();
  check_trade_mod_in_message();
  check_gr_request_message();
  check_user_addr_unlock_in_message();
  check_reset_user_password_in_message();
  check_col_user_status_change_in_message();
  check_user_trd_mod_cxl_status_chg_in_message();
  check_st_market_status();
  check_st_ex_market_status();
  check_st_pl_market_status();
  check_update_localdb_in_message();
  check_box_sign_on_request_in_message();
  check_secure_box_registration_request_in_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
