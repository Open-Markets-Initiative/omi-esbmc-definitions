// nseindia/nseix/broadcast/NseIx_Broadcast_v1_12.c
/*
 * National Stock Exchange of India Ltd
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
 *   - a Conversion rule
 *   - a Composite rule
 *   - a run of a stated number of entries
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

/* ---- Bcast Header: 40 bytes -------------------------------------------------- */

/* BCAST_HEADER */
typedef struct {
  uint8_t reserved_0[2];        /* bytes 0 to 1 */
  uint8_t reserved_2[2];        /* bytes 2 to 3 */
  uint8_t log_time[4];          /* bytes 4 to 7 */
  uint8_t alpha_char[2];        /* bytes 8 to 9 */
  uint8_t transaction_code[2];  /* bytes 10 to 11 */
  uint8_t error_code[2];        /* bytes 12 to 13 */
  uint8_t bc_seq_no[4];         /* bytes 14 to 17 */
  uint8_t reserved_18;          /* byte 18 */
  uint8_t reserved_19[3];       /* bytes 19 to 21 */
  uint8_t time_stamp_2[8];      /* bytes 22 to 29 */
  uint8_t filler_2[8];          /* bytes 30 to 37 */
  uint8_t message_length[2];    /* bytes 38 to 39 */
} BcastHeader;

/* any Bcast Header at all: every byte one the checker chooses */
static void any_bcast_header(BcastHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->reserved_0[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->log_time[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->alpha_char[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->transaction_code[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->error_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bc_seq_no[i] = arbitrary(); }
  record->reserved_18 = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->reserved_19[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->time_stamp_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->filler_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
}

/* Bcast Header to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_bcast_header(const BcastHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_0[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->log_time[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->alpha_char[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->transaction_code[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->error_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bc_seq_no[i]; }
  wire[at++] = record->reserved_18;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->reserved_19[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->time_stamp_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->filler_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }

  return at;
}

/* Bcast Header off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_bcast_header(BcastHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->reserved_0[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->log_time[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->alpha_char[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->transaction_code[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->error_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bc_seq_no[i] = wire[at++]; }
  record->reserved_18 = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->reserved_19[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->time_stamp_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->filler_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }

  return at;
}

/* every field of Bcast Header lies on the wire at its own offset */
static void lies_bcast_header(const BcastHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->reserved_0[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->log_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->alpha_char[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->transaction_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->error_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->bc_seq_no[i]); }
  assert(wire[at + 18] == record->reserved_18);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 19 + i] == record->reserved_19[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->time_stamp_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 30 + i] == record->filler_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->message_length[i]); }
}

/* what was read of Bcast Header is what was written, byte for byte */
static void equal_bcast_header(const BcastHeader *read, const BcastHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_0[i] == written->reserved_0[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->log_time[i] == written->log_time[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->alpha_char[i] == written->alpha_char[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->transaction_code[i] == written->transaction_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->error_code[i] == written->error_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bc_seq_no[i] == written->bc_seq_no[i]); }
  assert(read->reserved_18 == written->reserved_18);
  for (size_t i = 0; i < 3; i++) { assert(read->reserved_19[i] == written->reserved_19[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->time_stamp_2[i] == written->time_stamp_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->filler_2[i] == written->filler_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
}

/* Bcast Header: written and read back, then read and written back */
static void check_bcast_header(void) {
  BcastHeader sent;
  BcastHeader got;
  uint8_t wire[40];
  uint8_t again[40];

  any_bcast_header(&sent);
  assert(encode_bcast_header(&sent, wire, 0) == 40);
  lies_bcast_header(&sent, wire, 0);
  assert(decode_bcast_header(&got, wire, 0) == 40);
  equal_bcast_header(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_bcast_header(&got, wire, 0) == 40);
  assert(encode_bcast_header(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Broadcast Journal Vct Message: 279 bytes -------------------------------- */

/* Carries a general message broadcast to the trading terminals */
typedef struct {
  uint8_t branch_number[2];             /* bytes 0 to 1 */
  uint8_t broker_number[5];             /* bytes 2 to 6 */
  uint8_t action_code[3];               /* bytes 7 to 9 */
  uint8_t st_bcast_destination[2];      /* bytes 10 to 11 */
  uint8_t reserved_26[26];              /* bytes 12 to 37 */
  uint8_t broadcast_message_length[2];  /* bytes 38 to 39 */
  uint8_t broadcast_message[239];       /* bytes 40 to 278 */
} BroadcastJournalVctMessage;

/* any Broadcast Journal Vct Message at all: every byte one the checker chooses */
static void any_broadcast_journal_vct_message(BroadcastJournalVctMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->branch_number[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->broker_number[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->action_code[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->st_bcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 26; i++) { record->reserved_26[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 239; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Broadcast Journal Vct Message to the wire: 279 bytes from at, returning where the next byte goes */
static size_t encode_broadcast_journal_vct_message(const BroadcastJournalVctMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->branch_number[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->broker_number[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->action_code[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->st_bcast_destination[i]; }
  for (size_t i = 0; i < 26; i++) { wire[at++] = record->reserved_26[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 239; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Broadcast Journal Vct Message off the wire: 279 bytes from at, returning where the next byte lies */
static size_t decode_broadcast_journal_vct_message(BroadcastJournalVctMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->branch_number[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->broker_number[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->action_code[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->st_bcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 26; i++) { record->reserved_26[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 239; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Broadcast Journal Vct Message lies on the wire at its own offset */
static void lies_broadcast_journal_vct_message(const BroadcastJournalVctMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->branch_number[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 2 + i] == record->broker_number[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 7 + i] == record->action_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->st_bcast_destination[i]); }
  for (size_t i = 0; i < 26; i++) { assert(wire[at + 12 + i] == record->reserved_26[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 38 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 239; i++) { assert(wire[at + 40 + i] == record->broadcast_message[i]); }
}

/* what was read of Broadcast Journal Vct Message is what was written, byte for byte */
static void equal_broadcast_journal_vct_message(const BroadcastJournalVctMessage *read, const BroadcastJournalVctMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->branch_number[i] == written->branch_number[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->broker_number[i] == written->broker_number[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->action_code[i] == written->action_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->st_bcast_destination[i] == written->st_bcast_destination[i]); }
  for (size_t i = 0; i < 26; i++) { assert(read->reserved_26[i] == written->reserved_26[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 239; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Broadcast Journal Vct Message: written and read back, then read and written back */
static void check_broadcast_journal_vct_message(void) {
  BroadcastJournalVctMessage sent;
  BroadcastJournalVctMessage got;
  uint8_t wire[279];
  uint8_t again[279];

  any_broadcast_journal_vct_message(&sent);
  assert(encode_broadcast_journal_vct_message(&sent, wire, 0) == 279);
  lies_broadcast_journal_vct_message(&sent, wire, 0);
  assert(decode_broadcast_journal_vct_message(&got, wire, 0) == 279);
  equal_broadcast_journal_vct_message(&got, &sent);

  for (size_t i = 0; i < 279; i++) { wire[i] = arbitrary(); }
  assert(decode_broadcast_journal_vct_message(&got, wire, 0) == 279);
  assert(encode_broadcast_journal_vct_message(&got, again, 0) == 279);
  for (size_t i = 0; i < 279; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sec Info: 30 bytes ------------------------------------------------------ */

/* SEC_INFO */
typedef struct {
  uint8_t instrument_name[6];  /* bytes 0 to 5 */
  uint8_t symbol[10];          /* bytes 6 to 15 */
  uint8_t series[2];           /* bytes 16 to 17 */
  uint8_t expiry_date[4];      /* bytes 18 to 21 */
  uint8_t strike_price[4];     /* bytes 22 to 25 */
  uint8_t option_type[2];      /* bytes 26 to 27 */
  uint8_t ca_level[2];         /* bytes 28 to 29 */
} SecInfo;

/* any Sec Info at all: every byte one the checker chooses */
static void any_sec_info(SecInfo *record) {
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->series[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->expiry_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->option_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ca_level[i] = arbitrary(); }
}

/* Sec Info to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_sec_info(const SecInfo *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->instrument_name[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->series[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expiry_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->option_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ca_level[i]; }

  return at;
}

/* Sec Info off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_sec_info(SecInfo *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->series[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->expiry_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->option_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ca_level[i] = wire[at++]; }

  return at;
}

/* every field of Sec Info lies on the wire at its own offset */
static void lies_sec_info(const SecInfo *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->instrument_name[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 6 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->series[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->expiry_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 26 + i] == record->option_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 28 + i] == record->ca_level[i]); }
}

/* what was read of Sec Info is what was written, byte for byte */
static void equal_sec_info(const SecInfo *read, const SecInfo *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->instrument_name[i] == written->instrument_name[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->series[i] == written->series[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->expiry_date[i] == written->expiry_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->option_type[i] == written->option_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ca_level[i] == written->ca_level[i]); }
}

/* Sec Info: written and read back, then read and written back */
static void check_sec_info(void) {
  SecInfo sent;
  SecInfo got;
  uint8_t wire[30];
  uint8_t again[30];

  any_sec_info(&sent);
  assert(encode_sec_info(&sent, wire, 0) == 30);
  lies_sec_info(&sent, wire, 0);
  assert(decode_sec_info(&got, wire, 0) == 30);
  equal_sec_info(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_sec_info(&got, wire, 0) == 30);
  assert(encode_sec_info(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Instrument Master Change Message: 39 bytes ------------------------------ */

/* Broadcasts a change to the instrument master */
typedef struct {
  uint8_t instrument_id[2];                /* bytes 0 to 1 */
  uint8_t instrument_name[6];              /* bytes 2 to 7 */
  uint8_t instrument_description[26];      /* bytes 8 to 33 */
  uint8_t instrument_update_date_time[4];  /* bytes 34 to 37 */
  uint8_t delete_flag;                     /* byte 38 */
} InstrumentMasterChangeMessage;

/* any Instrument Master Change Message at all: every byte one the checker chooses */
static void any_instrument_master_change_message(InstrumentMasterChangeMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = arbitrary(); }
  for (size_t i = 0; i < 26; i++) { record->instrument_description[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_update_date_time[i] = arbitrary(); }
  record->delete_flag = arbitrary();
}

/* Instrument Master Change Message to the wire: 39 bytes from at, returning where the next byte goes */
static size_t encode_instrument_master_change_message(const InstrumentMasterChangeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->instrument_name[i]; }
  for (size_t i = 0; i < 26; i++) { wire[at++] = record->instrument_description[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_update_date_time[i]; }
  wire[at++] = record->delete_flag;

  return at;
}

/* Instrument Master Change Message off the wire: 39 bytes from at, returning where the next byte lies */
static size_t decode_instrument_master_change_message(InstrumentMasterChangeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = wire[at++]; }
  for (size_t i = 0; i < 26; i++) { record->instrument_description[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_update_date_time[i] = wire[at++]; }
  record->delete_flag = wire[at++];

  return at;
}

/* every field of Instrument Master Change Message lies on the wire at its own offset */
static void lies_instrument_master_change_message(const InstrumentMasterChangeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 2 + i] == record->instrument_name[i]); }
  for (size_t i = 0; i < 26; i++) { assert(wire[at + 8 + i] == record->instrument_description[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->instrument_update_date_time[i]); }
  assert(wire[at + 38] == record->delete_flag);
}

/* what was read of Instrument Master Change Message is what was written, byte for byte */
static void equal_instrument_master_change_message(const InstrumentMasterChangeMessage *read, const InstrumentMasterChangeMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->instrument_name[i] == written->instrument_name[i]); }
  for (size_t i = 0; i < 26; i++) { assert(read->instrument_description[i] == written->instrument_description[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_update_date_time[i] == written->instrument_update_date_time[i]); }
  assert(read->delete_flag == written->delete_flag);
}

/* Instrument Master Change Message: written and read back, then read and written back */
static void check_instrument_master_change_message(void) {
  InstrumentMasterChangeMessage sent;
  InstrumentMasterChangeMessage got;
  uint8_t wire[39];
  uint8_t again[39];

  any_instrument_master_change_message(&sent);
  assert(encode_instrument_master_change_message(&sent, wire, 0) == 39);
  lies_instrument_master_change_message(&sent, wire, 0);
  assert(decode_instrument_master_change_message(&got, wire, 0) == 39);
  equal_instrument_master_change_message(&got, &sent);

  for (size_t i = 0; i < 39; i++) { wire[i] = arbitrary(); }
  assert(decode_instrument_master_change_message(&got, wire, 0) == 39);
  assert(encode_instrument_master_change_message(&got, again, 0) == 39);
  for (size_t i = 0; i < 39; i++) { assert(again[i] == wire[i]); }
}

/* ---- Participant Master Change Message: 43 bytes ----------------------------- */

/* Broadcasts a change to a participant */
typedef struct {
  uint8_t participant_id[12];               /* bytes 0 to 11 */
  uint8_t participant_name[25];             /* bytes 12 to 36 */
  uint8_t participant_status;               /* byte 37 */
  uint8_t participant_update_date_time[4];  /* bytes 38 to 41 */
  uint8_t delete_flag;                      /* byte 42 */
} ParticipantMasterChangeMessage;

/* any Participant Master Change Message at all: every byte one the checker chooses */
static void any_participant_master_change_message(ParticipantMasterChangeMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->participant_id[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->participant_name[i] = arbitrary(); }
  record->participant_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->participant_update_date_time[i] = arbitrary(); }
  record->delete_flag = arbitrary();
}

/* Participant Master Change Message to the wire: 43 bytes from at, returning where the next byte goes */
static size_t encode_participant_master_change_message(const ParticipantMasterChangeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->participant_id[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->participant_name[i]; }
  wire[at++] = record->participant_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->participant_update_date_time[i]; }
  wire[at++] = record->delete_flag;

  return at;
}

/* Participant Master Change Message off the wire: 43 bytes from at, returning where the next byte lies */
static size_t decode_participant_master_change_message(ParticipantMasterChangeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->participant_id[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->participant_name[i] = wire[at++]; }
  record->participant_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->participant_update_date_time[i] = wire[at++]; }
  record->delete_flag = wire[at++];

  return at;
}

/* every field of Participant Master Change Message lies on the wire at its own offset */
static void lies_participant_master_change_message(const ParticipantMasterChangeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->participant_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 12 + i] == record->participant_name[i]); }
  assert(wire[at + 37] == record->participant_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 38 + i] == record->participant_update_date_time[i]); }
  assert(wire[at + 42] == record->delete_flag);
}

/* what was read of Participant Master Change Message is what was written, byte for byte */
static void equal_participant_master_change_message(const ParticipantMasterChangeMessage *read, const ParticipantMasterChangeMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->participant_id[i] == written->participant_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->participant_name[i] == written->participant_name[i]); }
  assert(read->participant_status == written->participant_status);
  for (size_t i = 0; i < 4; i++) { assert(read->participant_update_date_time[i] == written->participant_update_date_time[i]); }
  assert(read->delete_flag == written->delete_flag);
}

/* Participant Master Change Message: written and read back, then read and written back */
static void check_participant_master_change_message(void) {
  ParticipantMasterChangeMessage sent;
  ParticipantMasterChangeMessage got;
  uint8_t wire[43];
  uint8_t again[43];

  any_participant_master_change_message(&sent);
  assert(encode_participant_master_change_message(&sent, wire, 0) == 43);
  lies_participant_master_change_message(&sent, wire, 0);
  assert(decode_participant_master_change_message(&got, wire, 0) == 43);
  equal_participant_master_change_message(&got, &sent);

  for (size_t i = 0; i < 43; i++) { wire[i] = arbitrary(); }
  assert(decode_participant_master_change_message(&got, wire, 0) == 43);
  assert(encode_participant_master_change_message(&got, again, 0) == 43);
  for (size_t i = 0; i < 43; i++) { assert(again[i] == wire[i]); }
}

/* ---- Turnover Exceeded Message: 58 bytes ------------------------------------- */

/* Broadcast when a broker's turnover limit is about to exceed or has exceeded, or when the broker is reactivated */
typedef struct {
  uint8_t broker_code[5];          /* bytes 0 to 4 */
  uint8_t counter_broker_code[5];  /* bytes 5 to 9 */
  uint8_t warning_type[2];         /* bytes 10 to 11 */
  uint8_t token[4];                /* bytes 12 to 15 */
  uint8_t instrument_name[6];      /* bytes 16 to 21 */
  uint8_t symbol[10];              /* bytes 22 to 31 */
  uint8_t expiry_date[4];          /* bytes 32 to 35 */
  uint8_t strike_price[4];         /* bytes 36 to 39 */
  uint8_t option_type[2];          /* bytes 40 to 41 */
  uint8_t ca_level[2];             /* bytes 42 to 43 */
  uint8_t trade_number[4];         /* bytes 44 to 47 */
  uint8_t trade_price[4];          /* bytes 48 to 51 */
  uint8_t trade_volume[4];         /* bytes 52 to 55 */
  uint8_t final;                   /* byte 56 */
  uint8_t c_filler;                /* byte 57 */
} TurnoverExceededMessage;

/* any Turnover Exceeded Message at all: every byte one the checker chooses */
static void any_turnover_exceeded_message(TurnoverExceededMessage *record) {
  for (size_t i = 0; i < 5; i++) { record->broker_code[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->counter_broker_code[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->warning_type[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->token[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->expiry_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->option_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ca_level[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = arbitrary(); }
  record->final = arbitrary();
  record->c_filler = arbitrary();
}

/* Turnover Exceeded Message to the wire: 58 bytes from at, returning where the next byte goes */
static size_t encode_turnover_exceeded_message(const TurnoverExceededMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->broker_code[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->counter_broker_code[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->warning_type[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->instrument_name[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expiry_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->option_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ca_level[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_volume[i]; }
  wire[at++] = record->final;
  wire[at++] = record->c_filler;

  return at;
}

/* Turnover Exceeded Message off the wire: 58 bytes from at, returning where the next byte lies */
static size_t decode_turnover_exceeded_message(TurnoverExceededMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 5; i++) { record->broker_code[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->counter_broker_code[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->warning_type[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->token[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->expiry_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->option_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ca_level[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = wire[at++]; }
  record->final = wire[at++];
  record->c_filler = wire[at++];

  return at;
}

/* every field of Turnover Exceeded Message lies on the wire at its own offset */
static void lies_turnover_exceeded_message(const TurnoverExceededMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 0 + i] == record->broker_code[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 5 + i] == record->counter_broker_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->warning_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->token[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 16 + i] == record->instrument_name[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 22 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->expiry_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 40 + i] == record->option_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 42 + i] == record->ca_level[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->trade_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 48 + i] == record->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->trade_volume[i]); }
  assert(wire[at + 56] == record->final);
  assert(wire[at + 57] == record->c_filler);
}

/* what was read of Turnover Exceeded Message is what was written, byte for byte */
static void equal_turnover_exceeded_message(const TurnoverExceededMessage *read, const TurnoverExceededMessage *written) {
  for (size_t i = 0; i < 5; i++) { assert(read->broker_code[i] == written->broker_code[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->counter_broker_code[i] == written->counter_broker_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->warning_type[i] == written->warning_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->token[i] == written->token[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->instrument_name[i] == written->instrument_name[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->expiry_date[i] == written->expiry_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->option_type[i] == written->option_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ca_level[i] == written->ca_level[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_number[i] == written->trade_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_volume[i] == written->trade_volume[i]); }
  assert(read->final == written->final);
  assert(read->c_filler == written->c_filler);
}

/* Turnover Exceeded Message: written and read back, then read and written back */
static void check_turnover_exceeded_message(void) {
  TurnoverExceededMessage sent;
  TurnoverExceededMessage got;
  uint8_t wire[58];
  uint8_t again[58];

  any_turnover_exceeded_message(&sent);
  assert(encode_turnover_exceeded_message(&sent, wire, 0) == 58);
  lies_turnover_exceeded_message(&sent, wire, 0);
  assert(decode_turnover_exceeded_message(&got, wire, 0) == 58);
  equal_turnover_exceeded_message(&got, &sent);

  for (size_t i = 0; i < 58; i++) { wire[i] = arbitrary(); }
  assert(decode_turnover_exceeded_message(&got, wire, 0) == 58);
  assert(encode_turnover_exceeded_message(&got, again, 0) == 58);
  for (size_t i = 0; i < 58; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Status Message: 278 bytes ---------------------------------------- */

/* Broadcast when a market opens, closes, enters or leaves pre open or enters or leaves pre close. Transaction Code names which */
typedef struct {
  uint8_t token[4];                              /* bytes 0 to 3 */
  SecInfo sec_info;                              /* bytes 4 to 33 */
  uint8_t market_type[2];                        /* bytes 34 to 35 */
  uint8_t reserved_4[4];                         /* bytes 36 to 39 */
  uint8_t st_bcast_destination[2];               /* bytes 40 to 41 */
  uint8_t broadcast_message_length[2];           /* bytes 42 to 43 */
  uint8_t market_status_broadcast_message[234];  /* bytes 44 to 277 */
} MarketStatusMessage;

/* any Market Status Message at all: every byte one the checker chooses */
static void any_market_status_message(MarketStatusMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->token[i] = arbitrary(); }
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->st_bcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 234; i++) { record->market_status_broadcast_message[i] = arbitrary(); }
}

/* Market Status Message to the wire: 278 bytes from at, returning where the next byte goes */
static size_t encode_market_status_message(const MarketStatusMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token[i]; }
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->st_bcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 234; i++) { wire[at++] = record->market_status_broadcast_message[i]; }

  return at;
}

/* Market Status Message off the wire: 278 bytes from at, returning where the next byte lies */
static size_t decode_market_status_message(MarketStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->token[i] = wire[at++]; }
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->st_bcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 234; i++) { record->market_status_broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Market Status Message lies on the wire at its own offset */
static void lies_market_status_message(const MarketStatusMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->token[i]); }
  lies_sec_info(&record->sec_info, wire, at + 4);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 34 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 40 + i] == record->st_bcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 42 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 234; i++) { assert(wire[at + 44 + i] == record->market_status_broadcast_message[i]); }
}

/* what was read of Market Status Message is what was written, byte for byte */
static void equal_market_status_message(const MarketStatusMessage *read, const MarketStatusMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->token[i] == written->token[i]); }
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->st_bcast_destination[i] == written->st_bcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 234; i++) { assert(read->market_status_broadcast_message[i] == written->market_status_broadcast_message[i]); }
}

/* Market Status Message: written and read back, then read and written back */
static void check_market_status_message(void) {
  MarketStatusMessage sent;
  MarketStatusMessage got;
  uint8_t wire[278];
  uint8_t again[278];

  any_market_status_message(&sent);
  assert(encode_market_status_message(&sent, wire, 0) == 278);
  lies_market_status_message(&sent, wire, 0);
  assert(decode_market_status_message(&got, wire, 0) == 278);
  equal_market_status_message(&got, &sent);

  for (size_t i = 0; i < 278; i++) { wire[i] = arbitrary(); }
  assert(decode_market_status_message(&got, wire, 0) == 278);
  assert(encode_market_status_message(&got, again, 0) == 278);
  for (size_t i = 0; i < 278; i++) { assert(again[i] == wire[i]); }
}

/* ---- Currency Assets Message: 36 bytes --------------------------------------- */

/* Broadcasts the price details of an asset */
typedef struct {
  uint8_t token[4];          /* bytes 0 to 3 */
  uint8_t bid_price[4];      /* bytes 4 to 7 */
  uint8_t ask_price[4];      /* bytes 8 to 11 */
  uint8_t deal_price[4];     /* bytes 12 to 15 */
  uint8_t symbol[10];        /* bytes 16 to 25 */
  uint8_t instrument[6];     /* bytes 26 to 31 */
  uint8_t closing_price[4];  /* bytes 32 to 35 */
} CurrencyAssetsMessage;

/* any Currency Assets Message at all: every byte one the checker chooses */
static void any_currency_assets_message(CurrencyAssetsMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->token[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->deal_price[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->instrument[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->closing_price[i] = arbitrary(); }
}

/* Currency Assets Message to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_currency_assets_message(const CurrencyAssetsMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->deal_price[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->instrument[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->closing_price[i]; }

  return at;
}

/* Currency Assets Message off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_currency_assets_message(CurrencyAssetsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->token[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->deal_price[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->instrument[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->closing_price[i] = wire[at++]; }

  return at;
}

/* every field of Currency Assets Message lies on the wire at its own offset */
static void lies_currency_assets_message(const CurrencyAssetsMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->token[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->deal_price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 16 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 26 + i] == record->instrument[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->closing_price[i]); }
}

/* what was read of Currency Assets Message is what was written, byte for byte */
static void equal_currency_assets_message(const CurrencyAssetsMessage *read, const CurrencyAssetsMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->token[i] == written->token[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_price[i] == written->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_price[i] == written->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->deal_price[i] == written->deal_price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->instrument[i] == written->instrument[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->closing_price[i] == written->closing_price[i]); }
}

/* Currency Assets Message: written and read back, then read and written back */
static void check_currency_assets_message(void) {
  CurrencyAssetsMessage sent;
  CurrencyAssetsMessage got;
  uint8_t wire[36];
  uint8_t again[36];

  any_currency_assets_message(&sent);
  assert(encode_currency_assets_message(&sent, wire, 0) == 36);
  lies_currency_assets_message(&sent, wire, 0);
  assert(decode_currency_assets_message(&got, wire, 0) == 36);
  equal_currency_assets_message(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_currency_assets_message(&got, wire, 0) == 36);
  assert(encode_currency_assets_message(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Asset Interest Rate Change Message: 12 bytes ---------------------------- */

/* Broadcast when the interest rates or volatility of an asset change */
typedef struct {
  uint8_t token[4];                   /* bytes 0 to 3 */
  uint8_t foreign_interest_rate[2];   /* bytes 4 to 5 */
  uint8_t volatility[4];              /* bytes 6 to 9 */
  uint8_t domestic_interest_rate[2];  /* bytes 10 to 11 */
} AssetInterestRateChangeMessage;

/* any Asset Interest Rate Change Message at all: every byte one the checker chooses */
static void any_asset_interest_rate_change_message(AssetInterestRateChangeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->token[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->foreign_interest_rate[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->volatility[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->domestic_interest_rate[i] = arbitrary(); }
}

/* Asset Interest Rate Change Message to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_asset_interest_rate_change_message(const AssetInterestRateChangeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->foreign_interest_rate[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->volatility[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->domestic_interest_rate[i]; }

  return at;
}

/* Asset Interest Rate Change Message off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_asset_interest_rate_change_message(AssetInterestRateChangeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->token[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->foreign_interest_rate[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->volatility[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->domestic_interest_rate[i] = wire[at++]; }

  return at;
}

/* every field of Asset Interest Rate Change Message lies on the wire at its own offset */
static void lies_asset_interest_rate_change_message(const AssetInterestRateChangeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->token[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->foreign_interest_rate[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 6 + i] == record->volatility[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->domestic_interest_rate[i]); }
}

/* what was read of Asset Interest Rate Change Message is what was written, byte for byte */
static void equal_asset_interest_rate_change_message(const AssetInterestRateChangeMessage *read, const AssetInterestRateChangeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->token[i] == written->token[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->foreign_interest_rate[i] == written->foreign_interest_rate[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->volatility[i] == written->volatility[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->domestic_interest_rate[i] == written->domestic_interest_rate[i]); }
}

/* Asset Interest Rate Change Message: written and read back, then read and written back */
static void check_asset_interest_rate_change_message(void) {
  AssetInterestRateChangeMessage sent;
  AssetInterestRateChangeMessage got;
  uint8_t wire[12];
  uint8_t again[12];

  any_asset_interest_rate_change_message(&sent);
  assert(encode_asset_interest_rate_change_message(&sent, wire, 0) == 12);
  lies_asset_interest_rate_change_message(&sent, wire, 0);
  assert(decode_asset_interest_rate_change_message(&got, wire, 0) == 12);
  equal_asset_interest_rate_change_message(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_asset_interest_rate_change_message(&got, wire, 0) == 12);
  assert(encode_asset_interest_rate_change_message(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sec Info 1: 30 bytes ---------------------------------------------------- */

/* SecInfo1 */
typedef struct {
  uint8_t instrument_name[6];  /* bytes 0 to 5 */
  uint8_t symbol[10];          /* bytes 6 to 15 */
  uint8_t series[2];           /* bytes 16 to 17 */
  uint8_t expiry_date[4];      /* bytes 18 to 21 */
  uint8_t strike_price[4];     /* bytes 22 to 25 */
  uint8_t option_type[2];      /* bytes 26 to 27 */
  uint8_t ca_level[2];         /* bytes 28 to 29 */
} SecInfo1;

/* any Sec Info 1 at all: every byte one the checker chooses */
static void any_sec_info1(SecInfo1 *record) {
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->series[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->expiry_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->option_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ca_level[i] = arbitrary(); }
}

/* Sec Info 1 to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_sec_info1(const SecInfo1 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->instrument_name[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->series[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expiry_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->option_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ca_level[i]; }

  return at;
}

/* Sec Info 1 off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_sec_info1(SecInfo1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->series[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->expiry_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->option_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ca_level[i] = wire[at++]; }

  return at;
}

/* every field of Sec Info 1 lies on the wire at its own offset */
static void lies_sec_info1(const SecInfo1 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->instrument_name[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 6 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->series[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->expiry_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 26 + i] == record->option_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 28 + i] == record->ca_level[i]); }
}

/* what was read of Sec Info 1 is what was written, byte for byte */
static void equal_sec_info1(const SecInfo1 *read, const SecInfo1 *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->instrument_name[i] == written->instrument_name[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->series[i] == written->series[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->expiry_date[i] == written->expiry_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->option_type[i] == written->option_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ca_level[i] == written->ca_level[i]); }
}

/* Sec Info 1: written and read back, then read and written back */
static void check_sec_info1(void) {
  SecInfo1 sent;
  SecInfo1 got;
  uint8_t wire[30];
  uint8_t again[30];

  any_sec_info1(&sent);
  assert(encode_sec_info1(&sent, wire, 0) == 30);
  lies_sec_info1(&sent, wire, 0);
  assert(decode_sec_info1(&got, wire, 0) == 30);
  equal_sec_info1(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_sec_info1(&got, wire, 0) == 30);
  assert(encode_sec_info1(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sec Info 2: 30 bytes ---------------------------------------------------- */

/* SecInfo2 */
typedef struct {
  uint8_t instrument_name[6];  /* bytes 0 to 5 */
  uint8_t symbol[10];          /* bytes 6 to 15 */
  uint8_t series[2];           /* bytes 16 to 17 */
  uint8_t expiry_date[4];      /* bytes 18 to 21 */
  uint8_t strike_price[4];     /* bytes 22 to 25 */
  uint8_t option_type[2];      /* bytes 26 to 27 */
  uint8_t ca_level[2];         /* bytes 28 to 29 */
} SecInfo2;

/* any Sec Info 2 at all: every byte one the checker chooses */
static void any_sec_info2(SecInfo2 *record) {
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->series[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->expiry_date[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->option_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->ca_level[i] = arbitrary(); }
}

/* Sec Info 2 to the wire: 30 bytes from at, returning where the next byte goes */
static size_t encode_sec_info2(const SecInfo2 *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->instrument_name[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->series[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expiry_date[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->strike_price[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->option_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->ca_level[i]; }

  return at;
}

/* Sec Info 2 off the wire: 30 bytes from at, returning where the next byte lies */
static size_t decode_sec_info2(SecInfo2 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { record->instrument_name[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->series[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->expiry_date[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->strike_price[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->option_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->ca_level[i] = wire[at++]; }

  return at;
}

/* every field of Sec Info 2 lies on the wire at its own offset */
static void lies_sec_info2(const SecInfo2 *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 0 + i] == record->instrument_name[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 6 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->series[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->expiry_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 26 + i] == record->option_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 28 + i] == record->ca_level[i]); }
}

/* what was read of Sec Info 2 is what was written, byte for byte */
static void equal_sec_info2(const SecInfo2 *read, const SecInfo2 *written) {
  for (size_t i = 0; i < 6; i++) { assert(read->instrument_name[i] == written->instrument_name[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->series[i] == written->series[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->expiry_date[i] == written->expiry_date[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->strike_price[i] == written->strike_price[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->option_type[i] == written->option_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->ca_level[i] == written->ca_level[i]); }
}

/* Sec Info 2: written and read back, then read and written back */
static void check_sec_info2(void) {
  SecInfo2 sent;
  SecInfo2 got;
  uint8_t wire[30];
  uint8_t again[30];

  any_sec_info2(&sent);
  assert(encode_sec_info2(&sent, wire, 0) == 30);
  lies_sec_info2(&sent, wire, 0);
  assert(decode_sec_info2(&got, wire, 0) == 30);
  equal_sec_info2(&got, &sent);

  for (size_t i = 0; i < 30; i++) { wire[i] = arbitrary(); }
  assert(decode_sec_info2(&got, wire, 0) == 30);
  assert(encode_sec_info2(&got, again, 0) == 30);
  for (size_t i = 0; i < 30; i++) { assert(again[i] == wire[i]); }
}

/* ---- Spread Combination Master Change Message: 92 bytes ---------------------- */

/* Broadcasts a change to the spread combination master, and periodically the combinations changed during the day */
typedef struct {
  uint8_t token_1[4];                    /* bytes 0 to 3 */
  uint8_t token_2[4];                    /* bytes 4 to 7 */
  SecInfo1 sec_info_1;                   /* bytes 8 to 37 */
  SecInfo2 sec_info_2;                   /* bytes 38 to 67 */
  uint8_t reference_price[4];            /* bytes 68 to 71 */
  uint8_t day_low_price_diff_range[4];   /* bytes 72 to 75 */
  uint8_t day_high_price_diff_range[4];  /* bytes 76 to 79 */
  uint8_t op_low_price_diff_range[4];    /* bytes 80 to 83 */
  uint8_t op_high_price_diff_range[4];   /* bytes 84 to 87 */
  uint8_t st_spd_eligibility;            /* byte 88 */
  uint8_t reserved_1;                    /* byte 89 */
  uint8_t delete_flag;                   /* byte 90 */
  uint8_t second_reserved_1;             /* byte 91 */
} SpreadCombinationMasterChangeMessage;

/* any Spread Combination Master Change Message at all: every byte one the checker chooses */
static void any_spread_combination_master_change_message(SpreadCombinationMasterChangeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->token_1[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->token_2[i] = arbitrary(); }
  any_sec_info1(&record->sec_info_1);
  any_sec_info2(&record->sec_info_2);
  for (size_t i = 0; i < 4; i++) { record->reference_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->day_low_price_diff_range[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->day_high_price_diff_range[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->op_low_price_diff_range[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->op_high_price_diff_range[i] = arbitrary(); }
  record->st_spd_eligibility = arbitrary();
  record->reserved_1 = arbitrary();
  record->delete_flag = arbitrary();
  record->second_reserved_1 = arbitrary();
}

/* Spread Combination Master Change Message to the wire: 92 bytes from at, returning where the next byte goes */
static size_t encode_spread_combination_master_change_message(const SpreadCombinationMasterChangeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token_1[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token_2[i]; }
  at = encode_sec_info1(&record->sec_info_1, wire, at);
  at = encode_sec_info2(&record->sec_info_2, wire, at);
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reference_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->day_low_price_diff_range[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->day_high_price_diff_range[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->op_low_price_diff_range[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->op_high_price_diff_range[i]; }
  wire[at++] = record->st_spd_eligibility;
  wire[at++] = record->reserved_1;
  wire[at++] = record->delete_flag;
  wire[at++] = record->second_reserved_1;

  return at;
}

/* Spread Combination Master Change Message off the wire: 92 bytes from at, returning where the next byte lies */
static size_t decode_spread_combination_master_change_message(SpreadCombinationMasterChangeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->token_1[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->token_2[i] = wire[at++]; }
  at = decode_sec_info1(&record->sec_info_1, wire, at);
  at = decode_sec_info2(&record->sec_info_2, wire, at);
  for (size_t i = 0; i < 4; i++) { record->reference_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->day_low_price_diff_range[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->day_high_price_diff_range[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->op_low_price_diff_range[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->op_high_price_diff_range[i] = wire[at++]; }
  record->st_spd_eligibility = wire[at++];
  record->reserved_1 = wire[at++];
  record->delete_flag = wire[at++];
  record->second_reserved_1 = wire[at++];

  return at;
}

/* every field of Spread Combination Master Change Message lies on the wire at its own offset */
static void lies_spread_combination_master_change_message(const SpreadCombinationMasterChangeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->token_1[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->token_2[i]); }
  lies_sec_info1(&record->sec_info_1, wire, at + 8);
  lies_sec_info2(&record->sec_info_2, wire, at + 38);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 68 + i] == record->reference_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 72 + i] == record->day_low_price_diff_range[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 76 + i] == record->day_high_price_diff_range[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 80 + i] == record->op_low_price_diff_range[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 84 + i] == record->op_high_price_diff_range[i]); }
  assert(wire[at + 88] == record->st_spd_eligibility);
  assert(wire[at + 89] == record->reserved_1);
  assert(wire[at + 90] == record->delete_flag);
  assert(wire[at + 91] == record->second_reserved_1);
}

/* what was read of Spread Combination Master Change Message is what was written, byte for byte */
static void equal_spread_combination_master_change_message(const SpreadCombinationMasterChangeMessage *read, const SpreadCombinationMasterChangeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->token_1[i] == written->token_1[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->token_2[i] == written->token_2[i]); }
  equal_sec_info1(&read->sec_info_1, &written->sec_info_1);
  equal_sec_info2(&read->sec_info_2, &written->sec_info_2);
  for (size_t i = 0; i < 4; i++) { assert(read->reference_price[i] == written->reference_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->day_low_price_diff_range[i] == written->day_low_price_diff_range[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->day_high_price_diff_range[i] == written->day_high_price_diff_range[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->op_low_price_diff_range[i] == written->op_low_price_diff_range[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->op_high_price_diff_range[i] == written->op_high_price_diff_range[i]); }
  assert(read->st_spd_eligibility == written->st_spd_eligibility);
  assert(read->reserved_1 == written->reserved_1);
  assert(read->delete_flag == written->delete_flag);
  assert(read->second_reserved_1 == written->second_reserved_1);
}

/* Spread Combination Master Change Message: written and read back, then read and written back */
static void check_spread_combination_master_change_message(void) {
  SpreadCombinationMasterChangeMessage sent;
  SpreadCombinationMasterChangeMessage got;
  uint8_t wire[92];
  uint8_t again[92];

  any_spread_combination_master_change_message(&sent);
  assert(encode_spread_combination_master_change_message(&sent, wire, 0) == 92);
  lies_spread_combination_master_change_message(&sent, wire, 0);
  assert(decode_spread_combination_master_change_message(&got, wire, 0) == 92);
  equal_spread_combination_master_change_message(&got, &sent);

  for (size_t i = 0; i < 92; i++) { wire[i] = arbitrary(); }
  assert(decode_spread_combination_master_change_message(&got, wire, 0) == 92);
  assert(encode_spread_combination_master_change_message(&got, again, 0) == 92);
  for (size_t i = 0; i < 92; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_bcast_header();
  check_broadcast_journal_vct_message();
  check_sec_info();
  check_instrument_master_change_message();
  check_participant_master_change_message();
  check_turnover_exceeded_message();
  check_market_status_message();
  check_currency_assets_message();
  check_asset_interest_rate_change_message();
  check_sec_info1();
  check_sec_info2();
  check_spread_combination_master_change_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
